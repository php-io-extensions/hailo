/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 050a4c7c34dc2a99552bbe3a0634254af909ac76 */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_MemoryView___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_MemoryView_data, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_MemoryView_size arginfo_class_hailort_MemoryView_data

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_Buffer___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_Buffer_data arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_Buffer_size arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_Hef___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_Hef_create, 0, 1, hailort\\Hef, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, hef, hailort\\MemoryView, MAY_BE_STRING, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_Hef_hash, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, hef_path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_Hef_get_description, 0, 2, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, stream_infos, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, vstream_infos, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_Hef_get_network_groups_names, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_Hef_get_compatible_device_archs arginfo_class_hailort_Hef_get_network_groups_names

#define arginfo_class_hailort_Hef_get_external_resource_names arginfo_class_hailort_Hef_get_network_groups_names

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_Hef_get_external_resources, 0, 1, hailort\\MemoryView, 0)
	ZEND_ARG_TYPE_INFO(0, resource_name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_Hef_set_memory_footprint_optimization, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, should_optimize, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_Hef_get_computational_ops, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, net_group_name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_VDevice___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_VDevice_create, 0, 0, hailort\\VDevice, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, params, hailo_vdevice_params_t, MAY_BE_ARRAY|MAY_BE_NULL, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_VDevice_create_infer_model, 0, 1, hailort\\InferModel, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, hef, hailort\\MemoryView|hailort\\Hef, MAY_BE_STRING, NULL)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, name, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_VDevice_get_physical_devices_ids arginfo_class_hailort_Hef_get_network_groups_names

#define arginfo_class_hailort_VDevice_get_default_streams_interface arginfo_class_hailort_MemoryView_data

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_VDevice_dma_map, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, address, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_VDevice_dma_unmap arginfo_class_hailort_VDevice_dma_map

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_VDevice_dma_map_dmabuf, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dmabuf_fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_VDevice_dma_unmap_dmabuf arginfo_class_hailort_VDevice_dma_map_dmabuf

#define arginfo_class_hailort_VDevice_before_fork arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_VDevice_after_fork_in_parent arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_VDevice_after_fork_in_child arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_InferModel___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_InferModel_hef, 0, 0, hailort\\Hef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_set_batch_size, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, batch_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_set_power_mode, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, power_mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_set_hw_latency_measurement_flags, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, latency, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_set_enable_kv_cache, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enable_kv_cache, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_InferModel_configure, 0, 0, hailort\\ConfiguredInferModel, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_InferModel_input, 0, 0, hailort\\InferModel\\InferStream, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, name, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_InferModel_output arginfo_class_hailort_InferModel_input

#define arginfo_class_hailort_InferModel_inputs arginfo_class_hailort_Hef_get_network_groups_names

#define arginfo_class_hailort_InferModel_outputs arginfo_class_hailort_Hef_get_network_groups_names

#define arginfo_class_hailort_InferModel_get_input_names arginfo_class_hailort_Hef_get_network_groups_names

#define arginfo_class_hailort_InferModel_get_output_names arginfo_class_hailort_Hef_get_network_groups_names

#define arginfo_class_hailort_ConfiguredInferModel___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_create_bindings, 0, 0, hailort\\ConfiguredInferModel\\Bindings, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, buffers, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_wait_for_async_ready, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, timeout, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, frames_count, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_ConfiguredInferModel_activate arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_ConfiguredInferModel_deactivate arginfo_class_hailort_MemoryView_data

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_run, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, bindings, hailort\\ConfiguredInferModel\\Bindings, 0)
	ZEND_ARG_TYPE_INFO(0, timeout, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_run_async, 0, 1, hailort\\AsyncInferJob, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, bindings, hailort\\ConfiguredInferModel\\Bindings, MAY_BE_ARRAY, NULL)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, callback, IS_CALLABLE, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_run_async_for_duration, 0, 4, hailort\\AsyncInferJob, 0)
	ZEND_ARG_OBJ_INFO(0, bindings, hailort\\ConfiguredInferModel\\Bindings, 0)
	ZEND_ARG_TYPE_INFO(0, duration_ms, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, sleep_between_frames_ms, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_ConfiguredInferModel_get_hw_latency_measurement arginfo_class_hailort_MemoryView_data

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_set_scheduler_timeout, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, timeout, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_set_scheduler_threshold, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, threshold, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_set_scheduler_priority, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, priority, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_ConfiguredInferModel_get_async_queue_size arginfo_class_hailort_MemoryView_data

#define arginfo_class_hailort_ConfiguredInferModel_shutdown arginfo_class_hailort_MemoryView_data

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_update_cache_offset, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, offset_delta_entries, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_init_cache, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, read_offset, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_ConfiguredInferModel_get_cache_buffers arginfo_class_hailort_Hef_get_network_groups_names

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_update_cache_buffer, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cache_id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, buffer, hailort\\MemoryView, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_AsyncInferJob___construct arginfo_class_hailort_Buffer___construct

#define arginfo_class_hailort_AsyncInferJob_wait arginfo_class_hailort_ConfiguredInferModel_set_scheduler_timeout

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_AsyncInferJob_detach, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_InferModel_InferStream___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_name, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_InferModel_InferStream_shape, 0, 0, hailo_3d_image_shape_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_InferModel_InferStream_format, 0, 0, hailo_format_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_InferModel_InferStream_get_frame_size arginfo_class_hailort_MemoryView_data

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_InferModel_InferStream_get_nms_shape, 0, 0, hailo_nms_shape_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_format_type, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_format_order, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, order, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_InferModel_InferStream_get_quant_infos arginfo_class_hailort_Hef_get_network_groups_names

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_is_nms, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_nms_score_threshold, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, threshold, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_nms_classes_filter_mask, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, classes_filter_mask, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_InferModel_InferStream_set_nms_iou_threshold arginfo_class_hailort_InferModel_InferStream_set_nms_score_threshold

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_nms_max_proposals_per_class, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, max_proposals_per_class, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_nms_max_proposals_total, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, max_proposals_total, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_InferModel_InferStream_set_nms_max_accumulated_mask_size, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, max_accumulated_mask_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_ConfiguredInferModel_Bindings___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_input, 0, 0, hailort\\ConfiguredInferModel\\Bindings\\InferStream, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, name, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_ConfiguredInferModel_Bindings_output arginfo_class_hailort_ConfiguredInferModel_Bindings_input

#define arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream___construct arginfo_class_hailort_Buffer___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_set_buffer, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, view, hailort\\MemoryView, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_get_buffer, 0, 0, hailort\\MemoryView, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_set_pix_buffer, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pix_buffer, hailo_pix_buffer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_get_pix_buffer, 0, 0, hailo_pix_buffer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_set_dma_buffer, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dma_buffer, hailo_dma_buffer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_get_dma_buffer, 0, 0, hailo_dma_buffer_t, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(hailort_MemoryView, __construct);
ZEND_METHOD(hailort_MemoryView, data);
ZEND_METHOD(hailort_MemoryView, size);
ZEND_METHOD(hailort_Buffer, __construct);
ZEND_METHOD(hailort_Buffer, data);
ZEND_METHOD(hailort_Buffer, size);
ZEND_METHOD(hailort_Hef, __construct);
ZEND_METHOD(hailort_Hef, create);
ZEND_METHOD(hailort_Hef, hash);
ZEND_METHOD(hailort_Hef, get_description);
ZEND_METHOD(hailort_Hef, get_network_groups_names);
ZEND_METHOD(hailort_Hef, get_compatible_device_archs);
ZEND_METHOD(hailort_Hef, get_external_resource_names);
ZEND_METHOD(hailort_Hef, get_external_resources);
ZEND_METHOD(hailort_Hef, set_memory_footprint_optimization);
ZEND_METHOD(hailort_Hef, get_computational_ops);
ZEND_METHOD(hailort_VDevice, __construct);
ZEND_METHOD(hailort_VDevice, create);
ZEND_METHOD(hailort_VDevice, create_infer_model);
ZEND_METHOD(hailort_VDevice, get_physical_devices_ids);
ZEND_METHOD(hailort_VDevice, get_default_streams_interface);
ZEND_METHOD(hailort_VDevice, dma_map);
ZEND_METHOD(hailort_VDevice, dma_unmap);
ZEND_METHOD(hailort_VDevice, dma_map_dmabuf);
ZEND_METHOD(hailort_VDevice, dma_unmap_dmabuf);
ZEND_METHOD(hailort_VDevice, before_fork);
ZEND_METHOD(hailort_VDevice, after_fork_in_parent);
ZEND_METHOD(hailort_VDevice, after_fork_in_child);
ZEND_METHOD(hailort_InferModel, __construct);
ZEND_METHOD(hailort_InferModel, hef);
ZEND_METHOD(hailort_InferModel, set_batch_size);
ZEND_METHOD(hailort_InferModel, set_power_mode);
ZEND_METHOD(hailort_InferModel, set_hw_latency_measurement_flags);
ZEND_METHOD(hailort_InferModel, set_enable_kv_cache);
ZEND_METHOD(hailort_InferModel, configure);
ZEND_METHOD(hailort_InferModel, input);
ZEND_METHOD(hailort_InferModel, output);
ZEND_METHOD(hailort_InferModel, inputs);
ZEND_METHOD(hailort_InferModel, outputs);
ZEND_METHOD(hailort_InferModel, get_input_names);
ZEND_METHOD(hailort_InferModel, get_output_names);
ZEND_METHOD(hailort_ConfiguredInferModel, __construct);
ZEND_METHOD(hailort_ConfiguredInferModel, create_bindings);
ZEND_METHOD(hailort_ConfiguredInferModel, wait_for_async_ready);
ZEND_METHOD(hailort_ConfiguredInferModel, activate);
ZEND_METHOD(hailort_ConfiguredInferModel, deactivate);
ZEND_METHOD(hailort_ConfiguredInferModel, run);
ZEND_METHOD(hailort_ConfiguredInferModel, run_async);
ZEND_METHOD(hailort_ConfiguredInferModel, run_async_for_duration);
ZEND_METHOD(hailort_ConfiguredInferModel, get_hw_latency_measurement);
ZEND_METHOD(hailort_ConfiguredInferModel, set_scheduler_timeout);
ZEND_METHOD(hailort_ConfiguredInferModel, set_scheduler_threshold);
ZEND_METHOD(hailort_ConfiguredInferModel, set_scheduler_priority);
ZEND_METHOD(hailort_ConfiguredInferModel, get_async_queue_size);
ZEND_METHOD(hailort_ConfiguredInferModel, shutdown);
ZEND_METHOD(hailort_ConfiguredInferModel, update_cache_offset);
ZEND_METHOD(hailort_ConfiguredInferModel, init_cache);
ZEND_METHOD(hailort_ConfiguredInferModel, get_cache_buffers);
ZEND_METHOD(hailort_ConfiguredInferModel, update_cache_buffer);
ZEND_METHOD(hailort_AsyncInferJob, __construct);
ZEND_METHOD(hailort_AsyncInferJob, wait);
ZEND_METHOD(hailort_AsyncInferJob, detach);
ZEND_METHOD(hailort_InferModel_InferStream, __construct);
ZEND_METHOD(hailort_InferModel_InferStream, name);
ZEND_METHOD(hailort_InferModel_InferStream, shape);
ZEND_METHOD(hailort_InferModel_InferStream, format);
ZEND_METHOD(hailort_InferModel_InferStream, get_frame_size);
ZEND_METHOD(hailort_InferModel_InferStream, get_nms_shape);
ZEND_METHOD(hailort_InferModel_InferStream, set_format_type);
ZEND_METHOD(hailort_InferModel_InferStream, set_format_order);
ZEND_METHOD(hailort_InferModel_InferStream, get_quant_infos);
ZEND_METHOD(hailort_InferModel_InferStream, is_nms);
ZEND_METHOD(hailort_InferModel_InferStream, set_nms_score_threshold);
ZEND_METHOD(hailort_InferModel_InferStream, set_nms_classes_filter_mask);
ZEND_METHOD(hailort_InferModel_InferStream, set_nms_iou_threshold);
ZEND_METHOD(hailort_InferModel_InferStream, set_nms_max_proposals_per_class);
ZEND_METHOD(hailort_InferModel_InferStream, set_nms_max_proposals_total);
ZEND_METHOD(hailort_InferModel_InferStream, set_nms_max_accumulated_mask_size);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings, __construct);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings, input);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings, output);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, __construct);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, set_buffer);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, get_buffer);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, set_pix_buffer);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, get_pix_buffer);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, set_dma_buffer);
ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, get_dma_buffer);

static const zend_function_entry class_hailort_MemoryView_methods[] = {
	ZEND_ME(hailort_MemoryView, __construct, arginfo_class_hailort_MemoryView___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_MemoryView, data, arginfo_class_hailort_MemoryView_data, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_MemoryView, size, arginfo_class_hailort_MemoryView_size, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_Buffer_methods[] = {
	ZEND_ME(hailort_Buffer, __construct, arginfo_class_hailort_Buffer___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_Buffer, data, arginfo_class_hailort_Buffer_data, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Buffer, size, arginfo_class_hailort_Buffer_size, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_Hef_methods[] = {
	ZEND_ME(hailort_Hef, __construct, arginfo_class_hailort_Hef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_Hef, create, arginfo_class_hailort_Hef_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(hailort_Hef, hash, arginfo_class_hailort_Hef_hash, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(hailort_Hef, get_description, arginfo_class_hailort_Hef_get_description, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Hef, get_network_groups_names, arginfo_class_hailort_Hef_get_network_groups_names, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Hef, get_compatible_device_archs, arginfo_class_hailort_Hef_get_compatible_device_archs, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Hef, get_external_resource_names, arginfo_class_hailort_Hef_get_external_resource_names, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Hef, get_external_resources, arginfo_class_hailort_Hef_get_external_resources, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Hef, set_memory_footprint_optimization, arginfo_class_hailort_Hef_set_memory_footprint_optimization, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_Hef, get_computational_ops, arginfo_class_hailort_Hef_get_computational_ops, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_VDevice_methods[] = {
	ZEND_ME(hailort_VDevice, __construct, arginfo_class_hailort_VDevice___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_VDevice, create, arginfo_class_hailort_VDevice_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(hailort_VDevice, create_infer_model, arginfo_class_hailort_VDevice_create_infer_model, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, get_physical_devices_ids, arginfo_class_hailort_VDevice_get_physical_devices_ids, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, get_default_streams_interface, arginfo_class_hailort_VDevice_get_default_streams_interface, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, dma_map, arginfo_class_hailort_VDevice_dma_map, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, dma_unmap, arginfo_class_hailort_VDevice_dma_unmap, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, dma_map_dmabuf, arginfo_class_hailort_VDevice_dma_map_dmabuf, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, dma_unmap_dmabuf, arginfo_class_hailort_VDevice_dma_unmap_dmabuf, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, before_fork, arginfo_class_hailort_VDevice_before_fork, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, after_fork_in_parent, arginfo_class_hailort_VDevice_after_fork_in_parent, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_VDevice, after_fork_in_child, arginfo_class_hailort_VDevice_after_fork_in_child, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_InferModel_methods[] = {
	ZEND_ME(hailort_InferModel, __construct, arginfo_class_hailort_InferModel___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_InferModel, hef, arginfo_class_hailort_InferModel_hef, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, set_batch_size, arginfo_class_hailort_InferModel_set_batch_size, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, set_power_mode, arginfo_class_hailort_InferModel_set_power_mode, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, set_hw_latency_measurement_flags, arginfo_class_hailort_InferModel_set_hw_latency_measurement_flags, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, set_enable_kv_cache, arginfo_class_hailort_InferModel_set_enable_kv_cache, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, configure, arginfo_class_hailort_InferModel_configure, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, input, arginfo_class_hailort_InferModel_input, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, output, arginfo_class_hailort_InferModel_output, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, inputs, arginfo_class_hailort_InferModel_inputs, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, outputs, arginfo_class_hailort_InferModel_outputs, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, get_input_names, arginfo_class_hailort_InferModel_get_input_names, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel, get_output_names, arginfo_class_hailort_InferModel_get_output_names, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_ConfiguredInferModel_methods[] = {
	ZEND_ME(hailort_ConfiguredInferModel, __construct, arginfo_class_hailort_ConfiguredInferModel___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_ConfiguredInferModel, create_bindings, arginfo_class_hailort_ConfiguredInferModel_create_bindings, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, wait_for_async_ready, arginfo_class_hailort_ConfiguredInferModel_wait_for_async_ready, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, activate, arginfo_class_hailort_ConfiguredInferModel_activate, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, deactivate, arginfo_class_hailort_ConfiguredInferModel_deactivate, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, run, arginfo_class_hailort_ConfiguredInferModel_run, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, run_async, arginfo_class_hailort_ConfiguredInferModel_run_async, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, run_async_for_duration, arginfo_class_hailort_ConfiguredInferModel_run_async_for_duration, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, get_hw_latency_measurement, arginfo_class_hailort_ConfiguredInferModel_get_hw_latency_measurement, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, set_scheduler_timeout, arginfo_class_hailort_ConfiguredInferModel_set_scheduler_timeout, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, set_scheduler_threshold, arginfo_class_hailort_ConfiguredInferModel_set_scheduler_threshold, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, set_scheduler_priority, arginfo_class_hailort_ConfiguredInferModel_set_scheduler_priority, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, get_async_queue_size, arginfo_class_hailort_ConfiguredInferModel_get_async_queue_size, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, shutdown, arginfo_class_hailort_ConfiguredInferModel_shutdown, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, update_cache_offset, arginfo_class_hailort_ConfiguredInferModel_update_cache_offset, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, init_cache, arginfo_class_hailort_ConfiguredInferModel_init_cache, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, get_cache_buffers, arginfo_class_hailort_ConfiguredInferModel_get_cache_buffers, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel, update_cache_buffer, arginfo_class_hailort_ConfiguredInferModel_update_cache_buffer, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_AsyncInferJob_methods[] = {
	ZEND_ME(hailort_AsyncInferJob, __construct, arginfo_class_hailort_AsyncInferJob___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_AsyncInferJob, wait, arginfo_class_hailort_AsyncInferJob_wait, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_AsyncInferJob, detach, arginfo_class_hailort_AsyncInferJob_detach, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_InferModel_InferStream_methods[] = {
	ZEND_ME(hailort_InferModel_InferStream, __construct, arginfo_class_hailort_InferModel_InferStream___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_InferModel_InferStream, name, arginfo_class_hailort_InferModel_InferStream_name, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, shape, arginfo_class_hailort_InferModel_InferStream_shape, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, format, arginfo_class_hailort_InferModel_InferStream_format, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, get_frame_size, arginfo_class_hailort_InferModel_InferStream_get_frame_size, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, get_nms_shape, arginfo_class_hailort_InferModel_InferStream_get_nms_shape, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_format_type, arginfo_class_hailort_InferModel_InferStream_set_format_type, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_format_order, arginfo_class_hailort_InferModel_InferStream_set_format_order, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, get_quant_infos, arginfo_class_hailort_InferModel_InferStream_get_quant_infos, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, is_nms, arginfo_class_hailort_InferModel_InferStream_is_nms, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_nms_score_threshold, arginfo_class_hailort_InferModel_InferStream_set_nms_score_threshold, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_nms_classes_filter_mask, arginfo_class_hailort_InferModel_InferStream_set_nms_classes_filter_mask, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_nms_iou_threshold, arginfo_class_hailort_InferModel_InferStream_set_nms_iou_threshold, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_nms_max_proposals_per_class, arginfo_class_hailort_InferModel_InferStream_set_nms_max_proposals_per_class, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_nms_max_proposals_total, arginfo_class_hailort_InferModel_InferStream_set_nms_max_proposals_total, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_InferModel_InferStream, set_nms_max_accumulated_mask_size, arginfo_class_hailort_InferModel_InferStream_set_nms_max_accumulated_mask_size, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_ConfiguredInferModel_Bindings_methods[] = {
	ZEND_ME(hailort_ConfiguredInferModel_Bindings, __construct, arginfo_class_hailort_ConfiguredInferModel_Bindings___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings, input, arginfo_class_hailort_ConfiguredInferModel_Bindings_input, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings, output, arginfo_class_hailort_ConfiguredInferModel_Bindings_output, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_ConfiguredInferModel_Bindings_InferStream_methods[] = {
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, __construct, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, set_buffer, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_set_buffer, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, get_buffer, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_get_buffer, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, set_pix_buffer, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_set_pix_buffer, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, get_pix_buffer, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_get_pix_buffer, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, set_dma_buffer, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_set_dma_buffer, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_ConfiguredInferModel_Bindings_InferStream, get_dma_buffer, arginfo_class_hailort_ConfiguredInferModel_Bindings_InferStream_get_dma_buffer, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_hailort_hailort_error(zend_class_entry *class_entry_RuntimeException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "hailort_error", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RuntimeException, 0);

	return class_entry;
}

static zend_class_entry *register_class_hailort_MemoryView(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "MemoryView", class_hailort_MemoryView_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_Buffer(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "Buffer", class_hailort_Buffer_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_Hef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "Hef", class_hailort_Hef_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_VDevice(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "VDevice", class_hailort_VDevice_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_InferModel(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "InferModel", class_hailort_InferModel_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_ConfiguredInferModel(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "ConfiguredInferModel", class_hailort_ConfiguredInferModel_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_AsyncInferJob(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "AsyncInferJob", class_hailort_AsyncInferJob_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_AsyncInferCompletionInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort", "AsyncInferCompletionInfo", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);

	zval property_status_default_value;
	ZVAL_LONG(&property_status_default_value, 0);
	zend_string *property_status_name = zend_string_init("status", sizeof("status") - 1, 1);
	zend_declare_typed_property(class_entry, property_status_name, &property_status_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_status_name);

	return class_entry;
}

static zend_class_entry *register_class_hailort_InferModel_InferStream(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\InferModel", "InferStream", class_hailort_InferModel_InferStream_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_ConfiguredInferModel_Bindings(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\ConfiguredInferModel", "Bindings", class_hailort_ConfiguredInferModel_Bindings_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_ConfiguredInferModel_Bindings_InferStream(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\ConfiguredInferModel\\Bindings", "InferStream", class_hailort_ConfiguredInferModel_Bindings_InferStream_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
