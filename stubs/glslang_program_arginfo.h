/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 74b0d78a10a6b50ec48dc827604659325bc41927 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_glslang_program_create, 0, 0, glslang_program_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_add_shader, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_link, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(0, messages, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_add_source_text, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(0, stage, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_set_source_file, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(0, stage, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, file, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_map_io, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_map_io_with_resolver_and_mapper, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_OBJ_INFO(0, resolver, glslang_resolver_t, 1)
	ZEND_ARG_OBJ_INFO(0, mapper, glslang_mapper_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_SPIRV_generate, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(0, stage, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_SPIRV_generate_with_options, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(0, stage, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, spv_options, glslang_spv_options_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_glslang_program_SPIRV_get_size arginfo_glslang_program_map_io

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_SPIRV_get, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(1, out, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_glslang_program_SPIRV_get_ptr arginfo_glslang_program_map_io

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_SPIRV_get_messages, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_program_get_info_log, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_glslang_program_get_info_debug_log arginfo_glslang_program_get_info_log

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_glslang_glsl_mapper_create, 0, 0, glslang_mapper_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_glsl_mapper_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, mapper, glslang_mapper_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_glslang_glsl_resolver_create, 0, 2, glslang_resolver_t, 0)
	ZEND_ARG_OBJ_INFO(0, program, glslang_program_t, 0)
	ZEND_ARG_TYPE_INFO(0, stage, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_glsl_resolver_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, resolver, glslang_resolver_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_glslang_program_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_glslang_program_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_glslang_program_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_glslang_mapper_t___construct arginfo_class_glslang_program_t___construct

#define arginfo_class_glslang_mapper_t_pointer arginfo_class_glslang_program_t_pointer

#define arginfo_class_glslang_mapper_t_fromPointer arginfo_class_glslang_program_t_fromPointer

#define arginfo_class_glslang_resolver_t___construct arginfo_class_glslang_program_t___construct

#define arginfo_class_glslang_resolver_t_pointer arginfo_class_glslang_program_t_pointer

#define arginfo_class_glslang_resolver_t_fromPointer arginfo_class_glslang_program_t_fromPointer

ZEND_FUNCTION(glslang_program_create);
ZEND_FUNCTION(glslang_program_delete);
ZEND_FUNCTION(glslang_program_add_shader);
ZEND_FUNCTION(glslang_program_link);
ZEND_FUNCTION(glslang_program_add_source_text);
ZEND_FUNCTION(glslang_program_set_source_file);
ZEND_FUNCTION(glslang_program_map_io);
ZEND_FUNCTION(glslang_program_map_io_with_resolver_and_mapper);
ZEND_FUNCTION(glslang_program_SPIRV_generate);
ZEND_FUNCTION(glslang_program_SPIRV_generate_with_options);
ZEND_FUNCTION(glslang_program_SPIRV_get_size);
ZEND_FUNCTION(glslang_program_SPIRV_get);
ZEND_FUNCTION(glslang_program_SPIRV_get_ptr);
ZEND_FUNCTION(glslang_program_SPIRV_get_messages);
ZEND_FUNCTION(glslang_program_get_info_log);
ZEND_FUNCTION(glslang_program_get_info_debug_log);
ZEND_FUNCTION(glslang_glsl_mapper_create);
ZEND_FUNCTION(glslang_glsl_mapper_delete);
ZEND_FUNCTION(glslang_glsl_resolver_create);
ZEND_FUNCTION(glslang_glsl_resolver_delete);
ZEND_METHOD(glslang_program_t, __construct);
ZEND_METHOD(glslang_program_t, pointer);
ZEND_METHOD(glslang_program_t, fromPointer);
ZEND_METHOD(glslang_mapper_t, __construct);
ZEND_METHOD(glslang_mapper_t, pointer);
ZEND_METHOD(glslang_mapper_t, fromPointer);
ZEND_METHOD(glslang_resolver_t, __construct);
ZEND_METHOD(glslang_resolver_t, pointer);
ZEND_METHOD(glslang_resolver_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(glslang_program_create, arginfo_glslang_program_create)
	ZEND_FE(glslang_program_delete, arginfo_glslang_program_delete)
	ZEND_FE(glslang_program_add_shader, arginfo_glslang_program_add_shader)
	ZEND_FE(glslang_program_link, arginfo_glslang_program_link)
	ZEND_FE(glslang_program_add_source_text, arginfo_glslang_program_add_source_text)
	ZEND_FE(glslang_program_set_source_file, arginfo_glslang_program_set_source_file)
	ZEND_FE(glslang_program_map_io, arginfo_glslang_program_map_io)
	ZEND_FE(glslang_program_map_io_with_resolver_and_mapper, arginfo_glslang_program_map_io_with_resolver_and_mapper)
	ZEND_FE(glslang_program_SPIRV_generate, arginfo_glslang_program_SPIRV_generate)
	ZEND_FE(glslang_program_SPIRV_generate_with_options, arginfo_glslang_program_SPIRV_generate_with_options)
	ZEND_FE(glslang_program_SPIRV_get_size, arginfo_glslang_program_SPIRV_get_size)
	ZEND_FE(glslang_program_SPIRV_get, arginfo_glslang_program_SPIRV_get)
	ZEND_FE(glslang_program_SPIRV_get_ptr, arginfo_glslang_program_SPIRV_get_ptr)
	ZEND_FE(glslang_program_SPIRV_get_messages, arginfo_glslang_program_SPIRV_get_messages)
	ZEND_FE(glslang_program_get_info_log, arginfo_glslang_program_get_info_log)
	ZEND_FE(glslang_program_get_info_debug_log, arginfo_glslang_program_get_info_debug_log)
	ZEND_FE(glslang_glsl_mapper_create, arginfo_glslang_glsl_mapper_create)
	ZEND_FE(glslang_glsl_mapper_delete, arginfo_glslang_glsl_mapper_delete)
	ZEND_FE(glslang_glsl_resolver_create, arginfo_glslang_glsl_resolver_create)
	ZEND_FE(glslang_glsl_resolver_delete, arginfo_glslang_glsl_resolver_delete)
	ZEND_FE_END
};

static const zend_function_entry class_glslang_program_t_methods[] = {
	ZEND_ME(glslang_program_t, __construct, arginfo_class_glslang_program_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(glslang_program_t, pointer, arginfo_class_glslang_program_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(glslang_program_t, fromPointer, arginfo_class_glslang_program_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_glslang_mapper_t_methods[] = {
	ZEND_ME(glslang_mapper_t, __construct, arginfo_class_glslang_mapper_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(glslang_mapper_t, pointer, arginfo_class_glslang_mapper_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(glslang_mapper_t, fromPointer, arginfo_class_glslang_mapper_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_glslang_resolver_t_methods[] = {
	ZEND_ME(glslang_resolver_t, __construct, arginfo_class_glslang_resolver_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(glslang_resolver_t, pointer, arginfo_class_glslang_resolver_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(glslang_resolver_t, fromPointer, arginfo_class_glslang_resolver_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_glslang_program_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_program_t", class_glslang_program_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_glslang_mapper_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_mapper_t", class_glslang_mapper_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_glslang_resolver_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_resolver_t", class_glslang_resolver_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_glslang_spv_options_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_spv_options_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_generate_debug_info_default_value;
	ZVAL_FALSE(&property_generate_debug_info_default_value);
	zend_string *property_generate_debug_info_name = zend_string_init("generate_debug_info", sizeof("generate_debug_info") - 1, 1);
	zend_declare_typed_property(class_entry, property_generate_debug_info_name, &property_generate_debug_info_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_generate_debug_info_name);

	zval property_strip_debug_info_default_value;
	ZVAL_FALSE(&property_strip_debug_info_default_value);
	zend_string *property_strip_debug_info_name = zend_string_init("strip_debug_info", sizeof("strip_debug_info") - 1, 1);
	zend_declare_typed_property(class_entry, property_strip_debug_info_name, &property_strip_debug_info_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_strip_debug_info_name);

	zval property_disable_optimizer_default_value;
	ZVAL_FALSE(&property_disable_optimizer_default_value);
	zend_string *property_disable_optimizer_name = zend_string_init("disable_optimizer", sizeof("disable_optimizer") - 1, 1);
	zend_declare_typed_property(class_entry, property_disable_optimizer_name, &property_disable_optimizer_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_disable_optimizer_name);

	zval property_optimize_size_default_value;
	ZVAL_FALSE(&property_optimize_size_default_value);
	zend_string *property_optimize_size_name = zend_string_init("optimize_size", sizeof("optimize_size") - 1, 1);
	zend_declare_typed_property(class_entry, property_optimize_size_name, &property_optimize_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_optimize_size_name);

	zval property_disassemble_default_value;
	ZVAL_FALSE(&property_disassemble_default_value);
	zend_string *property_disassemble_name = zend_string_init("disassemble", sizeof("disassemble") - 1, 1);
	zend_declare_typed_property(class_entry, property_disassemble_name, &property_disassemble_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_disassemble_name);

	zval property_validate_default_value;
	ZVAL_FALSE(&property_validate_default_value);
	zend_string *property_validate_name = zend_string_init("validate", sizeof("validate") - 1, 1);
	zend_declare_typed_property(class_entry, property_validate_name, &property_validate_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_validate_name);

	zval property_emit_nonsemantic_shader_debug_info_default_value;
	ZVAL_FALSE(&property_emit_nonsemantic_shader_debug_info_default_value);
	zend_string *property_emit_nonsemantic_shader_debug_info_name = zend_string_init("emit_nonsemantic_shader_debug_info", sizeof("emit_nonsemantic_shader_debug_info") - 1, 1);
	zend_declare_typed_property(class_entry, property_emit_nonsemantic_shader_debug_info_name, &property_emit_nonsemantic_shader_debug_info_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_emit_nonsemantic_shader_debug_info_name);

	zval property_emit_nonsemantic_shader_debug_source_default_value;
	ZVAL_FALSE(&property_emit_nonsemantic_shader_debug_source_default_value);
	zend_string *property_emit_nonsemantic_shader_debug_source_name = zend_string_init("emit_nonsemantic_shader_debug_source", sizeof("emit_nonsemantic_shader_debug_source") - 1, 1);
	zend_declare_typed_property(class_entry, property_emit_nonsemantic_shader_debug_source_name, &property_emit_nonsemantic_shader_debug_source_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_emit_nonsemantic_shader_debug_source_name);

	zval property_compile_only_default_value;
	ZVAL_FALSE(&property_compile_only_default_value);
	zend_string *property_compile_only_name = zend_string_init("compile_only", sizeof("compile_only") - 1, 1);
	zend_declare_typed_property(class_entry, property_compile_only_name, &property_compile_only_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_compile_only_name);

	zval property_optimize_allow_expanded_id_bound_default_value;
	ZVAL_FALSE(&property_optimize_allow_expanded_id_bound_default_value);
	zend_string *property_optimize_allow_expanded_id_bound_name = zend_string_init("optimize_allow_expanded_id_bound", sizeof("optimize_allow_expanded_id_bound") - 1, 1);
	zend_declare_typed_property(class_entry, property_optimize_allow_expanded_id_bound_name, &property_optimize_allow_expanded_id_bound_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release(property_optimize_allow_expanded_id_bound_name);

	return class_entry;
}
