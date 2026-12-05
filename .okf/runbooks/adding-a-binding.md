---
type: Runbook
title: Adding a binding
description: Declare it in the stub for its group, regenerate arginfo, implement it beside that group, test it, and refresh coverage.
resource: stubs/
tags: [glslang, contributing]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-03T00:00:00-05:00 }
sources:
  - id: build
    resource: runbooks/build.md
    title: Build runbook
---

# Overview

Every function of glslang 15.1.0's C API is bound. A new binding comes with a new floor: a function glslang 16 or later added (such as `glslang_shader_set_entry_point`) is bound once Ubuntu's and Debian's glslang reach that version and `config.m4`'s check moves with it.

1. Check the function exists in the floor's `glslang_c_interface.h` or `resource_limits_c.h`. Add it, its class or its `@cvalue` constant to the stub of its group: `stubs/glslang_shader.stub.php`, `glslang_program.stub.php`, `glslang_resource.stub.php`, or `glslang.stub.php` for process calls and constants. ext-guard checks the stub against the glslang headers.
2. `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit the stub and the arginfo.
3. Read the call's implementation in glslang's `CInterface/` at the floor's tag: what it dereferences, and what it keeps by pointer. Implement it in the C file that includes that arginfo, one written-out `ZEND_FUNCTION` per stub function. A shader or program glslang dereferences goes through `PHPGLSLANG_LIVE`; a program call that reads its shaders through `phpglslang_program_shaders`, and one that takes a stage through `phpglslang_program_stage`. A pointer glslang keeps points at memory the binding owns ([handles](/architecture/handles.md)). A new handle class gets `phpglslang_handle_setup`, `PHPGLSLANG_HANDLE_METHODS`, and `pointer`/`fromPointer` under `glue` in `bindings.json` (the maintainer adds those). A new struct gets `phpglslang_struct_setup`.
4. Write the test first, watch it fail, build per [build](/runbooks/build.md), watch it pass. A crash the call can cause gets a probe in `tests/Probes` before its refusal.
5. `php84 scripts/support.php` refreshes SUPPORT.md and the README badge.

[^build]: Build runbook
