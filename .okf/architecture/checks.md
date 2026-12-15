---
type: Architecture
title: Safety checks
description: The four calls ext-hailo refuses, and the crash each refusal prevents.
resource: src/runtime.c
tags: [hailo, security]
status: draft
stale_after: 2027-06-15
generated: { by: claude/opus-5.5, at: 2026-12-15T12:00:00Z }
---

# Safety checks

A refusal is the extension declining to make the native call. It is allowed only for memory unsafety, uncatchable process death, or VM corruption, and only with a probe on a real build for that exact call. Everything else passes through: a bad address, a bad size and a status are HailoRT's to answer.

| Site | Refuses | Without it | Probe |
|---|---|---|---|
| `hailo-released-handle` | a released device or model, in the calls that read it unchecked | NULL dereference | `tests/Probes/ReleasedHandleTest.php` |
| `hailo-list-count` | a count past the end of its list | read past the array | `tests/Probes/CountTest.php` |
| `hailo-struct-count` | a struct's count past its C array | read past the array | `tests/Probes/CountTest.php` |
| `hailort-no-native` | a C++ object whose constructor has not finished | NULL dereference | `tests/Probes/NoNativeTest.php` |

HailoRT answers a NULL handle with `HAILO_INVALID_ARGUMENT` nearly everywhere, so a released handle is passed on as NULL. The five parameters it reads without checking are `UNCHECKED` in `tools/generate.php`, and only those refuse.

The other sites in `bindings.json` are not refusals. They reject a PHP value that has no C form (`marshal`), or turn a C++ error into `hailort_error` (`translate`).

`./configure --enable-hailo-probes` defines `HAILO_PROBES`, and `PHP_HAILO_PROBE_OFF=<id>` turns that one site off. A release build has no switch.
