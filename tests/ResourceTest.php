<?php

declare(strict_types=1);

it('copies the default resources, limits included', function (): void {
    $resource = glslang_default_resource();

    expect($resource->max_draw_buffers)->toBeGreaterThan(0)
        ->and($resource->limits)->toBeInstanceOf(glslang_limits_t::class)
        ->and($resource->limits->while_loops)->toBeTrue();
});

it('decodes the default resource string into the default resources', function (): void {
    $decoded = new glslang_resource_t();
    glslang_decode_resource_limits($decoded, glslang_default_resource_string());

    expect($decoded)->toEqual(glslang_default_resource());
});

it('decodes one limit and leaves the rest', function (): void {
    $resource = glslang_default_resource();
    glslang_decode_resource_limits($resource, "MaxDrawBuffers 3\nwhileLoops 0\n");

    expect($resource->max_draw_buffers)->toBe(3)
        ->and($resource->limits->while_loops)->toBeFalse()
        ->and($resource->max_lights)->toBe(glslang_default_resource()->max_lights);
});

it('builds a zeroed resource with its limits', function (): void {
    $resource = new glslang_resource_t();

    expect($resource->max_lights)->toBe(0)
        ->and($resource->limits->while_loops)->toBeFalse();
});

it('reports the library version', function (): void {
    glslang_get_version($version);

    expect($version)->toBeInstanceOf(glslang_version_t::class)
        ->and($version->major)->toBeGreaterThanOrEqual(15);
});
