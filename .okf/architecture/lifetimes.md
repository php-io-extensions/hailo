---
type: Architecture
title: Ownership and callbacks
description: What keeps a native object alive, and how HailoRT's callbacks reach the PHP thread.
resource: src/native.hpp
tags: [hailo, lifetimes, threads]
status: draft
stale_after: 2027-06-15
generated: { by: claude/opus-5.5, at: 2026-12-15T12:00:00Z }
---

# Ownership and callbacks

**C++ objects.** A PHP object owns its C++ object together with a share of the one it came from (`php_hailort_owned`). The value is destroyed before the parent, so a configured model never outlives its model or device, in whatever order PHP frees them. Dropping an `AsyncInferJob` waits for the run, unless `detach()` was called.

**C handles.** HailoRT destroys them in its release functions, not PHP's garbage collector. Releasing one zeroes its PHP object, and the objects of everything it owned: after `hailo_release_vdevice()`, the devices it listed read `0` from `pointer()`.

**Buffers.** The caller's. One stays valid until the run that uses it is over, which for an asynchronous run is when its job is done.

**Callbacks.** HailoRT calls back on its own threads. The call is copied and posted to the queue of the PHP thread that registered it, and the callable runs there at the next interrupt point. A HailoRT thread never touches a zval. A callable does not run while an exception is pending; it waits for the next interrupt point.

**C++ exceptions.** Native C++ runs inside `php_hailort_guard()`, which turns an exception into `hailort_error`. None unwinds through PHP's frames.
