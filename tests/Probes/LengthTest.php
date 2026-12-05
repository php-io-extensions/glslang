<?php

declare(strict_types=1);

// Sites glslang-binding-count and glslang-source-text-length (outcome 1): glslang reads the counts and lengths
// it is given without checking them against the list or the text.

beforeEach(fn () => requireProbeBuild());

it('refuses a binding count past the list, which glslang reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $shader = glslang_shader_create(vulkanInput(VERTEX_SHADER));
        glslang_shader_set_resource_set_binding($shader, ['0'], 4096);

        return 'set';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-binding-count');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: glslang_shader_set_resource_set_binding(): Argument #3 ($num_bindings) must be between 0 and the number of elements in argument #2 ($bindings)')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a source text length past the text, which glslang reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        [$program] = linkedProgram(vulkanInput(VERTEX_SHADER));
        glslang_program_add_source_text($program, GLSLANG_STAGE_VERTEX, 'abc', 1 << 20);

        return 'added';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-source-text-length');

    expect($kept['threw'])->toBe('ValueError: glslang_program_add_source_text(): Argument #4 ($len) must be between 0 and the length of argument #3 ($text)')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
