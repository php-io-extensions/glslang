<?php

declare(strict_types=1);

// Site glslang-null-handle (outcome 1): glslang dereferences the glslang_shader_t and glslang_program_t it is
// given. A handle that holds NULL (deleted by glslang_shader_delete / glslang_program_delete, or made by
// fromPointer(0)) gives it NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses a deleted shader, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $input = vulkanInput(VERTEX_SHADER);
        $shader = glslang_shader_create($input);
        glslang_shader_delete($shader);

        return glslang_shader_preprocess($shader, $input);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: glslang_shader_preprocess(): Argument #1 ($shader) holds NULL: it was deleted, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a deleted program, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $program = glslang_program_create();
        glslang_program_delete($program);

        return glslang_program_link($program, 0);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-null-handle');

    expect($kept['threw'])->toBe('ValueError: glslang_program_link(): Argument #1 ($program) holds NULL: it was deleted, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses to add a deleted shader to a program, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $shader = glslang_shader_create(vulkanInput(VERTEX_SHADER));
        glslang_shader_delete($shader);
        glslang_program_add_shader(glslang_program_create(), $shader);

        return 'added';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-null-handle');

    expect($kept['threw'])->toBe('ValueError: glslang_program_add_shader(): Argument #2 ($shader) holds NULL: it was deleted, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
