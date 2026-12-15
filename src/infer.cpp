/*
 * HailoRT's C++ inference API: VDevice, Hef, InferModel, ConfiguredInferModel and what they hand out.
 * Each PHP object holds its C++ object and a share of the one that made it (src/native.hpp).
 */
#include "native.hpp"
#include "ext/spl/spl_exceptions.h"

extern "C" {
#include "../stubs/infer_arginfo.h"
}

#include <functional>
#include <map>
#include <new>

using namespace hailort;
using std::chrono::milliseconds;
using BindStream = ConfiguredInferModel::Bindings::InferStream;
using Bindings = ConfiguredInferModel::Bindings;

zend_class_entry *php_hailort_ce_error;
zend_class_entry *php_hailort_ce_MemoryView;
zend_class_entry *php_hailort_ce_Buffer;
zend_class_entry *php_hailort_ce_VDevice;
static zend_class_entry *ce_Hef, *ce_InferModel, *ce_InferStream, *ce_Configured, *ce_Bindings, *ce_BindStream,
	*ce_Job, *ce_Completion;

static zend_object_handlers object_handlers, bindings_handlers;

static zend_object *object_create(zend_class_entry *ce)
{
	php_hailort_object *intern = static_cast<php_hailort_object *>(zend_object_alloc(sizeof(php_hailort_object), ce));

	new (&intern->native) std::shared_ptr<void>();
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = ce->default_object_handlers;
	return &intern->std;
}

static void object_free(zend_object *obj)
{
	php_hailort_from(obj)->native.~shared_ptr();
	zend_object_std_dtor(obj);
}

void php_hailort_class(zend_class_entry *ce)
{
	ce->create_object = object_create;
	ce->default_object_handlers = &object_handlers;
}

void php_hailort_throw(hailo_status status)
{
	zend_throw_exception(php_hailort_ce_error, hailo_get_status_message(status), status); /* binding:hailort-error */
}

void php_hailort_wrap(zval *rv, zend_class_entry *ce, std::shared_ptr<void> native)
{
	object_init_ex(rv, ce);
	php_hailort_from(Z_OBJ_P(rv))->native = std::move(native);
}

bool php_hailort_strings(HashTable *list, uint32_t arg, std::vector<std::string> &out)
{
	zval *element;

	ZEND_HASH_FOREACH_VAL(list, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_STRING) {
			zend_argument_type_error(arg, "must be a list of strings, %s given", zend_zval_value_name(element)); /* binding:hailort-list-type */
			return false;
		}
		out.push_back(php_hailort_string(Z_STR_P(element)));
	} ZEND_HASH_FOREACH_END();
	return true;
}

void php_hailort_return_view(zval *rv, MemoryView view, std::shared_ptr<void> parent)
{
	php_hailort_wrap(rv, php_hailort_ce_MemoryView, php_hailort_own(MemoryView(view), std::move(parent)));
}

extern "C" void php_hailort_completion(zval *rv, hailo_status status)
{
	object_init_ex(rv, ce_Completion);
	ZVAL_LONG(OBJ_PROP_NUM(Z_OBJ_P(rv), 0), status);
}

/* An object of class ce, or an array. False with a TypeError pending for anything else. */
static bool object_or_array(zval *zv, uint32_t arg, zend_class_entry *ce, zend_object **object, HashTable **array)
{
	if (Z_TYPE_P(zv) == IS_ARRAY) {
		*array = Z_ARRVAL_P(zv);
		return true;
	}
	if (Z_TYPE_P(zv) == IS_OBJECT && Z_OBJCE_P(zv) == ce) {
		*object = Z_OBJ_P(zv);
		return true;
	}
	zend_argument_type_error(arg, "must be of type %s|array, %s given", ZSTR_VAL(ce->name), zend_zval_value_name(zv)); /* binding:hailort-object-or-array */
	return false;
}

/* MemoryView, Buffer */

ZEND_METHOD(hailort_MemoryView, __construct)
{
	zend_long data, size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(data)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_from(Z_OBJ_P(ZEND_THIS))->native =
		php_hailort_own(MemoryView(reinterpret_cast<void *>(static_cast<uintptr_t>(data)), static_cast<size_t>(size)), nullptr);
}

ZEND_METHOD(hailort_MemoryView, data)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(MemoryView, self);
	RETURN_LONG((zend_long) reinterpret_cast<uintptr_t>(self->data()));
}

ZEND_METHOD(hailort_MemoryView, size)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(MemoryView, self);
	RETURN_LONG((zend_long) self->size());
}

ZEND_METHOD(hailort_Buffer, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

ZEND_METHOD(hailort_Buffer, data)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(Buffer, self);
	RETURN_LONG((zend_long) reinterpret_cast<uintptr_t>(self->data()));
}

ZEND_METHOD(hailort_Buffer, size)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(Buffer, self);
	RETURN_LONG((zend_long) self->size());
}

/* Hef */

ZEND_METHOD(hailort_Hef, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

ZEND_METHOD(hailort_Hef, create)
{
	zend_object *view = NULL;
	zend_string *path = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS_OR_STR(view, php_hailort_ce_MemoryView, path)
	ZEND_PARSE_PARAMETERS_END();

	MemoryView *memory = view != NULL ? php_hailort_native<MemoryView>(view) : nullptr;
	if (view != NULL && memory == nullptr) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] {
		auto hef = memory != nullptr ? Hef::create(*memory) : Hef::create(php_hailort_string(path));
		if (php_hailort_has(hef)) {
			php_hailort_wrap(return_value, ce_Hef, php_hailort_own(hef.release(), nullptr));
		}
	});
}

ZEND_METHOD(hailort_Hef, hash)
{
	zend_string *path;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();

	php_hailort_guard([&] {
		auto hash = Hef::hash(php_hailort_string(path));
		if (php_hailort_has(hash)) {
			php_hailort_return_string(return_value, hash.value());
		}
	});
}

ZEND_METHOD(hailort_Hef, get_description)
{
	bool stream_infos, vstream_infos;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_BOOL(stream_infos)
		Z_PARAM_BOOL(vstream_infos)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(Hef, self);

	php_hailort_guard([&] {
		auto description = self->get_description(stream_infos, vstream_infos);
		if (php_hailort_has(description)) {
			php_hailort_return_string(return_value, description.value());
		}
	});
}

ZEND_METHOD(hailort_Hef, get_network_groups_names)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(Hef, self);
	php_hailort_guard([&] { php_hailort_return_strings(return_value, self->get_network_groups_names()); });
}

ZEND_METHOD(hailort_Hef, get_compatible_device_archs)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(Hef, self);
	php_hailort_guard([&] {
		auto archs = self->get_compatible_device_archs();
		if (php_hailort_has(archs)) {
			array_init(return_value);
			for (hailo_device_architecture_t arch : archs.value()) {
				add_next_index_long(return_value, arch);
			}
		}
	});
}

ZEND_METHOD(hailort_Hef, get_external_resource_names)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(Hef, self);
	php_hailort_guard([&] { php_hailort_return_strings(return_value, self->get_external_resource_names()); });
}

ZEND_METHOD(hailort_Hef, get_external_resources)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(Hef, self);

	php_hailort_guard([&] {
		auto view = self->get_external_resources(php_hailort_string(name));
		if (php_hailort_has(view)) {
			php_hailort_return_view(return_value, view.value(), HAILORT_SHARE);
		}
	});
}

ZEND_METHOD(hailort_Hef, set_memory_footprint_optimization)
{
	bool should_optimize;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(should_optimize)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(Hef, self);
	php_hailort_guard([&] { self->set_memory_footprint_optimization(should_optimize); });
}

ZEND_METHOD(hailort_Hef, get_computational_ops)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(Hef, self);

	php_hailort_guard([&] {
		auto ops = self->get_computational_ops(php_hailort_string(name));
		if (php_hailort_has(ops)) {
			RETVAL_LONG((zend_long) ops.value());
		}
	});
}

/* VDevice */

ZEND_METHOD(hailort_VDevice, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

/* VDevice keeps the pointers of the params it was made with and reads them later. */
struct vdevice_memory {
	std::string group_id;
	std::vector<hailo_device_id_t> device_ids;
};

ZEND_METHOD(hailort_VDevice, create)
{
	zval *argument = NULL;
	HashTable *ids = NULL;
	zend_object *z_params = NULL;
	std::vector<std::string> device_ids;
	hailo_vdevice_params_t params = {};

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(argument)
	ZEND_PARSE_PARAMETERS_END();

	if (argument != NULL && !object_or_array(argument, 1, php_hailo_ce_hailo_vdevice_params_t, &z_params, &ids)) {
		RETURN_THROWS();
	}
	if (ids != NULL && !php_hailort_strings(ids, 1, device_ids)) {
		RETURN_THROWS();
	}
	bool read = z_params == NULL || php_hailo_hailo_vdevice_params_t_from(z_params, &params);
	if (read) {
		php_hailort_guard([&] {
			auto memory = std::make_shared<vdevice_memory>();
			if (z_params != NULL) {
				if (params.group_id != nullptr) {
					memory->group_id = params.group_id;
				}
				if (params.device_ids != nullptr) {
					memory->device_ids.assign(params.device_ids, params.device_ids + params.device_count);
				}
			}
			hailo_vdevice_params_t kept = params;
			kept.group_id = params.group_id != nullptr ? memory->group_id.c_str() : nullptr;
			kept.device_ids = params.device_ids != nullptr ? memory->device_ids.data() : nullptr;

			auto vdevice = z_params != NULL ? VDevice::create_shared(kept)
				: ids != NULL ? VDevice::create_shared(device_ids) : VDevice::create_shared();
			if (php_hailort_has(vdevice)) {
				php_hailort_wrap(return_value, php_hailort_ce_VDevice, php_hailort_own_shared(vdevice.release(), memory));
			}
		});
	}
	if (params.device_ids != NULL) {
		efree(params.device_ids);
	}
}

ZEND_METHOD(hailort_VDevice, create_infer_model)
{
	zval *z_hef;
	zend_string *name = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(z_hef)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(VDevice, self);

	zend_class_entry *ce = Z_TYPE_P(z_hef) == IS_OBJECT ? Z_OBJCE_P(z_hef) : NULL;
	if (ce != ce_Hef && ce != php_hailort_ce_MemoryView && Z_TYPE_P(z_hef) != IS_STRING) {
		zend_argument_type_error(1, "must be of type hailort\\MemoryView|hailort\\Hef|string, %s given", zend_zval_value_name(z_hef)); /* binding:hailort-hef-type */
		RETURN_THROWS();
	}
	Hef *hef = ce == ce_Hef ? php_hailort_native<Hef>(Z_OBJ_P(z_hef)) : nullptr;
	MemoryView *view = ce == php_hailort_ce_MemoryView ? php_hailort_native<MemoryView>(Z_OBJ_P(z_hef)) : nullptr;
	if (EG(exception)) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] {
		std::string network = name != NULL ? php_hailort_string(name) : std::string();
		auto model = hef != nullptr ? self->create_infer_model(Hef(*hef), network)
			: view != nullptr ? self->create_infer_model(*view, network)
			: self->create_infer_model(php_hailort_string(Z_STR_P(z_hef)), network);
		if (php_hailort_has(model)) {
			php_hailort_wrap(return_value, ce_InferModel, php_hailort_own_shared(model.release(), HAILORT_SHARE));
		}
	});
}

ZEND_METHOD(hailort_VDevice, get_physical_devices_ids)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(VDevice, self);
	php_hailort_guard([&] {
		auto ids = self->get_physical_devices_ids();
		if (php_hailort_has(ids)) {
			php_hailort_return_strings(return_value, ids.value());
		}
	});
}

ZEND_METHOD(hailort_VDevice, get_default_streams_interface)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(VDevice, self);
	php_hailort_guard([&] {
		auto stream_interface = self->get_default_streams_interface();
		if (php_hailort_has(stream_interface)) {
			RETVAL_LONG(stream_interface.value());
		}
	});
}

#define VDEVICE_DMA(method, cast) \
	ZEND_METHOD(hailort_VDevice, method) \
	{ \
		zend_long target, size, direction; \
		ZEND_PARSE_PARAMETERS_START(3, 3) \
			Z_PARAM_LONG(target) \
			Z_PARAM_LONG(size) \
			Z_PARAM_LONG(direction) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(VDevice, self); \
		php_hailort_guard([&] { \
			RETVAL_LONG(self->method(cast(target), static_cast<size_t>(size), static_cast<hailo_dma_buffer_direction_t>(direction))); \
		}); \
	}

static void *address_of(zend_long address)
{
	return reinterpret_cast<void *>(static_cast<uintptr_t>(address));
}

VDEVICE_DMA(dma_map, address_of)
VDEVICE_DMA(dma_unmap, address_of)
VDEVICE_DMA(dma_map_dmabuf, static_cast<int>)
VDEVICE_DMA(dma_unmap_dmabuf, static_cast<int>)

/* A method without arguments that returns hailo_status. */
#define STATUS_METHOD(cls, T, method) \
	ZEND_METHOD(cls, method) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { RETVAL_LONG(self->method()); }); \
	}

STATUS_METHOD(hailort_VDevice, VDevice, before_fork)
STATUS_METHOD(hailort_VDevice, VDevice, after_fork_in_parent)
STATUS_METHOD(hailort_VDevice, VDevice, after_fork_in_child)

/* A method with one integer argument: nothing returned, or hailo_status. */
#define SET_INT(cls, T, method, type) \
	ZEND_METHOD(cls, method) \
	{ \
		zend_long value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_LONG(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { self->method(static_cast<type>(value)); }); \
	}

#define STATUS_INT(cls, T, method, type) \
	ZEND_METHOD(cls, method) \
	{ \
		zend_long value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_LONG(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { RETVAL_LONG(self->method(type(value))); }); \
	}

/* InferModel */

ZEND_METHOD(hailort_InferModel, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

ZEND_METHOD(hailort_InferModel, hef)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel, self);
	php_hailort_guard([&] { php_hailort_wrap(return_value, ce_Hef, php_hailort_own(Hef(self->hef()), HAILORT_SHARE)); });
}

SET_INT(hailort_InferModel, InferModel, set_batch_size, uint16_t)
SET_INT(hailort_InferModel, InferModel, set_power_mode, hailo_power_mode_t)
SET_INT(hailort_InferModel, InferModel, set_hw_latency_measurement_flags, hailo_latency_measurement_flags_t)

ZEND_METHOD(hailort_InferModel, set_enable_kv_cache)
{
	bool enable;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enable)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(InferModel, self);
	php_hailort_guard([&] { self->set_enable_kv_cache(enable); });
}

ZEND_METHOD(hailort_InferModel, configure)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel, self);
	php_hailort_guard([&] {
		auto configured = self->configure();
		if (php_hailort_has(configured)) {
			php_hailort_wrap(return_value, ce_Configured, php_hailort_own(configured.release(), HAILORT_SHARE));
		}
	});
}

/* input() and output(), on a model and on bindings. */
#define STREAM_METHOD(cls, T, method, stream_ce) \
	ZEND_METHOD(cls, method) \
	{ \
		zend_string *name = NULL; \
		ZEND_PARSE_PARAMETERS_START(0, 1) \
			Z_PARAM_OPTIONAL \
			Z_PARAM_STR_OR_NULL(name) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(T, self); \
		php_hailort_guard([&] { \
			auto stream = name != NULL ? self->method(php_hailort_string(name)) : self->method(); \
			if (php_hailort_has(stream)) { \
				php_hailort_wrap(return_value, stream_ce, php_hailort_own(stream.release(), HAILORT_SHARE)); \
			} \
		}); \
	}

#define STREAMS_METHOD(method) \
	ZEND_METHOD(hailort_InferModel, method) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(InferModel, self); \
		php_hailort_guard([&] { \
			array_init(return_value); \
			for (const InferModel::InferStream &stream : self->method()) { \
				zval item; \
				php_hailort_wrap(&item, ce_InferStream, php_hailort_own(InferModel::InferStream(stream), HAILORT_SHARE)); \
				add_next_index_zval(return_value, &item); \
			} \
		}); \
	}

#define NAMES_METHOD(method) \
	ZEND_METHOD(hailort_InferModel, method) \
	{ \
		ZEND_PARSE_PARAMETERS_NONE(); \
		HAILORT_THIS(InferModel, self); \
		php_hailort_guard([&] { php_hailort_return_strings(return_value, self->method()); }); \
	}

STREAM_METHOD(hailort_InferModel, InferModel, input, ce_InferStream)
STREAM_METHOD(hailort_InferModel, InferModel, output, ce_InferStream)
STREAMS_METHOD(inputs)
STREAMS_METHOD(outputs)
NAMES_METHOD(get_input_names)
NAMES_METHOD(get_output_names)

/* InferModel\InferStream */

ZEND_METHOD(hailort_InferModel_InferStream, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

ZEND_METHOD(hailort_InferModel_InferStream, name)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] { php_hailort_return_string(return_value, self->name()); });
}

ZEND_METHOD(hailort_InferModel_InferStream, shape)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] {
		hailo_3d_image_shape_t shape = self->shape();
		php_hailo_hailo_3d_image_shape_t_to(&shape, return_value);
	});
}

ZEND_METHOD(hailort_InferModel_InferStream, format)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] {
		hailo_format_t format = self->format();
		php_hailo_hailo_format_t_to(&format, return_value);
	});
}

ZEND_METHOD(hailort_InferModel_InferStream, get_frame_size)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] { RETVAL_LONG((zend_long) self->get_frame_size()); });
}

ZEND_METHOD(hailort_InferModel_InferStream, get_nms_shape)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] {
		auto shape = self->get_nms_shape();
		if (php_hailort_has(shape)) {
			php_hailo_hailo_nms_shape_t_to(&shape.value(), return_value);
		}
	});
}

ZEND_METHOD(hailort_InferModel_InferStream, get_quant_infos)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] {
		array_init(return_value);
		for (const hailo_quant_info_t &info : self->get_quant_infos()) {
			zval item;
			php_hailo_hailo_quant_info_t_to(&info, &item);
			add_next_index_zval(return_value, &item);
		}
	});
}

ZEND_METHOD(hailort_InferModel_InferStream, is_nms)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(InferModel::InferStream, self);
	php_hailort_guard([&] { RETVAL_BOOL(self->is_nms()); });
}

#define SET_FLOAT(method) \
	ZEND_METHOD(hailort_InferModel_InferStream, method) \
	{ \
		double value; \
		ZEND_PARSE_PARAMETERS_START(1, 1) \
			Z_PARAM_DOUBLE(value) \
		ZEND_PARSE_PARAMETERS_END(); \
		HAILORT_THIS(InferModel::InferStream, self); \
		php_hailort_guard([&] { self->method(static_cast<float32_t>(value)); }); \
	}

SET_INT(hailort_InferModel_InferStream, InferModel::InferStream, set_format_type, hailo_format_type_t)
SET_INT(hailort_InferModel_InferStream, InferModel::InferStream, set_format_order, hailo_format_order_t)
SET_FLOAT(set_nms_score_threshold)
SET_FLOAT(set_nms_iou_threshold)
SET_INT(hailort_InferModel_InferStream, InferModel::InferStream, set_nms_max_proposals_per_class, uint32_t)
SET_INT(hailort_InferModel_InferStream, InferModel::InferStream, set_nms_max_proposals_total, uint32_t)
SET_INT(hailort_InferModel_InferStream, InferModel::InferStream, set_nms_max_accumulated_mask_size, uint32_t)

ZEND_METHOD(hailort_InferModel_InferStream, set_nms_classes_filter_mask)
{
	HashTable *list;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(list)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(InferModel::InferStream, self);

	php_hailort_guard([&] {
		std::vector<bool> mask;
		zval *element;
		ZEND_HASH_FOREACH_VAL(list, element) {
			mask.push_back(zend_is_true(element));
		} ZEND_HASH_FOREACH_END();
		self->set_nms_classes_filter_mask(mask);
	});
}

/* ConfiguredInferModel */

ZEND_METHOD(hailort_ConfiguredInferModel, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

ZEND_METHOD(hailort_ConfiguredInferModel, create_bindings)
{
	HashTable *list = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT_OR_NULL(list)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(ConfiguredInferModel, self);

	std::map<std::string, MemoryView> buffers;
	if (list != NULL) {
		zend_string *name;
		zval *element;
		ZEND_HASH_FOREACH_STR_KEY_VAL(list, name, element) {
			ZVAL_DEREF(element);
			if (name == NULL || Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != php_hailort_ce_MemoryView) {
				zend_argument_type_error(1, "must be an array of hailort\\MemoryView by stream name"); /* binding:hailort-buffers-type */
				RETURN_THROWS();
			}
			MemoryView *view = php_hailort_native<MemoryView>(Z_OBJ_P(element));
			if (view == nullptr) {
				RETURN_THROWS();
			}
			buffers.emplace(php_hailort_string(name), *view);
		} ZEND_HASH_FOREACH_END();
	}
	php_hailort_guard([&] {
		auto bindings = list != NULL ? self->create_bindings(buffers) : self->create_bindings();
		if (php_hailort_has(bindings)) {
			php_hailort_wrap(return_value, ce_Bindings, php_hailort_own(bindings.release(), HAILORT_SHARE));
		}
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel, wait_for_async_ready)
{
	zend_long timeout, frames_count = 1;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_LONG(timeout)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(frames_count)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(ConfiguredInferModel, self);
	php_hailort_guard([&] { RETVAL_LONG(self->wait_for_async_ready(milliseconds(timeout), static_cast<uint32_t>(frames_count))); });
}

STATUS_METHOD(hailort_ConfiguredInferModel, ConfiguredInferModel, activate)
STATUS_METHOD(hailort_ConfiguredInferModel, ConfiguredInferModel, deactivate)
STATUS_METHOD(hailort_ConfiguredInferModel, ConfiguredInferModel, shutdown)
STATUS_INT(hailort_ConfiguredInferModel, ConfiguredInferModel, set_scheduler_timeout, milliseconds)
STATUS_INT(hailort_ConfiguredInferModel, ConfiguredInferModel, set_scheduler_threshold, static_cast<uint32_t>)
STATUS_INT(hailort_ConfiguredInferModel, ConfiguredInferModel, set_scheduler_priority, static_cast<uint8_t>)
STATUS_INT(hailort_ConfiguredInferModel, ConfiguredInferModel, update_cache_offset, static_cast<int32_t>)
STATUS_INT(hailort_ConfiguredInferModel, ConfiguredInferModel, init_cache, static_cast<uint32_t>)

ZEND_METHOD(hailort_ConfiguredInferModel, run)
{
	zend_object *z_bindings;
	zend_long timeout;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(z_bindings, ce_Bindings)
		Z_PARAM_LONG(timeout)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(ConfiguredInferModel, self);

	Bindings *bindings = php_hailort_native<Bindings>(z_bindings);
	if (bindings == nullptr) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] { RETVAL_LONG(self->run(*bindings, milliseconds(timeout))); });
}

/* Runs start with the callable's number, and wraps the job it returns. */
static void run_job(zval *return_value, zval *callable, bool with_fps, std::shared_ptr<void> parent,
	const std::function<Expected<AsyncInferJob>(uintptr_t)> &start)
{
	uintptr_t number = callable != NULL ? php_hailo_infer_begin(callable, with_fps) : 0;
	bool started = false;

	php_hailort_guard([&] {
		auto job = start(number);
		if (php_hailort_has(job)) {
			started = true;
			php_hailort_wrap(return_value, ce_Job, php_hailort_own(job.release(), std::move(parent)));
		}
	});
	if (!started && number != 0) {
		php_hailo_infer_cancel(number);
	}
}

ZEND_METHOD(hailort_ConfiguredInferModel, run_async)
{
	zval *argument;
	zend_object *one = NULL;
	HashTable *list = NULL;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	std::vector<Bindings> all;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(argument)
		Z_PARAM_OPTIONAL
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(ConfiguredInferModel, self);

	if (!object_or_array(argument, 1, ce_Bindings, &one, &list)) {
		RETURN_THROWS();
	}
	Bindings *bindings = one != NULL ? php_hailort_native<Bindings>(one) : nullptr;
	if (one != NULL && bindings == nullptr) {
		RETURN_THROWS();
	}
	if (list != NULL) {
		zval *element;
		ZEND_HASH_FOREACH_VAL(list, element) {
			ZVAL_DEREF(element);
			if (Z_TYPE_P(element) != IS_OBJECT || Z_OBJCE_P(element) != ce_Bindings) {
				zend_argument_type_error(1, "must be a list of %s, %s given", ZSTR_VAL(ce_Bindings->name), zend_zval_value_name(element)); /* binding:hailort-bindings-type */
				RETURN_THROWS();
			}
			Bindings *item = php_hailort_native<Bindings>(Z_OBJ_P(element));
			if (item == nullptr) {
				RETURN_THROWS();
			}
			all.push_back(*item);
		} ZEND_HASH_FOREACH_END();
	}

	run_job(return_value, ZEND_FCI_INITIALIZED(fci) ? &fci.function_name : NULL, false, HAILORT_SHARE, [&](uintptr_t number) {
		std::function<void(const AsyncInferCompletionInfo &)> done = ASYNC_INFER_EMPTY_CALLBACK;
		if (number != 0) {
			done = [number](const AsyncInferCompletionInfo &info) { php_hailo_infer_done(number, info.status, 0); };
		}
		return bindings != nullptr ? self->run_async(*bindings, done) : self->run_async(all, done);
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel, run_async_for_duration)
{
	zend_object *z_bindings;
	zend_long duration_ms, sleep_ms;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJ_OF_CLASS(z_bindings, ce_Bindings)
		Z_PARAM_LONG(duration_ms)
		Z_PARAM_LONG(sleep_ms)
		Z_PARAM_FUNC(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(ConfiguredInferModel, self);

	Bindings *bindings = php_hailort_native<Bindings>(z_bindings);
	if (bindings == nullptr) {
		RETURN_THROWS();
	}
	run_job(return_value, &fci.function_name, true, HAILORT_SHARE, [&](uintptr_t number) {
		return self->run_async_for_duration(*bindings, static_cast<uint32_t>(duration_ms), static_cast<uint32_t>(sleep_ms),
			[number](const AsyncInferCompletionInfo &info, uint32_t fps) { php_hailo_infer_done(number, info.status, fps); });
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel, get_hw_latency_measurement)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(ConfiguredInferModel, self);
	php_hailort_guard([&] {
		auto latency = self->get_hw_latency_measurement();
		if (php_hailort_has(latency)) {
			RETVAL_LONG((zend_long) latency->avg_hw_latency.count());
		}
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel, get_async_queue_size)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(ConfiguredInferModel, self);
	php_hailort_guard([&] {
		auto size = self->get_async_queue_size();
		if (php_hailort_has(size)) {
			RETVAL_LONG((zend_long) size.value());
		}
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel, get_cache_buffers)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(ConfiguredInferModel, self);
	php_hailort_guard([&] {
		auto buffers = self->get_cache_buffers();
		if (!php_hailort_has(buffers)) {
			return;
		}
		array_init(return_value);
		for (const auto &entry : buffers.value()) {
			zval item;
			php_hailort_wrap(&item, php_hailort_ce_Buffer, php_hailort_own_shared(entry.second, HAILORT_SHARE));
			add_index_zval(return_value, entry.first, &item);
		}
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel, update_cache_buffer)
{
	zend_long cache_id;
	zend_object *z_view;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(cache_id)
		Z_PARAM_OBJ_OF_CLASS(z_view, php_hailort_ce_MemoryView)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(ConfiguredInferModel, self);

	MemoryView *view = php_hailort_native<MemoryView>(z_view);
	if (view == nullptr) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] { RETVAL_LONG(self->update_cache_buffer(static_cast<uint32_t>(cache_id), *view)); });
}

/* Bindings */

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

STREAM_METHOD(hailort_ConfiguredInferModel_Bindings, Bindings, input, ce_BindStream)
STREAM_METHOD(hailort_ConfiguredInferModel_Bindings, Bindings, output, ce_BindStream)

static zend_object *bindings_clone(zend_object *from)
{
	zend_object *copy = object_create(from->ce);
	std::shared_ptr<void> native = php_hailort_from(from)->native;

	if (native) {
		/* The copy keeps the original's owner alive by keeping the original. */
		php_hailort_guard([&] {
			php_hailort_from(copy)->native = php_hailort_own(Bindings(*static_cast<Bindings *>(native.get())), native);
		});
	}
	return copy;
}

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, set_buffer)
{
	zend_object *z_view;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(z_view, php_hailort_ce_MemoryView)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(BindStream, self);

	MemoryView *view = php_hailort_native<MemoryView>(z_view);
	if (view == nullptr) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] { RETVAL_LONG(self->set_buffer(*view)); });
}

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, get_buffer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(BindStream, self);
	php_hailort_guard([&] {
		auto view = self->get_buffer();
		if (php_hailort_has(view)) {
			php_hailort_return_view(return_value, view.value(), nullptr);
		}
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, set_pix_buffer)
{
	zend_object *z_buffer;
	hailo_pix_buffer_t buffer = {};

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(z_buffer, php_hailo_ce_hailo_pix_buffer_t)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(BindStream, self);

	if (!php_hailo_hailo_pix_buffer_t_from(z_buffer, &buffer)) {
		RETURN_THROWS();
	}
	php_hailort_guard([&] { RETVAL_LONG(self->set_pix_buffer(buffer)); });
}

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, get_pix_buffer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(BindStream, self);
	php_hailort_guard([&] {
		auto buffer = self->get_pix_buffer();
		if (php_hailort_has(buffer)) {
			php_hailo_hailo_pix_buffer_t_to(&buffer.value(), return_value);
		}
	});
}

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, set_dma_buffer)
{
	zend_object *z_buffer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(z_buffer, php_hailo_ce_hailo_dma_buffer_t)
	ZEND_PARSE_PARAMETERS_END();
	HAILORT_THIS(BindStream, self);

	hailo_dma_buffer_t buffer = {};
	buffer.fd = static_cast<int>(php_hailo_prop_long(z_buffer, 0));
	buffer.size = static_cast<size_t>(php_hailo_prop_long(z_buffer, 1));
	php_hailort_guard([&] { RETVAL_LONG(self->set_dma_buffer(buffer)); });
}

ZEND_METHOD(hailort_ConfiguredInferModel_Bindings_InferStream, get_dma_buffer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(BindStream, self);
	php_hailort_guard([&] {
		auto buffer = self->get_dma_buffer();
		if (php_hailort_has(buffer)) {
			php_hailo_hailo_dma_buffer_t_to(&buffer.value(), return_value);
		}
	});
}

/* AsyncInferJob */

ZEND_METHOD(hailort_AsyncInferJob, __construct) { ZEND_PARSE_PARAMETERS_NONE(); }

STATUS_INT(hailort_AsyncInferJob, AsyncInferJob, wait, milliseconds)

ZEND_METHOD(hailort_AsyncInferJob, detach)
{
	ZEND_PARSE_PARAMETERS_NONE();
	HAILORT_THIS(AsyncInferJob, self);
	php_hailort_guard([&] { self->detach(); });
}

extern "C" void php_hailort_register(void)
{
	memcpy(&object_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	object_handlers.offset = XtOffsetOf(php_hailort_object, std);
	object_handlers.free_obj = object_free;
	object_handlers.clone_obj = NULL;
	memcpy(&bindings_handlers, &object_handlers, sizeof(zend_object_handlers));
	bindings_handlers.clone_obj = bindings_clone;

	php_hailort_ce_error = register_class_hailort_hailort_error(spl_ce_RuntimeException);
	ce_Completion = register_class_hailort_AsyncInferCompletionInfo();
	php_hailort_class(php_hailort_ce_MemoryView = register_class_hailort_MemoryView());
	php_hailort_class(php_hailort_ce_Buffer = register_class_hailort_Buffer());
	php_hailort_class(php_hailort_ce_VDevice = register_class_hailort_VDevice());
	php_hailort_class(ce_Hef = register_class_hailort_Hef());
	php_hailort_class(ce_InferModel = register_class_hailort_InferModel());
	php_hailort_class(ce_InferStream = register_class_hailort_InferModel_InferStream());
	php_hailort_class(ce_Configured = register_class_hailort_ConfiguredInferModel());
	php_hailort_class(ce_Bindings = register_class_hailort_ConfiguredInferModel_Bindings());
	ce_Bindings->default_object_handlers = &bindings_handlers;
	php_hailort_class(ce_BindStream = register_class_hailort_ConfiguredInferModel_Bindings_InferStream());
	php_hailort_class(ce_Job = register_class_hailort_AsyncInferJob());
}
