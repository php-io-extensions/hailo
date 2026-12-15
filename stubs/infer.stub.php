<?php

/** @generate-class-entries */

/*
 * HailoRT's C++ inference API (hailo/infer_model.hpp, vdevice.hpp, hef.hpp, buffer.hpp).
 * Implementation: src/infer.cpp. A method that returns hailo_status returns it as int; one that
 * returns Expected<T> returns T, or throws hailort_error with the status as its code.
 */

namespace hailort {

/** getCode() is the hailo_status. */
class hailort_error extends \RuntimeException
{
}

/**
 * An address and a size. The memory is the caller's and stays valid while HailoRT uses it.
 *
 * @strict-properties
 * @not-serializable
 */
final class MemoryView
{
    public function __construct(int $data, int $size) {}

    public function data(): int {}

    public function size(): int {}
}

/**
 * Memory HailoRT allocated, freed with this object.
 *
 * @strict-properties
 * @not-serializable
 */
final class Buffer
{
    private function __construct() {}

    public function data(): int {}

    public function size(): int {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class Hef
{
    private function __construct() {}

    /** A path, or the file's bytes in memory, which stay valid while the Hef and its models live. */
    public static function create(string|MemoryView $hef): Hef {}

    /** A path's hash. */
    public static function hash(string $hef_path): string {}

    public function get_description(bool $stream_infos, bool $vstream_infos): string {}

    /** @return list<string> */
    public function get_network_groups_names(): array {}

    /** @return list<int> */
    public function get_compatible_device_archs(): array {}

    /** @return list<string> */
    public function get_external_resource_names(): array {}

    public function get_external_resources(string $resource_name): MemoryView {}

    public function set_memory_footprint_optimization(bool $should_optimize): void {}

    public function get_computational_ops(string $net_group_name): int {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class VDevice
{
    private function __construct() {}

    /** Parameters, or a list of device ids. */
    public static function create(\hailo_vdevice_params_t|array|null $params = null): VDevice {}

    public function create_infer_model(string|MemoryView|Hef $hef, string $name = ""): InferModel {}

    /** @return list<string> */
    public function get_physical_devices_ids(): array {}

    public function get_default_streams_interface(): int {}

    public function dma_map(int $address, int $size, int $direction): int {}

    public function dma_unmap(int $address, int $size, int $direction): int {}

    public function dma_map_dmabuf(int $dmabuf_fd, int $size, int $direction): int {}

    public function dma_unmap_dmabuf(int $dmabuf_fd, int $size, int $direction): int {}

    public function before_fork(): int {}

    public function after_fork_in_parent(): int {}

    public function after_fork_in_child(): int {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class InferModel
{
    private function __construct() {}

    public function hef(): Hef {}

    public function set_batch_size(int $batch_size): void {}

    public function set_power_mode(int $power_mode): void {}

    public function set_hw_latency_measurement_flags(int $latency): void {}

    public function set_enable_kv_cache(bool $enable_kv_cache): void {}

    public function configure(): ConfiguredInferModel {}

    /** Without a name, the model's only input. */
    public function input(?string $name = null): InferModel\InferStream {}

    /** Without a name, the model's only output. */
    public function output(?string $name = null): InferModel\InferStream {}

    /** @return list<InferModel\InferStream> */
    public function inputs(): array {}

    /** @return list<InferModel\InferStream> */
    public function outputs(): array {}

    /** @return list<string> */
    public function get_input_names(): array {}

    /** @return list<string> */
    public function get_output_names(): array {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class ConfiguredInferModel
{
    private function __construct() {}

    /** $buffers is array<string, MemoryView>, by stream name. */
    public function create_bindings(?array $buffers = null): ConfiguredInferModel\Bindings {}

    public function wait_for_async_ready(int $timeout, int $frames_count = 1): int {}

    public function activate(): int {}

    public function deactivate(): int {}

    public function run(ConfiguredInferModel\Bindings $bindings, int $timeout): int {}

    /**
     * The bound buffers stay valid until the job is done. $callback is
     * fn(AsyncInferCompletionInfo $info): void and runs on the PHP thread.
     * $bindings is one Bindings, or a list of them.
     */
    public function run_async(ConfiguredInferModel\Bindings|array $bindings, ?callable $callback = null): AsyncInferJob {}

    /** $callback is fn(AsyncInferCompletionInfo $completion_info, int $fps): void. */
    public function run_async_for_duration(ConfiguredInferModel\Bindings $bindings, int $duration_ms, int $sleep_between_frames_ms, callable $callback): AsyncInferJob {}

    /** LatencyMeasurementResult::avg_hw_latency, in nanoseconds. */
    public function get_hw_latency_measurement(): int {}

    public function set_scheduler_timeout(int $timeout): int {}

    public function set_scheduler_threshold(int $threshold): int {}

    public function set_scheduler_priority(int $priority): int {}

    public function get_async_queue_size(): int {}

    public function shutdown(): int {}

    public function update_cache_offset(int $offset_delta_entries): int {}

    public function init_cache(int $read_offset): int {}

    /** @return array<int, Buffer> */
    public function get_cache_buffers(): array {}

    public function update_cache_buffer(int $cache_id, MemoryView $buffer): int {}
}

/**
 * A run in progress. Dropping it waits for the run, unless detach() was called.
 *
 * @strict-properties
 * @not-serializable
 */
final class AsyncInferJob
{
    private function __construct() {}

    public function wait(int $timeout): int {}

    public function detach(): void {}
}

/** @strict-properties */
final class AsyncInferCompletionInfo
{
    public int $status = 0;
}

}

namespace hailort\InferModel {

/**
 * @strict-properties
 * @not-serializable
 */
final class InferStream
{
    private function __construct() {}

    public function name(): string {}

    public function shape(): \hailo_3d_image_shape_t {}

    public function format(): \hailo_format_t {}

    public function get_frame_size(): int {}

    public function get_nms_shape(): \hailo_nms_shape_t {}

    public function set_format_type(int $type): void {}

    public function set_format_order(int $order): void {}

    /** @return list<\hailo_quant_info_t> */
    public function get_quant_infos(): array {}

    public function is_nms(): bool {}

    public function set_nms_score_threshold(float $threshold): void {}

    /** $classes_filter_mask is list<bool>. */
    public function set_nms_classes_filter_mask(array $classes_filter_mask): void {}

    public function set_nms_iou_threshold(float $threshold): void {}

    public function set_nms_max_proposals_per_class(int $max_proposals_per_class): void {}

    public function set_nms_max_proposals_total(int $max_proposals_total): void {}

    public function set_nms_max_accumulated_mask_size(int $max_accumulated_mask_size): void {}
}

}

namespace hailort\ConfiguredInferModel {

/**
 * Which memory a run reads and writes. Cloning copies it, as C++ does.
 *
 * @strict-properties
 * @not-serializable
 */
final class Bindings
{
    private function __construct() {}

    /** Without a name, the model's only input. */
    public function input(?string $name = null): Bindings\InferStream {}

    /** Without a name, the model's only output. */
    public function output(?string $name = null): Bindings\InferStream {}
}

}

namespace hailort\ConfiguredInferModel\Bindings {

/**
 * @strict-properties
 * @not-serializable
 */
final class InferStream
{
    private function __construct() {}

    public function set_buffer(\hailort\MemoryView $view): int {}

    public function get_buffer(): \hailort\MemoryView {}

    public function set_pix_buffer(\hailo_pix_buffer_t $pix_buffer): int {}

    public function get_pix_buffer(): \hailo_pix_buffer_t {}

    public function set_dma_buffer(\hailo_dma_buffer_t $dma_buffer): int {}

    public function get_dma_buffer(): \hailo_dma_buffer_t {}
}

}
