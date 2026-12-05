---
type: Runbook
title: Build, install, test
description: How glslang is found and linked on macOS and Linux, release and probe builds, and the test runs that gate a commit.
resource: config.m4
tags: [glslang, build]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-03T00:00:00-05:00 }
sources:
  - id: m4
    resource: config.m4
    title: config.m4
  - id: debian
    resource: https://sources.debian.org/src/glslang/15.1.0+1.4.309.0-1/debian/
    title: Debian glslang 15.1.0 packaging
---

# Finding and linking glslang

glslang installs no pkg-config file of its own: Homebrew ships CMake files only, and Debian's `glslang.pc` is its own patch, listing glslang's archives without SPIRV-Tools-opt or the C++ runtime.[^debian] `config.m4` finds the prefix by `include/glslang/build_info.h` under `--with-glslang-dir`, `/opt/homebrew`, `/usr/local`, then `/usr`, and fails below 15.1.0 with `GLSLANG_VERSION_GREATER_OR_EQUAL_TO(15, 1, 0)`.[^m4]

It then links a test program twice: with `-lglslang-default-resource-limits -lglslang` (Homebrew's shared libraries carry their own SPIRV-Tools), and, when that fails, with `-lSPIRV-Tools-opt -lSPIRV-Tools -lstdc++ -lpthread -lm` added for Debian's static archives (`BUILD_SHARED_LIBS=OFF`, position-independent). At 15.1.0 `libglslang.a` holds the whole compiler, the C interface and SPIR-V generation included; `libMachineIndependent.a` and the other split archives are empty stubs. The module exports `get_module` only (`-exported_symbol` on macOS, `src/glslang.map` on Linux), so a static glslang and SPIRV-Tools stay local.

Floors: Ubuntu 24.04 has 15.1.0 in `noble-updates` and `noble-security` (14.0.0 in the release pocket); Debian Trixie has 15.1.0. Homebrew is at 16.x.

# Build and install

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts` against `brew --prefix glslang`, installs, ad-hoc signs and enables `30-glslang.ini`. It fails on any warning from `src/`.

Linux (Debian Trixie, Ubuntu 24.04): `apt install glslang-dev spirv-tools`, then `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files. The packages are build-time only.

Probe build: `GLSLANG_CONFIGURE=--enable-glslang-probes bash install-macos.sh /opt/homebrew/opt/php@8.4-zts/bin/php`. Run `tests/Probes`, then reinstall the release build. Never ship a probe build.

# Tests

`composer install`, then `XDEBUG_MODE=off php -d memory_limit=128M vendor/bin/pest`. Gate a commit on the exit code. The probe tests' children run with `-n` and `extension_dir/glslang.so` alone, under libgmalloc with Zend's allocator off on macOS: with the full ini of a PHP that loads many extensions, a faulting child spun at the fault instead of dying, and a probe run took over ten minutes. With `-n` each probe child ends in about two seconds and `tests/Probes` runs in under a minute.

[^m4]: config.m4
[^debian]: Debian glslang 15.1.0 packaging
