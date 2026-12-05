#include "runtime.h"
#include "../stubs/glslang_shader_arginfo.h"

zend_class_entry *phpglslang_ce_glslang_shader_t;
static zend_class_entry *phpglslang_ce_glsl_include_result_t;
static zend_class_entry *phpglslang_ce_glsl_include_callbacks_t;
static zend_class_entry *phpglslang_ce_glslang_input_t;

PHPGLSLANG_HANDLE_METHODS(glslang_shader_t)

/* The callbacks_ctx glslang passes back to the include callbacks: the input's closures and its ctx. */
typedef struct {
	zval include_system;           /* undef when null */
	zval include_local;
	zval free_include_result;
	zval ctx;
} phpglslang_includer;

/* One include result handed to glslang: the strings it points into stay referenced until glslang frees it. */
typedef struct {
	glsl_include_result_t result;
	zval object;
	zend_string *header_name;
	zend_string *header_data;
} phpglslang_include;

static void phpglslang_include_free(phpglslang_include *include)
{
	if (include->header_name != NULL) {
		zend_string_release(include->header_name);
	}
	if (include->header_data != NULL) {
		zend_string_release(include->header_data);
	}
	zval_ptr_dtor(&include->object);
	efree(include);
}

/* The ?glsl_include_result_t an include callback returned, as the glsl_include_result_t glslang reads. */
static glsl_include_result_t *phpglslang_include_result(zval *retval)
{
	phpglslang_include *include;
	zend_object *obj;
	zval rv, *name, *data;

	if (Z_TYPE_P(retval) == IS_NULL) {
		return NULL;
	}
	if (Z_TYPE_P(retval) != IS_OBJECT || Z_OBJCE_P(retval) != phpglslang_ce_glsl_include_result_t) {
		zend_type_error("An include callback must return ?glsl_include_result_t, %s returned", zend_zval_value_name(retval));
		return NULL;
	}
	obj = Z_OBJ_P(retval);
	name = phpglslang_prop(obj, ZEND_STRL("header_name"), &rv);
	if (EG(exception)) {
		return NULL;
	}
	/* glslang makes a std::string of header_name without checking it for NULL. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-include-header-name") && Z_TYPE_P(name) != IS_STRING) {
		zend_value_error("An include result needs a header_name: glslang copies it"); /* binding:glslang-include-header-name */
		return NULL;
	}
	include = ecalloc(1, sizeof(*include));
	ZVAL_OBJ_COPY(&include->object, obj);
	if (Z_TYPE_P(name) == IS_STRING) {
		include->header_name = zend_string_copy(Z_STR_P(name));
		include->result.header_name = ZSTR_VAL(include->header_name);
	}
	data = phpglslang_prop(obj, ZEND_STRL("header_data"), &rv);
	if (data != NULL && Z_TYPE_P(data) == IS_STRING) {
		include->header_data = zend_string_copy(Z_STR_P(data));
		include->result.header_data = ZSTR_VAL(include->header_data);
	}
	zend_long length = phpglslang_long_prop(obj, ZEND_STRL("header_length"));
	/* glslang reads header_length bytes of header_data without checking it against the data. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-include-length") && include->header_data != NULL && (length < 0 || length > (zend_long) ZSTR_LEN(include->header_data))) {
		zend_value_error("An include result's header_length must be between 0 and the length of its header_data"); /* binding:glslang-include-length */
		phpglslang_include_free(include);
		return NULL;
	}
	include->result.header_length = (size_t) length;

	return &include->result;
}

/* The list of strings $bindings holds, as the const char * array glslang reads: NULL, with a TypeError,
 * for an element that is not a string. efree() the array after the call. */
static const char **phpglslang_bindings(HashTable *list, uint32_t arg_num)
{
	const char **bindings = safe_emalloc(MAX(zend_hash_num_elements(list), 1), sizeof(char *), 0);
	uint32_t i = 0;
	zval *element;

	ZEND_HASH_FOREACH_VAL(list, element) {
		ZVAL_DEREF(element);
		if (Z_TYPE_P(element) != IS_STRING) {
			efree(bindings);
			zend_argument_type_error(arg_num, "must be a list of strings, %s given at position %u", zend_zval_value_name(element), i);
			return NULL;
		}
		bindings[i++] = Z_STRVAL_P(element);
	} ZEND_HASH_FOREACH_END();

	return bindings;
}

static glsl_include_result_t *phpglslang_include_call(zval *fn, phpglslang_includer *includer, const char *header_name,
	const char *includer_name, size_t include_depth)
{
	zval args[4], retval;
	glsl_include_result_t *result = NULL;

	ZVAL_COPY(&args[0], &includer->ctx);
	ZVAL_STRING(&args[1], header_name);
	ZVAL_STRING(&args[2], includer_name);
	ZVAL_LONG(&args[3], (zend_long) include_depth);
	ZVAL_UNDEF(&retval);
	/* A callback that threw leaves its exception pending: the include fails, and later calls are skipped. */
	if (call_user_function(NULL, NULL, fn, &retval, 4, args) == SUCCESS && !EG(exception)) {
		result = phpglslang_include_result(&retval);
	}
	zval_ptr_dtor(&retval);
	for (int i = 0; i < 4; i++) {
		zval_ptr_dtor(&args[i]);
	}

	return result;
}

static glsl_include_result_t *phpglslang_include_system(void *ctx, const char *header_name, const char *includer_name, size_t include_depth)
{
	phpglslang_includer *includer = ctx;

	return phpglslang_include_call(&includer->include_system, includer, header_name, includer_name, include_depth);
}

static glsl_include_result_t *phpglslang_include_local(void *ctx, const char *header_name, const char *includer_name, size_t include_depth)
{
	phpglslang_includer *includer = ctx;

	return phpglslang_include_call(&includer->include_local, includer, header_name, includer_name, include_depth);
}

static int phpglslang_free_include_result(void *ctx, glsl_include_result_t *result)
{
	phpglslang_includer *includer = ctx;
	phpglslang_include *include = (phpglslang_include *) result;
	zval args[2], retval;
	int answer = 0;

	if (Z_TYPE(includer->free_include_result) != IS_UNDEF) {
		ZVAL_COPY(&args[0], &includer->ctx);
		ZVAL_COPY(&args[1], &include->object);
		ZVAL_UNDEF(&retval);
		if (call_user_function(NULL, NULL, &includer->free_include_result, &retval, 2, args) == SUCCESS && !EG(exception)) {
			answer = (int) zval_get_long(&retval);
		}
		zval_ptr_dtor(&retval);
		zval_ptr_dtor(&args[0]);
		zval_ptr_dtor(&args[1]);
	}
	phpglslang_include_free(include);

	return answer;
}

static void phpglslang_includer_release(phpglslang_includer *includer)
{
	zval_ptr_dtor(&includer->include_system);
	zval_ptr_dtor(&includer->include_local);
	zval_ptr_dtor(&includer->free_include_result);
	zval_ptr_dtor(&includer->ctx);
}

static void phpglslang_closure_prop(zend_object *callbacks, const char *name, size_t len, zval *out)
{
	zval rv, *value = phpglslang_prop(callbacks, name, len, &rv);

	ZVAL_UNDEF(out);
	if (value != NULL && Z_TYPE_P(value) == IS_OBJECT) {
		ZVAL_COPY(out, value);
	}
}

/*
 * The glslang_input_t a PHP glslang_input_t holds, for the length of one call: code points into the PHP
 * string, resource at *resource, and the include callbacks at the binding's trampolines with *includer as
 * their callbacks_ctx. Release *includer after the call.
 */
static void phpglslang_input_in(zend_object *obj, glslang_input_t *out, glslang_resource_t *resource, phpglslang_includer *includer)
{
	zval rv, *code, *res, *callbacks, *ctx;

	memset(out, 0, sizeof(*out));
	ZVAL_UNDEF(&includer->include_system);
	ZVAL_UNDEF(&includer->include_local);
	ZVAL_UNDEF(&includer->free_include_result);
	ZVAL_NULL(&includer->ctx);

	out->language = (glslang_source_t) phpglslang_long_prop(obj, ZEND_STRL("language"));
	out->stage = (glslang_stage_t) phpglslang_long_prop(obj, ZEND_STRL("stage"));
	out->client = (glslang_client_t) phpglslang_long_prop(obj, ZEND_STRL("client"));
	out->client_version = (glslang_target_client_version_t) phpglslang_long_prop(obj, ZEND_STRL("client_version"));
	out->target_language = (glslang_target_language_t) phpglslang_long_prop(obj, ZEND_STRL("target_language"));
	out->target_language_version = (glslang_target_language_version_t) phpglslang_long_prop(obj, ZEND_STRL("target_language_version"));
	out->default_version = (int) phpglslang_long_prop(obj, ZEND_STRL("default_version"));
	out->default_profile = (glslang_profile_t) phpglslang_long_prop(obj, ZEND_STRL("default_profile"));
	out->force_default_version_and_profile = (int) phpglslang_long_prop(obj, ZEND_STRL("force_default_version_and_profile"));
	out->forward_compatible = (int) phpglslang_long_prop(obj, ZEND_STRL("forward_compatible"));
	out->messages = (glslang_messages_t) phpglslang_long_prop(obj, ZEND_STRL("messages"));
	if (EG(exception)) {
		return;
	}

	code = phpglslang_prop(obj, ZEND_STRL("code"), &rv);
	if (code != NULL && Z_TYPE_P(code) == IS_STRING) {
		out->code = Z_STRVAL_P(code);
	}
	res = phpglslang_prop(obj, ZEND_STRL("resource"), &rv);
	if (res != NULL && Z_TYPE_P(res) == IS_OBJECT) {
		phpglslang_resource_in(Z_OBJ_P(res), resource);
		out->resource = resource;
	}
	ctx = phpglslang_prop(obj, ZEND_STRL("callbacks_ctx"), &rv);
	if (ctx != NULL) {
		ZVAL_COPY(&includer->ctx, ctx);
	}
	callbacks = phpglslang_prop(obj, ZEND_STRL("callbacks"), &rv);
	if (callbacks == NULL || EG(exception)) {
		return;
	}
	phpglslang_closure_prop(Z_OBJ_P(callbacks), ZEND_STRL("include_system"), &includer->include_system);
	phpglslang_closure_prop(Z_OBJ_P(callbacks), ZEND_STRL("include_local"), &includer->include_local);
	phpglslang_closure_prop(Z_OBJ_P(callbacks), ZEND_STRL("free_include_result"), &includer->free_include_result);
	if (Z_TYPE(includer->include_system) != IS_UNDEF) {
		out->callbacks.include_system = phpglslang_include_system;
	}
	if (Z_TYPE(includer->include_local) != IS_UNDEF) {
		out->callbacks.include_local = phpglslang_include_local;
	}
	/* glslang releases each result through free_include_result: the binding's own copy is freed there,
	 * and the PHP free_include_result, when there is one, is called first. */
	if (out->callbacks.include_system != NULL || out->callbacks.include_local != NULL) {
		out->callbacks.free_include_result = phpglslang_free_include_result;
	}
	out->callbacks_ctx = includer;
}

ZEND_METHOD(glslang_input_t, __construct)
{
	zval callbacks;

	ZEND_PARSE_PARAMETERS_NONE();

	object_init_ex(&callbacks, phpglslang_ce_glsl_include_callbacks_t);
	zend_update_property(phpglslang_ce_glslang_input_t, Z_OBJ_P(ZEND_THIS), ZEND_STRL("callbacks"), &callbacks);
	zval_ptr_dtor(&callbacks);
}

ZEND_FUNCTION(glslang_shader_create)
{
	zval *input = NULL;
	glslang_input_t native;
	glslang_resource_t resource;
	phpglslang_includer includer;
	phpglslang_shader_data *data;
	glslang_shader_t *shader;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(input, phpglslang_ce_glslang_input_t)
	ZEND_PARSE_PARAMETERS_END();

	if (input == NULL) {
		phpglslang_box(return_value, glslang_shader_create(NULL), phpglslang_ce_glslang_shader_t);
		return;
	}
	phpglslang_input_in(Z_OBJ_P(input), &native, &resource, &includer);
	phpglslang_includer_release(&includer);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	if (native.code == NULL) {
		phpglslang_box(return_value, glslang_shader_create(&native), phpglslang_ce_glslang_shader_t);
		return;
	}
	/* glslang keeps the address of the input's code field and reads it at preprocess: the shader gets an
	 * input of its own, at a fixed address, for its life. */
	data = pecalloc(1, sizeof(*data), 1);
	data->code = phpglslang_strdup(native.code, strlen(native.code));
	data->input = native;
	data->input.code = data->code;
	data->input.resource = NULL;
	memset(&data->input.callbacks, 0, sizeof(data->input.callbacks));
	data->input.callbacks_ctx = NULL;
	shader = glslang_shader_create(&data->input);
	if (shader == NULL) {
		pefree(data->code, 1);
		pefree(data, 1);
		RETURN_NULL();
	}
	phpglslang_shader_data_attach(shader, data);
	phpglslang_box(return_value, shader, phpglslang_ce_glslang_shader_t);
}

ZEND_FUNCTION(glslang_shader_delete)
{
	zval *shader;
	glslang_shader_t *s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
	ZEND_PARSE_PARAMETERS_END();

	/* glslang_shader_delete takes NULL as a no-op: a second delete passes through. */
	s = phpglslang_handle_ptr(shader);
	glslang_shader_delete(s);
	if (s != NULL) {
		phpglslang_shader_data_drop(s);
	}
	phpglslang_release(Z_OBJ_P(shader));
}

ZEND_FUNCTION(glslang_shader_set_preamble)
{
	zval *shader;
	zend_string *s;
	glslang_shader_t *sh;
	phpglslang_shader_data *data;
	char *previous;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_STR(s)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(sh, shader, 1);
	/* glslang keeps the preamble's pointer and reads it at preprocess and parse. */
	data = phpglslang_shader_data_for(sh);
	previous = data->preamble;
	data->preamble = phpglslang_strdup(ZSTR_VAL(s), ZSTR_LEN(s));
	glslang_shader_set_preamble(sh, data->preamble);
	if (previous != NULL) {
		pefree(previous, 1);
	}
}

ZEND_FUNCTION(glslang_shader_shift_binding)
{
	zval *shader;
	zend_long res, base;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_LONG(res)
		Z_PARAM_LONG(base)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	glslang_shader_shift_binding(s, (glslang_resource_type_t) res, (unsigned int) base);
}

ZEND_FUNCTION(glslang_shader_shift_binding_for_set)
{
	zval *shader;
	zend_long res, base, set;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_LONG(res)
		Z_PARAM_LONG(base)
		Z_PARAM_LONG(set)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	glslang_shader_shift_binding_for_set(s, (glslang_resource_type_t) res, (unsigned int) base, (unsigned int) set);
}

ZEND_FUNCTION(glslang_shader_set_options)
{
	zval *shader;
	zend_long options;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_LONG(options)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	glslang_shader_set_options(s, (int) options);
}

ZEND_FUNCTION(glslang_shader_set_glsl_version)
{
	zval *shader;
	zend_long version;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_LONG(version)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	glslang_shader_set_glsl_version(s, (int) version);
}

ZEND_FUNCTION(glslang_shader_set_default_uniform_block_set_and_binding)
{
	zval *shader;
	zend_long set, binding;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_LONG(set)
		Z_PARAM_LONG(binding)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	glslang_shader_set_default_uniform_block_set_and_binding(s, (unsigned int) set, (unsigned int) binding);
}

ZEND_FUNCTION(glslang_shader_set_default_uniform_block_name)
{
	zval *shader;
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	/* glslang copies the name. */
	glslang_shader_set_default_uniform_block_name(s, ZSTR_VAL(name));
}

ZEND_FUNCTION(glslang_shader_set_resource_set_binding)
{
	zval *shader;
	HashTable *list;
	zend_long num_bindings;
	const char **bindings;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_ARRAY_HT(list)
		Z_PARAM_LONG(num_bindings)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	/* glslang reads num_bindings strings from the list without checking the count against it. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-binding-count") && (num_bindings < 0 || num_bindings > (zend_long) zend_hash_num_elements(list))) {
		zend_argument_value_error(3, "must be between 0 and the number of elements in argument #2 ($bindings)"); /* binding:glslang-binding-count */
		RETURN_THROWS();
	}
	if ((bindings = phpglslang_bindings(list, 2)) == NULL) {
		RETURN_THROWS();
	}
	/* glslang copies each string. */
	glslang_shader_set_resource_set_binding(s, bindings, (unsigned int) num_bindings);
	efree(bindings);
}

static void phpglslang_shader_run(INTERNAL_FUNCTION_PARAMETERS, int (*run)(glslang_shader_t *, const glslang_input_t *))
{
	zval *shader, *input;
	glslang_input_t native;
	glslang_resource_t resource;
	phpglslang_includer includer;
	int ok;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_OBJECT_OF_CLASS(input, phpglslang_ce_glslang_input_t)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	phpglslang_input_in(Z_OBJ_P(input), &native, &resource, &includer);
	if (EG(exception)) {
		phpglslang_includer_release(&includer);
		RETURN_THROWS();
	}
	/* Preprocess and parse read the limits the resource points at, without checking it for NULL. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-resource-null") && native.resource == NULL) {
		phpglslang_includer_release(&includer);
		zend_argument_value_error(2, "has no resource: glslang reads the limits it points at"); /* binding:glslang-resource-null */
		RETURN_THROWS();
	}
	ok = run(s, &native);
	phpglslang_includer_release(&includer);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(ok);
}

ZEND_FUNCTION(glslang_shader_preprocess)
{
	phpglslang_shader_run(INTERNAL_FUNCTION_PARAM_PASSTHRU, glslang_shader_preprocess);
}

ZEND_FUNCTION(glslang_shader_parse)
{
	phpglslang_shader_run(INTERNAL_FUNCTION_PARAM_PASSTHRU, glslang_shader_parse);
}

ZEND_FUNCTION(glslang_shader_get_preprocessed_code)
{
	zval *shader;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	RETURN_STRING(glslang_shader_get_preprocessed_code(s));
}

ZEND_FUNCTION(glslang_shader_set_preprocessed_code)
{
	zval *shader;
	zend_string *code;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
		Z_PARAM_STR(code)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	/* glslang copies the code. */
	glslang_shader_set_preprocessed_code(s, ZSTR_VAL(code));
}

ZEND_FUNCTION(glslang_shader_get_info_log)
{
	zval *shader;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	RETURN_STRING(glslang_shader_get_info_log(s));
}

ZEND_FUNCTION(glslang_shader_get_info_debug_log)
{
	zval *shader;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
	ZEND_PARSE_PARAMETERS_END();

	glslang_shader_t *s;

	PHPGLSLANG_LIVE(s, shader, 1);
	RETURN_STRING(glslang_shader_get_info_debug_log(s));
}

void phpglslang_register_glslang_shader(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpglslang_ce_glslang_shader_t = register_class_glslang_shader_t();
	phpglslang_handle_setup(phpglslang_ce_glslang_shader_t);
	phpglslang_ce_glsl_include_result_t = register_class_glsl_include_result_t();
	phpglslang_struct_setup(phpglslang_ce_glsl_include_result_t);
	phpglslang_ce_glsl_include_callbacks_t = register_class_glsl_include_callbacks_t();
	phpglslang_struct_setup(phpglslang_ce_glsl_include_callbacks_t);
	phpglslang_ce_glslang_input_t = register_class_glslang_input_t();
	phpglslang_struct_setup(phpglslang_ce_glslang_input_t);
}
