#ifndef HAILO_RUNTIME_H
#define HAILO_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include <stdbool.h>
#include <stdint.h>
#include "php.h"
#include "zend_exceptions.h"
#include "php_hailo.h"

#include <hailo/hailort.h>

ZEND_BEGIN_MODULE_GLOBALS(hailo)
	HashTable boxes;                 /* native address => zend_object*, live handles only, not refcounted */
	struct php_hailo_queue *queue;   /* this request's callback queue (src/callbacks.c) */
ZEND_END_MODULE_GLOBALS(hailo)

ZEND_EXTERN_MODULE_GLOBALS(hailo)
#define HAILO_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(hailo, v)

typedef struct {
	void *ptr;                       /* the native object; NULL once released */
	void *parent;                    /* the native object whose release ends this one; NULL for none */
	zend_object std;
} php_hailo_handle;

static zend_always_inline php_hailo_handle *php_hailo_handle_from(zend_object *obj)
{
	return (php_hailo_handle *) ((char *) obj - XtOffsetOf(php_hailo_handle, std));
}

/* The native pointer of a handle argument: NULL once released, which HailoRT answers with HAILO_INVALID_ARGUMENT. */
#define HAILO_PTR(zv) (php_hailo_handle_from(Z_OBJ_P(zv))->ptr)

/* Handle object model: not constructable from PHP, not cloneable, not serializable. */
void php_hailo_handle_setup(zend_class_entry *ce);

/* The PHP object for ptr, the one already boxed when there is one; null for NULL. */
void php_hailo_box(zval *rv, void *ptr, void *parent, zend_class_entry *ce);

/* HailoRT destroyed ptr: its PHP object, and those of everything it owned, read 0 from pointer(). */
void php_hailo_release(void *ptr);

/*
 * A handle HailoRT dereferences without checking: a ValueError when it was released (site
 * hailo-released-handle). Callers RETURN_THROWS on EG(exception).
 */
void *php_hailo_handle_arg(zval *zv, uint32_t arg_num);

/* A list's C count, its own parameter: false (and a ValueError) when past the list (site hailo-list-count). */
bool php_hailo_list_count(zend_long given, uint32_t length, uint32_t count_arg, uint32_t list_arg);

/* The first count elements of a list of handles of class ce as an ecalloc'd C array; NULL on a TypeError. */
void **php_hailo_handles_from(HashTable *list, zend_long count, zend_class_entry *ce, uint32_t arg);

/* A struct's element count: false (and a ValueError) when past its C array (site hailo-struct-count). */
bool php_hailo_struct_count(zend_long given, size_t capacity, const char *field);

/* The declared property at slot i, dereferenced. */
static zend_always_inline zval *php_hailo_prop(zend_object *obj, uint32_t i)
{
	zval *zv = OBJ_PROP_NUM(obj, i);
	ZVAL_DEREF(zv);
	return zv;
}

static zend_always_inline zend_long php_hailo_prop_long(zend_object *obj, uint32_t i)
{
	zval *zv = php_hailo_prop(obj, i);
	return Z_TYPE_P(zv) == IS_LONG ? Z_LVAL_P(zv) : 0;
}

static zend_always_inline double php_hailo_prop_double(zend_object *obj, uint32_t i)
{
	zval *zv = php_hailo_prop(obj, i);
	return Z_TYPE_P(zv) == IS_DOUBLE ? Z_DVAL_P(zv) : 0.0;
}

static zend_always_inline bool php_hailo_prop_bool(zend_object *obj, uint32_t i)
{
	return Z_TYPE_P(php_hailo_prop(obj, i)) == IS_TRUE;
}

/* A char[size] field: at most size - 1 bytes, NUL-terminated. */
void php_hailo_prop_chars(zend_object *obj, uint32_t i, char *out, size_t size);

/* A uint8_t[size] field: the string's bytes, the rest zero. */
void php_hailo_prop_bytes(zend_object *obj, uint32_t i, uint8_t *out, size_t size);

/* Replaces the value of a freshly made object's slot i. */
#define HAILO_SLOT(obj, i) OBJ_PROP_NUM(obj, i)

#define HAILO_POINTER_METHODS(cls) \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) HAILO_PTR(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		php_hailo_box(return_value, (void *) (uintptr_t) p, NULL, zend_get_called_scope(execute_data)); } \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

void php_hailo_register_types(void);
void php_hailo_register_constants(int module_number);
void php_hailo_register_functions(void);
void php_hailo_register_callbacks(void);

void php_hailo_queue_minit(void);
void php_hailo_queue_rinit(void);
void php_hailo_queue_rshutdown(void);

/* HailoRT is done with device: its notification callables go. */
void php_hailo_device_gone(void *device);

/*
 * The probe switch. A kept refusal site reads `if (!HAILO_PROBE_OFF("<id>") && (<check>))`.
 * A build configured with --enable-hailo-probes lets env PHP_HAILO_PROBE_OFF=<id> turn that one
 * site off, so tests/Probes can show the crash the site prevents.
 */
#ifdef HAILO_PROBES
bool php_hailo_probe_off(const char *id);
# define HAILO_PROBE_OFF(id) php_hailo_probe_off(id)
#else
# define HAILO_PROBE_OFF(id) 0
#endif

#endif
