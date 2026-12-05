<?php

declare(strict_types=1);

// Sites glslang-include-header-name and glslang-include-length (outcome 1): glslang makes a std::string of the
// result's header_name, and reads header_length bytes of its header_data, without checking either.

beforeEach(fn () => requireProbeBuild());

it('refuses an include result without a header_name, which glslang dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $input = vulkanInput(INCLUDING_SHADER);
        $input->callbacks->include_local = function (): glsl_include_result_t {
            $result = new glsl_include_result_t();
            $result->header_data = "\n";
            $result->header_length = 1;

            return $result;
        };
        $shader = glslang_shader_create($input);

        return glslang_shader_preprocess($shader, $input);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-include-header-name');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: An include result needs a header_name: glslang copies it')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses an include result whose header_length runs past its header_data, which glslang reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $input = vulkanInput(INCLUDING_SHADER);
        $input->callbacks->include_local = function (): glsl_include_result_t {
            $result = new glsl_include_result_t();
            $result->header_name = 'a.glsl';
            $result->header_data = "\n";
            $result->header_length = 1 << 20;

            return $result;
        };
        $shader = glslang_shader_create($input);

        return glslang_shader_preprocess($shader, $input);
    PHP;

    $kept = glslangChild($code);
    $off = glslangChild($code, 'glslang-include-length');

    expect($kept['threw'])->toBe('ValueError: An include result\'s header_length must be between 0 and the length of its header_data')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
