<?php

declare(strict_types=1);

if (! extension_loaded('glslang')) {
    throw new RuntimeException('The glslang extension is not loaded; run ./install-macos.sh or ./install-debian-trixie.sh');
}

glslang_initialize_process();

/** A Vulkan 1.2 / SPIR-V 1.5 input for $code at $stage, against glslang's default resources. */
function vulkanInput(string $code, int $stage = GLSLANG_STAGE_VERTEX): glslang_input_t
{
    $input = new glslang_input_t();
    $input->language = GLSLANG_SOURCE_GLSL;
    $input->stage = $stage;
    $input->client = GLSLANG_CLIENT_VULKAN;
    $input->client_version = GLSLANG_TARGET_VULKAN_1_2;
    $input->target_language = GLSLANG_TARGET_SPV;
    $input->target_language_version = GLSLANG_TARGET_SPV_1_5;
    $input->code = $code;
    $input->default_version = 100;
    $input->default_profile = GLSLANG_NO_PROFILE;
    $input->messages = GLSLANG_MSG_DEFAULT_BIT;
    $input->resource = glslang_default_resource();

    return $input;
}

/**
 * Preprocesses, parses and links $input, and answers the linked program with its shader.
 *
 * @return array{0: glslang_program_t, 1: glslang_shader_t}
 */
function linkedProgram(glslang_input_t $input): array
{
    $shader = glslang_shader_create($input) ?? throw new RuntimeException('glslang_shader_create answered null');
    glslang_shader_preprocess($shader, $input) === 1 || throw new RuntimeException('preprocess: '.glslang_shader_get_info_log($shader));
    glslang_shader_parse($shader, $input) === 1 || throw new RuntimeException('parse: '.glslang_shader_get_info_log($shader));
    $program = glslang_program_create();
    glslang_program_add_shader($program, $shader);
    glslang_program_link($program, GLSLANG_MSG_SPV_RULES_BIT | GLSLANG_MSG_VULKAN_RULES_BIT) === 1
        || throw new RuntimeException('link: '.glslang_program_get_info_log($program));

    return [$program, $shader];
}

const VERTEX_SHADER = <<<'GLSL'
#version 450
layout(location = 0) in vec2 position;
void main() { gl_Position = vec4(position, 0.0, 1.0); }
GLSL;

/** A vertex shader that includes "a.glsl" through the include callbacks. */
const INCLUDING_SHADER = "#version 450\n#extension GL_GOOGLE_include_directive : require\n#include \"a.glsl\"\nvoid main() {}\n";

/** Signal numbers a child process dies by. */
const PROBE_SIGSEGV = 11;

/**
 * Skips a tests/Probes test unless the loaded ext-glslang is a probe build (--enable-glslang-probes),
 * the only build where env PHPGLSLANG_PROBE_OFF turns a kept refusal off.
 */
function requireProbeBuild(): void
{
    if (! defined('PHPGLSLANG_PROBES')) {
        test()->markTestSkipped('ext-glslang is not a probe build (configure --enable-glslang-probes): PHPGLSLANG_PROBES is undefined');
    }
}

/**
 * Runs $code in a child of this PHP, with no ini file and ext-glslang alone, after glslang_initialize_process()
 * and with vulkanInput(), linkedProgram(), VERTEX_SHADER and INCLUDING_SHADER defined. The code is a function
 * body: what it returns comes back as 'result' (JSON), a throw as 'threw' ("Class: message"). $siteOff names
 * the kept site env PHPGLSLANG_PROBE_OFF turns off (a probe build only); null keeps every site. On macOS the
 * child runs under libgmalloc with Zend's allocator off, so a read of freed or short memory faults.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function glslangChild(string $code, ?string $siteOff = null): array
{
    $pest = __FILE__;
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    require '{$pest}';
    try {
        \$result = (static function () {
    {$code}
        })();
        echo "\\nRESULT ", json_encode(\$result, JSON_PARTIAL_OUTPUT_ON_ERROR), "\\n";
    } catch (Throwable \$t) {
        echo "\\nREFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $base = tempnam(sys_get_temp_dir(), 'glslang-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPGLSLANG_PROBE_OFF'], $env['DYLD_INSERT_LIBRARIES'], $env['USE_ZEND_ALLOC']);
    $env['XDEBUG_MODE'] = 'off';
    if ($siteOff !== null) {
        $env['PHPGLSLANG_PROBE_OFF'] = $siteOff;
    }
    if (PHP_OS_FAMILY === 'Darwin') {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
    }

    // -n and this module alone, as ext-vulkan's probes: the child holds glslang and nothing else that could
    // change how its crash ends.
    $process = proc_open([PHP_BINARY, '-n', '-d', 'memory_limit=256M', '-d', 'extension='.ini_get('extension_dir').'/glslang.so', $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    do {
        $status = proc_get_status($process);
    } while ($status['running'] && usleep(10_000) === null);
    proc_close($process);
    @unlink($base);
    @unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'exit' => $status['signaled'] ? null : $status['exitcode'],
        'result' => preg_match('/^RESULT (.*)$/m', $stdout, $m) === 1 ? json_decode($m[1], true) : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stdout' => $stdout,
        'stderr' => $stderr,
    ];
}
