---
type: Module
title: Handles
description: One PHP object per native pointer and class, released by glslang_*_delete; what the binding owns for each shader and program because glslang keeps their pointers; and the refusals that read it.
resource: src/runtime.c
tags: [glslang, zend, lifetime]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-03T00:00:00-05:00 }
sources:
  - id: runtime
    resource: src/runtime.c
    title: phpglslang_handle, the shader data and the program bookkeeping
  - id: capi
    resource: https://github.com/KhronosGroup/glslang/blob/15.1.0/glslang/CInterface/glslang_c_interface.cpp
    title: glslang 15.1.0 C API implementation
  - id: probes
    resource: tests/Probes/
    title: The probe tests
---

# Overview

A handle is `phpglslang_handle { void *ptr; zend_object std; }`. `ptr` is the native object, or NULL once deleted or when made by `fromPointer(0)`. `free_obj` drops the identity entry; it never calls `glslang_*_delete`. `phpglslang_box` returns the PHP object already stored for that address and class, or a new one; the identity table is module global `boxes`, keyed by (address, class), one per ZTS thread. `glslang_shader_delete`, `glslang_program_delete`, `glslang_glsl_mapper_delete` and `glslang_glsl_resolver_delete` call `phpglslang_release` after the native call. A second delete passes NULL, which glslang takes.[^runtime]

# What glslang keeps

glslang 15.1.0 keeps three things by pointer after the call returns:[^capi]

| Call | What it keeps | Read again at |
|---|---|---|
| `glslang_shader_create` | `&input->code`, the address of the input struct's field (`TShader::setStrings(&input->code, 1)`) | `glslang_shader_preprocess` |
| `glslang_shader_set_preamble` | the string (`TShader::setPreamble`) | preprocess and parse |
| `glslang_program_add_shader` | the `TShader*`; with one shader of a stage, link reuses that shader's intermediate | link, I/O mapping, SPIR-V generation, `glslang_glsl_resolver_create`, source text and file |

So the binding owns, process-wide and by native address, a `phpglslang_shader_data` per shader: its own `glslang_input_t` at a fixed address whose `code` is a persistent copy, the preamble copy, a serial, and whether its stage is known. `glslang_shader_create` fills it before the call and attaches it to the shader glslang returns; `glslang_shader_delete` frees it. A shader boxed through `fromPointer()` that the binding did not make gets data on first use, with its stage unknown. Each program has a `phpglslang_program_data`: the shaders added to it, each with the serial and stage it had then, and whether it was linked. Both tables are process-wide behind one mutex under ZTS, since a native object outlives the thread and PHP objects that made it.[^runtime]

Every other string glslang is given it copies (the uniform block name, resource set bindings, preprocessed code, source text and file).

# Refusals

Each has a probe in `tests/Probes` that shows the crash with the check off.[^probes]

| Site | Check | Where |
|---|---|---|
| `glslang-null-handle` | a shader or program holding NULL, in any call that reads it | `phpglslang_live_ptr` (marshal helper) |
| `glslang-program-shader-deleted` | a shader the program was given is gone, or its address now holds another shader (serial) | `phpglslang_program_shaders` (marshal helper): link, I/O mapping, source text and file, generation, resolver create |
| `glslang-program-stage` | the stage is outside `glslang_stage_t`, the program is not linked, or no shader it was given has that stage (a shader of unknown stage counts for every stage) | `phpglslang_program_stage` (marshal helper): source text and file, generation, resolver create |
| `glslang-program-link-failed` | the program's first link failed (glslang links once: a later link answers 0 and changes nothing). Two ES shaders of one stage, or ES mixed with non-ES, stop `TProgram::linkStage` before it fills that stage's intermediate; glslangValidator and shaderc never generate after a failed link | `phpglslang_program_link_ok` (marshal helper): source text and file, generation, resolver create |

Pass-through, probed: a resolver whose program was deleted, used in another program's I/O mapping; `glslang_shader_create` with a stage outside `glslang_stage_t`; calls with no `glslang_initialize_process()`. None of them crashes glslang 15.1.0.

[^runtime]: phpglslang_handle, the shader data and the program bookkeeping
[^capi]: glslang 15.1.0 C API implementation
[^probes]: The probe tests
