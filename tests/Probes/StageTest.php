<?php

declare(strict_types=1);

// Site glslang-program-stage (outcome 1): the program calls that take a stage index the program's
// intermediates by it, unchecked, and dereference what they find. Link fills one for each stage the program
// has a shader of; before link, for another stage, or for a stage outside glslang_stage_t there is none.

beforeEach(fn () => requireProbeBuild());

it('refuses a stage the program has no shader of, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        [$program] = linkedProgram(vulkanInput(VERTEX_SHADER));
        glslang_program_SPIRV_generate($program, GLSLANG_STAGE_FRAGMENT);

        return 'generated';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-program-stage');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: glslang_program_SPIRV_generate(): Argument #2 ($stage) is a stage the program has no intermediate for: link a shader of that stage first')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses to generate before link, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        glslang_program_SPIRV_generate(glslang_program_create(), GLSLANG_STAGE_VERTEX);

        return 'generated';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-program-stage');

    expect($kept['threw'])->toStartWith('ValueError: glslang_program_SPIRV_generate(): Argument #2 ($stage) is a stage')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a stage outside glslang_stage_t, which glslang reads past its intermediates for (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        [$program] = linkedProgram(vulkanInput(VERTEX_SHADER));
        glslang_program_SPIRV_generate($program, 99);

        return 'generated';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-program-stage');

    expect($kept['threw'])->toStartWith('ValueError: glslang_program_SPIRV_generate(): Argument #2 ($stage) is a stage')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses add_source_text, set_source_file and resolver_create before link, which glslang dereferences (SIGSEGV) without the refusal', function (string $call): void {
    $kept = glslangChild($call);
    $off = glslangChild($call, 'glslang-program-stage');

    expect($kept['threw'])->toContain('Argument #2 ($stage) is a stage the program has no intermediate for')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with([
    'add_source_text' => 'glslang_program_add_source_text(glslang_program_create(), GLSLANG_STAGE_VERTEX, "abc", 3); return "added";',
    'set_source_file' => 'glslang_program_set_source_file(glslang_program_create(), GLSLANG_STAGE_VERTEX, "a.vert"); return "set";',
    'resolver_create' => 'glslang_glsl_resolver_create(glslang_program_create(), GLSLANG_STAGE_VERTEX); return "made";',
]);
