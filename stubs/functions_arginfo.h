/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 004c8107f5615bb0d8e1ffff6d5574fae227bd5a */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_library_version, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, version, hailo_version_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_status_message, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, status, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_scan_devices, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, params, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, device_ids, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, device_ids_length, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_device_by_id, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device_id, hailo_device_id_t, 0)
	ZEND_ARG_OBJ_INFO(1, device, hailo_device, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_scan_pcie_devices, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, pcie_device_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, pcie_device_infos_length, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, number_of_devices, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_parse_pcie_device_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, device_info_str, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(1, device_info, hailo_pcie_device_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_pcie_device, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device_info, hailo_pcie_device_info_t, 0)
	ZEND_ARG_OBJ_INFO(1, device, hailo_device, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_device, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_device_get_type_by_device_id, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device_id, hailo_device_id_t, 0)
	ZEND_ARG_TYPE_INFO(1, device_type, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_identify, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(1, device_identity, hailo_device_identity_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_core_identify, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(1, core_information, hailo_core_information_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_extended_device_information, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(1, extended_device_information, hailo_extended_device_information_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_fw_logger, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, level, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, interface_mask, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_throttling_state, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, should_activate, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_throttling_state, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(1, is_active, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_supported_clock_frequencies, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, domain, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, count, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, clocks_mhz, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_nominal_clock_frequency, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, domain, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, frequency_mhz, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_default_nominal_clock_frequency, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, domain, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, frequency_mhz, IS_LONG, 1)
ZEND_END_ARG_INFO()

#define arginfo_hailo_get_nominal_clock_frequency arginfo_hailo_get_default_nominal_clock_frequency

#define arginfo_hailo_get_current_clock_frequency arginfo_hailo_get_default_nominal_clock_frequency
#endif

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_wd_enable, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, cpu_id, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_wd_disable arginfo_hailo_wd_enable

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_wd_config, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, cpu_id, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, wd_cycles, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, wd_mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_previous_system_state, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, cpu_id, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, previous_system_state, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_pause_frames, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, rx_pause_frames_enable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_device_id, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(1, id, hailo_device_id_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_chip_temperature, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(1, temp_info, hailo_chip_temperature_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_reset_device, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_i2c_read, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(0, slave_config, hailo_i2c_slave_config_t, 0)
	ZEND_ARG_TYPE_INFO(0, register_address, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_i2c_write arginfo_hailo_i2c_read

#define arginfo_hailo_test_chip_memories arginfo_hailo_release_device

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_init_vdevice_params, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, params, hailo_vdevice_params_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_vdevice, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, params, hailo_vdevice_params_t, 1)
	ZEND_ARG_OBJ_INFO(1, vdevice, hailo_vdevice, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_configure_vdevice, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_OBJ_INFO(0, params, hailo_configure_params_t, 1)
	ZEND_ARG_TYPE_INFO(1, network_groups, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_network_groups, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_physical_devices, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
	ZEND_ARG_TYPE_INFO(1, devices, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_devices, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vdevice_get_physical_devices_ids, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
	ZEND_ARG_TYPE_INFO(1, devices_ids, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_devices, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_vdevice, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_power_measurement, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, dvm, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, measurement_type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, measurement, IS_DOUBLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_start_power_measurement, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, averaging_factor, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, sampling_period, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_power_measurement, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, buffer_index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dvm, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, measurement_type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_power_measurement, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, buffer_index, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, should_clear, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(1, measurement_data, hailo_power_measurement_data_t, 1)
ZEND_END_ARG_INFO()

#define arginfo_hailo_stop_power_measurement arginfo_hailo_release_device

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_hef_file, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, hef, hailo_hef, 1)
	ZEND_ARG_TYPE_INFO(0, file_name, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_hef_buffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, hef, hailo_hef, 1)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_hef, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_all_stream_infos, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, stream_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, stream_infos_length, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, number_of_streams, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_stream_info_by_name, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, stream_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, stream_direction, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, stream_info, hailo_stream_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_all_vstream_infos, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, vstream_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, vstream_infos_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_vstream_name_from_original_name, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, original_name, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(1, vstream_name, hailo_layer_name_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_original_names_from_vstream_name, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, vstream_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, original_names, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, original_names_length, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_vstream_names_from_stream_name, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, stream_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, vstream_names, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, vstream_names_length, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_stream_names_from_vstream_name, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, vstream_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, stream_names, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, stream_names_length, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_sorted_output_names, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, sorted_output_names, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, sorted_output_names_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_bottleneck_fps, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, bottleneck_fps, IS_DOUBLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_init_configure_params, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, stream_interface, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, params, hailo_configure_params_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_init_configure_params_by_vdevice, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
	ZEND_ARG_OBJ_INFO(1, params, hailo_configure_params_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_init_configure_params_by_device, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(1, params, hailo_configure_params_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_init_configure_network_group_params, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, stream_interface, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(1, params, hailo_configure_network_group_params_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_configure_device, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_OBJ_INFO(0, params, hailo_configure_params_t, 1)
	ZEND_ARG_TYPE_INFO(1, network_groups, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_network_groups, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_wait_for_network_group_activation, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, timeout_ms, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_network_groups_infos, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(1, infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_infos, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_network_group_get_all_stream_infos, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(1, stream_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, stream_infos_length, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, number_of_streams, IS_LONG, 1)
ZEND_END_ARG_INFO()

#define arginfo_hailo_network_group_get_input_stream_infos arginfo_hailo_network_group_get_all_stream_infos

#define arginfo_hailo_network_group_get_output_stream_infos arginfo_hailo_network_group_get_all_stream_infos

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_shutdown_network_group, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_activate_network_group, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_OBJ_INFO(0, activation_params, hailo_activate_network_group_params_t, 1)
	ZEND_ARG_OBJ_INFO(1, activated_network_group_out, hailo_activated_network_group, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_deactivate_network_group, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, activated_network_group, hailo_activated_network_group, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_stream, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, stream_name, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(1, stream, hailo_input_stream, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_stream, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, stream_name, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(1, stream, hailo_output_stream, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_latency_measurement, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, network_name, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(1, result, hailo_latency_measurement_result_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_scheduler_timeout, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, timeout_ms, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, network_name, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_scheduler_threshold, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, threshold, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, network_name, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_scheduler_priority, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, priority, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, network_name, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_allocate_buffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, allocation_params, hailo_buffer_parameters_t, 1)
	ZEND_ARG_TYPE_INFO(1, buffer_out, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_free_buffer, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_device_dma_map_buffer, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, address, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_device_dma_unmap_buffer arginfo_hailo_device_dma_map_buffer

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vdevice_dma_map_buffer, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
	ZEND_ARG_TYPE_INFO(0, address, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_vdevice_dma_unmap_buffer arginfo_hailo_vdevice_dma_map_buffer

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_device_dma_map_dmabuf, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, dmabuf_fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_device_dma_unmap_dmabuf arginfo_hailo_device_dma_map_dmabuf

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vdevice_dma_map_dmabuf, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailo_vdevice, 0)
	ZEND_ARG_TYPE_INFO(0, dmabuf_fd, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, direction, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_vdevice_dma_unmap_dmabuf arginfo_hailo_vdevice_dma_map_dmabuf

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_input_stream_timeout, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_TYPE_INFO(0, timeout_ms, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_output_stream_timeout, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_TYPE_INFO(0, timeout_ms, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_stream_frame_size, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_stream_frame_size, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_stream_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_OBJ_INFO(1, stream_info, hailo_stream_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_stream_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_OBJ_INFO(1, stream_info, hailo_stream_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_stream_quant_infos, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_TYPE_INFO(1, quant_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, quant_infos_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_stream_quant_infos, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_TYPE_INFO(1, quant_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, quant_infos_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_stream_read_raw_buffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_stream_write_raw_buffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_stream_wait_for_async_output_ready, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_TYPE_INFO(0, transfer_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, timeout_ms, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_stream_wait_for_async_input_ready, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_TYPE_INFO(0, transfer_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, timeout_ms, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_output_stream_get_async_max_queue_size, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_TYPE_INFO(1, queue_size, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_input_stream_get_async_max_queue_size, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_TYPE_INFO(1, queue_size, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_host_frame_size, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream_info, hailo_stream_info_t, 0)
	ZEND_ARG_OBJ_INFO(0, transform_params, hailo_transform_params_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_input_transform_context, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream_info, hailo_stream_info_t, 0)
	ZEND_ARG_OBJ_INFO(0, transform_params, hailo_transform_params_t, 0)
	ZEND_ARG_OBJ_INFO(1, transform_context, hailo_input_transform_context, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_input_transform_context_by_stream, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_input_stream, 0)
	ZEND_ARG_OBJ_INFO(0, transform_params, hailo_transform_params_t, 0)
	ZEND_ARG_OBJ_INFO(1, transform_context, hailo_input_transform_context, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_input_transform_context, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, transform_context, hailo_input_transform_context, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_is_input_transformation_required2, 0, 7, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, src_image_shape, hailo_3d_image_shape_t, 0)
	ZEND_ARG_OBJ_INFO(0, src_format, hailo_format_t, 0)
	ZEND_ARG_OBJ_INFO(0, dst_image_shape, hailo_3d_image_shape_t, 0)
	ZEND_ARG_OBJ_INFO(0, dst_format, hailo_format_t, 0)
	ZEND_ARG_TYPE_INFO(0, quant_infos, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, quant_infos_count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, transformation_required, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_transform_frame_by_input_transform_context, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, transform_context, hailo_input_transform_context, 0)
	ZEND_ARG_TYPE_INFO(0, src, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dst, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dst_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_is_output_transformation_required2 arginfo_hailo_is_input_transformation_required2

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_output_transform_context, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream_info, hailo_stream_info_t, 0)
	ZEND_ARG_OBJ_INFO(0, transform_params, hailo_transform_params_t, 0)
	ZEND_ARG_OBJ_INFO(1, transform_context, hailo_output_transform_context, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_output_transform_context_by_stream, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_OBJ_INFO(0, transform_params, hailo_transform_params_t, 0)
	ZEND_ARG_OBJ_INFO(1, transform_context, hailo_output_transform_context, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_output_transform_context, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, transform_context, hailo_output_transform_context, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_transform_frame_by_output_transform_context, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, transform_context, hailo_output_transform_context, 0)
	ZEND_ARG_TYPE_INFO(0, src, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dst, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dst_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_is_qp_valid, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, quant_info, hailo_quant_info_t, 0)
	ZEND_ARG_TYPE_INFO(1, is_qp_valid, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_demuxer_by_stream, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, stream, hailo_output_stream, 0)
	ZEND_ARG_OBJ_INFO(0, demux_params, hailo_demux_params_t, 1)
	ZEND_ARG_OBJ_INFO(1, demuxer, hailo_output_demuxer, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_output_demuxer, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, demuxer, hailo_output_demuxer, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_demux_raw_frame_by_output_demuxer, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, demuxer, hailo_output_demuxer, 0)
	ZEND_ARG_TYPE_INFO(0, src, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, raw_buffers, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, raw_buffers_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_demux_by_name_raw_frame_by_output_demuxer, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, demuxer, hailo_output_demuxer, 0)
	ZEND_ARG_TYPE_INFO(0, src, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, raw_buffers_by_name, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, raw_buffers_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_mux_infos_by_output_demuxer, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, demuxer, hailo_output_demuxer, 0)
	ZEND_ARG_TYPE_INFO(1, stream_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_streams, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_fuse_nms_frames, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, nms_fuse_inputs, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, inputs_count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fused_buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fused_buffer_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_make_input_vstream_params, 0, 6, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, unused, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, format_type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, input_params, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, input_params_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_make_output_vstream_params, 0, 6, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, unused, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, format_type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, output_params, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, output_params_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_make_input_vstream_params, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, unused, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, format_type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, input_params, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, input_params_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_make_output_vstream_params, 0, 5, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, unused, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, format_type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, output_params, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, output_params_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_vstream_groups, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(1, output_name_by_group, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, output_name_by_group_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_input_vstreams, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, inputs_params, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, inputs_count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, input_vstreams, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_create_output_vstreams, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, outputs_params, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, outputs_count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, output_vstreams, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_vstream_frame_size, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, input_vstream, hailo_input_vstream, 0)
	ZEND_ARG_TYPE_INFO(1, frame_size, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_vstream_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, input_vstream, hailo_input_vstream, 0)
	ZEND_ARG_OBJ_INFO(1, vstream_info, hailo_vstream_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_vstream_user_format, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, input_vstream, hailo_input_vstream, 0)
	ZEND_ARG_OBJ_INFO(1, user_buffer_format, hailo_format_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_input_vstream_quant_infos, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vstream, hailo_input_vstream, 0)
	ZEND_ARG_TYPE_INFO(1, quant_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, quant_infos_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_vstream_quant_infos, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vstream, hailo_output_vstream, 0)
	ZEND_ARG_TYPE_INFO(1, quant_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, quant_infos_count, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_vstream_frame_size, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, output_vstream, hailo_output_vstream, 0)
	ZEND_ARG_TYPE_INFO(1, frame_size, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_vstream_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, output_vstream, hailo_output_vstream, 0)
	ZEND_ARG_OBJ_INFO(1, vstream_info, hailo_vstream_info_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_output_vstream_user_format, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, output_vstream, hailo_output_vstream, 0)
	ZEND_ARG_OBJ_INFO(1, user_buffer_format, hailo_format_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_vstream_frame_size, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, vstream_info, hailo_vstream_info_t, 0)
	ZEND_ARG_OBJ_INFO(0, user_buffer_format, hailo_format_t, 0)
	ZEND_ARG_TYPE_INFO(1, frame_size, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vstream_write_raw_buffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, input_vstream, hailo_input_vstream, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buffer_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vstream_write_pix_buffer, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, input_vstream, hailo_input_vstream, 0)
	ZEND_ARG_OBJ_INFO(0, buffer, hailo_pix_buffer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_flush_input_vstream, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, input_vstream, hailo_input_vstream, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vstream_read_raw_buffer, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, output_vstream, hailo_output_vstream, 0)
	ZEND_ARG_TYPE_INFO(0, buffer, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buffer_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vstream_set_nms_score_threshold, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, output_vstream, hailo_output_vstream, 0)
	ZEND_ARG_TYPE_INFO(0, threshold, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_vstream_set_nms_iou_threshold arginfo_hailo_vstream_set_nms_score_threshold

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_vstream_set_nms_max_proposals_per_class, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, output_vstream, hailo_output_vstream, 0)
	ZEND_ARG_TYPE_INFO(0, max_proposals_per_class, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_input_vstreams, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, input_vstreams, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, inputs_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_release_output_vstreams, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, output_vstreams, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, outputs_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_hailo_clear_input_vstreams arginfo_hailo_release_input_vstreams

#define arginfo_hailo_clear_output_vstreams arginfo_hailo_release_output_vstreams

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_infer, 0, 8, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, configured_network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(0, inputs_params, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, input_buffers, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, inputs_count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, outputs_params, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, output_buffers, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, outputs_count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, frames_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_hef_get_network_infos, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, hef, hailo_hef, 0)
	ZEND_ARG_TYPE_INFO(0, network_group_name, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(1, networks_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_networks, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_get_network_infos, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, network_group, hailo_configured_network_group, 0)
	ZEND_ARG_TYPE_INFO(1, networks_infos, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(1, number_of_networks, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_set_sleep_state, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, device, hailo_device, 0)
	ZEND_ARG_TYPE_INFO(0, sleep_state, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hailo_is_input_transformation_required, 0, 6, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, src_image_shape, hailo_3d_image_shape_t, 0)
	ZEND_ARG_OBJ_INFO(0, src_format, hailo_format_t, 0)
	ZEND_ARG_OBJ_INFO(0, dst_image_shape, hailo_3d_image_shape_t, 0)
	ZEND_ARG_OBJ_INFO(0, dst_format, hailo_format_t, 0)
	ZEND_ARG_OBJ_INFO(0, quant_info, hailo_quant_info_t, 0)
	ZEND_ARG_TYPE_INFO(1, transformation_required, _IS_BOOL, 1)
ZEND_END_ARG_INFO()

#define arginfo_hailo_is_output_transformation_required arginfo_hailo_is_input_transformation_required

ZEND_FUNCTION(hailo_get_library_version);
ZEND_FUNCTION(hailo_get_status_message);
ZEND_FUNCTION(hailo_scan_devices);
ZEND_FUNCTION(hailo_create_device_by_id);
ZEND_FUNCTION(hailo_scan_pcie_devices);
ZEND_FUNCTION(hailo_parse_pcie_device_info);
ZEND_FUNCTION(hailo_create_pcie_device);
ZEND_FUNCTION(hailo_release_device);
ZEND_FUNCTION(hailo_device_get_type_by_device_id);
ZEND_FUNCTION(hailo_identify);
ZEND_FUNCTION(hailo_core_identify);
ZEND_FUNCTION(hailo_get_extended_device_information);
ZEND_FUNCTION(hailo_set_fw_logger);
ZEND_FUNCTION(hailo_set_throttling_state);
ZEND_FUNCTION(hailo_get_throttling_state);
#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
ZEND_FUNCTION(hailo_get_supported_clock_frequencies);
ZEND_FUNCTION(hailo_set_nominal_clock_frequency);
ZEND_FUNCTION(hailo_get_default_nominal_clock_frequency);
ZEND_FUNCTION(hailo_get_nominal_clock_frequency);
ZEND_FUNCTION(hailo_get_current_clock_frequency);
#endif
ZEND_FUNCTION(hailo_wd_enable);
ZEND_FUNCTION(hailo_wd_disable);
ZEND_FUNCTION(hailo_wd_config);
ZEND_FUNCTION(hailo_get_previous_system_state);
ZEND_FUNCTION(hailo_set_pause_frames);
ZEND_FUNCTION(hailo_get_device_id);
ZEND_FUNCTION(hailo_get_chip_temperature);
ZEND_FUNCTION(hailo_reset_device);
ZEND_FUNCTION(hailo_i2c_read);
ZEND_FUNCTION(hailo_i2c_write);
ZEND_FUNCTION(hailo_test_chip_memories);
ZEND_FUNCTION(hailo_init_vdevice_params);
ZEND_FUNCTION(hailo_create_vdevice);
ZEND_FUNCTION(hailo_configure_vdevice);
ZEND_FUNCTION(hailo_get_physical_devices);
ZEND_FUNCTION(hailo_vdevice_get_physical_devices_ids);
ZEND_FUNCTION(hailo_release_vdevice);
ZEND_FUNCTION(hailo_power_measurement);
ZEND_FUNCTION(hailo_start_power_measurement);
ZEND_FUNCTION(hailo_set_power_measurement);
ZEND_FUNCTION(hailo_get_power_measurement);
ZEND_FUNCTION(hailo_stop_power_measurement);
ZEND_FUNCTION(hailo_create_hef_file);
ZEND_FUNCTION(hailo_create_hef_buffer);
ZEND_FUNCTION(hailo_release_hef);
ZEND_FUNCTION(hailo_hef_get_all_stream_infos);
ZEND_FUNCTION(hailo_hef_get_stream_info_by_name);
ZEND_FUNCTION(hailo_hef_get_all_vstream_infos);
ZEND_FUNCTION(hailo_hef_get_vstream_name_from_original_name);
ZEND_FUNCTION(hailo_hef_get_original_names_from_vstream_name);
ZEND_FUNCTION(hailo_hef_get_vstream_names_from_stream_name);
ZEND_FUNCTION(hailo_hef_get_stream_names_from_vstream_name);
ZEND_FUNCTION(hailo_hef_get_sorted_output_names);
ZEND_FUNCTION(hailo_hef_get_bottleneck_fps);
ZEND_FUNCTION(hailo_init_configure_params);
ZEND_FUNCTION(hailo_init_configure_params_by_vdevice);
ZEND_FUNCTION(hailo_init_configure_params_by_device);
ZEND_FUNCTION(hailo_init_configure_network_group_params);
ZEND_FUNCTION(hailo_configure_device);
ZEND_FUNCTION(hailo_wait_for_network_group_activation);
ZEND_FUNCTION(hailo_get_network_groups_infos);
ZEND_FUNCTION(hailo_network_group_get_all_stream_infos);
ZEND_FUNCTION(hailo_network_group_get_input_stream_infos);
ZEND_FUNCTION(hailo_network_group_get_output_stream_infos);
ZEND_FUNCTION(hailo_shutdown_network_group);
ZEND_FUNCTION(hailo_activate_network_group);
ZEND_FUNCTION(hailo_deactivate_network_group);
ZEND_FUNCTION(hailo_get_input_stream);
ZEND_FUNCTION(hailo_get_output_stream);
ZEND_FUNCTION(hailo_get_latency_measurement);
ZEND_FUNCTION(hailo_set_scheduler_timeout);
ZEND_FUNCTION(hailo_set_scheduler_threshold);
ZEND_FUNCTION(hailo_set_scheduler_priority);
ZEND_FUNCTION(hailo_allocate_buffer);
ZEND_FUNCTION(hailo_free_buffer);
ZEND_FUNCTION(hailo_device_dma_map_buffer);
ZEND_FUNCTION(hailo_device_dma_unmap_buffer);
ZEND_FUNCTION(hailo_vdevice_dma_map_buffer);
ZEND_FUNCTION(hailo_vdevice_dma_unmap_buffer);
ZEND_FUNCTION(hailo_device_dma_map_dmabuf);
ZEND_FUNCTION(hailo_device_dma_unmap_dmabuf);
ZEND_FUNCTION(hailo_vdevice_dma_map_dmabuf);
ZEND_FUNCTION(hailo_vdevice_dma_unmap_dmabuf);
ZEND_FUNCTION(hailo_set_input_stream_timeout);
ZEND_FUNCTION(hailo_set_output_stream_timeout);
ZEND_FUNCTION(hailo_get_input_stream_frame_size);
ZEND_FUNCTION(hailo_get_output_stream_frame_size);
ZEND_FUNCTION(hailo_get_input_stream_info);
ZEND_FUNCTION(hailo_get_output_stream_info);
ZEND_FUNCTION(hailo_get_input_stream_quant_infos);
ZEND_FUNCTION(hailo_get_output_stream_quant_infos);
ZEND_FUNCTION(hailo_stream_read_raw_buffer);
ZEND_FUNCTION(hailo_stream_write_raw_buffer);
ZEND_FUNCTION(hailo_stream_wait_for_async_output_ready);
ZEND_FUNCTION(hailo_stream_wait_for_async_input_ready);
ZEND_FUNCTION(hailo_output_stream_get_async_max_queue_size);
ZEND_FUNCTION(hailo_input_stream_get_async_max_queue_size);
ZEND_FUNCTION(hailo_get_host_frame_size);
ZEND_FUNCTION(hailo_create_input_transform_context);
ZEND_FUNCTION(hailo_create_input_transform_context_by_stream);
ZEND_FUNCTION(hailo_release_input_transform_context);
ZEND_FUNCTION(hailo_is_input_transformation_required2);
ZEND_FUNCTION(hailo_transform_frame_by_input_transform_context);
ZEND_FUNCTION(hailo_is_output_transformation_required2);
ZEND_FUNCTION(hailo_create_output_transform_context);
ZEND_FUNCTION(hailo_create_output_transform_context_by_stream);
ZEND_FUNCTION(hailo_release_output_transform_context);
ZEND_FUNCTION(hailo_transform_frame_by_output_transform_context);
ZEND_FUNCTION(hailo_is_qp_valid);
ZEND_FUNCTION(hailo_create_demuxer_by_stream);
ZEND_FUNCTION(hailo_release_output_demuxer);
ZEND_FUNCTION(hailo_demux_raw_frame_by_output_demuxer);
ZEND_FUNCTION(hailo_demux_by_name_raw_frame_by_output_demuxer);
ZEND_FUNCTION(hailo_get_mux_infos_by_output_demuxer);
ZEND_FUNCTION(hailo_fuse_nms_frames);
ZEND_FUNCTION(hailo_hef_make_input_vstream_params);
ZEND_FUNCTION(hailo_hef_make_output_vstream_params);
ZEND_FUNCTION(hailo_make_input_vstream_params);
ZEND_FUNCTION(hailo_make_output_vstream_params);
ZEND_FUNCTION(hailo_get_output_vstream_groups);
ZEND_FUNCTION(hailo_create_input_vstreams);
ZEND_FUNCTION(hailo_create_output_vstreams);
ZEND_FUNCTION(hailo_get_input_vstream_frame_size);
ZEND_FUNCTION(hailo_get_input_vstream_info);
ZEND_FUNCTION(hailo_get_input_vstream_user_format);
ZEND_FUNCTION(hailo_get_input_vstream_quant_infos);
ZEND_FUNCTION(hailo_get_output_vstream_quant_infos);
ZEND_FUNCTION(hailo_get_output_vstream_frame_size);
ZEND_FUNCTION(hailo_get_output_vstream_info);
ZEND_FUNCTION(hailo_get_output_vstream_user_format);
ZEND_FUNCTION(hailo_get_vstream_frame_size);
ZEND_FUNCTION(hailo_vstream_write_raw_buffer);
ZEND_FUNCTION(hailo_vstream_write_pix_buffer);
ZEND_FUNCTION(hailo_flush_input_vstream);
ZEND_FUNCTION(hailo_vstream_read_raw_buffer);
ZEND_FUNCTION(hailo_vstream_set_nms_score_threshold);
ZEND_FUNCTION(hailo_vstream_set_nms_iou_threshold);
ZEND_FUNCTION(hailo_vstream_set_nms_max_proposals_per_class);
ZEND_FUNCTION(hailo_release_input_vstreams);
ZEND_FUNCTION(hailo_release_output_vstreams);
ZEND_FUNCTION(hailo_clear_input_vstreams);
ZEND_FUNCTION(hailo_clear_output_vstreams);
ZEND_FUNCTION(hailo_infer);
ZEND_FUNCTION(hailo_hef_get_network_infos);
ZEND_FUNCTION(hailo_get_network_infos);
ZEND_FUNCTION(hailo_set_sleep_state);
ZEND_FUNCTION(hailo_is_input_transformation_required);
ZEND_FUNCTION(hailo_is_output_transformation_required);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(hailo_get_library_version, arginfo_hailo_get_library_version)
	ZEND_FE(hailo_get_status_message, arginfo_hailo_get_status_message)
	ZEND_FE(hailo_scan_devices, arginfo_hailo_scan_devices)
	ZEND_FE(hailo_create_device_by_id, arginfo_hailo_create_device_by_id)
	ZEND_FE(hailo_scan_pcie_devices, arginfo_hailo_scan_pcie_devices)
	ZEND_FE(hailo_parse_pcie_device_info, arginfo_hailo_parse_pcie_device_info)
	ZEND_FE(hailo_create_pcie_device, arginfo_hailo_create_pcie_device)
	ZEND_FE(hailo_release_device, arginfo_hailo_release_device)
	ZEND_FE(hailo_device_get_type_by_device_id, arginfo_hailo_device_get_type_by_device_id)
	ZEND_FE(hailo_identify, arginfo_hailo_identify)
	ZEND_FE(hailo_core_identify, arginfo_hailo_core_identify)
	ZEND_FE(hailo_get_extended_device_information, arginfo_hailo_get_extended_device_information)
	ZEND_FE(hailo_set_fw_logger, arginfo_hailo_set_fw_logger)
	ZEND_FE(hailo_set_throttling_state, arginfo_hailo_set_throttling_state)
	ZEND_FE(hailo_get_throttling_state, arginfo_hailo_get_throttling_state)
#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
	ZEND_FE(hailo_get_supported_clock_frequencies, arginfo_hailo_get_supported_clock_frequencies)
	ZEND_FE(hailo_set_nominal_clock_frequency, arginfo_hailo_set_nominal_clock_frequency)
	ZEND_FE(hailo_get_default_nominal_clock_frequency, arginfo_hailo_get_default_nominal_clock_frequency)
	ZEND_FE(hailo_get_nominal_clock_frequency, arginfo_hailo_get_nominal_clock_frequency)
	ZEND_FE(hailo_get_current_clock_frequency, arginfo_hailo_get_current_clock_frequency)
#endif
	ZEND_FE(hailo_wd_enable, arginfo_hailo_wd_enable)
	ZEND_FE(hailo_wd_disable, arginfo_hailo_wd_disable)
	ZEND_FE(hailo_wd_config, arginfo_hailo_wd_config)
	ZEND_FE(hailo_get_previous_system_state, arginfo_hailo_get_previous_system_state)
	ZEND_FE(hailo_set_pause_frames, arginfo_hailo_set_pause_frames)
	ZEND_FE(hailo_get_device_id, arginfo_hailo_get_device_id)
	ZEND_FE(hailo_get_chip_temperature, arginfo_hailo_get_chip_temperature)
	ZEND_FE(hailo_reset_device, arginfo_hailo_reset_device)
	ZEND_FE(hailo_i2c_read, arginfo_hailo_i2c_read)
	ZEND_FE(hailo_i2c_write, arginfo_hailo_i2c_write)
	ZEND_FE(hailo_test_chip_memories, arginfo_hailo_test_chip_memories)
	ZEND_FE(hailo_init_vdevice_params, arginfo_hailo_init_vdevice_params)
	ZEND_FE(hailo_create_vdevice, arginfo_hailo_create_vdevice)
	ZEND_FE(hailo_configure_vdevice, arginfo_hailo_configure_vdevice)
	ZEND_FE(hailo_get_physical_devices, arginfo_hailo_get_physical_devices)
	ZEND_FE(hailo_vdevice_get_physical_devices_ids, arginfo_hailo_vdevice_get_physical_devices_ids)
	ZEND_FE(hailo_release_vdevice, arginfo_hailo_release_vdevice)
	ZEND_FE(hailo_power_measurement, arginfo_hailo_power_measurement)
	ZEND_FE(hailo_start_power_measurement, arginfo_hailo_start_power_measurement)
	ZEND_FE(hailo_set_power_measurement, arginfo_hailo_set_power_measurement)
	ZEND_FE(hailo_get_power_measurement, arginfo_hailo_get_power_measurement)
	ZEND_FE(hailo_stop_power_measurement, arginfo_hailo_stop_power_measurement)
	ZEND_FE(hailo_create_hef_file, arginfo_hailo_create_hef_file)
	ZEND_FE(hailo_create_hef_buffer, arginfo_hailo_create_hef_buffer)
	ZEND_FE(hailo_release_hef, arginfo_hailo_release_hef)
	ZEND_FE(hailo_hef_get_all_stream_infos, arginfo_hailo_hef_get_all_stream_infos)
	ZEND_FE(hailo_hef_get_stream_info_by_name, arginfo_hailo_hef_get_stream_info_by_name)
	ZEND_FE(hailo_hef_get_all_vstream_infos, arginfo_hailo_hef_get_all_vstream_infos)
	ZEND_FE(hailo_hef_get_vstream_name_from_original_name, arginfo_hailo_hef_get_vstream_name_from_original_name)
	ZEND_FE(hailo_hef_get_original_names_from_vstream_name, arginfo_hailo_hef_get_original_names_from_vstream_name)
	ZEND_FE(hailo_hef_get_vstream_names_from_stream_name, arginfo_hailo_hef_get_vstream_names_from_stream_name)
	ZEND_FE(hailo_hef_get_stream_names_from_vstream_name, arginfo_hailo_hef_get_stream_names_from_vstream_name)
	ZEND_FE(hailo_hef_get_sorted_output_names, arginfo_hailo_hef_get_sorted_output_names)
	ZEND_FE(hailo_hef_get_bottleneck_fps, arginfo_hailo_hef_get_bottleneck_fps)
	ZEND_FE(hailo_init_configure_params, arginfo_hailo_init_configure_params)
	ZEND_FE(hailo_init_configure_params_by_vdevice, arginfo_hailo_init_configure_params_by_vdevice)
	ZEND_FE(hailo_init_configure_params_by_device, arginfo_hailo_init_configure_params_by_device)
	ZEND_FE(hailo_init_configure_network_group_params, arginfo_hailo_init_configure_network_group_params)
	ZEND_FE(hailo_configure_device, arginfo_hailo_configure_device)
	ZEND_FE(hailo_wait_for_network_group_activation, arginfo_hailo_wait_for_network_group_activation)
	ZEND_FE(hailo_get_network_groups_infos, arginfo_hailo_get_network_groups_infos)
	ZEND_FE(hailo_network_group_get_all_stream_infos, arginfo_hailo_network_group_get_all_stream_infos)
	ZEND_FE(hailo_network_group_get_input_stream_infos, arginfo_hailo_network_group_get_input_stream_infos)
	ZEND_FE(hailo_network_group_get_output_stream_infos, arginfo_hailo_network_group_get_output_stream_infos)
	ZEND_FE(hailo_shutdown_network_group, arginfo_hailo_shutdown_network_group)
	ZEND_FE(hailo_activate_network_group, arginfo_hailo_activate_network_group)
	ZEND_FE(hailo_deactivate_network_group, arginfo_hailo_deactivate_network_group)
	ZEND_FE(hailo_get_input_stream, arginfo_hailo_get_input_stream)
	ZEND_FE(hailo_get_output_stream, arginfo_hailo_get_output_stream)
	ZEND_FE(hailo_get_latency_measurement, arginfo_hailo_get_latency_measurement)
	ZEND_FE(hailo_set_scheduler_timeout, arginfo_hailo_set_scheduler_timeout)
	ZEND_FE(hailo_set_scheduler_threshold, arginfo_hailo_set_scheduler_threshold)
	ZEND_FE(hailo_set_scheduler_priority, arginfo_hailo_set_scheduler_priority)
	ZEND_FE(hailo_allocate_buffer, arginfo_hailo_allocate_buffer)
	ZEND_FE(hailo_free_buffer, arginfo_hailo_free_buffer)
	ZEND_FE(hailo_device_dma_map_buffer, arginfo_hailo_device_dma_map_buffer)
	ZEND_FE(hailo_device_dma_unmap_buffer, arginfo_hailo_device_dma_unmap_buffer)
	ZEND_FE(hailo_vdevice_dma_map_buffer, arginfo_hailo_vdevice_dma_map_buffer)
	ZEND_FE(hailo_vdevice_dma_unmap_buffer, arginfo_hailo_vdevice_dma_unmap_buffer)
	ZEND_FE(hailo_device_dma_map_dmabuf, arginfo_hailo_device_dma_map_dmabuf)
	ZEND_FE(hailo_device_dma_unmap_dmabuf, arginfo_hailo_device_dma_unmap_dmabuf)
	ZEND_FE(hailo_vdevice_dma_map_dmabuf, arginfo_hailo_vdevice_dma_map_dmabuf)
	ZEND_FE(hailo_vdevice_dma_unmap_dmabuf, arginfo_hailo_vdevice_dma_unmap_dmabuf)
	ZEND_FE(hailo_set_input_stream_timeout, arginfo_hailo_set_input_stream_timeout)
	ZEND_FE(hailo_set_output_stream_timeout, arginfo_hailo_set_output_stream_timeout)
	ZEND_FE(hailo_get_input_stream_frame_size, arginfo_hailo_get_input_stream_frame_size)
	ZEND_FE(hailo_get_output_stream_frame_size, arginfo_hailo_get_output_stream_frame_size)
	ZEND_FE(hailo_get_input_stream_info, arginfo_hailo_get_input_stream_info)
	ZEND_FE(hailo_get_output_stream_info, arginfo_hailo_get_output_stream_info)
	ZEND_FE(hailo_get_input_stream_quant_infos, arginfo_hailo_get_input_stream_quant_infos)
	ZEND_FE(hailo_get_output_stream_quant_infos, arginfo_hailo_get_output_stream_quant_infos)
	ZEND_FE(hailo_stream_read_raw_buffer, arginfo_hailo_stream_read_raw_buffer)
	ZEND_FE(hailo_stream_write_raw_buffer, arginfo_hailo_stream_write_raw_buffer)
	ZEND_FE(hailo_stream_wait_for_async_output_ready, arginfo_hailo_stream_wait_for_async_output_ready)
	ZEND_FE(hailo_stream_wait_for_async_input_ready, arginfo_hailo_stream_wait_for_async_input_ready)
	ZEND_FE(hailo_output_stream_get_async_max_queue_size, arginfo_hailo_output_stream_get_async_max_queue_size)
	ZEND_FE(hailo_input_stream_get_async_max_queue_size, arginfo_hailo_input_stream_get_async_max_queue_size)
	ZEND_FE(hailo_get_host_frame_size, arginfo_hailo_get_host_frame_size)
	ZEND_FE(hailo_create_input_transform_context, arginfo_hailo_create_input_transform_context)
	ZEND_FE(hailo_create_input_transform_context_by_stream, arginfo_hailo_create_input_transform_context_by_stream)
	ZEND_FE(hailo_release_input_transform_context, arginfo_hailo_release_input_transform_context)
	ZEND_FE(hailo_is_input_transformation_required2, arginfo_hailo_is_input_transformation_required2)
	ZEND_FE(hailo_transform_frame_by_input_transform_context, arginfo_hailo_transform_frame_by_input_transform_context)
	ZEND_FE(hailo_is_output_transformation_required2, arginfo_hailo_is_output_transformation_required2)
	ZEND_FE(hailo_create_output_transform_context, arginfo_hailo_create_output_transform_context)
	ZEND_FE(hailo_create_output_transform_context_by_stream, arginfo_hailo_create_output_transform_context_by_stream)
	ZEND_FE(hailo_release_output_transform_context, arginfo_hailo_release_output_transform_context)
	ZEND_FE(hailo_transform_frame_by_output_transform_context, arginfo_hailo_transform_frame_by_output_transform_context)
	ZEND_FE(hailo_is_qp_valid, arginfo_hailo_is_qp_valid)
	ZEND_FE(hailo_create_demuxer_by_stream, arginfo_hailo_create_demuxer_by_stream)
	ZEND_FE(hailo_release_output_demuxer, arginfo_hailo_release_output_demuxer)
	ZEND_FE(hailo_demux_raw_frame_by_output_demuxer, arginfo_hailo_demux_raw_frame_by_output_demuxer)
	ZEND_FE(hailo_demux_by_name_raw_frame_by_output_demuxer, arginfo_hailo_demux_by_name_raw_frame_by_output_demuxer)
	ZEND_FE(hailo_get_mux_infos_by_output_demuxer, arginfo_hailo_get_mux_infos_by_output_demuxer)
	ZEND_FE(hailo_fuse_nms_frames, arginfo_hailo_fuse_nms_frames)
	ZEND_FE(hailo_hef_make_input_vstream_params, arginfo_hailo_hef_make_input_vstream_params)
	ZEND_FE(hailo_hef_make_output_vstream_params, arginfo_hailo_hef_make_output_vstream_params)
	ZEND_FE(hailo_make_input_vstream_params, arginfo_hailo_make_input_vstream_params)
	ZEND_FE(hailo_make_output_vstream_params, arginfo_hailo_make_output_vstream_params)
	ZEND_FE(hailo_get_output_vstream_groups, arginfo_hailo_get_output_vstream_groups)
	ZEND_FE(hailo_create_input_vstreams, arginfo_hailo_create_input_vstreams)
	ZEND_FE(hailo_create_output_vstreams, arginfo_hailo_create_output_vstreams)
	ZEND_FE(hailo_get_input_vstream_frame_size, arginfo_hailo_get_input_vstream_frame_size)
	ZEND_FE(hailo_get_input_vstream_info, arginfo_hailo_get_input_vstream_info)
	ZEND_FE(hailo_get_input_vstream_user_format, arginfo_hailo_get_input_vstream_user_format)
	ZEND_FE(hailo_get_input_vstream_quant_infos, arginfo_hailo_get_input_vstream_quant_infos)
	ZEND_FE(hailo_get_output_vstream_quant_infos, arginfo_hailo_get_output_vstream_quant_infos)
	ZEND_FE(hailo_get_output_vstream_frame_size, arginfo_hailo_get_output_vstream_frame_size)
	ZEND_FE(hailo_get_output_vstream_info, arginfo_hailo_get_output_vstream_info)
	ZEND_FE(hailo_get_output_vstream_user_format, arginfo_hailo_get_output_vstream_user_format)
	ZEND_FE(hailo_get_vstream_frame_size, arginfo_hailo_get_vstream_frame_size)
	ZEND_FE(hailo_vstream_write_raw_buffer, arginfo_hailo_vstream_write_raw_buffer)
	ZEND_FE(hailo_vstream_write_pix_buffer, arginfo_hailo_vstream_write_pix_buffer)
	ZEND_FE(hailo_flush_input_vstream, arginfo_hailo_flush_input_vstream)
	ZEND_FE(hailo_vstream_read_raw_buffer, arginfo_hailo_vstream_read_raw_buffer)
	ZEND_FE(hailo_vstream_set_nms_score_threshold, arginfo_hailo_vstream_set_nms_score_threshold)
	ZEND_FE(hailo_vstream_set_nms_iou_threshold, arginfo_hailo_vstream_set_nms_iou_threshold)
	ZEND_FE(hailo_vstream_set_nms_max_proposals_per_class, arginfo_hailo_vstream_set_nms_max_proposals_per_class)
	ZEND_FE(hailo_release_input_vstreams, arginfo_hailo_release_input_vstreams)
	ZEND_FE(hailo_release_output_vstreams, arginfo_hailo_release_output_vstreams)
	ZEND_FE(hailo_clear_input_vstreams, arginfo_hailo_clear_input_vstreams)
	ZEND_FE(hailo_clear_output_vstreams, arginfo_hailo_clear_output_vstreams)
	ZEND_FE(hailo_infer, arginfo_hailo_infer)
	ZEND_FE(hailo_hef_get_network_infos, arginfo_hailo_hef_get_network_infos)
	ZEND_FE(hailo_get_network_infos, arginfo_hailo_get_network_infos)
	ZEND_FE(hailo_set_sleep_state, arginfo_hailo_set_sleep_state)
	ZEND_FE(hailo_is_input_transformation_required, arginfo_hailo_is_input_transformation_required)
	ZEND_FE(hailo_is_output_transformation_required, arginfo_hailo_is_output_transformation_required)
	ZEND_FE_END
};
