---
type: API
title: Bindings
description: What ext-hailo binds of HailoRT, under which names, and how values cross.
resource: SUPPORT.md
tags: [hailo, hailort, api]
status: draft
stale_after: 2027-06-15
generated: { by: claude/opus-5.5, at: 2026-12-15T12:00:00Z }
---

# Bindings

152 C functions and 167 C++ methods. `SUPPORT.md` lists them and `bindings.json` carries the same names.

**C.** Every function of `hailort.h`, under its C name. It returns its `hailo_status` as an `int`, and an out-parameter is by reference. Five clock frequency functions exist from 5.5.0 on (`tools/since-5.5.txt`); built against an older HailoRT they are absent. The structs are classes with the C field names, and `fromPointer()` copies one from an address. The handles are classes with `pointer()` and `fromPointer()`.

**C++.** `hailort\` has `VDevice`, `Hef`, `InferModel`, `ConfiguredInferModel`, its `Bindings`, `AsyncInferJob`, `MemoryView` and `Buffer`. `hailort\genai\` has `LLM`, `VLM` and `Speech2Text` with their parameters and generators. A method that returns `hailo_status` returns it as an `int`. One that returns `Expected<T>` returns the value, or throws `hailort\hailort_error` with the status as its code.

**Which one runs a model.** On a Hailo-10H, `hailo_configure_vdevice()` returns `HAILO_NOT_IMPLEMENTED` and HailoRT logs that `InferModel` is the way in. Models run there through `VDevice::create_infer_model()`.

**Buffers.** An `int` address and a size, or a `MemoryView` of the two. Nothing is copied into PHP. `hailo_allocate_buffer()` returns an address HailoRT owns until `hailo_free_buffer()`.

**A detection model's answer.** With `HAILO_FORMAT_TYPE_FLOAT32`, for each class in turn: a float count, then that many `hailo_bbox_float32_t`, 20 bytes each, with no gap.

**Not bound.** The C++ API the C functions already cover (`Device`, streams, vstreams, network groups), `Session`, and the C++ quantization helpers.
