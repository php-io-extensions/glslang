<?php

declare(strict_types=1);

it('answers the same object for the same native program', function (): void {
    $program = glslang_program_create();

    expect(glslang_program_t::fromPointer($program->pointer()))->toBe($program);

    glslang_program_delete($program);
});

it('keeps a handle when another class boxes its address', function (): void {
    $program = glslang_program_create();
    $address = $program->pointer();

    glslang_mapper_t::fromPointer($address);

    expect($program->pointer())->toBe($address)
        ->and(glslang_program_t::fromPointer($address))->toBe($program);

    glslang_program_delete($program);
});

it('clears a handle on delete, and passes a second delete through', function (): void {
    $shader = glslang_shader_create(vulkanInput(VERTEX_SHADER));
    glslang_shader_delete($shader);
    glslang_shader_delete($shader);

    expect($shader->pointer())->toBe(0);
});

it('answers a handle holding NULL for fromPointer(0)', function (): void {
    expect(glslang_mapper_t::fromPointer(0)->pointer())->toBe(0);
});

it('refuses to clone or serialize a handle', function (): void {
    $mapper = glslang_glsl_mapper_create();

    expect(fn () => clone $mapper)->toThrow(Error::class)
        ->and(fn () => serialize($mapper))->toThrow(Exception::class);

    glslang_glsl_mapper_delete($mapper);
});
