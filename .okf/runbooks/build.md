---
type: Runbook
title: Build, generate, test
description: Building ext-hailo on Linux and macOS, regenerating the C side, and running Pest with and without a chip.
resource: install-debian-trixie.sh
tags: [hailo, build]
status: draft
stale_after: 2027-06-15
generated: { by: claude/opus-5.5, at: 2026-12-15T12:00:00Z }
---

# Build, generate, test

1. Debian/Pi: `./install-debian-trixie.sh`. It links the HailoRT under `/usr/local` or `/usr`. When there is none it builds `HAILORT_TAG` (v5.5.0) from Hailo's source into `/usr/local`. The library has to match the machine's Hailo driver and firmware.
2. macOS, Apple Silicon: `./install-macos.sh`. Hailo publishes no macOS HailoRT, so it builds the community 5.3.0 port at commit `13c3dbb98b243558c4b501235ed4d600ff88d9d5`, with USB, when the prefix has none. The prefix is `/usr/local` when that directory is writable, otherwise `$HOME/.local`. It then builds for Homebrew `php@8.4` and `php@8.4-zts` and signs ad hoc. Needs `cmake`, `git`, `pkgconf` and `libusb`.
   - An ASUS UGen300 stick needs ASUS's one-time firmware update, on Linux (its 5.2.2 pass ends with "completed with failure" by design, its 5.3.0 pass with success), and `ugen300-loader rfs-upload` after every power-up. `rfs-upload` can report that the runtime did not appear when it did: `ugen300-loader probe` from a new process is the answer that counts.
3. Both write `30-hailo.ini`, unless an ini in the scan directory already loads the extension.
4. Probe build: `HAILO_CONFIGURE=--enable-hailo-probes` with either script, or `./configure --with-hailo=DIR --enable-hailo-probes`. Never ship one.
5. Sources: `php tools/generate.php 5.5.0/hailort.h 5.3.0/hailort.h`, then PHP's `gen_stub.php stubs`. Commit stubs, sources, arginfo, `SUPPORT.md`, `bindings.json` and `tools/since-5.5.txt` together.
6. Pest: `php -d memory_limit=128M vendor/bin/pest`, with `ffi`. `HAILO_TEST_HEF` is the path of a vision model with one input and one output, and `HAILO_TEST_LLM_HEF` of a language model. Without a chip or a model, the tests that need it skip. The probes skip on a release build. After the suite, delete `vendor` and `composer.lock`.
7. CI (`.github/workflows/ci.yml`) is the same matrix as the other extensions: `ubuntu-24.04` and `macos-15`, PHP 8.4 and 8.5, NTS and ZTS. It builds HailoRT from source, 5.5.0 on Linux and the 5.3.0 port on macOS, so both ends of the supported range compile. No runner has a chip.
