<?php

/** @generate-class-entries */

/**
 * A glslang_program_t. One PHP object per native pointer; dropping it does not call glslang_program_delete().
 * fromPointer() trusts any address other than 0.
 */
final class glslang_program_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** A glslang_mapper_t. One PHP object per native pointer; dropping it does not call glslang_glsl_mapper_delete(). */
final class glslang_mapper_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** A glslang_resolver_t. One PHP object per native pointer; dropping it does not call glslang_glsl_resolver_delete(). */
final class glslang_resolver_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** A copy of glslang_spv_options_t. */
final class glslang_spv_options_t
{
    public bool $generate_debug_info = false;
    public bool $strip_debug_info = false;
    public bool $disable_optimizer = false;
    public bool $optimize_size = false;
    public bool $disassemble = false;
    public bool $validate = false;
    public bool $emit_nonsemantic_shader_debug_info = false;
    public bool $emit_nonsemantic_shader_debug_source = false;
    public bool $compile_only = false;
    public bool $optimize_allow_expanded_id_bound = false;
}

function glslang_program_create(): glslang_program_t {}

function glslang_program_delete(glslang_program_t $program): void {}

function glslang_program_add_shader(glslang_program_t $program, glslang_shader_t $shader): void {}

/** $messages is passed to glslang as it is: glslang does not translate it here, unlike the shader calls. */
function glslang_program_link(glslang_program_t $program, int $messages): int {}

function glslang_program_add_source_text(glslang_program_t $program, int $stage, string $text, int $len): void {}

function glslang_program_set_source_file(glslang_program_t $program, int $stage, string $file): void {}

function glslang_program_map_io(glslang_program_t $program): int {}

/** Null for either is glslang's default. */
function glslang_program_map_io_with_resolver_and_mapper(glslang_program_t $program, ?glslang_resolver_t $resolver, ?glslang_mapper_t $mapper): int {}

function glslang_program_SPIRV_generate(glslang_program_t $program, int $stage): void {}

function glslang_program_SPIRV_generate_with_options(glslang_program_t $program, int $stage, glslang_spv_options_t $spv_options): void {}

/** The number of 32-bit SPIR-V words. */
function glslang_program_SPIRV_get_size(glslang_program_t $program): int {}

/** The SPIR-V words, glslang_program_SPIRV_get_size() of them, as their bytes in host order. */
function glslang_program_SPIRV_get(glslang_program_t $program, ?string &$out): void {}

/** The address of the program's SPIR-V words, valid until the next generate or the program's delete. */
function glslang_program_SPIRV_get_ptr(glslang_program_t $program): int {}

/** Null when the last generate logged nothing. */
function glslang_program_SPIRV_get_messages(glslang_program_t $program): ?string {}

function glslang_program_get_info_log(glslang_program_t $program): string {}

function glslang_program_get_info_debug_log(glslang_program_t $program): string {}

function glslang_glsl_mapper_create(): glslang_mapper_t {}

function glslang_glsl_mapper_delete(glslang_mapper_t $mapper): void {}

function glslang_glsl_resolver_create(glslang_program_t $program, int $stage): glslang_resolver_t {}

function glslang_glsl_resolver_delete(glslang_resolver_t $resolver): void {}
