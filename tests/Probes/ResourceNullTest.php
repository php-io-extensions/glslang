<?php

declare(strict_types=1);

// Site glslang-resource-null (outcome 1): glslang_shader_preprocess and glslang_shader_parse read the limits
// the input's resource points at; an input without a resource gives them NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses to preprocess an input without a resource, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $input = vulkanInput(VERTEX_SHADER);
        $input->resource = null;
        $shader = glslang_shader_create($input);

        return glslang_shader_preprocess($shader, $input);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-resource-null');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: glslang_shader_preprocess(): Argument #2 ($input) has no resource: glslang reads the limits it points at')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses to parse an input without a resource, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $input = vulkanInput(VERTEX_SHADER);
        $shader = glslang_shader_create($input);
        glslang_shader_preprocess($shader, $input);
        $input->resource = null;

        return glslang_shader_parse($shader, $input);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-resource-null');

    expect($kept['threw'])->toBe('ValueError: glslang_shader_parse(): Argument #2 ($input) has no resource: glslang reads the limits it points at')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
