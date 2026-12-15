#ifndef PHP_HAILO_H
#define PHP_HAILO_H

extern zend_module_entry hailo_module_entry;
#define phpext_hailo_ptr &hailo_module_entry

#define PHP_HAILO_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_HAILO)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
