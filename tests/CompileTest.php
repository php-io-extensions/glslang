<?php

declare(strict_types=1);

it('compiles a GLSL vertex shader to SPIR-V words', function (): void {
    [$program, $shader] = linkedProgram(vulkanInput(VERTEX_SHADER));
    glslang_program_SPIRV_generate($program, GLSLANG_STAGE_VERTEX);
    glslang_program_SPIRV_get($program, $words);
    $size = glslang_program_SPIRV_get_size($program);

    expect($size)->toBeGreaterThan(5)
        ->and(strlen($words))->toBe($size * 4)
        ->and(unpack('V', $words)[1])->toBe(0x07230203)
        ->and(glslang_program_SPIRV_get_ptr($program))->not->toBe(0);

    glslang_program_delete($program);
    glslang_shader_delete($shader);
});

it('passes glslang info log through when a shader does not parse', function (): void {
    $input = vulkanInput("#version 450\nvoid main() { undeclared = 1; }\n");
    $shader = glslang_shader_create($input);

    expect(glslang_shader_preprocess($shader, $input))->toBe(1)
        ->and(glslang_shader_parse($shader, $input))->toBe(0)
        ->and(glslang_shader_get_info_log($shader))->toContain('undeclared');

    glslang_shader_delete($shader);
});

it('reads the code glslang_shader_create was given, after the input object is gone', function (): void {
    $shader = glslang_shader_create(vulkanInput(VERTEX_SHADER));
    gc_collect_cycles();
    $other = vulkanInput('this is not GLSL');

    expect(glslang_shader_preprocess($shader, $other))->toBe(1)
        ->and(glslang_shader_get_preprocessed_code($shader))->toContain('gl_Position');

    glslang_shader_delete($shader);
});

it('keeps the preamble after the PHP string is gone', function (): void {
    $input = vulkanInput("#version 450\nvoid main() { gl_Position = vec4(SCALE); }\n");
    $shader = glslang_shader_create($input);
    glslang_shader_set_preamble($shader, str_repeat(' ', 2)."#define SCALE 2.0\n");
    gc_collect_cycles();

    expect(glslang_shader_preprocess($shader, $input))->toBe(1)
        ->and(glslang_shader_get_preprocessed_code($shader))->toContain('vec4(2.0)');

    glslang_shader_delete($shader);
});

it('answers null for an input without code, as glslang does', function (): void {
    // glslang prints the reason to the process's stdout with printf.
    expect(glslang_shader_create(new glslang_input_t()))->toBeNull();
});

it('generates with options and reports no messages when there are none', function (): void {
    [$program, $shader] = linkedProgram(vulkanInput(VERTEX_SHADER));
    $options = new glslang_spv_options_t();
    $options->disable_optimizer = true;
    glslang_program_SPIRV_generate_with_options($program, GLSLANG_STAGE_VERTEX, $options);

    expect(glslang_program_SPIRV_get_size($program))->toBeGreaterThan(5)
        ->and(glslang_program_SPIRV_get_messages($program))->toBeNull();

    glslang_program_delete($program);
    glslang_shader_delete($shader);
});
