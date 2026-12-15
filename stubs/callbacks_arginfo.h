/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 0b003c70a43ec173d364877acd510d45e76a4bb3 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_notification_callback, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, notification_id, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, opaque, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_remove_notification_callback, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, notification_id, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_stream_read_raw_buffer_async, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, user_callback, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, opaque, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_stream_write_raw_buffer_async, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, user_callback, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, opaque, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(hailo_set_notification_callback);
ZEND_FUNCTION(hailo_remove_notification_callback);
ZEND_FUNCTION(hailo_stream_read_raw_buffer_async);
ZEND_FUNCTION(hailo_stream_write_raw_buffer_async);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(hailo_set_notification_callback, arginfo_hailo_set_notification_callback)
	ZEND_FE(hailo_remove_notification_callback, arginfo_hailo_remove_notification_callback)
	ZEND_FE(hailo_stream_read_raw_buffer_async, arginfo_hailo_stream_read_raw_buffer_async)
	ZEND_FE(hailo_stream_write_raw_buffer_async, arginfo_hailo_stream_write_raw_buffer_async)
	ZEND_FE_END
};
