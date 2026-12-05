#include "runtime.h"
#include "../stubs/glslang_resource_arginfo.h"

zend_class_entry *phpglslang_ce_glslang_resource_t;
zend_class_entry *phpglslang_ce_glslang_limits_t;

/* The int fields of glslang_resource_t, in C order. max_dual_source_draw_buffers_ext is the anonymous union's
 * int, which maxDualSourceDrawBuffersEXT names too. */
#define PHPGLSLANG_RESOURCE_INTS(X) \
	X(max_lights) X(max_clip_planes) X(max_texture_units) X(max_texture_coords) X(max_vertex_attribs) \
	X(max_vertex_uniform_components) X(max_varying_floats) X(max_vertex_texture_image_units) \
	X(max_combined_texture_image_units) X(max_texture_image_units) X(max_fragment_uniform_components) \
	X(max_draw_buffers) X(max_vertex_uniform_vectors) X(max_varying_vectors) X(max_fragment_uniform_vectors) \
	X(max_vertex_output_vectors) X(max_fragment_input_vectors) X(min_program_texel_offset) \
	X(max_program_texel_offset) X(max_clip_distances) X(max_compute_work_group_count_x) \
	X(max_compute_work_group_count_y) X(max_compute_work_group_count_z) X(max_compute_work_group_size_x) \
	X(max_compute_work_group_size_y) X(max_compute_work_group_size_z) X(max_compute_uniform_components) \
	X(max_compute_texture_image_units) X(max_compute_image_uniforms) X(max_compute_atomic_counters) \
	X(max_compute_atomic_counter_buffers) X(max_varying_components) X(max_vertex_output_components) \
	X(max_geometry_input_components) X(max_geometry_output_components) X(max_fragment_input_components) \
	X(max_image_units) X(max_combined_image_units_and_fragment_outputs) X(max_combined_shader_output_resources) \
	X(max_image_samples) X(max_vertex_image_uniforms) X(max_tess_control_image_uniforms) \
	X(max_tess_evaluation_image_uniforms) X(max_geometry_image_uniforms) X(max_fragment_image_uniforms) \
	X(max_combined_image_uniforms) X(max_geometry_texture_image_units) X(max_geometry_output_vertices) \
	X(max_geometry_total_output_components) X(max_geometry_uniform_components) X(max_geometry_varying_components) \
	X(max_tess_control_input_components) X(max_tess_control_output_components) \
	X(max_tess_control_texture_image_units) X(max_tess_control_uniform_components) \
	X(max_tess_control_total_output_components) X(max_tess_evaluation_input_components) \
	X(max_tess_evaluation_output_components) X(max_tess_evaluation_texture_image_units) \
	X(max_tess_evaluation_uniform_components) X(max_tess_patch_components) X(max_patch_vertices) \
	X(max_tess_gen_level) X(max_viewports) X(max_vertex_atomic_counters) X(max_tess_control_atomic_counters) \
	X(max_tess_evaluation_atomic_counters) X(max_geometry_atomic_counters) X(max_fragment_atomic_counters) \
	X(max_combined_atomic_counters) X(max_atomic_counter_bindings) X(max_vertex_atomic_counter_buffers) \
	X(max_tess_control_atomic_counter_buffers) X(max_tess_evaluation_atomic_counter_buffers) \
	X(max_geometry_atomic_counter_buffers) X(max_fragment_atomic_counter_buffers) \
	X(max_combined_atomic_counter_buffers) X(max_atomic_counter_buffer_size) X(max_transform_feedback_buffers) \
	X(max_transform_feedback_interleaved_components) X(max_cull_distances) X(max_combined_clip_and_cull_distances) \
	X(max_samples) X(max_mesh_output_vertices_nv) X(max_mesh_output_primitives_nv) \
	X(max_mesh_work_group_size_x_nv) X(max_mesh_work_group_size_y_nv) X(max_mesh_work_group_size_z_nv) \
	X(max_task_work_group_size_x_nv) X(max_task_work_group_size_y_nv) X(max_task_work_group_size_z_nv) \
	X(max_mesh_view_count_nv) X(max_mesh_output_vertices_ext) X(max_mesh_output_primitives_ext) \
	X(max_mesh_work_group_size_x_ext) X(max_mesh_work_group_size_y_ext) X(max_mesh_work_group_size_z_ext) \
	X(max_task_work_group_size_x_ext) X(max_task_work_group_size_y_ext) X(max_task_work_group_size_z_ext) \
	X(max_mesh_view_count_ext) X(max_dual_source_draw_buffers_ext)

#define PHPGLSLANG_LIMITS_BOOLS(X) \
	X(non_inductive_for_loops) X(while_loops) X(do_while_loops) X(general_uniform_indexing) \
	X(general_attribute_matrix_vector_indexing) X(general_varying_indexing) X(general_sampler_indexing) \
	X(general_variable_indexing) X(general_constant_matrix_vector_indexing)

void phpglslang_resource_in(zend_object *obj, glslang_resource_t *out)
{
	zval rv, *limits;

	memset(out, 0, sizeof(*out));
#define PHPGLSLANG_IN_INT(f) out->f = (int) phpglslang_long_prop(obj, ZEND_STRL(#f));
	PHPGLSLANG_RESOURCE_INTS(PHPGLSLANG_IN_INT)
#undef PHPGLSLANG_IN_INT
	if (EG(exception)) {
		return;
	}
	limits = phpglslang_prop(obj, ZEND_STRL("limits"), &rv);
	if (limits == NULL) {
		return;
	}
#define PHPGLSLANG_IN_BOOL(f) out->limits.f = phpglslang_bool_prop(Z_OBJ_P(limits), ZEND_STRL(#f));
	PHPGLSLANG_LIMITS_BOOLS(PHPGLSLANG_IN_BOOL)
#undef PHPGLSLANG_IN_BOOL
}

void phpglslang_resource_out(zval *rv, const glslang_resource_t *in)
{
	zval limits;

#define PHPGLSLANG_OUT_INT(f) PHPGLSLANG_SET_LONG(rv, #f, in->f);
	PHPGLSLANG_RESOURCE_INTS(PHPGLSLANG_OUT_INT)
#undef PHPGLSLANG_OUT_INT
	object_init_ex(&limits, phpglslang_ce_glslang_limits_t);
#define PHPGLSLANG_OUT_BOOL(f) PHPGLSLANG_SET_BOOL(&limits, #f, in->limits.f);
	PHPGLSLANG_LIMITS_BOOLS(PHPGLSLANG_OUT_BOOL)
#undef PHPGLSLANG_OUT_BOOL
	zend_update_property(Z_OBJCE_P(rv), Z_OBJ_P(rv), ZEND_STRL("limits"), &limits);
	zval_ptr_dtor(&limits);
}

ZEND_METHOD(glslang_resource_t, __construct)
{
	zval limits;

	ZEND_PARSE_PARAMETERS_NONE();

	object_init_ex(&limits, phpglslang_ce_glslang_limits_t);
	zend_update_property(phpglslang_ce_glslang_resource_t, Z_OBJ_P(ZEND_THIS), ZEND_STRL("limits"), &limits);
	zval_ptr_dtor(&limits);
}

ZEND_FUNCTION(glslang_resource)
{
	ZEND_PARSE_PARAMETERS_NONE();

	object_init_ex(return_value, phpglslang_ce_glslang_resource_t);
	phpglslang_resource_out(return_value, glslang_resource());
}

ZEND_FUNCTION(glslang_default_resource)
{
	ZEND_PARSE_PARAMETERS_NONE();

	object_init_ex(return_value, phpglslang_ce_glslang_resource_t);
	phpglslang_resource_out(return_value, glslang_default_resource());
}

ZEND_FUNCTION(glslang_default_resource_string)
{
	ZEND_PARSE_PARAMETERS_NONE();

	/* glslang mallocs the string and hands it to the caller. */
	char *config = (char *) glslang_default_resource_string();
	RETVAL_STRING(config);
	free(config);
}

ZEND_FUNCTION(glslang_decode_resource_limits)
{
	zval *resources;
	zend_string *config;
	glslang_resource_t native;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(resources, phpglslang_ce_glslang_resource_t)
		Z_PARAM_STR(config)
	ZEND_PARSE_PARAMETERS_END();

	phpglslang_resource_in(Z_OBJ_P(resources), &native);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* glslang takes char*: it gets a copy it may write to. */
	char *copy = estrndup(ZSTR_VAL(config), ZSTR_LEN(config));
	glslang_decode_resource_limits(&native, copy);
	efree(copy);
	phpglslang_resource_out(resources, &native);
}

void phpglslang_register_glslang_resource(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpglslang_ce_glslang_limits_t = register_class_glslang_limits_t();
	phpglslang_struct_setup(phpglslang_ce_glslang_limits_t);
	phpglslang_ce_glslang_resource_t = register_class_glslang_resource_t();
	phpglslang_struct_setup(phpglslang_ce_glslang_resource_t);
}
