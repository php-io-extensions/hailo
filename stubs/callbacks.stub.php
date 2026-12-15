<?php

/** @generate-class-entries */

/*
 * The functions that take a callback. Implementations: src/callbacks.c. HailoRT calls back on its
 * own threads; the callable runs on the PHP thread, at its next interrupt point.
 */

/** $callback is fn(hailo_device $device, hailo_notification_t $notification, int $opaque): void. */
function hailo_set_notification_callback(hailo_device $device, callable $callback, int $notification_id, int $opaque): int {}

function hailo_remove_notification_callback(hailo_device $device, int $notification_id): int {}

/** $user_callback is fn(hailo_stream_read_async_completion_info_t $info): void. $buffer stays valid until it runs. */
function hailo_stream_read_raw_buffer_async(hailo_output_stream $stream, int $buffer, int $size, callable $user_callback, int $opaque): int {}

/** $user_callback is fn(hailo_stream_write_async_completion_info_t $info): void. $buffer stays valid until it runs. */
function hailo_stream_write_raw_buffer_async(hailo_input_stream $stream, int $buffer, int $size, callable $user_callback, int $opaque): int {}
