/*
 * Callbacks. HailoRT calls back on its own threads, and none of its callbacks returns a value: the
 * call is copied and posted, HailoRT's thread goes on, and the owning PHP thread runs the callable
 * at its next interrupt point.
 *
 * HailoRT is given a record's number as its opaque, never a pointer: a call for a record that is
 * gone finds nothing and is dropped.
 */
#include "types.h"
#include "callbacks.h"
#include "../stubs/callbacks_arginfo.h"

#include <pthread.h>
#include <stdlib.h>

enum { HAILO_CB_NOTIFICATION = 1, HAILO_CB_READ, HAILO_CB_WRITE, HAILO_CB_INFER, HAILO_CB_INFER_FPS };

typedef struct php_hailo_queue php_hailo_queue;

typedef struct php_hailo_cb {
	struct php_hailo_cb *next;
	uintptr_t number;
	php_hailo_queue *queue;
	int kind;
	hailo_device device;                  /* notifications only */
	hailo_notification_id_t id;           /* notifications only */
	zend_long opaque;
	zval callable;                        /* owner thread only */
} php_hailo_cb;

typedef struct php_hailo_event {
	struct php_hailo_event *next;
	uintptr_t number;
	hailo_device device;
	union {
		hailo_notification_t notification;
		hailo_stream_read_async_completion_info_t read;
		hailo_stream_write_async_completion_info_t write;
		struct { hailo_status status; uint32_t fps; } infer;
	} u;
} php_hailo_event;

struct php_hailo_queue {
	php_hailo_event *head, *tail;
	zend_atomic_bool *vm_interrupt;
};

/* Guards every record and every queue. */
static pthread_mutex_t php_hailo_lock = PTHREAD_MUTEX_INITIALIZER;
static php_hailo_cb *php_hailo_records;
static uintptr_t php_hailo_last_number;

static void (*php_hailo_prev_interrupt)(zend_execute_data *execute_data);

static php_hailo_cb *php_hailo_find(uintptr_t number)
{
	php_hailo_cb *cb = php_hailo_records;

	while (cb != NULL && cb->number != number) {
		cb = cb->next;
	}
	return cb;
}

/* Any thread. */
static void php_hailo_post(const php_hailo_event *event)
{
	php_hailo_event *copy = malloc(sizeof(*copy));
	php_hailo_cb *cb;

	if (copy == NULL) {
		return;
	}
	*copy = *event;
	copy->next = NULL;

	pthread_mutex_lock(&php_hailo_lock);
	cb = php_hailo_find(event->number);
	if (cb == NULL) {
		pthread_mutex_unlock(&php_hailo_lock);
		free(copy);
		return;
	}
	if (cb->queue->tail != NULL) {
		cb->queue->tail->next = copy;
	} else {
		cb->queue->head = copy;
	}
	cb->queue->tail = copy;
	zend_atomic_bool_store(cb->queue->vm_interrupt, true);
	pthread_mutex_unlock(&php_hailo_lock);
}

static void php_hailo_on_notification(hailo_device device, const hailo_notification_t *notification, void *opaque)
{
	php_hailo_event event = { .number = (uintptr_t) opaque, .device = device };

	event.u.notification = *notification;
	php_hailo_post(&event);
}

static void php_hailo_on_read(const hailo_stream_read_async_completion_info_t *info)
{
	php_hailo_event event = { .number = (uintptr_t) info->opaque };

	event.u.read = *info;
	php_hailo_post(&event);
}

static void php_hailo_on_write(const hailo_stream_write_async_completion_info_t *info)
{
	php_hailo_event event = { .number = (uintptr_t) info->opaque };

	event.u.write = *info;
	php_hailo_post(&event);
}

static uintptr_t php_hailo_record(int kind, zval *callable, zend_long opaque, hailo_device device, hailo_notification_id_t id)
{
	php_hailo_cb *cb = pecalloc(1, sizeof(*cb), 1);

	cb->kind = kind;
	cb->queue = HAILO_G(queue);
	cb->device = device;
	cb->id = id;
	cb->opaque = opaque;
	ZVAL_COPY(&cb->callable, callable);

	pthread_mutex_lock(&php_hailo_lock);
	cb->number = ++php_hailo_last_number;
	cb->next = php_hailo_records;
	php_hailo_records = cb;
	pthread_mutex_unlock(&php_hailo_lock);

	return cb->number;
}

/* This thread's records that match: by number, or a device's notification, or (0, NULL) all of them. */
static void php_hailo_forget(uintptr_t number, hailo_device device, int id, uintptr_t except)
{
	php_hailo_cb *gone = NULL;

	pthread_mutex_lock(&php_hailo_lock);
	for (php_hailo_cb **at = &php_hailo_records; *at != NULL;) {
		php_hailo_cb *cb = *at;
		bool match = cb->queue == HAILO_G(queue) && cb->number != except
			&& (number == 0 || cb->number == number)
			&& (device == NULL || (cb->kind == HAILO_CB_NOTIFICATION && cb->device == device && (id < 0 || (int) cb->id == id)));
		if (match) {
			*at = cb->next;
			cb->next = gone;
			gone = cb;
		} else {
			at = &cb->next;
		}
	}
	pthread_mutex_unlock(&php_hailo_lock);

	/* Outside the lock: freeing a callable can run a destructor. */
	while (gone != NULL) {
		php_hailo_cb *cb = gone;
		gone = cb->next;
		zval_ptr_dtor(&cb->callable);
		pefree(cb, 1);
	}
}

uintptr_t php_hailo_infer_begin(zval *callable, bool with_fps)
{
	return php_hailo_record(with_fps ? HAILO_CB_INFER_FPS : HAILO_CB_INFER, callable, 0, NULL, 0);
}

void php_hailo_infer_cancel(uintptr_t number)
{
	php_hailo_forget(number, NULL, -1, 0);
}

void php_hailo_infer_done(uintptr_t number, hailo_status status, uint32_t fps)
{
	php_hailo_event event = { .number = number };

	event.u.infer.status = status;
	event.u.infer.fps = fps;
	php_hailo_post(&event);
}

void php_hailo_device_gone(void *device)
{
	php_hailo_forget(0, device, -1, 0);
}

static void php_hailo_serve(php_hailo_event *event)
{
	php_hailo_cb *cb;
	zval callable, args[3], retval;
	zend_long opaque;
	uint32_t argc = 1;
	int kind;

	pthread_mutex_lock(&php_hailo_lock);
	cb = php_hailo_find(event->number);
	if (cb == NULL) {
		pthread_mutex_unlock(&php_hailo_lock);
		return;
	}
	ZVAL_COPY(&callable, &cb->callable);
	opaque = cb->opaque;
	kind = cb->kind;
	pthread_mutex_unlock(&php_hailo_lock);

	if (kind == HAILO_CB_NOTIFICATION) {
		php_hailo_box(&args[0], event->device, NULL, php_hailo_ce_hailo_device);
		php_hailo_hailo_notification_t_to(&event->u.notification, &args[1]);
		ZVAL_LONG(&args[2], opaque);
		argc = 3;
	} else {
		/* HailoRT calls back once for each transfer. */
		php_hailo_forget(event->number, NULL, -1, 0);
		if (kind == HAILO_CB_READ) {
			event->u.read.opaque = (void *) (uintptr_t) opaque;
			php_hailo_hailo_stream_read_async_completion_info_t_to(&event->u.read, &args[0]);
		} else if (kind == HAILO_CB_INFER || kind == HAILO_CB_INFER_FPS) {
			php_hailort_completion(&args[0], event->u.infer.status);
			ZVAL_LONG(&args[1], event->u.infer.fps);
			argc = kind == HAILO_CB_INFER_FPS ? 2 : 1;
		} else {
			event->u.write.opaque = (void *) (uintptr_t) opaque;
			php_hailo_hailo_stream_write_async_completion_info_t_to(&event->u.write, &args[0]);
		}
	}
	ZVAL_UNDEF(&retval);
	call_user_function(NULL, NULL, &callable, &retval, argc, args);
	zval_ptr_dtor(&retval);
	for (uint32_t i = 0; i < argc; i++) {
		zval_ptr_dtor(&args[i]);
	}
	zval_ptr_dtor(&callable);
}

static void php_hailo_interrupt(zend_execute_data *execute_data)
{
	php_hailo_queue *queue = HAILO_G(queue);

	while (queue != NULL) {
		php_hailo_event *event;

		pthread_mutex_lock(&php_hailo_lock);
		event = queue->head;
		if (event != NULL && EG(exception) != NULL) {
			/* No callable runs under a pending exception: the rest waits for the next interrupt point. */
			zend_atomic_bool_store(queue->vm_interrupt, true);
			event = NULL;
		}
		if (event != NULL) {
			queue->head = event->next;
			if (queue->head == NULL) {
				queue->tail = NULL;
			}
		}
		pthread_mutex_unlock(&php_hailo_lock);
		if (event == NULL) {
			break;
		}
		php_hailo_serve(event);
		free(event);
	}
	if (php_hailo_prev_interrupt != NULL) {
		php_hailo_prev_interrupt(execute_data);
	}
}

/* Only the forking thread exists in the child: a lock another thread held is void. */
static void php_hailo_atfork_child(void)
{
	pthread_mutex_init(&php_hailo_lock, NULL);
}

void php_hailo_queue_minit(void)
{
	php_hailo_prev_interrupt = zend_interrupt_function;
	zend_interrupt_function = php_hailo_interrupt;
	pthread_atfork(NULL, NULL, php_hailo_atfork_child);
}

void php_hailo_queue_rinit(void)
{
	php_hailo_queue *queue = pecalloc(1, sizeof(*queue), 1);

	queue->vm_interrupt = &EG(vm_interrupt);
	HAILO_G(queue) = queue;
}

void php_hailo_queue_rshutdown(void)
{
	php_hailo_queue *queue = HAILO_G(queue);

	if (queue == NULL) {
		return;
	}
	/* With its records gone nothing reaches the queue any more. */
	php_hailo_forget(0, NULL, -1, 0);
	HAILO_G(queue) = NULL;
	while (queue->head != NULL) {
		php_hailo_event *event = queue->head;
		queue->head = event->next;
		free(event);
	}
	pefree(queue, 1);
}

PHP_FUNCTION(hailo_set_notification_callback)
{
	zval *z_device;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	zend_long notification_id, opaque;
	hailo_device device;
	hailo_status status;
	uintptr_t number;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(z_device, php_hailo_ce_hailo_device)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_LONG(notification_id)
		Z_PARAM_LONG(opaque)
	ZEND_PARSE_PARAMETERS_END();

	device = HAILO_PTR(z_device);
	number = php_hailo_record(HAILO_CB_NOTIFICATION, &fci.function_name, opaque, device, (hailo_notification_id_t) notification_id);
	status = hailo_set_notification_callback(device, php_hailo_on_notification, (hailo_notification_id_t) notification_id, (void *) number);
	if (status != HAILO_SUCCESS) {
		php_hailo_forget(number, NULL, -1, 0);
	} else {
		/* HailoRT keeps one callback for each id: the one before is replaced. */
		php_hailo_forget(0, device, (int) notification_id, number);
	}
	RETURN_LONG(status);
}

PHP_FUNCTION(hailo_remove_notification_callback)
{
	zval *z_device;
	zend_long notification_id;
	hailo_device device;
	hailo_status status;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(z_device, php_hailo_ce_hailo_device)
		Z_PARAM_LONG(notification_id)
	ZEND_PARSE_PARAMETERS_END();

	device = HAILO_PTR(z_device);
	status = hailo_remove_notification_callback(device, (hailo_notification_id_t) notification_id);
	if (status == HAILO_SUCCESS) {
		php_hailo_forget(0, device, (int) notification_id, 0);
	}
	RETURN_LONG(status);
}

PHP_FUNCTION(hailo_stream_read_raw_buffer_async)
{
	zval *z_stream;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	zend_long buffer, size, opaque;
	hailo_status status;
	uintptr_t number;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_stream, php_hailo_ce_hailo_output_stream)
		Z_PARAM_LONG(buffer)
		Z_PARAM_LONG(size)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_LONG(opaque)
	ZEND_PARSE_PARAMETERS_END();

	number = php_hailo_record(HAILO_CB_READ, &fci.function_name, opaque, NULL, 0);
	status = hailo_stream_read_raw_buffer_async(HAILO_PTR(z_stream), (void *) (uintptr_t) buffer, (size_t) size, php_hailo_on_read, (void *) number);
	if (status != HAILO_SUCCESS) {
		php_hailo_forget(number, NULL, -1, 0);
	}
	RETURN_LONG(status);
}

PHP_FUNCTION(hailo_stream_write_raw_buffer_async)
{
	zval *z_stream;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	zend_long buffer, size, opaque;
	hailo_status status;
	uintptr_t number;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(z_stream, php_hailo_ce_hailo_input_stream)
		Z_PARAM_LONG(buffer)
		Z_PARAM_LONG(size)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_LONG(opaque)
	ZEND_PARSE_PARAMETERS_END();

	number = php_hailo_record(HAILO_CB_WRITE, &fci.function_name, opaque, NULL, 0);
	status = hailo_stream_write_raw_buffer_async(HAILO_PTR(z_stream), (const void *) (uintptr_t) buffer, (size_t) size, php_hailo_on_write, (void *) number);
	if (status != HAILO_SUCCESS) {
		php_hailo_forget(number, NULL, -1, 0);
	}
	RETURN_LONG(status);
}

void php_hailo_register_callbacks(void)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
