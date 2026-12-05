---
type: API
title: Bindings
description: Every bound glslang C API function, handle, struct and constant group, by the stub that declares it.
resource: stubs/
tags: [glslang, api]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-03T00:00:00-05:00 }
sources:
  - id: stubs
    resource: stubs/
    title: The stubs
  - id: capi
    resource: https://github.com/KhronosGroup/glslang/blob/15.1.0/glslang/Include/glslang_c_interface.h
    title: glslang 15.1.0 C API header
---

# Overview

All 43 functions of glslang 15.1.0's C API are bound: the 39 of `glslang_c_interface.h` and the 4 of `resource_limits_c.h`.[^capi] `scripts/support.php` measures both headers at the 15.1.0 tag and writes SUPPORT.md.

| Stub | C file | Functions | Classes |
|---|---|---|---|
| `glslang.stub.php` | `src/glslang.c` | `glslang_get_version`, `glslang_initialize_process`, `glslang_finalize_process` | `glslang_version_t`; the constants |
| `glslang_resource.stub.php` | `src/glslang_resource.c` | `glslang_resource`, `glslang_default_resource`, `glslang_default_resource_string`, `glslang_decode_resource_limits` | `glslang_resource_t`, `glslang_limits_t` |
| `glslang_shader.stub.php` | `src/glslang_shader.c` | `glslang_shader_create`, `glslang_shader_delete`, `glslang_shader_set_preamble`, `glslang_shader_shift_binding`, `glslang_shader_shift_binding_for_set`, `glslang_shader_set_options`, `glslang_shader_set_glsl_version`, `glslang_shader_set_default_uniform_block_set_and_binding`, `glslang_shader_set_default_uniform_block_name`, `glslang_shader_set_resource_set_binding`, `glslang_shader_preprocess`, `glslang_shader_parse`, `glslang_shader_get_preprocessed_code`, `glslang_shader_set_preprocessed_code`, `glslang_shader_get_info_log`, `glslang_shader_get_info_debug_log` | `glslang_shader_t`, `glslang_input_t`, `glsl_include_callbacks_t`, `glsl_include_result_t` |
| `glslang_program.stub.php` | `src/glslang_program.c` | `glslang_program_create`, `glslang_program_delete`, `glslang_program_add_shader`, `glslang_program_link`, `glslang_program_add_source_text`, `glslang_program_set_source_file`, `glslang_program_map_io`, `glslang_program_map_io_with_resolver_and_mapper`, `glslang_program_SPIRV_generate`, `glslang_program_SPIRV_generate_with_options`, `glslang_program_SPIRV_get_size`, `glslang_program_SPIRV_get`, `glslang_program_SPIRV_get_ptr`, `glslang_program_SPIRV_get_messages`, `glslang_program_get_info_log`, `glslang_program_get_info_debug_log`, `glslang_glsl_mapper_create`, `glslang_glsl_mapper_delete`, `glslang_glsl_resolver_create`, `glslang_glsl_resolver_delete` | `glslang_program_t`, `glslang_mapper_t`, `glslang_resolver_t`, `glslang_spv_options_t` |

# Constants

`glslang.stub.php` registers the 118 enumerators of `glslang_c_shader_types.h` at 15.1.0 with `@cvalue`: stages and stage masks, sources, clients, target languages and versions, executables, optimization levels, texture-sampler transform modes, messages, reflection options, profiles, shader options and resource types.[^stubs] The 14 `GLSLANG_*_COUNT` enumerators, written through `LAST_ELEMENT_MARKER(...)`, are sentinels no call takes and are not bound; ext-guard's header reader does not see enumerators written through that macro.

glslang 16 adds `glslang_shader_set_entry_point`, `glslang_shader_set_invert_y`, two message bits, one shader option and three resource types. They wait for the floor to move to 16.

[^stubs]: The stubs
[^capi]: glslang 15.1.0 C API header
