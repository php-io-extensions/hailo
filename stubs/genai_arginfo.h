/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 49ca71f20ffdfadecde954fe75abe99326fcebdd */

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_genai_LLMParams___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, hef_path, IS_STRING, 0, "\"\"")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, lora_name, IS_STRING, 0, "\"\"")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, optimize_memory_on_device, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMParams_set_model, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, hef_path, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, lora_name, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMParams_hef, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMParams_lora arginfo_class_hailort_genai_LLMParams_hef

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMParams_optimize_memory_on_device, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMParams_set_optimize_memory_on_device, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, optimize_memory_on_device, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams___construct, 0, 0, 7)
	ZEND_ARG_TYPE_INFO(0, temperature, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, top_p, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, top_k, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, frequency_penalty, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, max_generated_tokens, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, do_sample, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, seed, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_temperature, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, temperature, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_temperature, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_top_p, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, top_p, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMGeneratorParams_top_p arginfo_class_hailort_genai_LLMGeneratorParams_temperature

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_top_k, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, top_k, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_top_k, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_frequency_penalty, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, frequency_penalty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMGeneratorParams_frequency_penalty arginfo_class_hailort_genai_LLMGeneratorParams_temperature

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_max_generated_tokens, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, max_generated_tokens, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMGeneratorParams_max_generated_tokens arginfo_class_hailort_genai_LLMGeneratorParams_top_k

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_do_sample, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, do_sample, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMGeneratorParams_do_sample arginfo_class_hailort_genai_LLMParams_optimize_memory_on_device

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorParams_set_seed, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, seed, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMGeneratorParams_seed arginfo_class_hailort_genai_LLMGeneratorParams_top_k

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorCompletion___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGeneratorCompletion_read, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeout, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLMGeneratorCompletion_read_all arginfo_class_hailort_genai_LLMGeneratorCompletion_read

#define arginfo_class_hailort_genai_LLMGeneratorCompletion_generation_status arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_LLMGeneratorCompletion_abort arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_LLMGenerator___construct arginfo_class_hailort_genai_LLMGeneratorCompletion___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLMGenerator_write, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_MASK(0, prompt, MAY_BE_STRING|MAY_BE_ARRAY, NULL)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, tools_json_strings, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_LLMGenerator_generate, 0, 0, hailort\\genai\\LLMGeneratorCompletion, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLM___construct arginfo_class_hailort_genai_LLMGeneratorCompletion___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_LLM_create, 0, 2, hailort\\genai\\LLM, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailort\\VDevice, 0)
	ZEND_ARG_OBJ_INFO(0, llm_params, hailort\\genai\\LLMParams, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_LLM_create_generator_params, 0, 0, hailort\\genai\\LLMGeneratorParams, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_LLM_create_generator, 0, 0, hailort\\genai\\LLMGenerator, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, params, hailort\\genai\\LLMGeneratorParams, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_LLM_generate, 0, 1, hailort\\genai\\LLMGeneratorCompletion, 0)
	ZEND_ARG_TYPE_INFO(0, prompt_json_strings, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, tools_json_strings, IS_ARRAY, 0, "[]")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, params, hailort\\genai\\LLMGeneratorParams, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_tokenize, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, prompt, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLM_get_context_usage_size arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_LLM_max_context_capacity arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_LLM_clear_context arginfo_class_hailort_genai_LLMGeneratorParams_top_k

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_LLM_save_context, 0, 0, hailort\\Buffer, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_load_context, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, context, hailort\\MemoryView, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_set_generation_recovery_sequence, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, sequence, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_LLM_get_generation_recovery_sequence arginfo_class_hailort_genai_LLMParams_hef

#define arginfo_class_hailort_genai_LLM_prompt_template arginfo_class_hailort_genai_LLMParams_hef

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_set_stop_tokens, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stop_tokens, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_get_stop_tokens, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_set_chat_template_kwargs, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, chat_template_kwargs, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_LLM_get_chat_template_kwargs, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()
#endif

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_genai_VLMParams___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, hef_path, IS_STRING, 0, "\"\"")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, optimize_memory_on_device, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_VLMParams_set_model, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, hef_path, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_VLMParams_hef arginfo_class_hailort_genai_LLMParams_hef

#define arginfo_class_hailort_genai_VLMParams_optimize_memory_on_device arginfo_class_hailort_genai_LLMParams_optimize_memory_on_device

#define arginfo_class_hailort_genai_VLMParams_set_optimize_memory_on_device arginfo_class_hailort_genai_LLMParams_set_optimize_memory_on_device

#define arginfo_class_hailort_genai_VLMGenerator___construct arginfo_class_hailort_genai_LLMGeneratorCompletion___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLMGenerator_generate, 0, 2, hailort\\genai\\LLMGeneratorCompletion, 0)
	ZEND_ARG_TYPE_MASK(0, prompt, MAY_BE_STRING|MAY_BE_ARRAY, NULL)
	ZEND_ARG_TYPE_INFO(0, input_frames, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, input_videos, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLMGenerator_generate_from_embeddings, 0, 2, hailort\\genai\\LLMGeneratorCompletion, 0)
	ZEND_ARG_TYPE_MASK(0, prompt, MAY_BE_STRING|MAY_BE_ARRAY, NULL)
	ZEND_ARG_TYPE_INFO(0, image_embeddings, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, video_embeddings, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_VLM___construct arginfo_class_hailort_genai_LLMGeneratorCompletion___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLM_create, 0, 2, hailort\\genai\\VLM, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailort\\VDevice, 0)
	ZEND_ARG_OBJ_INFO(0, vlm_params, hailort\\genai\\VLMParams, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_VLM_create_generator_params arginfo_class_hailort_genai_LLM_create_generator_params

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLM_create_generator, 0, 0, hailort\\genai\\VLMGenerator, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, params, hailort\\genai\\LLMGeneratorParams, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLM_generate, 0, 2, hailort\\genai\\LLMGeneratorCompletion, 0)
	ZEND_ARG_TYPE_INFO(0, messages_json_strings, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, input_frames, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, input_videos, IS_ARRAY, 0, "[]")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, params, hailort\\genai\\LLMGeneratorParams, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLM_generate_from_embeddings, 0, 2, hailort\\genai\\LLMGeneratorCompletion, 0)
	ZEND_ARG_TYPE_INFO(0, messages_json_strings, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, image_embeddings, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, video_embeddings, IS_ARRAY, 0, "[]")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, params, hailort\\genai\\LLMGeneratorParams, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_VLM_tokenize arginfo_class_hailort_genai_LLM_tokenize

#define arginfo_class_hailort_genai_VLM_get_context_usage_size arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_VLM_max_context_capacity arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_VLM_clear_context arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_VLM_save_context arginfo_class_hailort_genai_LLM_save_context

#define arginfo_class_hailort_genai_VLM_load_context arginfo_class_hailort_genai_LLM_load_context

#define arginfo_class_hailort_genai_VLM_set_generation_recovery_sequence arginfo_class_hailort_genai_LLM_set_generation_recovery_sequence

#define arginfo_class_hailort_genai_VLM_get_generation_recovery_sequence arginfo_class_hailort_genai_LLMParams_hef

#define arginfo_class_hailort_genai_VLM_prompt_template arginfo_class_hailort_genai_LLMParams_hef

#define arginfo_class_hailort_genai_VLM_set_stop_tokens arginfo_class_hailort_genai_LLM_set_stop_tokens

#define arginfo_class_hailort_genai_VLM_get_stop_tokens arginfo_class_hailort_genai_LLM_get_stop_tokens

#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
#define arginfo_class_hailort_genai_VLM_set_chat_template_kwargs arginfo_class_hailort_genai_LLM_set_chat_template_kwargs

#define arginfo_class_hailort_genai_VLM_get_chat_template_kwargs arginfo_class_hailort_genai_LLM_get_chat_template_kwargs
#endif

#define arginfo_class_hailort_genai_VLM_input_frame_size arginfo_class_hailort_genai_LLMGeneratorParams_top_k

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_VLM_input_frame_shape, 0, 0, hailo_3d_image_shape_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_VLM_input_frame_format_type arginfo_class_hailort_genai_LLMGeneratorParams_top_k

#define arginfo_class_hailort_genai_VLM_input_frame_format_order arginfo_class_hailort_genai_LLMGeneratorParams_top_k

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_genai_Speech2TextParams___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, hef_path, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_Speech2TextParams_set_model arginfo_class_hailort_genai_VLMParams_set_model

#define arginfo_class_hailort_genai_Speech2TextParams_hef arginfo_class_hailort_genai_LLMParams_hef

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_hailort_genai_Speech2TextGeneratorParams___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, task, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, language, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, repetition_penalty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_Speech2TextGeneratorParams_set_task, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, task, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_Speech2TextGeneratorParams_task arginfo_class_hailort_genai_LLMGeneratorParams_top_k

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_Speech2TextGeneratorParams_set_language, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, language, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_Speech2TextGeneratorParams_language arginfo_class_hailort_genai_LLMParams_hef

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_Speech2TextGeneratorParams_set_repetition_penalty, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, repetition_penalty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_hailort_genai_Speech2TextGeneratorParams_repetition_penalty arginfo_class_hailort_genai_LLMGeneratorParams_temperature

#define arginfo_class_hailort_genai_Speech2Text___construct arginfo_class_hailort_genai_LLMGeneratorCompletion___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_Speech2Text_create, 0, 2, hailort\\genai\\Speech2Text, 0)
	ZEND_ARG_OBJ_INFO(0, vdevice, hailort\\VDevice, 0)
	ZEND_ARG_OBJ_INFO(0, speech2text_params, hailort\\genai\\Speech2TextParams, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_hailort_genai_Speech2Text_create_generator_params, 0, 0, hailort\\genai\\Speech2TextGeneratorParams, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_Speech2Text_generate_all_text, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, audio_buffer, hailort\\MemoryView, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, generator_params, hailort\\genai\\Speech2TextGeneratorParams, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeout, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_Speech2Text_generate_all_segments, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_OBJ_INFO(0, audio_buffer, hailort\\MemoryView, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, generator_params, hailort\\genai\\Speech2TextGeneratorParams, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeout, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_hailort_genai_Speech2Text_tokenize, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(hailort_genai_LLMParams, __construct);
ZEND_METHOD(hailort_genai_LLMParams, set_model);
ZEND_METHOD(hailort_genai_LLMParams, hef);
ZEND_METHOD(hailort_genai_LLMParams, lora);
ZEND_METHOD(hailort_genai_LLMParams, optimize_memory_on_device);
ZEND_METHOD(hailort_genai_LLMParams, set_optimize_memory_on_device);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, __construct);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_temperature);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, temperature);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_top_p);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, top_p);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_top_k);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, top_k);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_frequency_penalty);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, frequency_penalty);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_max_generated_tokens);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, max_generated_tokens);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_do_sample);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, do_sample);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, set_seed);
ZEND_METHOD(hailort_genai_LLMGeneratorParams, seed);
ZEND_METHOD(hailort_genai_LLMGeneratorCompletion, __construct);
ZEND_METHOD(hailort_genai_LLMGeneratorCompletion, read);
ZEND_METHOD(hailort_genai_LLMGeneratorCompletion, read_all);
ZEND_METHOD(hailort_genai_LLMGeneratorCompletion, generation_status);
ZEND_METHOD(hailort_genai_LLMGeneratorCompletion, abort);
ZEND_METHOD(hailort_genai_LLMGenerator, __construct);
ZEND_METHOD(hailort_genai_LLMGenerator, write);
ZEND_METHOD(hailort_genai_LLMGenerator, generate);
ZEND_METHOD(hailort_genai_LLM, __construct);
ZEND_METHOD(hailort_genai_LLM, create);
ZEND_METHOD(hailort_genai_LLM, create_generator_params);
ZEND_METHOD(hailort_genai_LLM, create_generator);
ZEND_METHOD(hailort_genai_LLM, generate);
ZEND_METHOD(hailort_genai_LLM, tokenize);
ZEND_METHOD(hailort_genai_LLM, get_context_usage_size);
ZEND_METHOD(hailort_genai_LLM, max_context_capacity);
ZEND_METHOD(hailort_genai_LLM, clear_context);
ZEND_METHOD(hailort_genai_LLM, save_context);
ZEND_METHOD(hailort_genai_LLM, load_context);
ZEND_METHOD(hailort_genai_LLM, set_generation_recovery_sequence);
ZEND_METHOD(hailort_genai_LLM, get_generation_recovery_sequence);
ZEND_METHOD(hailort_genai_LLM, prompt_template);
ZEND_METHOD(hailort_genai_LLM, set_stop_tokens);
ZEND_METHOD(hailort_genai_LLM, get_stop_tokens);
#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
ZEND_METHOD(hailort_genai_LLM, set_chat_template_kwargs);
ZEND_METHOD(hailort_genai_LLM, get_chat_template_kwargs);
#endif
ZEND_METHOD(hailort_genai_VLMParams, __construct);
ZEND_METHOD(hailort_genai_VLMParams, set_model);
ZEND_METHOD(hailort_genai_VLMParams, hef);
ZEND_METHOD(hailort_genai_VLMParams, optimize_memory_on_device);
ZEND_METHOD(hailort_genai_VLMParams, set_optimize_memory_on_device);
ZEND_METHOD(hailort_genai_VLMGenerator, __construct);
ZEND_METHOD(hailort_genai_VLMGenerator, generate);
ZEND_METHOD(hailort_genai_VLMGenerator, generate_from_embeddings);
ZEND_METHOD(hailort_genai_VLM, __construct);
ZEND_METHOD(hailort_genai_VLM, create);
ZEND_METHOD(hailort_genai_VLM, create_generator_params);
ZEND_METHOD(hailort_genai_VLM, create_generator);
ZEND_METHOD(hailort_genai_VLM, generate);
ZEND_METHOD(hailort_genai_VLM, generate_from_embeddings);
ZEND_METHOD(hailort_genai_VLM, tokenize);
ZEND_METHOD(hailort_genai_VLM, get_context_usage_size);
ZEND_METHOD(hailort_genai_VLM, max_context_capacity);
ZEND_METHOD(hailort_genai_VLM, clear_context);
ZEND_METHOD(hailort_genai_VLM, save_context);
ZEND_METHOD(hailort_genai_VLM, load_context);
ZEND_METHOD(hailort_genai_VLM, set_generation_recovery_sequence);
ZEND_METHOD(hailort_genai_VLM, get_generation_recovery_sequence);
ZEND_METHOD(hailort_genai_VLM, prompt_template);
ZEND_METHOD(hailort_genai_VLM, set_stop_tokens);
ZEND_METHOD(hailort_genai_VLM, get_stop_tokens);
#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
ZEND_METHOD(hailort_genai_VLM, set_chat_template_kwargs);
ZEND_METHOD(hailort_genai_VLM, get_chat_template_kwargs);
#endif
ZEND_METHOD(hailort_genai_VLM, input_frame_size);
ZEND_METHOD(hailort_genai_VLM, input_frame_shape);
ZEND_METHOD(hailort_genai_VLM, input_frame_format_type);
ZEND_METHOD(hailort_genai_VLM, input_frame_format_order);
ZEND_METHOD(hailort_genai_Speech2TextParams, __construct);
ZEND_METHOD(hailort_genai_Speech2TextParams, set_model);
ZEND_METHOD(hailort_genai_Speech2TextParams, hef);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, __construct);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, set_task);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, task);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, set_language);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, language);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, set_repetition_penalty);
ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, repetition_penalty);
ZEND_METHOD(hailort_genai_Speech2Text, __construct);
ZEND_METHOD(hailort_genai_Speech2Text, create);
ZEND_METHOD(hailort_genai_Speech2Text, create_generator_params);
ZEND_METHOD(hailort_genai_Speech2Text, generate_all_text);
ZEND_METHOD(hailort_genai_Speech2Text, generate_all_segments);
ZEND_METHOD(hailort_genai_Speech2Text, tokenize);

static const zend_function_entry class_hailort_genai_LLMParams_methods[] = {
	ZEND_ME(hailort_genai_LLMParams, __construct, arginfo_class_hailort_genai_LLMParams___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMParams, set_model, arginfo_class_hailort_genai_LLMParams_set_model, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMParams, hef, arginfo_class_hailort_genai_LLMParams_hef, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMParams, lora, arginfo_class_hailort_genai_LLMParams_lora, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMParams, optimize_memory_on_device, arginfo_class_hailort_genai_LLMParams_optimize_memory_on_device, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMParams, set_optimize_memory_on_device, arginfo_class_hailort_genai_LLMParams_set_optimize_memory_on_device, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_LLMGeneratorParams_methods[] = {
	ZEND_ME(hailort_genai_LLMGeneratorParams, __construct, arginfo_class_hailort_genai_LLMGeneratorParams___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_temperature, arginfo_class_hailort_genai_LLMGeneratorParams_set_temperature, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, temperature, arginfo_class_hailort_genai_LLMGeneratorParams_temperature, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_top_p, arginfo_class_hailort_genai_LLMGeneratorParams_set_top_p, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, top_p, arginfo_class_hailort_genai_LLMGeneratorParams_top_p, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_top_k, arginfo_class_hailort_genai_LLMGeneratorParams_set_top_k, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, top_k, arginfo_class_hailort_genai_LLMGeneratorParams_top_k, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_frequency_penalty, arginfo_class_hailort_genai_LLMGeneratorParams_set_frequency_penalty, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, frequency_penalty, arginfo_class_hailort_genai_LLMGeneratorParams_frequency_penalty, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_max_generated_tokens, arginfo_class_hailort_genai_LLMGeneratorParams_set_max_generated_tokens, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, max_generated_tokens, arginfo_class_hailort_genai_LLMGeneratorParams_max_generated_tokens, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_do_sample, arginfo_class_hailort_genai_LLMGeneratorParams_set_do_sample, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, do_sample, arginfo_class_hailort_genai_LLMGeneratorParams_do_sample, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, set_seed, arginfo_class_hailort_genai_LLMGeneratorParams_set_seed, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorParams, seed, arginfo_class_hailort_genai_LLMGeneratorParams_seed, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_LLMGeneratorCompletion_methods[] = {
	ZEND_ME(hailort_genai_LLMGeneratorCompletion, __construct, arginfo_class_hailort_genai_LLMGeneratorCompletion___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_genai_LLMGeneratorCompletion, read, arginfo_class_hailort_genai_LLMGeneratorCompletion_read, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorCompletion, read_all, arginfo_class_hailort_genai_LLMGeneratorCompletion_read_all, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorCompletion, generation_status, arginfo_class_hailort_genai_LLMGeneratorCompletion_generation_status, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGeneratorCompletion, abort, arginfo_class_hailort_genai_LLMGeneratorCompletion_abort, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_LLMGenerator_methods[] = {
	ZEND_ME(hailort_genai_LLMGenerator, __construct, arginfo_class_hailort_genai_LLMGenerator___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_genai_LLMGenerator, write, arginfo_class_hailort_genai_LLMGenerator_write, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLMGenerator, generate, arginfo_class_hailort_genai_LLMGenerator_generate, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_LLM_methods[] = {
	ZEND_ME(hailort_genai_LLM, __construct, arginfo_class_hailort_genai_LLM___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_genai_LLM, create, arginfo_class_hailort_genai_LLM_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(hailort_genai_LLM, create_generator_params, arginfo_class_hailort_genai_LLM_create_generator_params, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, create_generator, arginfo_class_hailort_genai_LLM_create_generator, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, generate, arginfo_class_hailort_genai_LLM_generate, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, tokenize, arginfo_class_hailort_genai_LLM_tokenize, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, get_context_usage_size, arginfo_class_hailort_genai_LLM_get_context_usage_size, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, max_context_capacity, arginfo_class_hailort_genai_LLM_max_context_capacity, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, clear_context, arginfo_class_hailort_genai_LLM_clear_context, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, save_context, arginfo_class_hailort_genai_LLM_save_context, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, load_context, arginfo_class_hailort_genai_LLM_load_context, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, set_generation_recovery_sequence, arginfo_class_hailort_genai_LLM_set_generation_recovery_sequence, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, get_generation_recovery_sequence, arginfo_class_hailort_genai_LLM_get_generation_recovery_sequence, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, prompt_template, arginfo_class_hailort_genai_LLM_prompt_template, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, set_stop_tokens, arginfo_class_hailort_genai_LLM_set_stop_tokens, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, get_stop_tokens, arginfo_class_hailort_genai_LLM_get_stop_tokens, ZEND_ACC_PUBLIC)
#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
	ZEND_ME(hailort_genai_LLM, set_chat_template_kwargs, arginfo_class_hailort_genai_LLM_set_chat_template_kwargs, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_LLM, get_chat_template_kwargs, arginfo_class_hailort_genai_LLM_get_chat_template_kwargs, ZEND_ACC_PUBLIC)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_VLMParams_methods[] = {
	ZEND_ME(hailort_genai_VLMParams, __construct, arginfo_class_hailort_genai_VLMParams___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLMParams, set_model, arginfo_class_hailort_genai_VLMParams_set_model, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLMParams, hef, arginfo_class_hailort_genai_VLMParams_hef, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLMParams, optimize_memory_on_device, arginfo_class_hailort_genai_VLMParams_optimize_memory_on_device, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLMParams, set_optimize_memory_on_device, arginfo_class_hailort_genai_VLMParams_set_optimize_memory_on_device, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_VLMGenerator_methods[] = {
	ZEND_ME(hailort_genai_VLMGenerator, __construct, arginfo_class_hailort_genai_VLMGenerator___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_genai_VLMGenerator, generate, arginfo_class_hailort_genai_VLMGenerator_generate, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLMGenerator, generate_from_embeddings, arginfo_class_hailort_genai_VLMGenerator_generate_from_embeddings, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_VLM_methods[] = {
	ZEND_ME(hailort_genai_VLM, __construct, arginfo_class_hailort_genai_VLM___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_genai_VLM, create, arginfo_class_hailort_genai_VLM_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(hailort_genai_VLM, create_generator_params, arginfo_class_hailort_genai_VLM_create_generator_params, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, create_generator, arginfo_class_hailort_genai_VLM_create_generator, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, generate, arginfo_class_hailort_genai_VLM_generate, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, generate_from_embeddings, arginfo_class_hailort_genai_VLM_generate_from_embeddings, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, tokenize, arginfo_class_hailort_genai_VLM_tokenize, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, get_context_usage_size, arginfo_class_hailort_genai_VLM_get_context_usage_size, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, max_context_capacity, arginfo_class_hailort_genai_VLM_max_context_capacity, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, clear_context, arginfo_class_hailort_genai_VLM_clear_context, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, save_context, arginfo_class_hailort_genai_VLM_save_context, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, load_context, arginfo_class_hailort_genai_VLM_load_context, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, set_generation_recovery_sequence, arginfo_class_hailort_genai_VLM_set_generation_recovery_sequence, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, get_generation_recovery_sequence, arginfo_class_hailort_genai_VLM_get_generation_recovery_sequence, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, prompt_template, arginfo_class_hailort_genai_VLM_prompt_template, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, set_stop_tokens, arginfo_class_hailort_genai_VLM_set_stop_tokens, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, get_stop_tokens, arginfo_class_hailort_genai_VLM_get_stop_tokens, ZEND_ACC_PUBLIC)
#if defined(HAVE_HAILO_CLOCK_FREQUENCIES)
	ZEND_ME(hailort_genai_VLM, set_chat_template_kwargs, arginfo_class_hailort_genai_VLM_set_chat_template_kwargs, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, get_chat_template_kwargs, arginfo_class_hailort_genai_VLM_get_chat_template_kwargs, ZEND_ACC_PUBLIC)
#endif
	ZEND_ME(hailort_genai_VLM, input_frame_size, arginfo_class_hailort_genai_VLM_input_frame_size, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, input_frame_shape, arginfo_class_hailort_genai_VLM_input_frame_shape, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, input_frame_format_type, arginfo_class_hailort_genai_VLM_input_frame_format_type, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_VLM, input_frame_format_order, arginfo_class_hailort_genai_VLM_input_frame_format_order, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_Speech2TextParams_methods[] = {
	ZEND_ME(hailort_genai_Speech2TextParams, __construct, arginfo_class_hailort_genai_Speech2TextParams___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextParams, set_model, arginfo_class_hailort_genai_Speech2TextParams_set_model, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextParams, hef, arginfo_class_hailort_genai_Speech2TextParams_hef, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_Speech2TextGeneratorParams_methods[] = {
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, __construct, arginfo_class_hailort_genai_Speech2TextGeneratorParams___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, set_task, arginfo_class_hailort_genai_Speech2TextGeneratorParams_set_task, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, task, arginfo_class_hailort_genai_Speech2TextGeneratorParams_task, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, set_language, arginfo_class_hailort_genai_Speech2TextGeneratorParams_set_language, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, language, arginfo_class_hailort_genai_Speech2TextGeneratorParams_language, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, set_repetition_penalty, arginfo_class_hailort_genai_Speech2TextGeneratorParams_set_repetition_penalty, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2TextGeneratorParams, repetition_penalty, arginfo_class_hailort_genai_Speech2TextGeneratorParams_repetition_penalty, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_hailort_genai_Speech2Text_methods[] = {
	ZEND_ME(hailort_genai_Speech2Text, __construct, arginfo_class_hailort_genai_Speech2Text___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(hailort_genai_Speech2Text, create, arginfo_class_hailort_genai_Speech2Text_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(hailort_genai_Speech2Text, create_generator_params, arginfo_class_hailort_genai_Speech2Text_create_generator_params, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2Text, generate_all_text, arginfo_class_hailort_genai_Speech2Text_generate_all_text, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2Text, generate_all_segments, arginfo_class_hailort_genai_Speech2Text_generate_all_segments, ZEND_ACC_PUBLIC)
	ZEND_ME(hailort_genai_Speech2Text, tokenize, arginfo_class_hailort_genai_Speech2Text_tokenize, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_genai_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("hailort\\genai\\BUILTIN", hailort::genai::BUILTIN.c_str(), CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("hailort\\genai\\LLMGeneratorCompletion\\Status\\GENERATING", (zend_long) hailort::genai::LLMGeneratorCompletion::Status::GENERATING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("hailort\\genai\\LLMGeneratorCompletion\\Status\\MAX_TOKENS_REACHED", (zend_long) hailort::genai::LLMGeneratorCompletion::Status::MAX_TOKENS_REACHED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("hailort\\genai\\LLMGeneratorCompletion\\Status\\LOGICAL_END_OF_GENERATION", (zend_long) hailort::genai::LLMGeneratorCompletion::Status::LOGICAL_END_OF_GENERATION, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("hailort\\genai\\LLMGeneratorCompletion\\Status\\ABORTED", (zend_long) hailort::genai::LLMGeneratorCompletion::Status::ABORTED, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("hailort\\genai\\Speech2TextTask\\TRANSCRIBE", (zend_long) hailort::genai::Speech2TextTask::TRANSCRIBE, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("hailort\\genai\\Speech2TextTask\\TRANSLATE", (zend_long) hailort::genai::Speech2TextTask::TRANSLATE, CONST_PERSISTENT);
}

static zend_class_entry *register_class_hailort_genai_LLMParams(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "LLMParams", class_hailort_genai_LLMParams_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_LLMGeneratorParams(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "LLMGeneratorParams", class_hailort_genai_LLMGeneratorParams_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_LLMGeneratorCompletion(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "LLMGeneratorCompletion", class_hailort_genai_LLMGeneratorCompletion_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_LLMGenerator(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "LLMGenerator", class_hailort_genai_LLMGenerator_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_LLM(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "LLM", class_hailort_genai_LLM_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_VLMParams(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "VLMParams", class_hailort_genai_VLMParams_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_VLMGenerator(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "VLMGenerator", class_hailort_genai_VLMGenerator_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_VLM(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "VLM", class_hailort_genai_VLM_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_Speech2TextParams(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "Speech2TextParams", class_hailort_genai_Speech2TextParams_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_Speech2TextGeneratorParams(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "Speech2TextGeneratorParams", class_hailort_genai_Speech2TextGeneratorParams_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_Speech2Text(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai", "Speech2Text", class_hailort_genai_Speech2Text_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_hailort_genai_Speech2Text_SegmentInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "hailort\\genai\\Speech2Text", "SegmentInfo", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);

	zval property_start_sec_default_value;
	ZVAL_DOUBLE(&property_start_sec_default_value, 0.0);
	zend_string *property_start_sec_name = zend_string_init("start_sec", sizeof("start_sec") - 1, 1);
	zend_declare_typed_property(class_entry, property_start_sec_name, &property_start_sec_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_start_sec_name);

	zval property_end_sec_default_value;
	ZVAL_DOUBLE(&property_end_sec_default_value, 0.0);
	zend_string *property_end_sec_name = zend_string_init("end_sec", sizeof("end_sec") - 1, 1);
	zend_declare_typed_property(class_entry, property_end_sec_name, &property_end_sec_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_end_sec_name);

	zval property_text_default_value;
	ZVAL_EMPTY_STRING(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, 1);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release(property_text_name);

	return class_entry;
}
