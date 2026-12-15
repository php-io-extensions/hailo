<?php

/** @generate-class-entries */

/*
 * HailoRT's C++ generative API (hailo/genai). Implementation: src/genai.cpp. Statuses and errors as
 * in stubs/infer.stub.php. Timeouts are milliseconds; null is HailoRT's own default.
 */

namespace hailort\genai {

/**
 * @var string
 * @cvalue hailort::genai::BUILTIN.c_str()
 */
const BUILTIN = UNKNOWN;

/**
 * @strict-properties
 * @not-serializable
 */
final class LLMParams
{
    public function __construct(string $hef_path = "", string $lora_name = "", bool $optimize_memory_on_device = false) {}

    public function set_model(string $hef_path, string $lora_name = ""): int {}

    public function hef(): string {}

    public function lora(): string {}

    public function optimize_memory_on_device(): bool {}

    public function set_optimize_memory_on_device(bool $optimize_memory_on_device): void {}
}

/**
 * Made by create_generator_params(), which fills in the model's own defaults.
 *
 * @strict-properties
 * @not-serializable
 */
final class LLMGeneratorParams
{
    public function __construct(float $temperature, float $top_p, int $top_k, float $frequency_penalty, int $max_generated_tokens, bool $do_sample, int $seed) {}

    public function set_temperature(float $temperature): int {}

    public function temperature(): float {}

    public function set_top_p(float $top_p): int {}

    public function top_p(): float {}

    public function set_top_k(int $top_k): int {}

    public function top_k(): int {}

    public function set_frequency_penalty(float $frequency_penalty): int {}

    public function frequency_penalty(): float {}

    public function set_max_generated_tokens(int $max_generated_tokens): int {}

    public function max_generated_tokens(): int {}

    public function set_do_sample(bool $do_sample): int {}

    public function do_sample(): bool {}

    public function set_seed(int $seed): int {}

    public function seed(): int {}
}

/**
 * The text as it is generated. Dropping it aborts a generation that is still going.
 *
 * @strict-properties
 * @not-serializable
 */
final class LLMGeneratorCompletion
{
    private function __construct() {}

    /** The next token; "" once the generation has ended. */
    public function read(?int $timeout = null): string {}

    public function read_all(?int $timeout = null): string {}

    /** One of hailort\genai\LLMGeneratorCompletion\Status\*. */
    public function generation_status(): int {}

    public function abort(): int {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class LLMGenerator
{
    private function __construct() {}

    /** A raw prompt, or a list of messages as JSON strings with a list of tools. */
    public function write(string|array $prompt, array $tools_json_strings = []): int {}

    public function generate(): LLMGeneratorCompletion {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class LLM
{
    private function __construct() {}

    public static function create(\hailort\VDevice $vdevice, LLMParams $llm_params): LLM {}

    public function create_generator_params(): LLMGeneratorParams {}

    public function create_generator(?LLMGeneratorParams $params = null): LLMGenerator {}

    /** Messages and tools are lists of JSON strings. */
    public function generate(array $prompt_json_strings, array $tools_json_strings = [], ?LLMGeneratorParams $params = null): LLMGeneratorCompletion {}

    /** @return list<int> */
    public function tokenize(string $prompt): array {}

    public function get_context_usage_size(): int {}

    public function max_context_capacity(): int {}

    public function clear_context(): int {}

    public function save_context(): \hailort\Buffer {}

    public function load_context(\hailort\MemoryView $context): int {}

    public function set_generation_recovery_sequence(string $sequence): int {}

    public function get_generation_recovery_sequence(): string {}

    public function prompt_template(): string {}

    public function set_stop_tokens(array $stop_tokens): int {}

    /** @return list<string> */
    public function get_stop_tokens(): array {}

#ifdef HAVE_HAILO_CLOCK_FREQUENCIES
    public function set_chat_template_kwargs(string $chat_template_kwargs): int {}

    public function get_chat_template_kwargs(): string {}
#endif
}

/**
 * @strict-properties
 * @not-serializable
 */
final class VLMParams
{
    public function __construct(string $hef_path = "", bool $optimize_memory_on_device = false) {}

    public function set_model(string $hef_path): int {}

    public function hef(): string {}

    public function optimize_memory_on_device(): bool {}

    public function set_optimize_memory_on_device(bool $optimize_memory_on_device): void {}
}

/**
 * Frames are lists of hailort\MemoryView, videos lists of those lists; their memory stays valid
 * until the call returns.
 *
 * @strict-properties
 * @not-serializable
 */
final class VLMGenerator
{
    private function __construct() {}

    /** A raw prompt, or a list of messages as JSON strings. */
    public function generate(string|array $prompt, array $input_frames, array $input_videos = []): LLMGeneratorCompletion {}

    public function generate_from_embeddings(string|array $prompt, array $image_embeddings, array $video_embeddings = []): LLMGeneratorCompletion {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class VLM
{
    private function __construct() {}

    public static function create(\hailort\VDevice $vdevice, VLMParams $vlm_params): VLM {}

    public function create_generator_params(): LLMGeneratorParams {}

    public function create_generator(?LLMGeneratorParams $params = null): VLMGenerator {}

    public function generate(array $messages_json_strings, array $input_frames, array $input_videos = [], ?LLMGeneratorParams $params = null): LLMGeneratorCompletion {}

    public function generate_from_embeddings(array $messages_json_strings, array $image_embeddings, array $video_embeddings = [], ?LLMGeneratorParams $params = null): LLMGeneratorCompletion {}

    /** @return list<int> */
    public function tokenize(string $prompt): array {}

    public function get_context_usage_size(): int {}

    public function max_context_capacity(): int {}

    public function clear_context(): int {}

    public function save_context(): \hailort\Buffer {}

    public function load_context(\hailort\MemoryView $context): int {}

    public function set_generation_recovery_sequence(string $sequence): int {}

    public function get_generation_recovery_sequence(): string {}

    public function prompt_template(): string {}

    public function set_stop_tokens(array $stop_tokens): int {}

    /** @return list<string> */
    public function get_stop_tokens(): array {}

#ifdef HAVE_HAILO_CLOCK_FREQUENCIES
    public function set_chat_template_kwargs(string $chat_template_kwargs): int {}

    public function get_chat_template_kwargs(): string {}
#endif

    public function input_frame_size(): int {}

    public function input_frame_shape(): \hailo_3d_image_shape_t {}

    public function input_frame_format_type(): int {}

    public function input_frame_format_order(): int {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class Speech2TextParams
{
    public function __construct(string $hef_path = "") {}

    public function set_model(string $hef_path): int {}

    public function hef(): string {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class Speech2TextGeneratorParams
{
    /** $task is one of hailort\genai\Speech2TextTask\*. */
    public function __construct(int $task, string $language, float $repetition_penalty) {}

    public function set_task(int $task): int {}

    public function task(): int {}

    public function set_language(string $language): int {}

    public function language(): string {}

    public function set_repetition_penalty(float $repetition_penalty): int {}

    public function repetition_penalty(): float {}
}

/**
 * @strict-properties
 * @not-serializable
 */
final class Speech2Text
{
    private function __construct() {}

    public static function create(\hailort\VDevice $vdevice, Speech2TextParams $speech2text_params): Speech2Text {}

    public function create_generator_params(): Speech2TextGeneratorParams {}

    public function generate_all_text(\hailort\MemoryView $audio_buffer, ?Speech2TextGeneratorParams $generator_params = null, ?int $timeout = null): string {}

    /** @return list<Speech2Text\SegmentInfo> */
    public function generate_all_segments(\hailort\MemoryView $audio_buffer, ?Speech2TextGeneratorParams $generator_params = null, ?int $timeout = null): array {}

    /** @return list<int> */
    public function tokenize(string $text): array {}
}

}

namespace hailort\genai\Speech2Text {

/** @strict-properties */
final class SegmentInfo
{
    public float $start_sec = 0.0;

    public float $end_sec = 0.0;

    public string $text = "";
}

}

namespace hailort\genai\LLMGeneratorCompletion\Status {

/**
 * @var int
 * @cvalue (zend_long) hailort::genai::LLMGeneratorCompletion::Status::GENERATING
 */
const GENERATING = UNKNOWN;

/**
 * @var int
 * @cvalue (zend_long) hailort::genai::LLMGeneratorCompletion::Status::MAX_TOKENS_REACHED
 */
const MAX_TOKENS_REACHED = UNKNOWN;

/**
 * @var int
 * @cvalue (zend_long) hailort::genai::LLMGeneratorCompletion::Status::LOGICAL_END_OF_GENERATION
 */
const LOGICAL_END_OF_GENERATION = UNKNOWN;

/**
 * @var int
 * @cvalue (zend_long) hailort::genai::LLMGeneratorCompletion::Status::ABORTED
 */
const ABORTED = UNKNOWN;

}

namespace hailort\genai\Speech2TextTask {

/**
 * @var int
 * @cvalue (zend_long) hailort::genai::Speech2TextTask::TRANSCRIBE
 */
const TRANSCRIBE = UNKNOWN;

/**
 * @var int
 * @cvalue (zend_long) hailort::genai::Speech2TextTask::TRANSLATE
 */
const TRANSLATE = UNKNOWN;

}
