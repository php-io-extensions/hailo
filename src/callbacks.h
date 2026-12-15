/* What src/infer.cpp uses of the callback queue (src/callbacks.c). */
#ifndef HAILO_CALLBACKS_H
#define HAILO_CALLBACKS_H

#include "runtime.h"

/* Keeps callable for one run; with_fps when it also takes the frame rate. Returns the run's number. */
uintptr_t php_hailo_infer_begin(zval *callable, bool with_fps);

/* The run did not start: its callable goes. */
void php_hailo_infer_cancel(uintptr_t number);

/* Any thread: the run ended. */
void php_hailo_infer_done(uintptr_t number, hailo_status status, uint32_t fps);

/* src/infer.cpp: a hailort\AsyncInferCompletionInfo. */
void php_hailort_completion(zval *rv, hailo_status status);

/* MINIT: the C++ API's classes (src/infer.cpp, src/genai.cpp). */
void php_hailort_register(void);
void php_hailort_register_genai(int module_number);

#endif
