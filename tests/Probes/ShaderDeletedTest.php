<?php

declare(strict_types=1);

// Site glslang-program-shader-deleted (outcome 1): glslang_program_add_shader keeps the shader's TShader,
// link reads it, and a program with one shader of a stage links into that shader's own intermediate. A shader
// deleted after it was added leaves the program reading freed memory.

beforeEach(fn () => requireProbeBuild());

it('refuses to link a program whose shader was deleted, which reads freed memory (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $input = vulkanInput(VERTEX_SHADER);
        $shader = glslang_shader_create($input);
        glslang_shader_preprocess($shader, $input);
        glslang_shader_parse($shader, $input);
        $program = glslang_program_create();
        glslang_program_add_shader($program, $shader);
        glslang_shader_delete($shader);

        return glslang_program_link($program, 0);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-program-shader-deleted');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: glslang_program_link(): Argument #1 ($program) was given a shader that glslang_shader_delete() has deleted since')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses to generate from a linked program whose shader was deleted, which reads freed memory (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        [$program, $shader] = linkedProgram(vulkanInput(VERTEX_SHADER));
        glslang_shader_delete($shader);
        glslang_program_SPIRV_generate($program, GLSLANG_STAGE_VERTEX);

        return glslang_program_SPIRV_get_size($program);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-program-shader-deleted');

    expect($kept['threw'])->toBe('ValueError: glslang_program_SPIRV_generate(): Argument #1 ($program) was given a shader that glslang_shader_delete() has deleted since')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
