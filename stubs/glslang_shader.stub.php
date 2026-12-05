<?php

/** @generate-class-entries */

/**
 * A glslang_shader_t. One PHP object per native pointer; dropping it does not call glslang_shader_delete().
 * fromPointer() trusts any address other than 0.
 */
final class glslang_shader_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** What an include callback answers: the header's name and its text, header_length bytes of it. */
final class glsl_include_result_t
{
    public ?string $header_name = null;
    public ?string $header_data = null;
    public int $header_length = 0;
}

/**
 * The include callbacks glslang_shader_preprocess() calls while it runs, on the calling thread.
 * include_system and include_local: fn(mixed $ctx, string $header_name, string $includer_name, int $include_depth): ?glsl_include_result_t.
 * free_include_result: fn(mixed $ctx, glsl_include_result_t $result): int, once glslang is done with a result.
 */
final class glsl_include_callbacks_t
{
    public ?Closure $include_system = null;
    public ?Closure $include_local = null;
    public ?Closure $free_include_result = null;
}

/** A copy of glslang_input_t. The constructor fills $callbacks with a glsl_include_callbacks_t. */
final class glslang_input_t
{
    public int $language = 0;
    public int $stage = 0;
    public int $client = 0;
    public int $client_version = 0;
    public int $target_language = 0;
    public int $target_language_version = 0;
    public ?string $code = null;
    public int $default_version = 0;
    public int $default_profile = 0;
    public int $force_default_version_and_profile = 0;
    public int $forward_compatible = 0;
    public int $messages = 0;
    public ?glslang_resource_t $resource = null;
    public glsl_include_callbacks_t $callbacks;
    public mixed $callbacks_ctx = null;

    public function __construct() {}
}

/** Null when $input or its code is null: glslang prints why to stdout and makes no shader. */
function glslang_shader_create(?glslang_input_t $input): ?glslang_shader_t {}

function glslang_shader_delete(glslang_shader_t $shader): void {}

function glslang_shader_set_preamble(glslang_shader_t $shader, string $s): void {}

function glslang_shader_shift_binding(glslang_shader_t $shader, int $res, int $base): void {}

function glslang_shader_shift_binding_for_set(glslang_shader_t $shader, int $res, int $base, int $set): void {}

function glslang_shader_set_options(glslang_shader_t $shader, int $options): void {}

function glslang_shader_set_glsl_version(glslang_shader_t $shader, int $version): void {}

function glslang_shader_set_default_uniform_block_set_and_binding(glslang_shader_t $shader, int $set, int $binding): void {}

function glslang_shader_set_default_uniform_block_name(glslang_shader_t $shader, string $name): void {}

/** $bindings is a list of strings; glslang reads the first $num_bindings of them. */
function glslang_shader_set_resource_set_binding(glslang_shader_t $shader, array $bindings, int $num_bindings): void {}

function glslang_shader_preprocess(glslang_shader_t $shader, glslang_input_t $input): int {}

function glslang_shader_parse(glslang_shader_t $shader, glslang_input_t $input): int {}

function glslang_shader_get_preprocessed_code(glslang_shader_t $shader): string {}

function glslang_shader_set_preprocessed_code(glslang_shader_t $shader, string $code): void {}

function glslang_shader_get_info_log(glslang_shader_t $shader): string {}

function glslang_shader_get_info_debug_log(glslang_shader_t $shader): string {}
