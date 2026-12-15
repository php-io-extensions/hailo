/*
 * What the C++ bindings share: the PHP object that holds a HailoRT C++ object, ownership between
 * them, and the translation of Expected<T> and C++ exceptions into hailort\hailort_error.
 */
#ifndef HAILO_NATIVE_HPP
#define HAILO_NATIVE_HPP

#include <chrono>
#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

extern "C" {
#include "types.h"
#include "callbacks.h"
}

#include <hailo/hailort.hpp>

struct php_hailort_object {
	std::shared_ptr<void> native;    /* points at the C++ object itself; empty until it has one */
	zend_object std;
};

static inline php_hailort_object *php_hailort_from(zend_object *obj)
{
	return reinterpret_cast<php_hailort_object *>(reinterpret_cast<char *>(obj) - XtOffsetOf(php_hailort_object, std));
}

extern zend_class_entry *php_hailort_ce_error;

/* MINIT: ce's objects are php_hailort_objects. */
void php_hailort_class(zend_class_entry *ce);

/* Throws hailort_error with status as its code. */
void php_hailort_throw(hailo_status status);

/* A new PHP object of class ce that holds native. */
void php_hailort_wrap(zval *rv, zend_class_entry *ce, std::shared_ptr<void> native);

/*
 * Owns value together with a share of parent. value is declared last, so it is destroyed first:
 * a model never outlives its device, in whatever order PHP frees their objects.
 */
template <typename T>
struct php_hailort_owned {
	std::shared_ptr<void> parent;
	T value;
};

template <typename T>
std::shared_ptr<void> php_hailort_own(T &&value, std::shared_ptr<void> parent)
{
	using V = typename std::decay<T>::type;
	std::shared_ptr<php_hailort_owned<V>> box(new php_hailort_owned<V>{std::move(parent), std::forward<T>(value)});
	return std::shared_ptr<void>(box, &box->value);
}

/* For what HailoRT itself hands out as a shared_ptr: native is the object, not the shared_ptr. */
template <typename T>
std::shared_ptr<void> php_hailort_own_shared(std::shared_ptr<T> value, std::shared_ptr<void> parent)
{
	T *object = value.get();
	std::shared_ptr<php_hailort_owned<std::shared_ptr<T>>> box(
		new php_hailort_owned<std::shared_ptr<T>>{std::move(parent), std::move(value)});
	return std::shared_ptr<void>(box, object);
}

/*
 * The C++ object behind obj. An Error is pending when it has none: an error handler reached the
 * object through a backtrace while its constructor was still reading its arguments.
 */
template <typename T>
T *php_hailort_native(zend_object *obj)
{
	T *native = static_cast<T *>(php_hailort_from(obj)->native.get());
	if (!HAILO_PROBE_OFF("hailort-no-native") && native == nullptr) {
		zend_throw_error(NULL, "%s has no native object", ZSTR_VAL(obj->ce->name)); /* binding:hailort-no-native */
	}
	return native;
}

#define HAILORT_THIS(T, self) \
	T *self = php_hailort_native<T>(Z_OBJ_P(ZEND_THIS)); \
	if (EG(exception)) { \
		RETURN_THROWS(); \
	}

#define HAILORT_SHARE (php_hailort_from(Z_OBJ_P(ZEND_THIS))->native)

/* Runs native code. A C++ exception must not unwind through PHP's frames: it becomes hailort_error. */
template <typename F>
void php_hailort_guard(F &&body)
{
	try {
		body();
	} catch (const hailort::hailort_error &e) {
		php_hailort_throw(e.status());
	} catch (const std::bad_alloc &) {
		php_hailort_throw(HAILO_OUT_OF_HOST_MEMORY);
	} catch (const std::exception &e) {
		zend_throw_exception(php_hailort_ce_error, e.what(), HAILO_INTERNAL_FAILURE);
	}
}

/* Whether expected holds a value; hailort_error is pending when not. */
template <typename T>
bool php_hailort_has(const hailort::Expected<T> &expected)
{
	if (!expected) {
		php_hailort_throw(expected.status());
		return false;
	}
	return true;
}

static inline std::string php_hailort_string(const zend_string *s)
{
	return std::string(ZSTR_VAL(s), ZSTR_LEN(s));
}

static inline void php_hailort_return_string(zval *rv, const std::string &s)
{
	ZVAL_STRINGL(rv, s.data(), s.size());
}

static inline void php_hailort_return_strings(zval *rv, const std::vector<std::string> &list)
{
	array_init_size(rv, (uint32_t) list.size());
	for (const std::string &s : list) {
		add_next_index_stringl(rv, s.data(), s.size());
	}
}

/* A PHP list of strings; false with a TypeError pending when an element is something else. */
bool php_hailort_strings(HashTable *list, uint32_t arg, std::vector<std::string> &out);

/* A MemoryView object for view. parent, when given, keeps the memory alive. */
void php_hailort_return_view(zval *rv, hailort::MemoryView view, std::shared_ptr<void> parent);

extern zend_class_entry *php_hailort_ce_MemoryView;
extern zend_class_entry *php_hailort_ce_Buffer;
extern zend_class_entry *php_hailort_ce_VDevice;

#endif
