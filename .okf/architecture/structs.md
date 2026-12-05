---
type: Module
title: Structs
description: The input and its include callbacks copied in for each call, glslang_resource_t both ways, the SPIR-V options in, and the SPIR-V words out as a string.
resource: src/glslang_shader.c
tags: [glslang, structs]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-03T00:00:00-05:00 }
sources:
  - id: shader
    resource: src/glslang_shader.c
    title: The input and include glue
  - id: resource
    resource: src/glslang_resource.c
    title: The resource copies
  - id: program
    resource: src/glslang_program.c
    title: SPIR-V out
---

# Overview

Struct classes are `final`, not cloneable, not serializable, with one typed public property per C field. Each call that takes one copies it into a native struct for the length of the call; a property that was `unset()` throws PHP's uninitialized-property `Error` when it is read.

# The input

`phpglslang_input_in` reads a `glslang_input_t` into the native struct: the enums and ints as they are, `code` pointing into the PHP string, `resource` copied into a native `glslang_resource_t` when it is set, and the include callbacks.[^shader] `glslang_shader_create` then copies that input to the shader's own data (see [handles](/architecture/handles.md)), because glslang keeps its code field's address. A null input or null code passes through: glslang prints why to stdout and answers NULL, so the PHP call answers null. An input without `resource` is refused at preprocess and parse (site `glslang-resource-null`): glslang reads the limits from it.

`new glslang_input_t()` fills `callbacks` with a zeroed `glsl_include_callbacks_t` (`glue` `__construct`). When `include_system` or `include_local` holds a closure, the native callbacks point at the binding's trampolines, `free_include_result` points at the binding's own, and `callbacks_ctx` points at a `phpglslang_includer` holding the closures and the PHP `callbacks_ctx`. glslang calls them synchronously inside `glslang_shader_preprocess`, on the calling thread.

An include closure answers `?glsl_include_result_t`. `phpglslang_include_result` (marshal helper) holds a reference to the result object and to its `header_name` and `header_data` strings until glslang calls `free_include_result`, which calls the PHP `free_include_result` first when there is one. An answer of another type is a `TypeError`. A result without `header_name` is refused (site `glslang-include-header-name`: glslang makes a `std::string` of it), and so is a `header_length` below 0 or past `header_data` (site `glslang-include-length`). A `header_data` of null with a length passes through: glslang 15.1.0 does not read it. An exception from a closure stays pending, fails that include, skips later callbacks, and is thrown from `glslang_shader_preprocess`.

# Resources

`glslang_resource_t` has 102 `int` fields and `limits`, a `glslang_limits_t` of 9 bools. The C struct ends in an anonymous union of `max_dual_source_draw_buffers_ext` and its old spelling `maxDualSourceDrawBuffersEXT`; the class has the first only. `new` fills `limits` (`glue` `__construct`). `phpglslang_resource_in` and `phpglslang_resource_out` copy every field through one X-macro list.[^resource] `glslang_resource()` and `glslang_default_resource()` answer copies of the structs glslang points at; `glslang_default_resource_string()` answers a copy of the string glslang mallocs and frees it; `glslang_decode_resource_limits()` decodes a copy of the config into the object it is given.

# SPIR-V out

`glslang_program_SPIRV_get` allocates a string of `glslang_program_SPIRV_get_size()` × 4 bytes and has glslang copy the words into it (`typemap` `int*` → `string`): the words in host order, which is what `VkShaderModuleCreateInfo::$pCode` takes.[^program] `glslang_program_SPIRV_get_ptr` answers the address of glslang's own vector as an `int`, valid until the next generate or the program's delete. `glslang_program_SPIRV_get_messages` answers null when the last generate logged nothing. `glslang_spv_options_t` is copied in field by field.

[^shader]: The input and include glue
[^resource]: The resource copies
[^program]: SPIR-V out
