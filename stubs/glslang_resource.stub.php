<?php

/** @generate-class-entries */

/** A copy of glslang_limits_t, the limits part of a glslang_resource_t. */
final class glslang_limits_t
{
    public bool $non_inductive_for_loops = false;
    public bool $while_loops = false;
    public bool $do_while_loops = false;
    public bool $general_uniform_indexing = false;
    public bool $general_attribute_matrix_vector_indexing = false;
    public bool $general_varying_indexing = false;
    public bool $general_sampler_indexing = false;
    public bool $general_variable_indexing = false;
    public bool $general_constant_matrix_vector_indexing = false;
}

/**
 * A copy of glslang_resource_t, the TBuiltInResource limits a shader is preprocessed and parsed against.
 * max_dual_source_draw_buffers_ext is the one int of glslang's anonymous union with maxDualSourceDrawBuffersEXT,
 * the old spelling it keeps. The constructor fills $limits with a glslang_limits_t.
 */
final class glslang_resource_t
{
    public int $max_lights = 0;
    public int $max_clip_planes = 0;
    public int $max_texture_units = 0;
    public int $max_texture_coords = 0;
    public int $max_vertex_attribs = 0;
    public int $max_vertex_uniform_components = 0;
    public int $max_varying_floats = 0;
    public int $max_vertex_texture_image_units = 0;
    public int $max_combined_texture_image_units = 0;
    public int $max_texture_image_units = 0;
    public int $max_fragment_uniform_components = 0;
    public int $max_draw_buffers = 0;
    public int $max_vertex_uniform_vectors = 0;
    public int $max_varying_vectors = 0;
    public int $max_fragment_uniform_vectors = 0;
    public int $max_vertex_output_vectors = 0;
    public int $max_fragment_input_vectors = 0;
    public int $min_program_texel_offset = 0;
    public int $max_program_texel_offset = 0;
    public int $max_clip_distances = 0;
    public int $max_compute_work_group_count_x = 0;
    public int $max_compute_work_group_count_y = 0;
    public int $max_compute_work_group_count_z = 0;
    public int $max_compute_work_group_size_x = 0;
    public int $max_compute_work_group_size_y = 0;
    public int $max_compute_work_group_size_z = 0;
    public int $max_compute_uniform_components = 0;
    public int $max_compute_texture_image_units = 0;
    public int $max_compute_image_uniforms = 0;
    public int $max_compute_atomic_counters = 0;
    public int $max_compute_atomic_counter_buffers = 0;
    public int $max_varying_components = 0;
    public int $max_vertex_output_components = 0;
    public int $max_geometry_input_components = 0;
    public int $max_geometry_output_components = 0;
    public int $max_fragment_input_components = 0;
    public int $max_image_units = 0;
    public int $max_combined_image_units_and_fragment_outputs = 0;
    public int $max_combined_shader_output_resources = 0;
    public int $max_image_samples = 0;
    public int $max_vertex_image_uniforms = 0;
    public int $max_tess_control_image_uniforms = 0;
    public int $max_tess_evaluation_image_uniforms = 0;
    public int $max_geometry_image_uniforms = 0;
    public int $max_fragment_image_uniforms = 0;
    public int $max_combined_image_uniforms = 0;
    public int $max_geometry_texture_image_units = 0;
    public int $max_geometry_output_vertices = 0;
    public int $max_geometry_total_output_components = 0;
    public int $max_geometry_uniform_components = 0;
    public int $max_geometry_varying_components = 0;
    public int $max_tess_control_input_components = 0;
    public int $max_tess_control_output_components = 0;
    public int $max_tess_control_texture_image_units = 0;
    public int $max_tess_control_uniform_components = 0;
    public int $max_tess_control_total_output_components = 0;
    public int $max_tess_evaluation_input_components = 0;
    public int $max_tess_evaluation_output_components = 0;
    public int $max_tess_evaluation_texture_image_units = 0;
    public int $max_tess_evaluation_uniform_components = 0;
    public int $max_tess_patch_components = 0;
    public int $max_patch_vertices = 0;
    public int $max_tess_gen_level = 0;
    public int $max_viewports = 0;
    public int $max_vertex_atomic_counters = 0;
    public int $max_tess_control_atomic_counters = 0;
    public int $max_tess_evaluation_atomic_counters = 0;
    public int $max_geometry_atomic_counters = 0;
    public int $max_fragment_atomic_counters = 0;
    public int $max_combined_atomic_counters = 0;
    public int $max_atomic_counter_bindings = 0;
    public int $max_vertex_atomic_counter_buffers = 0;
    public int $max_tess_control_atomic_counter_buffers = 0;
    public int $max_tess_evaluation_atomic_counter_buffers = 0;
    public int $max_geometry_atomic_counter_buffers = 0;
    public int $max_fragment_atomic_counter_buffers = 0;
    public int $max_combined_atomic_counter_buffers = 0;
    public int $max_atomic_counter_buffer_size = 0;
    public int $max_transform_feedback_buffers = 0;
    public int $max_transform_feedback_interleaved_components = 0;
    public int $max_cull_distances = 0;
    public int $max_combined_clip_and_cull_distances = 0;
    public int $max_samples = 0;
    public int $max_mesh_output_vertices_nv = 0;
    public int $max_mesh_output_primitives_nv = 0;
    public int $max_mesh_work_group_size_x_nv = 0;
    public int $max_mesh_work_group_size_y_nv = 0;
    public int $max_mesh_work_group_size_z_nv = 0;
    public int $max_task_work_group_size_x_nv = 0;
    public int $max_task_work_group_size_y_nv = 0;
    public int $max_task_work_group_size_z_nv = 0;
    public int $max_mesh_view_count_nv = 0;
    public int $max_mesh_output_vertices_ext = 0;
    public int $max_mesh_output_primitives_ext = 0;
    public int $max_mesh_work_group_size_x_ext = 0;
    public int $max_mesh_work_group_size_y_ext = 0;
    public int $max_mesh_work_group_size_z_ext = 0;
    public int $max_task_work_group_size_x_ext = 0;
    public int $max_task_work_group_size_y_ext = 0;
    public int $max_task_work_group_size_z_ext = 0;
    public int $max_mesh_view_count_ext = 0;
    public int $max_dual_source_draw_buffers_ext = 0;
    public glslang_limits_t $limits;

    public function __construct() {}
}

/** A copy of the resources glslang_resource() points at: the process-wide, writable set. */
function glslang_resource(): glslang_resource_t {}

/** A copy of glslang's default resources. */
function glslang_default_resource(): glslang_resource_t {}

/** The default resources as glslang's text configuration; the binding frees the string glslang allocates. */
function glslang_default_resource_string(): string {}

/** Decodes the text configuration $config into $resources. */
function glslang_decode_resource_limits(glslang_resource_t $resources, string $config): void {}
