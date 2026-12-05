<?php

declare(strict_types=1);

// Site glslang-program-link-failed (outcome 1): the program calls that take a stage read the intermediate
// link fills for it, unchecked. A failed link can leave it unset: two ES shaders of one stage, or ES mixed
// with non-ES, stop linkStage before it is made. glslangValidator and shaderc never generate after a failed
// link; glslang links a program once, so the first link's result is the one kept.

beforeEach(fn () => requireProbeBuild());

it('refuses the stage calls after a failed link, which glslang dereferences (SIGSEGV) without the refusal', function (string $call): void {
    $code = <<<PHP
        \$source = "#version 310 es\\nvoid main() { gl_Position = vec4(0.0); }\\n";
        \$program = glslang_program_create();
        foreach ([1, 2] as \$n) {
            \$input = vulkanInput(\$source);
            \$shader = glslang_shader_create(\$input);
            glslang_shader_preprocess(\$shader, \$input);
            glslang_shader_parse(\$shader, \$input);
            glslang_program_add_shader(\$program, \$shader);
        }
        glslang_program_link(\$program, 0) === 0 || throw new RuntimeException('link succeeded');
        {$call}

        return 'generated';
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-program-link-failed');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toContain('Argument #1 ($program) is a program whose link failed')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
})->with([
    'SPIRV_generate' => 'glslang_program_SPIRV_generate($program, GLSLANG_STAGE_VERTEX);',
    'SPIRV_generate_with_options' => 'glslang_program_SPIRV_generate_with_options($program, GLSLANG_STAGE_VERTEX, new glslang_spv_options_t());',
    'add_source_text' => 'glslang_program_add_source_text($program, GLSLANG_STAGE_VERTEX, "abc", 3);',
    'set_source_file' => 'glslang_program_set_source_file($program, GLSLANG_STAGE_VERTEX, "a.vert");',
    'resolver_create' => 'glslang_glsl_resolver_create($program, GLSLANG_STAGE_VERTEX);',
]);
