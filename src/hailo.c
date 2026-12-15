/*
 * hailo: 1:1 bindings of HailoRT. The C API's functions, structs and constants keep their C names, and
 * dropping the last PHP reference to a C handle does not release it. The C++ API's classes are in
 * namespace hailort, and own their native object as C++ does.
 */
#include "runtime.h"
#include "callbacks.h"
#include "ext/standard/info.h"

ZEND_DECLARE_MODULE_GLOBALS(hailo)

static PHP_GINIT_FUNCTION(hailo)
{
#if defined(COMPILE_DL_HAILO) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&hailo_globals->boxes, 16, NULL, NULL, 1);
	hailo_globals->queue = NULL;
}

static PHP_GSHUTDOWN_FUNCTION(hailo)
{
	zend_hash_destroy(&hailo_globals->boxes);
}

PHP_MINIT_FUNCTION(hailo)
{
	php_hailo_register_types();
	php_hailo_register_constants(module_number);
	php_hailo_register_functions();
	php_hailo_register_callbacks();
	php_hailort_register();
	php_hailort_register_genai(module_number);
	php_hailo_queue_minit();
#ifdef HAILO_PROBES
	REGISTER_BOOL_CONSTANT("HAILO_PROBES", true, CONST_PERSISTENT);
#endif
	return SUCCESS;
}

PHP_RINIT_FUNCTION(hailo)
{
#if defined(COMPILE_DL_HAILO) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	php_hailo_queue_rinit();
	return SUCCESS;
}

PHP_RSHUTDOWN_FUNCTION(hailo)
{
	php_hailo_queue_rshutdown();
	return SUCCESS;
}

PHP_MINFO_FUNCTION(hailo)
{
	hailo_version_t version = {0};
	char text[48] = "unknown";

	if (hailo_get_library_version(&version) == HAILO_SUCCESS) {
		snprintf(text, sizeof(text), "%u.%u.%u", version.major, version.minor, version.revision);
	}
	php_info_print_table_start();
	php_info_print_table_row(2, "hailo support", "enabled");
	php_info_print_table_row(2, "Version", PHP_HAILO_VERSION);
	php_info_print_table_row(2, "HailoRT version", text);
	php_info_print_table_end();
}

zend_module_entry hailo_module_entry = {
	STANDARD_MODULE_HEADER,
	"hailo",
	NULL,
	PHP_MINIT(hailo),
	NULL,
	PHP_RINIT(hailo),
	PHP_RSHUTDOWN(hailo),
	PHP_MINFO(hailo),
	PHP_HAILO_VERSION,
	PHP_MODULE_GLOBALS(hailo),
	PHP_GINIT(hailo),
	PHP_GSHUTDOWN(hailo),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_HAILO
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(hailo)
#endif
