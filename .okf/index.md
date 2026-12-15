---
okf_version: "0.2"
---

# ext-hailo

1:1 PHP bindings of HailoRT: the C API of `hailort.h`, and the C++ classes that run models. Generated from 5.5.0, linked against the system HailoRT, 5.3.0 or newer. Version 0.11.0. Linux, macOS. PHP 8.4 NTS + ZTS. Buffers are integer addresses.

# API

* [Bindings](/api/bindings.md) — the C functions, the C++ classes, how values cross, and what is left out.

# Architecture

* [Safety checks](/architecture/checks.md) — the four refusals and the crash each prevents.
* [Ownership and callbacks](/architecture/lifetimes.md) — what keeps what alive, and how a callback reaches the PHP thread.

# Runbooks

* [Build, generate, test](/runbooks/build.md) — the installers, the generator, Pest, the probes, CI.
