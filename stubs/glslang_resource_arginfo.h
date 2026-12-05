/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 05e1fdc770c8eede1512f2f908601798287e1797 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_glslang_resource, 0, 0, glslang_resource_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_glslang_default_resource arginfo_glslang_resource

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_default_resource_string, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_decode_resource_limits, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, resources, glslang_resource_t, 0)
	ZEND_ARG_TYPE_INFO(0, config, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_glslang_resource_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(glslang_resource);
ZEND_FUNCTION(glslang_default_resource);
ZEND_FUNCTION(glslang_default_resource_string);
ZEND_FUNCTION(glslang_decode_resource_limits);
ZEND_METHOD(glslang_resource_t, __construct);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(glslang_resource, arginfo_glslang_resource)
	ZEND_FE(glslang_default_resource, arginfo_glslang_default_resource)
	ZEND_FE(glslang_default_resource_string, arginfo_glslang_default_resource_string)
	ZEND_FE(glslang_decode_resource_limits, arginfo_glslang_decode_resource_limits)
	ZEND_FE_END
};

static const zend_function_entry class_glslang_resource_t_methods[] = {
	ZEND_ME(glslang_resource_t, __construct, arginfo_class_glslang_resource_t___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_glslang_limits_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_limits_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_non_inductive_for_loops_default_value;
	ZVAL_FALSE(&property_non_inductive_for_loops_default_value);
	zend_string *property_non_inductive_for_loops_name = zend_string_init("non_inductive_for_loops", sizeof("non_inductive_for_loops") - 1, 1);
	zend_declare_typed_property(class_entry, property_non_inductive_for_loops_name, &property_non_inductive_for_loops_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_non_inductive_for_loops_name);

	zval property_while_loops_default_value;
	ZVAL_FALSE(&property_while_loops_default_value);
	zend_string *property_while_loops_name = zend_string_init("while_loops", sizeof("while_loops") - 1, 1);
	zend_declare_typed_property(class_entry, property_while_loops_name, &property_while_loops_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_while_loops_name);

	zval property_do_while_loops_default_value;
	ZVAL_FALSE(&property_do_while_loops_default_value);
	zend_string *property_do_while_loops_name = zend_string_init("do_while_loops", sizeof("do_while_loops") - 1, 1);
	zend_declare_typed_property(class_entry, property_do_while_loops_name, &property_do_while_loops_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_do_while_loops_name);

	zval property_general_uniform_indexing_default_value;
	ZVAL_FALSE(&property_general_uniform_indexing_default_value);
	zend_string *property_general_uniform_indexing_name = zend_string_init("general_uniform_indexing", sizeof("general_uniform_indexing") - 1, 1);
	zend_declare_typed_property(class_entry, property_general_uniform_indexing_name, &property_general_uniform_indexing_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_general_uniform_indexing_name);

	zval property_general_attribute_matrix_vector_indexing_default_value;
	ZVAL_FALSE(&property_general_attribute_matrix_vector_indexing_default_value);
	zend_string *property_general_attribute_matrix_vector_indexing_name = zend_string_init("general_attribute_matrix_vector_indexing", sizeof("general_attribute_matrix_vector_indexing") - 1, 1);
	zend_declare_typed_property(class_entry, property_general_attribute_matrix_vector_indexing_name, &property_general_attribute_matrix_vector_indexing_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_general_attribute_matrix_vector_indexing_name);

	zval property_general_varying_indexing_default_value;
	ZVAL_FALSE(&property_general_varying_indexing_default_value);
	zend_string *property_general_varying_indexing_name = zend_string_init("general_varying_indexing", sizeof("general_varying_indexing") - 1, 1);
	zend_declare_typed_property(class_entry, property_general_varying_indexing_name, &property_general_varying_indexing_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_general_varying_indexing_name);

	zval property_general_sampler_indexing_default_value;
	ZVAL_FALSE(&property_general_sampler_indexing_default_value);
	zend_string *property_general_sampler_indexing_name = zend_string_init("general_sampler_indexing", sizeof("general_sampler_indexing") - 1, 1);
	zend_declare_typed_property(class_entry, property_general_sampler_indexing_name, &property_general_sampler_indexing_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_general_sampler_indexing_name);

	zval property_general_variable_indexing_default_value;
	ZVAL_FALSE(&property_general_variable_indexing_default_value);
	zend_string *property_general_variable_indexing_name = zend_string_init("general_variable_indexing", sizeof("general_variable_indexing") - 1, 1);
	zend_declare_typed_property(class_entry, property_general_variable_indexing_name, &property_general_variable_indexing_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_general_variable_indexing_name);

	zval property_general_constant_matrix_vector_indexing_default_value;
	ZVAL_FALSE(&property_general_constant_matrix_vector_indexing_default_value);
	zend_string *property_general_constant_matrix_vector_indexing_name = zend_string_init("general_constant_matrix_vector_indexing", sizeof("general_constant_matrix_vector_indexing") - 1, 1);
	zend_declare_typed_property(class_entry, property_general_constant_matrix_vector_indexing_name, &property_general_constant_matrix_vector_indexing_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_general_constant_matrix_vector_indexing_name);

	return class_entry;
}

static zend_class_entry *register_class_glslang_resource_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_resource_t", class_glslang_resource_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_max_lights_default_value;
	ZVAL_LONG(&property_max_lights_default_value, 0);
	zend_string *property_max_lights_name = zend_string_init("max_lights", sizeof("max_lights") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_lights_name, &property_max_lights_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_lights_name);

	zval property_max_clip_planes_default_value;
	ZVAL_LONG(&property_max_clip_planes_default_value, 0);
	zend_string *property_max_clip_planes_name = zend_string_init("max_clip_planes", sizeof("max_clip_planes") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_clip_planes_name, &property_max_clip_planes_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_clip_planes_name);

	zval property_max_texture_units_default_value;
	ZVAL_LONG(&property_max_texture_units_default_value, 0);
	zend_string *property_max_texture_units_name = zend_string_init("max_texture_units", sizeof("max_texture_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_texture_units_name, &property_max_texture_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_texture_units_name);

	zval property_max_texture_coords_default_value;
	ZVAL_LONG(&property_max_texture_coords_default_value, 0);
	zend_string *property_max_texture_coords_name = zend_string_init("max_texture_coords", sizeof("max_texture_coords") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_texture_coords_name, &property_max_texture_coords_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_texture_coords_name);

	zval property_max_vertex_attribs_default_value;
	ZVAL_LONG(&property_max_vertex_attribs_default_value, 0);
	zend_string *property_max_vertex_attribs_name = zend_string_init("max_vertex_attribs", sizeof("max_vertex_attribs") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_attribs_name, &property_max_vertex_attribs_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_attribs_name);

	zval property_max_vertex_uniform_components_default_value;
	ZVAL_LONG(&property_max_vertex_uniform_components_default_value, 0);
	zend_string *property_max_vertex_uniform_components_name = zend_string_init("max_vertex_uniform_components", sizeof("max_vertex_uniform_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_uniform_components_name, &property_max_vertex_uniform_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_uniform_components_name);

	zval property_max_varying_floats_default_value;
	ZVAL_LONG(&property_max_varying_floats_default_value, 0);
	zend_string *property_max_varying_floats_name = zend_string_init("max_varying_floats", sizeof("max_varying_floats") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_varying_floats_name, &property_max_varying_floats_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_varying_floats_name);

	zval property_max_vertex_texture_image_units_default_value;
	ZVAL_LONG(&property_max_vertex_texture_image_units_default_value, 0);
	zend_string *property_max_vertex_texture_image_units_name = zend_string_init("max_vertex_texture_image_units", sizeof("max_vertex_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_texture_image_units_name, &property_max_vertex_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_texture_image_units_name);

	zval property_max_combined_texture_image_units_default_value;
	ZVAL_LONG(&property_max_combined_texture_image_units_default_value, 0);
	zend_string *property_max_combined_texture_image_units_name = zend_string_init("max_combined_texture_image_units", sizeof("max_combined_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_texture_image_units_name, &property_max_combined_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_texture_image_units_name);

	zval property_max_texture_image_units_default_value;
	ZVAL_LONG(&property_max_texture_image_units_default_value, 0);
	zend_string *property_max_texture_image_units_name = zend_string_init("max_texture_image_units", sizeof("max_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_texture_image_units_name, &property_max_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_texture_image_units_name);

	zval property_max_fragment_uniform_components_default_value;
	ZVAL_LONG(&property_max_fragment_uniform_components_default_value, 0);
	zend_string *property_max_fragment_uniform_components_name = zend_string_init("max_fragment_uniform_components", sizeof("max_fragment_uniform_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_uniform_components_name, &property_max_fragment_uniform_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_uniform_components_name);

	zval property_max_draw_buffers_default_value;
	ZVAL_LONG(&property_max_draw_buffers_default_value, 0);
	zend_string *property_max_draw_buffers_name = zend_string_init("max_draw_buffers", sizeof("max_draw_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_draw_buffers_name, &property_max_draw_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_draw_buffers_name);

	zval property_max_vertex_uniform_vectors_default_value;
	ZVAL_LONG(&property_max_vertex_uniform_vectors_default_value, 0);
	zend_string *property_max_vertex_uniform_vectors_name = zend_string_init("max_vertex_uniform_vectors", sizeof("max_vertex_uniform_vectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_uniform_vectors_name, &property_max_vertex_uniform_vectors_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_uniform_vectors_name);

	zval property_max_varying_vectors_default_value;
	ZVAL_LONG(&property_max_varying_vectors_default_value, 0);
	zend_string *property_max_varying_vectors_name = zend_string_init("max_varying_vectors", sizeof("max_varying_vectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_varying_vectors_name, &property_max_varying_vectors_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_varying_vectors_name);

	zval property_max_fragment_uniform_vectors_default_value;
	ZVAL_LONG(&property_max_fragment_uniform_vectors_default_value, 0);
	zend_string *property_max_fragment_uniform_vectors_name = zend_string_init("max_fragment_uniform_vectors", sizeof("max_fragment_uniform_vectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_uniform_vectors_name, &property_max_fragment_uniform_vectors_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_uniform_vectors_name);

	zval property_max_vertex_output_vectors_default_value;
	ZVAL_LONG(&property_max_vertex_output_vectors_default_value, 0);
	zend_string *property_max_vertex_output_vectors_name = zend_string_init("max_vertex_output_vectors", sizeof("max_vertex_output_vectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_output_vectors_name, &property_max_vertex_output_vectors_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_output_vectors_name);

	zval property_max_fragment_input_vectors_default_value;
	ZVAL_LONG(&property_max_fragment_input_vectors_default_value, 0);
	zend_string *property_max_fragment_input_vectors_name = zend_string_init("max_fragment_input_vectors", sizeof("max_fragment_input_vectors") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_input_vectors_name, &property_max_fragment_input_vectors_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_input_vectors_name);

	zval property_min_program_texel_offset_default_value;
	ZVAL_LONG(&property_min_program_texel_offset_default_value, 0);
	zend_string *property_min_program_texel_offset_name = zend_string_init("min_program_texel_offset", sizeof("min_program_texel_offset") - 1, 1);
	zend_declare_typed_property(class_entry, property_min_program_texel_offset_name, &property_min_program_texel_offset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_min_program_texel_offset_name);

	zval property_max_program_texel_offset_default_value;
	ZVAL_LONG(&property_max_program_texel_offset_default_value, 0);
	zend_string *property_max_program_texel_offset_name = zend_string_init("max_program_texel_offset", sizeof("max_program_texel_offset") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_program_texel_offset_name, &property_max_program_texel_offset_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_program_texel_offset_name);

	zval property_max_clip_distances_default_value;
	ZVAL_LONG(&property_max_clip_distances_default_value, 0);
	zend_string *property_max_clip_distances_name = zend_string_init("max_clip_distances", sizeof("max_clip_distances") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_clip_distances_name, &property_max_clip_distances_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_clip_distances_name);

	zval property_max_compute_work_group_count_x_default_value;
	ZVAL_LONG(&property_max_compute_work_group_count_x_default_value, 0);
	zend_string *property_max_compute_work_group_count_x_name = zend_string_init("max_compute_work_group_count_x", sizeof("max_compute_work_group_count_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_work_group_count_x_name, &property_max_compute_work_group_count_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_work_group_count_x_name);

	zval property_max_compute_work_group_count_y_default_value;
	ZVAL_LONG(&property_max_compute_work_group_count_y_default_value, 0);
	zend_string *property_max_compute_work_group_count_y_name = zend_string_init("max_compute_work_group_count_y", sizeof("max_compute_work_group_count_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_work_group_count_y_name, &property_max_compute_work_group_count_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_work_group_count_y_name);

	zval property_max_compute_work_group_count_z_default_value;
	ZVAL_LONG(&property_max_compute_work_group_count_z_default_value, 0);
	zend_string *property_max_compute_work_group_count_z_name = zend_string_init("max_compute_work_group_count_z", sizeof("max_compute_work_group_count_z") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_work_group_count_z_name, &property_max_compute_work_group_count_z_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_work_group_count_z_name);

	zval property_max_compute_work_group_size_x_default_value;
	ZVAL_LONG(&property_max_compute_work_group_size_x_default_value, 0);
	zend_string *property_max_compute_work_group_size_x_name = zend_string_init("max_compute_work_group_size_x", sizeof("max_compute_work_group_size_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_work_group_size_x_name, &property_max_compute_work_group_size_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_work_group_size_x_name);

	zval property_max_compute_work_group_size_y_default_value;
	ZVAL_LONG(&property_max_compute_work_group_size_y_default_value, 0);
	zend_string *property_max_compute_work_group_size_y_name = zend_string_init("max_compute_work_group_size_y", sizeof("max_compute_work_group_size_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_work_group_size_y_name, &property_max_compute_work_group_size_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_work_group_size_y_name);

	zval property_max_compute_work_group_size_z_default_value;
	ZVAL_LONG(&property_max_compute_work_group_size_z_default_value, 0);
	zend_string *property_max_compute_work_group_size_z_name = zend_string_init("max_compute_work_group_size_z", sizeof("max_compute_work_group_size_z") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_work_group_size_z_name, &property_max_compute_work_group_size_z_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_work_group_size_z_name);

	zval property_max_compute_uniform_components_default_value;
	ZVAL_LONG(&property_max_compute_uniform_components_default_value, 0);
	zend_string *property_max_compute_uniform_components_name = zend_string_init("max_compute_uniform_components", sizeof("max_compute_uniform_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_uniform_components_name, &property_max_compute_uniform_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_uniform_components_name);

	zval property_max_compute_texture_image_units_default_value;
	ZVAL_LONG(&property_max_compute_texture_image_units_default_value, 0);
	zend_string *property_max_compute_texture_image_units_name = zend_string_init("max_compute_texture_image_units", sizeof("max_compute_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_texture_image_units_name, &property_max_compute_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_texture_image_units_name);

	zval property_max_compute_image_uniforms_default_value;
	ZVAL_LONG(&property_max_compute_image_uniforms_default_value, 0);
	zend_string *property_max_compute_image_uniforms_name = zend_string_init("max_compute_image_uniforms", sizeof("max_compute_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_image_uniforms_name, &property_max_compute_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_image_uniforms_name);

	zval property_max_compute_atomic_counters_default_value;
	ZVAL_LONG(&property_max_compute_atomic_counters_default_value, 0);
	zend_string *property_max_compute_atomic_counters_name = zend_string_init("max_compute_atomic_counters", sizeof("max_compute_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_atomic_counters_name, &property_max_compute_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_atomic_counters_name);

	zval property_max_compute_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_compute_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_compute_atomic_counter_buffers_name = zend_string_init("max_compute_atomic_counter_buffers", sizeof("max_compute_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_compute_atomic_counter_buffers_name, &property_max_compute_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_compute_atomic_counter_buffers_name);

	zval property_max_varying_components_default_value;
	ZVAL_LONG(&property_max_varying_components_default_value, 0);
	zend_string *property_max_varying_components_name = zend_string_init("max_varying_components", sizeof("max_varying_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_varying_components_name, &property_max_varying_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_varying_components_name);

	zval property_max_vertex_output_components_default_value;
	ZVAL_LONG(&property_max_vertex_output_components_default_value, 0);
	zend_string *property_max_vertex_output_components_name = zend_string_init("max_vertex_output_components", sizeof("max_vertex_output_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_output_components_name, &property_max_vertex_output_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_output_components_name);

	zval property_max_geometry_input_components_default_value;
	ZVAL_LONG(&property_max_geometry_input_components_default_value, 0);
	zend_string *property_max_geometry_input_components_name = zend_string_init("max_geometry_input_components", sizeof("max_geometry_input_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_input_components_name, &property_max_geometry_input_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_input_components_name);

	zval property_max_geometry_output_components_default_value;
	ZVAL_LONG(&property_max_geometry_output_components_default_value, 0);
	zend_string *property_max_geometry_output_components_name = zend_string_init("max_geometry_output_components", sizeof("max_geometry_output_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_output_components_name, &property_max_geometry_output_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_output_components_name);

	zval property_max_fragment_input_components_default_value;
	ZVAL_LONG(&property_max_fragment_input_components_default_value, 0);
	zend_string *property_max_fragment_input_components_name = zend_string_init("max_fragment_input_components", sizeof("max_fragment_input_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_input_components_name, &property_max_fragment_input_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_input_components_name);

	zval property_max_image_units_default_value;
	ZVAL_LONG(&property_max_image_units_default_value, 0);
	zend_string *property_max_image_units_name = zend_string_init("max_image_units", sizeof("max_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_image_units_name, &property_max_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_image_units_name);

	zval property_max_combined_image_units_and_fragment_outputs_default_value;
	ZVAL_LONG(&property_max_combined_image_units_and_fragment_outputs_default_value, 0);
	zend_string *property_max_combined_image_units_and_fragment_outputs_name = zend_string_init("max_combined_image_units_and_fragment_outputs", sizeof("max_combined_image_units_and_fragment_outputs") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_image_units_and_fragment_outputs_name, &property_max_combined_image_units_and_fragment_outputs_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_image_units_and_fragment_outputs_name);

	zval property_max_combined_shader_output_resources_default_value;
	ZVAL_LONG(&property_max_combined_shader_output_resources_default_value, 0);
	zend_string *property_max_combined_shader_output_resources_name = zend_string_init("max_combined_shader_output_resources", sizeof("max_combined_shader_output_resources") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_shader_output_resources_name, &property_max_combined_shader_output_resources_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_shader_output_resources_name);

	zval property_max_image_samples_default_value;
	ZVAL_LONG(&property_max_image_samples_default_value, 0);
	zend_string *property_max_image_samples_name = zend_string_init("max_image_samples", sizeof("max_image_samples") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_image_samples_name, &property_max_image_samples_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_image_samples_name);

	zval property_max_vertex_image_uniforms_default_value;
	ZVAL_LONG(&property_max_vertex_image_uniforms_default_value, 0);
	zend_string *property_max_vertex_image_uniforms_name = zend_string_init("max_vertex_image_uniforms", sizeof("max_vertex_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_image_uniforms_name, &property_max_vertex_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_image_uniforms_name);

	zval property_max_tess_control_image_uniforms_default_value;
	ZVAL_LONG(&property_max_tess_control_image_uniforms_default_value, 0);
	zend_string *property_max_tess_control_image_uniforms_name = zend_string_init("max_tess_control_image_uniforms", sizeof("max_tess_control_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_image_uniforms_name, &property_max_tess_control_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_image_uniforms_name);

	zval property_max_tess_evaluation_image_uniforms_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_image_uniforms_default_value, 0);
	zend_string *property_max_tess_evaluation_image_uniforms_name = zend_string_init("max_tess_evaluation_image_uniforms", sizeof("max_tess_evaluation_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_image_uniforms_name, &property_max_tess_evaluation_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_image_uniforms_name);

	zval property_max_geometry_image_uniforms_default_value;
	ZVAL_LONG(&property_max_geometry_image_uniforms_default_value, 0);
	zend_string *property_max_geometry_image_uniforms_name = zend_string_init("max_geometry_image_uniforms", sizeof("max_geometry_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_image_uniforms_name, &property_max_geometry_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_image_uniforms_name);

	zval property_max_fragment_image_uniforms_default_value;
	ZVAL_LONG(&property_max_fragment_image_uniforms_default_value, 0);
	zend_string *property_max_fragment_image_uniforms_name = zend_string_init("max_fragment_image_uniforms", sizeof("max_fragment_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_image_uniforms_name, &property_max_fragment_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_image_uniforms_name);

	zval property_max_combined_image_uniforms_default_value;
	ZVAL_LONG(&property_max_combined_image_uniforms_default_value, 0);
	zend_string *property_max_combined_image_uniforms_name = zend_string_init("max_combined_image_uniforms", sizeof("max_combined_image_uniforms") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_image_uniforms_name, &property_max_combined_image_uniforms_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_image_uniforms_name);

	zval property_max_geometry_texture_image_units_default_value;
	ZVAL_LONG(&property_max_geometry_texture_image_units_default_value, 0);
	zend_string *property_max_geometry_texture_image_units_name = zend_string_init("max_geometry_texture_image_units", sizeof("max_geometry_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_texture_image_units_name, &property_max_geometry_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_texture_image_units_name);

	zval property_max_geometry_output_vertices_default_value;
	ZVAL_LONG(&property_max_geometry_output_vertices_default_value, 0);
	zend_string *property_max_geometry_output_vertices_name = zend_string_init("max_geometry_output_vertices", sizeof("max_geometry_output_vertices") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_output_vertices_name, &property_max_geometry_output_vertices_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_output_vertices_name);

	zval property_max_geometry_total_output_components_default_value;
	ZVAL_LONG(&property_max_geometry_total_output_components_default_value, 0);
	zend_string *property_max_geometry_total_output_components_name = zend_string_init("max_geometry_total_output_components", sizeof("max_geometry_total_output_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_total_output_components_name, &property_max_geometry_total_output_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_total_output_components_name);

	zval property_max_geometry_uniform_components_default_value;
	ZVAL_LONG(&property_max_geometry_uniform_components_default_value, 0);
	zend_string *property_max_geometry_uniform_components_name = zend_string_init("max_geometry_uniform_components", sizeof("max_geometry_uniform_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_uniform_components_name, &property_max_geometry_uniform_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_uniform_components_name);

	zval property_max_geometry_varying_components_default_value;
	ZVAL_LONG(&property_max_geometry_varying_components_default_value, 0);
	zend_string *property_max_geometry_varying_components_name = zend_string_init("max_geometry_varying_components", sizeof("max_geometry_varying_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_varying_components_name, &property_max_geometry_varying_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_varying_components_name);

	zval property_max_tess_control_input_components_default_value;
	ZVAL_LONG(&property_max_tess_control_input_components_default_value, 0);
	zend_string *property_max_tess_control_input_components_name = zend_string_init("max_tess_control_input_components", sizeof("max_tess_control_input_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_input_components_name, &property_max_tess_control_input_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_input_components_name);

	zval property_max_tess_control_output_components_default_value;
	ZVAL_LONG(&property_max_tess_control_output_components_default_value, 0);
	zend_string *property_max_tess_control_output_components_name = zend_string_init("max_tess_control_output_components", sizeof("max_tess_control_output_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_output_components_name, &property_max_tess_control_output_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_output_components_name);

	zval property_max_tess_control_texture_image_units_default_value;
	ZVAL_LONG(&property_max_tess_control_texture_image_units_default_value, 0);
	zend_string *property_max_tess_control_texture_image_units_name = zend_string_init("max_tess_control_texture_image_units", sizeof("max_tess_control_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_texture_image_units_name, &property_max_tess_control_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_texture_image_units_name);

	zval property_max_tess_control_uniform_components_default_value;
	ZVAL_LONG(&property_max_tess_control_uniform_components_default_value, 0);
	zend_string *property_max_tess_control_uniform_components_name = zend_string_init("max_tess_control_uniform_components", sizeof("max_tess_control_uniform_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_uniform_components_name, &property_max_tess_control_uniform_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_uniform_components_name);

	zval property_max_tess_control_total_output_components_default_value;
	ZVAL_LONG(&property_max_tess_control_total_output_components_default_value, 0);
	zend_string *property_max_tess_control_total_output_components_name = zend_string_init("max_tess_control_total_output_components", sizeof("max_tess_control_total_output_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_total_output_components_name, &property_max_tess_control_total_output_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_total_output_components_name);

	zval property_max_tess_evaluation_input_components_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_input_components_default_value, 0);
	zend_string *property_max_tess_evaluation_input_components_name = zend_string_init("max_tess_evaluation_input_components", sizeof("max_tess_evaluation_input_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_input_components_name, &property_max_tess_evaluation_input_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_input_components_name);

	zval property_max_tess_evaluation_output_components_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_output_components_default_value, 0);
	zend_string *property_max_tess_evaluation_output_components_name = zend_string_init("max_tess_evaluation_output_components", sizeof("max_tess_evaluation_output_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_output_components_name, &property_max_tess_evaluation_output_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_output_components_name);

	zval property_max_tess_evaluation_texture_image_units_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_texture_image_units_default_value, 0);
	zend_string *property_max_tess_evaluation_texture_image_units_name = zend_string_init("max_tess_evaluation_texture_image_units", sizeof("max_tess_evaluation_texture_image_units") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_texture_image_units_name, &property_max_tess_evaluation_texture_image_units_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_texture_image_units_name);

	zval property_max_tess_evaluation_uniform_components_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_uniform_components_default_value, 0);
	zend_string *property_max_tess_evaluation_uniform_components_name = zend_string_init("max_tess_evaluation_uniform_components", sizeof("max_tess_evaluation_uniform_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_uniform_components_name, &property_max_tess_evaluation_uniform_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_uniform_components_name);

	zval property_max_tess_patch_components_default_value;
	ZVAL_LONG(&property_max_tess_patch_components_default_value, 0);
	zend_string *property_max_tess_patch_components_name = zend_string_init("max_tess_patch_components", sizeof("max_tess_patch_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_patch_components_name, &property_max_tess_patch_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_patch_components_name);

	zval property_max_patch_vertices_default_value;
	ZVAL_LONG(&property_max_patch_vertices_default_value, 0);
	zend_string *property_max_patch_vertices_name = zend_string_init("max_patch_vertices", sizeof("max_patch_vertices") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_patch_vertices_name, &property_max_patch_vertices_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_patch_vertices_name);

	zval property_max_tess_gen_level_default_value;
	ZVAL_LONG(&property_max_tess_gen_level_default_value, 0);
	zend_string *property_max_tess_gen_level_name = zend_string_init("max_tess_gen_level", sizeof("max_tess_gen_level") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_gen_level_name, &property_max_tess_gen_level_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_gen_level_name);

	zval property_max_viewports_default_value;
	ZVAL_LONG(&property_max_viewports_default_value, 0);
	zend_string *property_max_viewports_name = zend_string_init("max_viewports", sizeof("max_viewports") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_viewports_name, &property_max_viewports_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_viewports_name);

	zval property_max_vertex_atomic_counters_default_value;
	ZVAL_LONG(&property_max_vertex_atomic_counters_default_value, 0);
	zend_string *property_max_vertex_atomic_counters_name = zend_string_init("max_vertex_atomic_counters", sizeof("max_vertex_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_atomic_counters_name, &property_max_vertex_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_atomic_counters_name);

	zval property_max_tess_control_atomic_counters_default_value;
	ZVAL_LONG(&property_max_tess_control_atomic_counters_default_value, 0);
	zend_string *property_max_tess_control_atomic_counters_name = zend_string_init("max_tess_control_atomic_counters", sizeof("max_tess_control_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_atomic_counters_name, &property_max_tess_control_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_atomic_counters_name);

	zval property_max_tess_evaluation_atomic_counters_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_atomic_counters_default_value, 0);
	zend_string *property_max_tess_evaluation_atomic_counters_name = zend_string_init("max_tess_evaluation_atomic_counters", sizeof("max_tess_evaluation_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_atomic_counters_name, &property_max_tess_evaluation_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_atomic_counters_name);

	zval property_max_geometry_atomic_counters_default_value;
	ZVAL_LONG(&property_max_geometry_atomic_counters_default_value, 0);
	zend_string *property_max_geometry_atomic_counters_name = zend_string_init("max_geometry_atomic_counters", sizeof("max_geometry_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_atomic_counters_name, &property_max_geometry_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_atomic_counters_name);

	zval property_max_fragment_atomic_counters_default_value;
	ZVAL_LONG(&property_max_fragment_atomic_counters_default_value, 0);
	zend_string *property_max_fragment_atomic_counters_name = zend_string_init("max_fragment_atomic_counters", sizeof("max_fragment_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_atomic_counters_name, &property_max_fragment_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_atomic_counters_name);

	zval property_max_combined_atomic_counters_default_value;
	ZVAL_LONG(&property_max_combined_atomic_counters_default_value, 0);
	zend_string *property_max_combined_atomic_counters_name = zend_string_init("max_combined_atomic_counters", sizeof("max_combined_atomic_counters") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_atomic_counters_name, &property_max_combined_atomic_counters_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_atomic_counters_name);

	zval property_max_atomic_counter_bindings_default_value;
	ZVAL_LONG(&property_max_atomic_counter_bindings_default_value, 0);
	zend_string *property_max_atomic_counter_bindings_name = zend_string_init("max_atomic_counter_bindings", sizeof("max_atomic_counter_bindings") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_atomic_counter_bindings_name, &property_max_atomic_counter_bindings_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_atomic_counter_bindings_name);

	zval property_max_vertex_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_vertex_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_vertex_atomic_counter_buffers_name = zend_string_init("max_vertex_atomic_counter_buffers", sizeof("max_vertex_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_vertex_atomic_counter_buffers_name, &property_max_vertex_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_vertex_atomic_counter_buffers_name);

	zval property_max_tess_control_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_tess_control_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_tess_control_atomic_counter_buffers_name = zend_string_init("max_tess_control_atomic_counter_buffers", sizeof("max_tess_control_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_control_atomic_counter_buffers_name, &property_max_tess_control_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_control_atomic_counter_buffers_name);

	zval property_max_tess_evaluation_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_tess_evaluation_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_tess_evaluation_atomic_counter_buffers_name = zend_string_init("max_tess_evaluation_atomic_counter_buffers", sizeof("max_tess_evaluation_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_tess_evaluation_atomic_counter_buffers_name, &property_max_tess_evaluation_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_tess_evaluation_atomic_counter_buffers_name);

	zval property_max_geometry_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_geometry_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_geometry_atomic_counter_buffers_name = zend_string_init("max_geometry_atomic_counter_buffers", sizeof("max_geometry_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_geometry_atomic_counter_buffers_name, &property_max_geometry_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_geometry_atomic_counter_buffers_name);

	zval property_max_fragment_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_fragment_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_fragment_atomic_counter_buffers_name = zend_string_init("max_fragment_atomic_counter_buffers", sizeof("max_fragment_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_fragment_atomic_counter_buffers_name, &property_max_fragment_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_fragment_atomic_counter_buffers_name);

	zval property_max_combined_atomic_counter_buffers_default_value;
	ZVAL_LONG(&property_max_combined_atomic_counter_buffers_default_value, 0);
	zend_string *property_max_combined_atomic_counter_buffers_name = zend_string_init("max_combined_atomic_counter_buffers", sizeof("max_combined_atomic_counter_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_atomic_counter_buffers_name, &property_max_combined_atomic_counter_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_atomic_counter_buffers_name);

	zval property_max_atomic_counter_buffer_size_default_value;
	ZVAL_LONG(&property_max_atomic_counter_buffer_size_default_value, 0);
	zend_string *property_max_atomic_counter_buffer_size_name = zend_string_init("max_atomic_counter_buffer_size", sizeof("max_atomic_counter_buffer_size") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_atomic_counter_buffer_size_name, &property_max_atomic_counter_buffer_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_atomic_counter_buffer_size_name);

	zval property_max_transform_feedback_buffers_default_value;
	ZVAL_LONG(&property_max_transform_feedback_buffers_default_value, 0);
	zend_string *property_max_transform_feedback_buffers_name = zend_string_init("max_transform_feedback_buffers", sizeof("max_transform_feedback_buffers") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_transform_feedback_buffers_name, &property_max_transform_feedback_buffers_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_transform_feedback_buffers_name);

	zval property_max_transform_feedback_interleaved_components_default_value;
	ZVAL_LONG(&property_max_transform_feedback_interleaved_components_default_value, 0);
	zend_string *property_max_transform_feedback_interleaved_components_name = zend_string_init("max_transform_feedback_interleaved_components", sizeof("max_transform_feedback_interleaved_components") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_transform_feedback_interleaved_components_name, &property_max_transform_feedback_interleaved_components_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_transform_feedback_interleaved_components_name);

	zval property_max_cull_distances_default_value;
	ZVAL_LONG(&property_max_cull_distances_default_value, 0);
	zend_string *property_max_cull_distances_name = zend_string_init("max_cull_distances", sizeof("max_cull_distances") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_cull_distances_name, &property_max_cull_distances_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_cull_distances_name);

	zval property_max_combined_clip_and_cull_distances_default_value;
	ZVAL_LONG(&property_max_combined_clip_and_cull_distances_default_value, 0);
	zend_string *property_max_combined_clip_and_cull_distances_name = zend_string_init("max_combined_clip_and_cull_distances", sizeof("max_combined_clip_and_cull_distances") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_combined_clip_and_cull_distances_name, &property_max_combined_clip_and_cull_distances_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_combined_clip_and_cull_distances_name);

	zval property_max_samples_default_value;
	ZVAL_LONG(&property_max_samples_default_value, 0);
	zend_string *property_max_samples_name = zend_string_init("max_samples", sizeof("max_samples") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_samples_name, &property_max_samples_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_samples_name);

	zval property_max_mesh_output_vertices_nv_default_value;
	ZVAL_LONG(&property_max_mesh_output_vertices_nv_default_value, 0);
	zend_string *property_max_mesh_output_vertices_nv_name = zend_string_init("max_mesh_output_vertices_nv", sizeof("max_mesh_output_vertices_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_output_vertices_nv_name, &property_max_mesh_output_vertices_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_output_vertices_nv_name);

	zval property_max_mesh_output_primitives_nv_default_value;
	ZVAL_LONG(&property_max_mesh_output_primitives_nv_default_value, 0);
	zend_string *property_max_mesh_output_primitives_nv_name = zend_string_init("max_mesh_output_primitives_nv", sizeof("max_mesh_output_primitives_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_output_primitives_nv_name, &property_max_mesh_output_primitives_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_output_primitives_nv_name);

	zval property_max_mesh_work_group_size_x_nv_default_value;
	ZVAL_LONG(&property_max_mesh_work_group_size_x_nv_default_value, 0);
	zend_string *property_max_mesh_work_group_size_x_nv_name = zend_string_init("max_mesh_work_group_size_x_nv", sizeof("max_mesh_work_group_size_x_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_work_group_size_x_nv_name, &property_max_mesh_work_group_size_x_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_work_group_size_x_nv_name);

	zval property_max_mesh_work_group_size_y_nv_default_value;
	ZVAL_LONG(&property_max_mesh_work_group_size_y_nv_default_value, 0);
	zend_string *property_max_mesh_work_group_size_y_nv_name = zend_string_init("max_mesh_work_group_size_y_nv", sizeof("max_mesh_work_group_size_y_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_work_group_size_y_nv_name, &property_max_mesh_work_group_size_y_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_work_group_size_y_nv_name);

	zval property_max_mesh_work_group_size_z_nv_default_value;
	ZVAL_LONG(&property_max_mesh_work_group_size_z_nv_default_value, 0);
	zend_string *property_max_mesh_work_group_size_z_nv_name = zend_string_init("max_mesh_work_group_size_z_nv", sizeof("max_mesh_work_group_size_z_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_work_group_size_z_nv_name, &property_max_mesh_work_group_size_z_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_work_group_size_z_nv_name);

	zval property_max_task_work_group_size_x_nv_default_value;
	ZVAL_LONG(&property_max_task_work_group_size_x_nv_default_value, 0);
	zend_string *property_max_task_work_group_size_x_nv_name = zend_string_init("max_task_work_group_size_x_nv", sizeof("max_task_work_group_size_x_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_task_work_group_size_x_nv_name, &property_max_task_work_group_size_x_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_task_work_group_size_x_nv_name);

	zval property_max_task_work_group_size_y_nv_default_value;
	ZVAL_LONG(&property_max_task_work_group_size_y_nv_default_value, 0);
	zend_string *property_max_task_work_group_size_y_nv_name = zend_string_init("max_task_work_group_size_y_nv", sizeof("max_task_work_group_size_y_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_task_work_group_size_y_nv_name, &property_max_task_work_group_size_y_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_task_work_group_size_y_nv_name);

	zval property_max_task_work_group_size_z_nv_default_value;
	ZVAL_LONG(&property_max_task_work_group_size_z_nv_default_value, 0);
	zend_string *property_max_task_work_group_size_z_nv_name = zend_string_init("max_task_work_group_size_z_nv", sizeof("max_task_work_group_size_z_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_task_work_group_size_z_nv_name, &property_max_task_work_group_size_z_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_task_work_group_size_z_nv_name);

	zval property_max_mesh_view_count_nv_default_value;
	ZVAL_LONG(&property_max_mesh_view_count_nv_default_value, 0);
	zend_string *property_max_mesh_view_count_nv_name = zend_string_init("max_mesh_view_count_nv", sizeof("max_mesh_view_count_nv") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_view_count_nv_name, &property_max_mesh_view_count_nv_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_view_count_nv_name);

	zval property_max_mesh_output_vertices_ext_default_value;
	ZVAL_LONG(&property_max_mesh_output_vertices_ext_default_value, 0);
	zend_string *property_max_mesh_output_vertices_ext_name = zend_string_init("max_mesh_output_vertices_ext", sizeof("max_mesh_output_vertices_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_output_vertices_ext_name, &property_max_mesh_output_vertices_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_output_vertices_ext_name);

	zval property_max_mesh_output_primitives_ext_default_value;
	ZVAL_LONG(&property_max_mesh_output_primitives_ext_default_value, 0);
	zend_string *property_max_mesh_output_primitives_ext_name = zend_string_init("max_mesh_output_primitives_ext", sizeof("max_mesh_output_primitives_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_output_primitives_ext_name, &property_max_mesh_output_primitives_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_output_primitives_ext_name);

	zval property_max_mesh_work_group_size_x_ext_default_value;
	ZVAL_LONG(&property_max_mesh_work_group_size_x_ext_default_value, 0);
	zend_string *property_max_mesh_work_group_size_x_ext_name = zend_string_init("max_mesh_work_group_size_x_ext", sizeof("max_mesh_work_group_size_x_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_work_group_size_x_ext_name, &property_max_mesh_work_group_size_x_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_work_group_size_x_ext_name);

	zval property_max_mesh_work_group_size_y_ext_default_value;
	ZVAL_LONG(&property_max_mesh_work_group_size_y_ext_default_value, 0);
	zend_string *property_max_mesh_work_group_size_y_ext_name = zend_string_init("max_mesh_work_group_size_y_ext", sizeof("max_mesh_work_group_size_y_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_work_group_size_y_ext_name, &property_max_mesh_work_group_size_y_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_work_group_size_y_ext_name);

	zval property_max_mesh_work_group_size_z_ext_default_value;
	ZVAL_LONG(&property_max_mesh_work_group_size_z_ext_default_value, 0);
	zend_string *property_max_mesh_work_group_size_z_ext_name = zend_string_init("max_mesh_work_group_size_z_ext", sizeof("max_mesh_work_group_size_z_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_work_group_size_z_ext_name, &property_max_mesh_work_group_size_z_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_work_group_size_z_ext_name);

	zval property_max_task_work_group_size_x_ext_default_value;
	ZVAL_LONG(&property_max_task_work_group_size_x_ext_default_value, 0);
	zend_string *property_max_task_work_group_size_x_ext_name = zend_string_init("max_task_work_group_size_x_ext", sizeof("max_task_work_group_size_x_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_task_work_group_size_x_ext_name, &property_max_task_work_group_size_x_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_task_work_group_size_x_ext_name);

	zval property_max_task_work_group_size_y_ext_default_value;
	ZVAL_LONG(&property_max_task_work_group_size_y_ext_default_value, 0);
	zend_string *property_max_task_work_group_size_y_ext_name = zend_string_init("max_task_work_group_size_y_ext", sizeof("max_task_work_group_size_y_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_task_work_group_size_y_ext_name, &property_max_task_work_group_size_y_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_task_work_group_size_y_ext_name);

	zval property_max_task_work_group_size_z_ext_default_value;
	ZVAL_LONG(&property_max_task_work_group_size_z_ext_default_value, 0);
	zend_string *property_max_task_work_group_size_z_ext_name = zend_string_init("max_task_work_group_size_z_ext", sizeof("max_task_work_group_size_z_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_task_work_group_size_z_ext_name, &property_max_task_work_group_size_z_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_task_work_group_size_z_ext_name);

	zval property_max_mesh_view_count_ext_default_value;
	ZVAL_LONG(&property_max_mesh_view_count_ext_default_value, 0);
	zend_string *property_max_mesh_view_count_ext_name = zend_string_init("max_mesh_view_count_ext", sizeof("max_mesh_view_count_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_mesh_view_count_ext_name, &property_max_mesh_view_count_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_mesh_view_count_ext_name);

	zval property_max_dual_source_draw_buffers_ext_default_value;
	ZVAL_LONG(&property_max_dual_source_draw_buffers_ext_default_value, 0);
	zend_string *property_max_dual_source_draw_buffers_ext_name = zend_string_init("max_dual_source_draw_buffers_ext", sizeof("max_dual_source_draw_buffers_ext") - 1, 1);
	zend_declare_typed_property(class_entry, property_max_dual_source_draw_buffers_ext_name, &property_max_dual_source_draw_buffers_ext_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_max_dual_source_draw_buffers_ext_name);

	zval property_limits_default_value;
	ZVAL_UNDEF(&property_limits_default_value);
	zend_string *property_limits_name = zend_string_init("limits", sizeof("limits") - 1, 1);
	zend_string *property_limits_class_glslang_limits_t = zend_string_init("glslang_limits_t", sizeof("glslang_limits_t")-1, 1);
	zend_declare_typed_property(class_entry, property_limits_name, &property_limits_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_limits_class_glslang_limits_t, 0, 0));
	zend_string_release(property_limits_name);

	return class_entry;
}
