/* Handles, argument lists and struct fields: what the generated sources are built on. */
#include "runtime.h"

#include <stdlib.h>
#include <string.h>

static zend_object_handlers php_hailo_handle_handlers;

static zend_object *php_hailo_create_object(zend_class_entry *ce)
{
	php_hailo_handle *intern = zend_object_alloc(sizeof(php_hailo_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = ce->default_object_handlers;
	intern->ptr = NULL;
	intern->parent = NULL;

	return &intern->std;
}

static void php_hailo_free_object(zend_object *object)
{
	php_hailo_handle *intern = php_hailo_handle_from(object);

	if (intern->ptr != NULL) {
		zend_hash_index_del(&HAILO_G(boxes), (zend_ulong) (uintptr_t) intern->ptr);
		intern->ptr = NULL;
	}
	zend_object_std_dtor(object);
}

void php_hailo_handle_setup(zend_class_entry *ce)
{
	if (php_hailo_handle_handlers.free_obj == NULL) {
		memcpy(&php_hailo_handle_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		php_hailo_handle_handlers.offset = XtOffsetOf(php_hailo_handle, std);
		php_hailo_handle_handlers.free_obj = php_hailo_free_object;
		php_hailo_handle_handlers.clone_obj = NULL;
	}

	ce->create_object = php_hailo_create_object;
	ce->default_object_handlers = &php_hailo_handle_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE;
}

void php_hailo_box(zval *rv, void *ptr, void *parent, zend_class_entry *ce)
{
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}

	existing = zend_hash_index_find_ptr(&HAILO_G(boxes), (zend_ulong) (uintptr_t) ptr);
	if (existing != NULL && existing->ce == ce) {
		if (parent != NULL) {
			php_hailo_handle_from(existing)->parent = parent;
		}
		ZVAL_OBJ_COPY(rv, existing);
		return;
	}
	if (existing != NULL) {
		/* Another class boxed this address: detach it, so freeing it cannot drop the new entry. */
		php_hailo_handle_from(existing)->ptr = NULL;
	}

	object_init_ex(rv, ce);
	php_hailo_handle_from(Z_OBJ_P(rv))->ptr = ptr;
	php_hailo_handle_from(Z_OBJ_P(rv))->parent = parent;
	zend_hash_index_update_ptr(&HAILO_G(boxes), (zend_ulong) (uintptr_t) ptr, Z_OBJ_P(rv));
}

void php_hailo_release(void *ptr)
{
	zend_object *object;
	void *child;

	if (ptr == NULL) {
		return;
	}
	object = zend_hash_index_find_ptr(&HAILO_G(boxes), (zend_ulong) (uintptr_t) ptr);
	if (object != NULL) {
		php_hailo_handle_from(object)->ptr = NULL;
		zend_hash_index_del(&HAILO_G(boxes), (zend_ulong) (uintptr_t) ptr);
	}
	php_hailo_device_gone(ptr);

	/* Each release changes the table, so the search starts over until no child is left. */
	do {
		child = NULL;
		ZEND_HASH_FOREACH_PTR(&HAILO_G(boxes), object) {
			if (php_hailo_handle_from(object)->parent == ptr) {
				child = php_hailo_handle_from(object)->ptr;
				break;
			}
		} ZEND_HASH_FOREACH_END();
		php_hailo_release(child);
	} while (child != NULL);
}

void *php_hailo_handle_arg(zval *zv, uint32_t arg_num)
{
	void *ptr = HAILO_PTR(zv);

	if (!HAILO_PROBE_OFF("hailo-released-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "%s has been released", ZSTR_VAL(Z_OBJCE_P(zv)->name)); /* binding:hailo-released-handle */
	}
	return ptr;
}

bool php_hailo_list_count(zend_long given, uint32_t length, uint32_t count_arg, uint32_t list_arg)
{
	if (!HAILO_PROBE_OFF("hailo-list-count") && (given < 0 || (zend_ulong) given > length)) {
		zend_argument_value_error(count_arg, "must be between 0 and the length of argument #%u ($%s)", list_arg, get_active_function_arg_name(list_arg)); /* binding:hailo-list-count */
		return false;
	}
	return true;
}

bool php_hailo_struct_count(zend_long given, size_t capacity, const char *field)
{
	if (!HAILO_PROBE_OFF("hailo-struct-count") && (given < 0 || (zend_ulong) given > capacity)) {
		zend_value_error("%s must be between 0 and %zu", field, capacity); /* binding:hailo-struct-count */
		return false;
	}
	return true;
}

void **php_hailo_handles_from(HashTable *list, zend_long count, zend_class_entry *ce, uint32_t arg)
{
	void **out = ecalloc((size_t) zend_hash_num_elements(list) + 1, sizeof(void *));
	zend_long i = 0;
	zval *element;

	ZEND_HASH_FOREACH_VAL(list, element) {
		if (i == count) {
			break;
		}
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != ce) {
			zend_argument_type_error(arg, "must be a list of %s, %s given", ZSTR_VAL(ce->name), zend_zval_value_name(element)); /* binding:hailo-handle-type */
			efree(out);
			return NULL;
		}
		/* HailoRT uses each element unchecked. */
		out[i++] = php_hailo_handle_arg(element, arg);
		if (EG(exception)) {
			efree(out);
			return NULL;
		}
	} ZEND_HASH_FOREACH_END();

	return out;
}

void php_hailo_prop_chars(zend_object *obj, uint32_t i, char *out, size_t size)
{
	zval *zv = php_hailo_prop(obj, i);
	size_t length = Z_TYPE_P(zv) == IS_STRING ? MIN(Z_STRLEN_P(zv), size - 1) : 0;

	memset(out, 0, size);
	if (length > 0) {
		memcpy(out, Z_STRVAL_P(zv), length);
	}
}

void php_hailo_prop_bytes(zend_object *obj, uint32_t i, uint8_t *out, size_t size)
{
	zval *zv = php_hailo_prop(obj, i);
	size_t length = Z_TYPE_P(zv) == IS_STRING ? MIN(Z_STRLEN_P(zv), size) : 0;

	memset(out, 0, size);
	if (length > 0) {
		memcpy(out, Z_STRVAL_P(zv), length);
	}
}

#ifdef HAILO_PROBES
bool php_hailo_probe_off(const char *id)
{
	const char *off = getenv("PHP_HAILO_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
