<?php

declare(strict_types=1);

it('resolves a local include through the PHP callback and frees the result through it', function (): void {
    $calls = [];
    $input = vulkanInput(<<<'GLSL'
        #version 450
        #extension GL_GOOGLE_include_directive : require
        #include "scale.glsl"
        void main() { gl_Position = vec4(SCALE); }
        GLSL);
    $input->callbacks_ctx = 'context';
    $input->callbacks->include_local = function (mixed $ctx, string $header, string $includer, int $depth) use (&$calls): glsl_include_result_t {
        $calls[] = ['include', $ctx, $header, $depth];
        $result = new glsl_include_result_t();
        $result->header_name = $header;
        $result->header_data = "#define SCALE 3.0\n";
        $result->header_length = strlen($result->header_data);

        return $result;
    };
    $input->callbacks->free_include_result = function (mixed $ctx, glsl_include_result_t $result) use (&$calls): int {
        $calls[] = ['free', $ctx, $result->header_name];

        return 0;
    };
    $shader = glslang_shader_create($input);

    expect(glslang_shader_preprocess($shader, $input))->toBe(1)
        ->and(glslang_shader_get_preprocessed_code($shader))->toContain('vec4(3.0)')
        ->and($calls)->toBe([['include', 'context', 'scale.glsl', 1], ['free', 'context', 'scale.glsl']]);

    glslang_shader_delete($shader);
});

it('fails the include when the callback answers null', function (): void {
    $input = vulkanInput("#version 450\n#extension GL_GOOGLE_include_directive : require\n#include \"missing.glsl\"\nvoid main() {}\n");
    $input->callbacks->include_local = fn (): ?glsl_include_result_t => null;
    $shader = glslang_shader_create($input);

    expect(glslang_shader_preprocess($shader, $input))->toBe(0)
        ->and(glslang_shader_get_info_log($shader))->toContain('missing.glsl');

    glslang_shader_delete($shader);
});

it('throws from preprocess what the include callback threw', function (): void {
    $input = vulkanInput("#version 450\n#extension GL_GOOGLE_include_directive : require\n#include \"a.glsl\"\nvoid main() {}\n");
    $input->callbacks->include_local = fn (): never => throw new LogicException('from the callback');
    $shader = glslang_shader_create($input);

    expect(fn () => glslang_shader_preprocess($shader, $input))->toThrow(LogicException::class, 'from the callback');

    glslang_shader_delete($shader);
});

it('throws a TypeError for a callback answer that is not a glsl_include_result_t', function (): void {
    $input = vulkanInput("#version 450\n#extension GL_GOOGLE_include_directive : require\n#include \"a.glsl\"\nvoid main() {}\n");
    $input->callbacks->include_local = fn (): string => 'text';
    $shader = glslang_shader_create($input);

    expect(fn () => glslang_shader_preprocess($shader, $input))
        ->toThrow(TypeError::class, 'An include callback must return ?glsl_include_result_t, string returned');

    glslang_shader_delete($shader);
});
