/*
 * HailoRT's C++ generative API: LLM, VLM, Speech2Text and what they hand out. Ownership as in
 * src/infer.cpp: each object keeps a share of the one that made it.
 */
#include "native.hpp"

using namespace hailort;
using namespace hailort::genai;
using std::chrono::milliseconds;

static zend_class_entry *ce_LLMParams, *ce_GeneratorParams, *ce_Completion, *ce_LLMGenerator, *ce_LLM, *ce_VLMParams,
	*ce_VLMGenerator, *ce_VLM, *ce_SpeechParams, *ce_SpeechGeneratorParams, *ce_Speech, *ce_Segment;

extern "C" {
#include "../stubs/genai_arginfo.h"
}

using Frames = std::vector<MemoryView>;
using Videos = std::vector<Frames>;

/* A list of MemoryView; false with an Error pending when an element is something else. */
static bool read_frames(HashTable *list, uint32_t arg, Frames &out)
{
	zval *element;

	ZEND_HASH_FOREACH_VAL(list, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != php_hailort_ce_MemoryView) {
			zend_argument_type_error(arg, "must be a list of hailort\\MemoryView, %s given", zend_zval_value_name(element)); /* binding:hailort-frames-type */
			return false;
		}
		MemoryView *view = php_hailort_native<MemoryView>(Z_OBJ_P(element));
		if (view == nullptr) {
			return false;
		}
		out.push_back(*view);
	} ZEND_HASH_FOREACH_END();
	return true;
}

static bool read_videos(HashTable *list, uint32_t arg, Videos &out)
{
	zval *element;

	ZEND_HASH_FOREACH_VAL(list, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_ARRAY) {
			zend_argument_type_error(arg, "must be a list of lists of hailort\\MemoryView, %s given", zend_zval_value_name(element)); /* binding:hailort-videos-type */
			return false;
		}
		out.emplace_back();
		if (!read_frames(Z_ARRVAL_P(element), arg, out.back())) {
			return false;
		}
	} ZEND_HASH_FOREACH_END();
	return true;
}

/* Wraps what Expected holds as an object of class ce, made by parent. */
template <typename T>
static void return_made(zval *rv, zend_class_entry *ce, Expected<T> &&made, std::shared_ptr<void> parent)
{
	if (php_hailort_has(made)) {
		php_hailort_wrap(rv, ce, php_hailort_own(made.release(), std::move(parent)));
	}
}

static void return_text(zval *rv, Expected<std::string> &&text)
{
	if (php_hailort_has(text)) {
		php_hailort_return_string(rv, text.value());
	}
}

static void return_tokens(zval *rv, Expected<std::vector<int>> &&tokens)
{
	if (php_hailort_has(tokens)) {
		array_init_size(rv, (uint32_t) tokens->size());
		for (int token : tokens.value()) {
			add_next_index_long(rv, token);
		}
	}
}

#define NO_CONSTRUCTOR(cls) ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

/* A method without arguments; value is what it returns. */
#define GETTER(cls, T, method, RETURN) \
	ZEND_METHOD(cls, method) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { RETURN(self->method()); }); \
	}

#define AS_LONG(value) RETVAL_LONG((zend_long) (value))
#define AS_DOUBLE(value) RETVAL_DOUBLE((double) (value))
#define AS_BOOL(value) RETVAL_BOOL(value)
#define AS_STRING(value) php_hailort_return_string(return_value, std::string(value))
#define AS_TEXT(value) return_text(return_value, value)
#define AS_SIZE(call) do { auto size = call; if (php_hailort_has(size)) { RETVAL_LONG((zend_long) size.value()); } } while (0)

/* A method with one scalar argument that returns hailo_status. */
#define SETTER(cls, T, method, ctype, PARAM, cast) \
	ZEND_METHOD(cls, method) \
	{ \
		ctype value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			PARAM(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { RETVAL_LONG(self->method(cast(value))); }); \
	}

#define SET_FLOAT(cls, T, method) SETTER(cls, T, method, double, Z_PARAM_DOUBLE, static_cast<float32_t>)
#define SET_UINT(cls, T, method) SETTER(cls, T, method, zend_long, Z_PARAM_LONG, static_cast<uint32_t>)
#define SET_STRING(cls, T, method) SETTER(cls, T, method, zend_string *, Z_PARAM_STR, php_hailort_string)

#define SET_MEMORY_OPTIMIZATION(cls, T) \
	ZEND_METHOD(cls, set_optimize_memory_on_device) \
	{ \
		bool value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_BOOL(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { self->set_optimize_memory_on_device(value); }); \
	}

/* LLMParams */

ZEND_METHOD(hailort_genai_LLMParams, __construct)
{
	zend_string *hef_path = NULL, *lora_name = NULL;
	bool optimize = false;

	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(hef_path)
		Z_PARAM_STR(lora_name)
		Z_PARAM_BOOL(optimize)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_guard([&] {
		php_hailort_from(Z_OBJ_P(ZEND_THIS))->native = php_hailort_own(LLMParams(
			hef_path != NULL ? php_hailort_string(hef_path) : "", lora_name != NULL ? php_hailort_string(lora_name) : "", optimize), nullptr);
	});
}

ZEND_METHOD(hailort_genai_LLMParams, set_model)
{
	zend_string *hef_path, *lora_name = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(hef_path)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(lora_name)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(LLMParams, self);
	php_hailort_guard([&] {
		RETVAL_LONG(self->set_model(php_hailort_string(hef_path), lora_name != NULL ? php_hailort_string(lora_name) : ""));
	});
}

GETTER(hailort_genai_LLMParams, LLMParams, hef, AS_STRING)
GETTER(hailort_genai_LLMParams, LLMParams, lora, AS_STRING)
GETTER(hailort_genai_LLMParams, LLMParams, optimize_memory_on_device, AS_BOOL)
SET_MEMORY_OPTIMIZATION(hailort_genai_LLMParams, LLMParams)

/* LLMGeneratorParams */

ZEND_METHOD(hailort_genai_LLMGeneratorParams, __construct)
{
	double temperature, top_p, frequency_penalty;
	zend_long top_k, max_generated_tokens, seed;
	bool do_sample;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_DOUBLE(temperature)
		Z_PARAM_DOUBLE(top_p)
		Z_PARAM_LONG(top_k)
		Z_PARAM_DOUBLE(frequency_penalty)
		Z_PARAM_LONG(max_generated_tokens)
		Z_PARAM_BOOL(do_sample)
		Z_PARAM_LONG(seed)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_from(Z_OBJ_P(ZEND_THIS))->native = php_hailort_own(LLMGeneratorParams((float32_t) temperature, (float32_t) top_p,
		(uint32_t) top_k, (float32_t) frequency_penalty, (uint32_t) max_generated_tokens, do_sample, (uint32_t) seed), nullptr);
}

SET_FLOAT(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_temperature)
SET_FLOAT(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_top_p)
SET_FLOAT(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_frequency_penalty)
SET_UINT(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_top_k)
SET_UINT(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_max_generated_tokens)
SET_UINT(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_seed)
SETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, set_do_sample, bool, Z_PARAM_BOOL, static_cast<bool>)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, temperature, AS_DOUBLE)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, top_p, AS_DOUBLE)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, frequency_penalty, AS_DOUBLE)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, top_k, AS_LONG)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, max_generated_tokens, AS_LONG)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, seed, AS_LONG)
GETTER(hailort_genai_LLMGeneratorParams, LLMGeneratorParams, do_sample, AS_BOOL)

/* LLMGeneratorCompletion */

NO_CONSTRUCTOR(hailort_genai_LLMGeneratorCompletion)

#define READ_METHOD(method) \
	ZEND_METHOD(hailort_genai_LLMGeneratorCompletion, method) \
	{ \
		zend_long timeout = 0; \
		bool is_default = true; \
		ZEND_PARSE_PARAMETERS_START(0, 1) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_LONG_OR_NULL(timeout, is_default) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(LLMGeneratorCompletion, self); \
		php_hailort_guard([&] { return_text(return_value, is_default ? self->method() : self->method(milliseconds(timeout))); }); \
	}

READ_METHOD(read)
READ_METHOD(read_all)
GETTER(hailort_genai_LLMGeneratorCompletion, LLMGeneratorCompletion, generation_status, AS_LONG)
GETTER(hailort_genai_LLMGeneratorCompletion, LLMGeneratorCompletion, abort, AS_LONG)

/* LLMGenerator */

NO_CONSTRUCTOR(hailort_genai_LLMGenerator)

ZEND_METHOD(hailort_genai_LLMGenerator, write)
{
	HashTable *messages = NULL, *tools = NULL;
	zend_string *prompt = NULL;
	std::vector<std::string> message_list, tool_list;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ARRAY_HT_OR_STR(messages, prompt)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT(tools)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(LLMGenerator, self);

	if ((messages != NULL && !php_hailort_strings(messages, 1, message_list)) || (tools != NULL && !php_hailort_strings(tools, 2, tool_list))) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] {
		RETVAL_LONG(prompt != NULL ? self->write(php_hailort_string(prompt)) : self->write(message_list, tool_list));
	});
}

ZEND_METHOD(hailort_genai_LLMGenerator, generate)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(LLMGenerator, self);
	php_hailort_guard([&] { return_made(return_value, ce_Completion, self->generate(), HAILORT_SHARE); });
}

/* What LLM and VLM share */

#define MODEL_CREATE(cls, T, TParams, params_ce, model_ce) \
	NO_CONSTRUCTOR(cls) \
	ZEND_METHOD(cls, create) \
	{ \
		zend_object *z_vdevice, *z_params; \
		ZEND_PARSE_PARAMETERS_START(2, 2) \
			Z_PARAM_OBJ_OF_CLASS(z_vdevice, php_hailort_ce_VDevice) \
			Z_PARAM_OBJ_OF_CLASS(z_params, params_ce) \
		ZEND_PARSE_PARAMETERS_END(); \
		VDevice *vdevice = php_hailort_native<VDevice>(z_vdevice); \
		TParams *params = vdevice != nullptr ? php_hailort_native<TParams>(z_params) : nullptr; \
		if (params == nullptr) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { \
			std::shared_ptr<void> share = php_hailort_from(z_vdevice)->native; \
			return_made(return_value, model_ce, T::create(std::shared_ptr<VDevice>(share, vdevice), *params), share); \
		}); \
	}

#define MODEL_GENERATORS(cls, T, generator_ce) \
	ZEND_METHOD(cls, create_generator_params) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { return_made(return_value, ce_GeneratorParams, self->create_generator_params(), nullptr); }); \
	} \
	ZEND_METHOD(cls, create_generator) \
	{ \
		zend_object *z_params = NULL; \
		ZEND_PARSE_PARAMETERS_START(0, 1) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_OBJ_OF_CLASS_OR_NULL(z_params, ce_GeneratorParams) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		LLMGeneratorParams *params = z_params != NULL ? php_hailort_native<LLMGeneratorParams>(z_params) : nullptr; \
		if (EG(exception)) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { \
			return_made(return_value, generator_ce, params != nullptr ? self->create_generator(*params) : self->create_generator(), HAILORT_SHARE); \
		}); \
	}

#define MODEL_CONTEXT(cls, T) \
	ZEND_METHOD(cls, tokenize) \
	{ \
		zend_string *prompt; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_STR(prompt) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { return_tokens(return_value, self->tokenize(php_hailort_string(prompt))); }); \
	} \
	GETTER(cls, T, get_context_usage_size, AS_SIZE) \
	GETTER(cls, T, max_context_capacity, AS_SIZE) \
	GETTER(cls, T, clear_context, AS_LONG) \
	ZEND_METHOD(cls, save_context) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { \
			auto context = self->save_context(); \
			if (php_hailort_has(context)) { \
				php_hailort_wrap(return_value, php_hailort_ce_Buffer, php_hailort_own_shared(context.release(), nullptr)); \
			} \
		}); \
	} \
	ZEND_METHOD(cls, load_context) \
	{ \
		zend_object *z_view; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_OBJ_OF_CLASS(z_view, php_hailort_ce_MemoryView) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		MemoryView *view = php_hailort_native<MemoryView>(z_view); \
		if (view == nullptr) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { RETVAL_LONG(self->load_context(*view)); }); \
	} \
	SET_STRING(cls, T, set_generation_recovery_sequence) \
	GETTER(cls, T, get_generation_recovery_sequence, AS_TEXT) \
	GETTER(cls, T, prompt_template, AS_TEXT) \
	ZEND_METHOD(cls, set_stop_tokens) \
	{ \
		HashTable *list; \
		std::vector<std::string> tokens; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_ARRAY_HT(list) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		if (!php_hailort_strings(list, 1, tokens)) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { RETVAL_LONG(self->set_stop_tokens(tokens)); }); \
	} \
	ZEND_METHOD(cls, get_stop_tokens) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { \
			auto tokens = self->get_stop_tokens(); \
			if (php_hailort_has(tokens)) { \
				php_hailort_return_strings(return_value, tokens.value()); \
			} \
		}); \
	}

/* LLM */

MODEL_CREATE(hailort_genai_LLM, LLM, LLMParams, ce_LLMParams, ce_LLM)
MODEL_GENERATORS(hailort_genai_LLM, LLM, ce_LLMGenerator)
MODEL_CONTEXT(hailort_genai_LLM, LLM)

ZEND_METHOD(hailort_genai_LLM, generate)
{
	HashTable *messages, *tools = NULL;
	zend_object *z_params = NULL;
	std::vector<std::string> message_list, tool_list;

	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ARRAY_HT(messages)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT(tools)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(z_params, ce_GeneratorParams)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(LLM, self);

	LLMGeneratorParams *params = z_params != NULL ? php_hailort_native<LLMGeneratorParams>(z_params) : nullptr;
	if (EG(exception) || !php_hailort_strings(messages, 1, message_list) || (tools != NULL && !php_hailort_strings(tools, 2, tool_list))) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] {
		return_made(return_value, ce_Completion, params != nullptr ? self->generate(*params, message_list, tool_list)
			: self->generate(message_list, tool_list), HAILORT_SHARE);
	});
}

/* VLMParams */

ZEND_METHOD(hailort_genai_VLMParams, __construct)
{
	zend_string *hef_path = NULL;
	bool optimize = false;

	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(hef_path)
		Z_PARAM_BOOL(optimize)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_guard([&] {
		php_hailort_from(Z_OBJ_P(ZEND_THIS))->native =
			php_hailort_own(VLMParams(hef_path != NULL ? php_hailort_string(hef_path) : "", optimize), nullptr);
	});
}

SET_STRING(hailort_genai_VLMParams, VLMParams, set_model)
GETTER(hailort_genai_VLMParams, VLMParams, hef, AS_STRING)
GETTER(hailort_genai_VLMParams, VLMParams, optimize_memory_on_device, AS_BOOL)
SET_MEMORY_OPTIMIZATION(hailort_genai_VLMParams, VLMParams)

/* VLMGenerator: a raw prompt or messages, with frames or their embeddings */

NO_CONSTRUCTOR(hailort_genai_VLMGenerator)

#define VLM_GENERATOR_METHOD(method) \
	ZEND_METHOD(hailort_genai_VLMGenerator, method) \
	{ \
		HashTable *messages = NULL, *z_frames, *z_videos = NULL; \
		zend_string *prompt = NULL; \
		std::vector<std::string> message_list; \
		Frames frames; \
		Videos videos; \
		ZEND_PARSE_PARAMETERS_START(2, 3) \
			Z_PARAM_ARRAY_HT_OR_STR(messages, prompt) \
			Z_PARAM_ARRAY_HT(z_frames) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_ARRAY_HT(z_videos) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(VLMGenerator, self); \
		if ((messages != NULL && !php_hailort_strings(messages, 1, message_list)) || !read_frames(z_frames, 2, frames) \
			|| (z_videos != NULL && !read_videos(z_videos, 3, videos))) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { \
			return_made(return_value, ce_Completion, prompt != NULL ? self->method(php_hailort_string(prompt), frames, videos) \
				: self->method(message_list, frames, videos), HAILORT_SHARE); \
		}); \
	}

VLM_GENERATOR_METHOD(generate)
VLM_GENERATOR_METHOD(generate_from_embeddings)

/* VLM */

MODEL_CREATE(hailort_genai_VLM, VLM, VLMParams, ce_VLMParams, ce_VLM)
MODEL_GENERATORS(hailort_genai_VLM, VLM, ce_VLMGenerator)
MODEL_CONTEXT(hailort_genai_VLM, VLM)

#define VLM_METHOD(method) \
	ZEND_METHOD(hailort_genai_VLM, method) \
	{ \
		HashTable *messages, *z_frames, *z_videos = NULL; \
		zend_object *z_params = NULL; \
		std::vector<std::string> message_list; \
		Frames frames; \
		Videos videos; \
		ZEND_PARSE_PARAMETERS_START(2, 4) \
			Z_PARAM_ARRAY_HT(messages) \
			Z_PARAM_ARRAY_HT(z_frames) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_ARRAY_HT(z_videos) \
			Z_PARAM_OBJ_OF_CLASS_OR_NULL(z_params, ce_GeneratorParams) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(VLM, self); \
		LLMGeneratorParams *params = z_params != NULL ? php_hailort_native<LLMGeneratorParams>(z_params) : nullptr; \
		if (EG(exception) || !php_hailort_strings(messages, 1, message_list) || !read_frames(z_frames, 2, frames) \
			|| (z_videos != NULL && !read_videos(z_videos, 3, videos))) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { \
			return_made(return_value, ce_Completion, params != nullptr ? self->method(*params, message_list, frames, videos) \
				: self->method(message_list, frames, videos), HAILORT_SHARE); \
		}); \
	}

VLM_METHOD(generate)
VLM_METHOD(generate_from_embeddings)

GETTER(hailort_genai_VLM, VLM, input_frame_size, AS_LONG)
GETTER(hailort_genai_VLM, VLM, input_frame_format_type, AS_LONG)
GETTER(hailort_genai_VLM, VLM, input_frame_format_order, AS_LONG)

ZEND_METHOD(hailort_genai_VLM, input_frame_shape)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(VLM, self);
	php_hailort_guard([&] { php_hailo_hailo_3d_image_shape_t_to(&self->input_frame_shape(), return_value); });
}

#ifdef HAVE_HAILO_CLOCK_FREQUENCIES
SET_STRING(hailort_genai_LLM, LLM, set_chat_template_kwargs)
GETTER(hailort_genai_LLM, LLM, get_chat_template_kwargs, AS_TEXT)
SET_STRING(hailort_genai_VLM, VLM, set_chat_template_kwargs)
GETTER(hailort_genai_VLM, VLM, get_chat_template_kwargs, AS_TEXT)
#endif

/* Speech2TextParams, Speech2TextGeneratorParams */

ZEND_METHOD(hailort_genai_Speech2TextParams, __construct)
{
	zend_string *hef_path = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(hef_path)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_guard([&] {
		php_hailort_from(Z_OBJ_P(ZEND_THIS))->native =
			php_hailort_own(hef_path != NULL ? Speech2TextParams(php_hailort_string(hef_path)) : Speech2TextParams(), nullptr);
	});
}

SET_STRING(hailort_genai_Speech2TextParams, Speech2TextParams, set_model)
GETTER(hailort_genai_Speech2TextParams, Speech2TextParams, hef, AS_STRING)

ZEND_METHOD(hailort_genai_Speech2TextGeneratorParams, __construct)
{
	zend_long task;
	zend_string *language;
	double repetition_penalty;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(task)
		Z_PARAM_STR(language)
		Z_PARAM_DOUBLE(repetition_penalty)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_guard([&] {
		php_hailort_from(Z_OBJ_P(ZEND_THIS))->native = php_hailort_own(Speech2TextGeneratorParams(
			static_cast<Speech2TextTask>(task), php_hailort_string(language), (float32_t) repetition_penalty), nullptr);
	});
}

SETTER(hailort_genai_Speech2TextGeneratorParams, Speech2TextGeneratorParams, set_task, zend_long, Z_PARAM_LONG, static_cast<Speech2TextTask>)
SET_STRING(hailort_genai_Speech2TextGeneratorParams, Speech2TextGeneratorParams, set_language)
SET_FLOAT(hailort_genai_Speech2TextGeneratorParams, Speech2TextGeneratorParams, set_repetition_penalty)
GETTER(hailort_genai_Speech2TextGeneratorParams, Speech2TextGeneratorParams, task, AS_LONG)
GETTER(hailort_genai_Speech2TextGeneratorParams, Speech2TextGeneratorParams, language, AS_STRING)
GETTER(hailort_genai_Speech2TextGeneratorParams, Speech2TextGeneratorParams, repetition_penalty, AS_DOUBLE)

/* Speech2Text */

MODEL_CREATE(hailort_genai_Speech2Text, Speech2Text, Speech2TextParams, ce_SpeechParams, ce_Speech)

ZEND_METHOD(hailort_genai_Speech2Text, create_generator_params)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(Speech2Text, self);
	php_hailort_guard([&] { return_made(return_value, ce_SpeechGeneratorParams, self->create_generator_params(), nullptr); });
}

static void return_segments(zval *rv, Expected<std::vector<Speech2Text::SegmentInfo>> &&segments)
{
	if (!php_hailort_has(segments)) {
		return;
	}
	array_init(rv);
	for (const Speech2Text::SegmentInfo &segment : segments.value()) {
		zval item;
		object_init_ex(&item, ce_Segment);
		ZVAL_DOUBLE(OBJ_PROP_NUM(Z_OBJ(item), 0), segment.start_sec);
		ZVAL_DOUBLE(OBJ_PROP_NUM(Z_OBJ(item), 1), segment.end_sec);
		ZVAL_STRINGL(OBJ_PROP_NUM(Z_OBJ(item), 2), segment.text.data(), segment.text.size());
		add_next_index_zval(rv, &item);
	}
}

#define SPEECH_METHOD(method, RETURN) \
	ZEND_METHOD(hailort_genai_Speech2Text, method) \
	{ \
		zend_object *z_audio, *z_params = NULL; \
		zend_long ms = 0; \
		bool is_default = true; \
		ZEND_PARSE_PARAMETERS_START(1, 3) \
			Z_PARAM_OBJ_OF_CLASS(z_audio, php_hailort_ce_MemoryView) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_OBJ_OF_CLASS_OR_NULL(z_params, ce_SpeechGeneratorParams) \
			Z_PARAM_LONG_OR_NULL(ms, is_default) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(Speech2Text, self); \
		MemoryView *audio = php_hailort_native<MemoryView>(z_audio); \
		Speech2TextGeneratorParams *params = z_params != NULL ? php_hailort_native<Speech2TextGeneratorParams>(z_params) : nullptr; \
		if (EG(exception)) { \
			RETURN_THROWS(); \
		} \
		php_hailort_guard([&] { \
			milliseconds timeout = is_default ? milliseconds(std::chrono::minutes(10)) : milliseconds(ms); \
			RETURN(return_value, params != nullptr ? self->method(*audio, *params, timeout) : self->method(*audio, timeout)); \
		}); \
	}

SPEECH_METHOD(generate_all_text, return_text)
SPEECH_METHOD(generate_all_segments, return_segments)

ZEND_METHOD(hailort_genai_Speech2Text, tokenize)
{
	zend_string *text;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(Speech2Text, self);
	php_hailort_guard([&] { return_tokens(return_value, self->tokenize(php_hailort_string(text))); });
}

extern "C" void php_hailort_register_genai(int module_number)
{
	register_genai_symbols(module_number);
	ce_Segment = register_class_hailort_genai_Speech2Text_SegmentInfo();
	php_hailort_class(ce_LLMParams = register_class_hailort_genai_LLMParams());
	php_hailort_class(ce_GeneratorParams = register_class_hailort_genai_LLMGeneratorParams());
	php_hailort_class(ce_Completion = register_class_hailort_genai_LLMGeneratorCompletion());
	php_hailort_class(ce_LLMGenerator = register_class_hailort_genai_LLMGenerator());
	php_hailort_class(ce_LLM = register_class_hailort_genai_LLM());
	php_hailort_class(ce_VLMParams = register_class_hailort_genai_VLMParams());
	php_hailort_class(ce_VLMGenerator = register_class_hailort_genai_VLMGenerator());
	php_hailort_class(ce_VLM = register_class_hailort_genai_VLM());
	php_hailort_class(ce_SpeechParams = register_class_hailort_genai_Speech2TextParams());
	php_hailort_class(ce_SpeechGeneratorParams = register_class_hailort_genai_Speech2TextGeneratorParams());
	php_hailort_class(ce_Speech = register_class_hailort_genai_Speech2Text());
}
