/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 7f90f4153f540bc0fc9d50b42ea37b06083ddfec */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_glslang_shader_create, 0, 1, glslang_shader_t, 1)
	ZEND_ARG_OBJ_INFO(0, input, glslang_input_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_preamble, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_shift_binding, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, res, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, base, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_shift_binding_for_set, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, res, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, base, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, set, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_options, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, options, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_glsl_version, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_default_uniform_block_set_and_binding, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, set, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, binding, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_default_uniform_block_name, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_resource_set_binding, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, bindings, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, num_bindings, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_preprocess, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_OBJ_INFO(0, input, glslang_input_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_glslang_shader_parse arginfo_glslang_shader_preprocess

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_get_preprocessed_code, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_glslang_shader_set_preprocessed_code, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, shader, glslang_shader_t, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_glslang_shader_get_info_log arginfo_glslang_shader_get_preprocessed_code

#define arginfo_glslang_shader_get_info_debug_log arginfo_glslang_shader_get_preprocessed_code

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_glslang_shader_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_glslang_shader_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_glslang_shader_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_glslang_input_t___construct arginfo_class_glslang_shader_t___construct

ZEND_FUNCTION(glslang_shader_create);
ZEND_FUNCTION(glslang_shader_delete);
ZEND_FUNCTION(glslang_shader_set_preamble);
ZEND_FUNCTION(glslang_shader_shift_binding);
ZEND_FUNCTION(glslang_shader_shift_binding_for_set);
ZEND_FUNCTION(glslang_shader_set_options);
ZEND_FUNCTION(glslang_shader_set_glsl_version);
ZEND_FUNCTION(glslang_shader_set_default_uniform_block_set_and_binding);
ZEND_FUNCTION(glslang_shader_set_default_uniform_block_name);
ZEND_FUNCTION(glslang_shader_set_resource_set_binding);
ZEND_FUNCTION(glslang_shader_preprocess);
ZEND_FUNCTION(glslang_shader_parse);
ZEND_FUNCTION(glslang_shader_get_preprocessed_code);
ZEND_FUNCTION(glslang_shader_set_preprocessed_code);
ZEND_FUNCTION(glslang_shader_get_info_log);
ZEND_FUNCTION(glslang_shader_get_info_debug_log);
ZEND_METHOD(glslang_shader_t, __construct);
ZEND_METHOD(glslang_shader_t, pointer);
ZEND_METHOD(glslang_shader_t, fromPointer);
ZEND_METHOD(glslang_input_t, __construct);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(glslang_shader_create, arginfo_glslang_shader_create)
	ZEND_FE(glslang_shader_delete, arginfo_glslang_shader_delete)
	ZEND_FE(glslang_shader_set_preamble, arginfo_glslang_shader_set_preamble)
	ZEND_FE(glslang_shader_shift_binding, arginfo_glslang_shader_shift_binding)
	ZEND_FE(glslang_shader_shift_binding_for_set, arginfo_glslang_shader_shift_binding_for_set)
	ZEND_FE(glslang_shader_set_options, arginfo_glslang_shader_set_options)
	ZEND_FE(glslang_shader_set_glsl_version, arginfo_glslang_shader_set_glsl_version)
	ZEND_FE(glslang_shader_set_default_uniform_block_set_and_binding, arginfo_glslang_shader_set_default_uniform_block_set_and_binding)
	ZEND_FE(glslang_shader_set_default_uniform_block_name, arginfo_glslang_shader_set_default_uniform_block_name)
	ZEND_FE(glslang_shader_set_resource_set_binding, arginfo_glslang_shader_set_resource_set_binding)
	ZEND_FE(glslang_shader_preprocess, arginfo_glslang_shader_preprocess)
	ZEND_FE(glslang_shader_parse, arginfo_glslang_shader_parse)
	ZEND_FE(glslang_shader_get_preprocessed_code, arginfo_glslang_shader_get_preprocessed_code)
	ZEND_FE(glslang_shader_set_preprocessed_code, arginfo_glslang_shader_set_preprocessed_code)
	ZEND_FE(glslang_shader_get_info_log, arginfo_glslang_shader_get_info_log)
	ZEND_FE(glslang_shader_get_info_debug_log, arginfo_glslang_shader_get_info_debug_log)
	ZEND_FE_END
};

static const zend_function_entry class_glslang_shader_t_methods[] = {
	ZEND_ME(glslang_shader_t, __construct, arginfo_class_glslang_shader_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(glslang_shader_t, pointer, arginfo_class_glslang_shader_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(glslang_shader_t, fromPointer, arginfo_class_glslang_shader_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_glslang_input_t_methods[] = {
	ZEND_ME(glslang_input_t, __construct, arginfo_class_glslang_input_t___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_glslang_shader_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_shader_t", class_glslang_shader_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_glsl_include_result_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glsl_include_result_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_header_name_default_value;
	ZVAL_NULL(&property_header_name_default_value);
	zend_string *property_header_name_name = zend_string_init("header_name", sizeof("header_name") - 1, 1);
	zend_declare_typed_property(class_entry, property_header_name_name, &property_header_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_header_name_name);

	zval property_header_data_default_value;
	ZVAL_NULL(&property_header_data_default_value);
	zend_string *property_header_data_name = zend_string_init("header_data", sizeof("header_data") - 1, 1);
	zend_declare_typed_property(class_entry, property_header_data_name, &property_header_data_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_header_data_name);

	zval property_header_length_default_value;
	ZVAL_LONG(&property_header_length_default_value, 0);
	zend_string *property_header_length_name = zend_string_init("header_length", sizeof("header_length") - 1, 1);
	zend_declare_typed_property(class_entry, property_header_length_name, &property_header_length_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_header_length_name);

	return class_entry;
}

static zend_class_entry *register_class_glsl_include_callbacks_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glsl_include_callbacks_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_include_system_default_value;
	ZVAL_NULL(&property_include_system_default_value);
	zend_string *property_include_system_name = zend_string_init("include_system", sizeof("include_system") - 1, 1);
	zend_string *property_include_system_class_Closure = zend_string_init("Closure", sizeof("Closure")-1, 1);
	zend_declare_typed_property(class_entry, property_include_system_name, &property_include_system_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_include_system_class_Closure, 0, MAY_BE_NULL));
	zend_string_release(property_include_system_name);

	zval property_include_local_default_value;
	ZVAL_NULL(&property_include_local_default_value);
	zend_string *property_include_local_name = zend_string_init("include_local", sizeof("include_local") - 1, 1);
	zend_string *property_include_local_class_Closure = zend_string_init("Closure", sizeof("Closure")-1, 1);
	zend_declare_typed_property(class_entry, property_include_local_name, &property_include_local_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_include_local_class_Closure, 0, MAY_BE_NULL));
	zend_string_release(property_include_local_name);

	zval property_free_include_result_default_value;
	ZVAL_NULL(&property_free_include_result_default_value);
	zend_string *property_free_include_result_name = zend_string_init("free_include_result", sizeof("free_include_result") - 1, 1);
	zend_string *property_free_include_result_class_Closure = zend_string_init("Closure", sizeof("Closure")-1, 1);
	zend_declare_typed_property(class_entry, property_free_include_result_name, &property_free_include_result_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_free_include_result_class_Closure, 0, MAY_BE_NULL));
	zend_string_release(property_free_include_result_name);

	return class_entry;
}

static zend_class_entry *register_class_glslang_input_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "glslang_input_t", class_glslang_input_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_language_default_value;
	ZVAL_LONG(&property_language_default_value, 0);
	zend_string *property_language_name = zend_string_init("language", sizeof("language") - 1, 1);
	zend_declare_typed_property(class_entry, property_language_name, &property_language_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_language_name);

	zval property_stage_default_value;
	ZVAL_LONG(&property_stage_default_value, 0);
	zend_string *property_stage_name = zend_string_init("stage", sizeof("stage") - 1, 1);
	zend_declare_typed_property(class_entry, property_stage_name, &property_stage_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_stage_name);

	zval property_client_default_value;
	ZVAL_LONG(&property_client_default_value, 0);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_client_name);

	zval property_client_version_default_value;
	ZVAL_LONG(&property_client_version_default_value, 0);
	zend_string *property_client_version_name = zend_string_init("client_version", sizeof("client_version") - 1, 1);
	zend_declare_typed_property(class_entry, property_client_version_name, &property_client_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_client_version_name);

	zval property_target_language_default_value;
	ZVAL_LONG(&property_target_language_default_value, 0);
	zend_string *property_target_language_name = zend_string_init("target_language", sizeof("target_language") - 1, 1);
	zend_declare_typed_property(class_entry, property_target_language_name, &property_target_language_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_target_language_name);

	zval property_target_language_version_default_value;
	ZVAL_LONG(&property_target_language_version_default_value, 0);
	zend_string *property_target_language_version_name = zend_string_init("target_language_version", sizeof("target_language_version") - 1, 1);
	zend_declare_typed_property(class_entry, property_target_language_version_name, &property_target_language_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_target_language_version_name);

	zval property_code_default_value;
	ZVAL_NULL(&property_code_default_value);
	zend_string *property_code_name = zend_string_init("code", sizeof("code") - 1, 1);
	zend_declare_typed_property(class_entry, property_code_name, &property_code_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_code_name);

	zval property_default_version_default_value;
	ZVAL_LONG(&property_default_version_default_value, 0);
	zend_string *property_default_version_name = zend_string_init("default_version", sizeof("default_version") - 1, 1);
	zend_declare_typed_property(class_entry, property_default_version_name, &property_default_version_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_default_version_name);

	zval property_default_profile_default_value;
	ZVAL_LONG(&property_default_profile_default_value, 0);
	zend_string *property_default_profile_name = zend_string_init("default_profile", sizeof("default_profile") - 1, 1);
	zend_declare_typed_property(class_entry, property_default_profile_name, &property_default_profile_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_default_profile_name);

	zval property_force_default_version_and_profile_default_value;
	ZVAL_LONG(&property_force_default_version_and_profile_default_value, 0);
	zend_string *property_force_default_version_and_profile_name = zend_string_init("force_default_version_and_profile", sizeof("force_default_version_and_profile") - 1, 1);
	zend_declare_typed_property(class_entry, property_force_default_version_and_profile_name, &property_force_default_version_and_profile_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_force_default_version_and_profile_name);

	zval property_forward_compatible_default_value;
	ZVAL_LONG(&property_forward_compatible_default_value, 0);
	zend_string *property_forward_compatible_name = zend_string_init("forward_compatible", sizeof("forward_compatible") - 1, 1);
	zend_declare_typed_property(class_entry, property_forward_compatible_name, &property_forward_compatible_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_forward_compatible_name);

	zval property_messages_default_value;
	ZVAL_LONG(&property_messages_default_value, 0);
	zend_string *property_messages_name = zend_string_init("messages", sizeof("messages") - 1, 1);
	zend_declare_typed_property(class_entry, property_messages_name, &property_messages_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_messages_name);

	zval property_resource_default_value;
	ZVAL_NULL(&property_resource_default_value);
	zend_string *property_resource_name = zend_string_init("resource", sizeof("resource") - 1, 1);
	zend_string *property_resource_class_glslang_resource_t = zend_string_init("glslang_resource_t", sizeof("glslang_resource_t")-1, 1);
	zend_declare_typed_property(class_entry, property_resource_name, &property_resource_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_resource_class_glslang_resource_t, 0, MAY_BE_NULL));
	zend_string_release(property_resource_name);

	zval property_callbacks_default_value;
	ZVAL_UNDEF(&property_callbacks_default_value);
	zend_string *property_callbacks_name = zend_string_init("callbacks", sizeof("callbacks") - 1, 1);
	zend_string *property_callbacks_class_glsl_include_callbacks_t = zend_string_init("glsl_include_callbacks_t", sizeof("glsl_include_callbacks_t")-1, 1);
	zend_declare_typed_property(class_entry, property_callbacks_name, &property_callbacks_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_callbacks_class_glsl_include_callbacks_t, 0, 0));
	zend_string_release(property_callbacks_name);

	zval property_callbacks_ctx_default_value;
	ZVAL_NULL(&property_callbacks_ctx_default_value);
	zend_string *property_callbacks_ctx_name = zend_string_init("callbacks_ctx", sizeof("callbacks_ctx") - 1, 1);
	zend_declare_typed_property(class_entry, property_callbacks_ctx_name, &property_callbacks_ctx_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ANY));
	zend_string_release(property_callbacks_ctx_name);

	return class_entry;
}
