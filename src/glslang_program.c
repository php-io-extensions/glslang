#include "runtime.h"
#include "../stubs/glslang_program_arginfo.h"

static zend_class_entry *phpglslang_ce_glslang_program_t;
static zend_class_entry *phpglslang_ce_glslang_mapper_t;
static zend_class_entry *phpglslang_ce_glslang_resolver_t;
static zend_class_entry *phpglslang_ce_glslang_spv_options_t;

PHPGLSLANG_HANDLE_METHODS(glslang_program_t)
PHPGLSLANG_HANDLE_METHODS(glslang_mapper_t)
PHPGLSLANG_HANDLE_METHODS(glslang_resolver_t)

ZEND_FUNCTION(glslang_program_create)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpglslang_box(return_value, glslang_program_create(), phpglslang_ce_glslang_program_t);
}

ZEND_FUNCTION(glslang_program_delete)
{
	zval *program;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	/* glslang_program_delete takes NULL as a no-op: a second delete passes through. */
	p = phpglslang_handle_ptr(program);
	glslang_program_delete(p);
	if (p != NULL) {
		phpglslang_program_drop(p);
	}
	phpglslang_release(Z_OBJ_P(program));
}

ZEND_FUNCTION(glslang_program_add_shader)
{
	zval *program, *shader;
	glslang_program_t *p;
	glslang_shader_t *s;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_OBJECT_OF_CLASS(shader, phpglslang_ce_glslang_shader_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	PHPGLSLANG_LIVE(s, shader, 2);
	glslang_program_add_shader(p, s);
	if (p != NULL && s != NULL) {
		phpglslang_program_add(p, s);
	}
}

ZEND_FUNCTION(glslang_program_link)
{
	zval *program;
	zend_long messages;
	glslang_program_t *p;
	int ok;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_LONG(messages)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1)) {
		RETURN_THROWS();
	}
	ok = glslang_program_link(p, (int) messages);
	if (p != NULL) {
		phpglslang_program_linked(p, ok);
	}
	RETURN_LONG(ok);
}

ZEND_FUNCTION(glslang_program_add_source_text)
{
	zval *program;
	zend_long stage, len;
	zend_string *text;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_LONG(stage)
		Z_PARAM_STR(text)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1) || !phpglslang_program_link_ok(p, 1) || !phpglslang_program_stage(p, stage, 2)) {
		RETURN_THROWS();
	}
	/* glslang appends len bytes of text to its own copy, without checking len against the text. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-source-text-length") && (len < 0 || len > (zend_long) ZSTR_LEN(text))) {
		zend_argument_value_error(4, "must be between 0 and the length of argument #3 ($text)"); /* binding:glslang-source-text-length */
		RETURN_THROWS();
	}
	glslang_program_add_source_text(p, (glslang_stage_t) stage, ZSTR_VAL(text), (size_t) len);
}

ZEND_FUNCTION(glslang_program_set_source_file)
{
	zval *program;
	zend_long stage;
	zend_string *file;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_LONG(stage)
		Z_PARAM_STR(file)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1) || !phpglslang_program_link_ok(p, 1) || !phpglslang_program_stage(p, stage, 2)) {
		RETURN_THROWS();
	}
	/* glslang copies the name. */
	glslang_program_set_source_file(p, (glslang_stage_t) stage, ZSTR_VAL(file));
}

ZEND_FUNCTION(glslang_program_map_io)
{
	zval *program;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1)) {
		RETURN_THROWS();
	}
	RETURN_LONG(glslang_program_map_io(p));
}

ZEND_FUNCTION(glslang_program_map_io_with_resolver_and_mapper)
{
	zval *program, *resolver = NULL, *mapper = NULL;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(resolver, phpglslang_ce_glslang_resolver_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(mapper, phpglslang_ce_glslang_mapper_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1)) {
		RETURN_THROWS();
	}
	/* A NULL resolver or mapper is glslang's default. */
	RETURN_LONG(glslang_program_map_io_with_resolver_and_mapper(p,
		resolver != NULL ? phpglslang_handle_ptr(resolver) : NULL,
		mapper != NULL ? phpglslang_handle_ptr(mapper) : NULL));
}

ZEND_FUNCTION(glslang_program_SPIRV_generate)
{
	zval *program;
	zend_long stage;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_LONG(stage)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1) || !phpglslang_program_link_ok(p, 1) || !phpglslang_program_stage(p, stage, 2)) {
		RETURN_THROWS();
	}
	glslang_program_SPIRV_generate(p, (glslang_stage_t) stage);
}

ZEND_FUNCTION(glslang_program_SPIRV_generate_with_options)
{
	zval *program, *options;
	zend_long stage;
	glslang_spv_options_t native;
	glslang_program_t *p;
	zend_object *o;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_LONG(stage)
		Z_PARAM_OBJECT_OF_CLASS(options, phpglslang_ce_glslang_spv_options_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1) || !phpglslang_program_link_ok(p, 1) || !phpglslang_program_stage(p, stage, 2)) {
		RETURN_THROWS();
	}
	o = Z_OBJ_P(options);
	memset(&native, 0, sizeof(native));
	native.generate_debug_info = phpglslang_bool_prop(o, ZEND_STRL("generate_debug_info"));
	native.strip_debug_info = phpglslang_bool_prop(o, ZEND_STRL("strip_debug_info"));
	native.disable_optimizer = phpglslang_bool_prop(o, ZEND_STRL("disable_optimizer"));
	native.optimize_size = phpglslang_bool_prop(o, ZEND_STRL("optimize_size"));
	native.disassemble = phpglslang_bool_prop(o, ZEND_STRL("disassemble"));
	native.validate = phpglslang_bool_prop(o, ZEND_STRL("validate"));
	native.emit_nonsemantic_shader_debug_info = phpglslang_bool_prop(o, ZEND_STRL("emit_nonsemantic_shader_debug_info"));
	native.emit_nonsemantic_shader_debug_source = phpglslang_bool_prop(o, ZEND_STRL("emit_nonsemantic_shader_debug_source"));
	native.compile_only = phpglslang_bool_prop(o, ZEND_STRL("compile_only"));
	native.optimize_allow_expanded_id_bound = phpglslang_bool_prop(o, ZEND_STRL("optimize_allow_expanded_id_bound"));
	if (EG(exception)) {
		RETURN_THROWS();
	}
	glslang_program_SPIRV_generate_with_options(p, (glslang_stage_t) stage, &native);
}

ZEND_FUNCTION(glslang_program_SPIRV_get_size)
{
	zval *program;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	RETURN_LONG((zend_long) glslang_program_SPIRV_get_size(p));
}

ZEND_FUNCTION(glslang_program_SPIRV_get)
{
	zval *program, *out;
	glslang_program_t *p;
	zend_string *words;
	size_t size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_ZVAL(out)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	/* glslang copies glslang_program_SPIRV_get_size() words into the buffer it is given. */
	size = glslang_program_SPIRV_get_size(p);
	words = zend_string_alloc(size * sizeof(unsigned int), 0);
	glslang_program_SPIRV_get(p, (unsigned int *) ZSTR_VAL(words));
	ZSTR_VAL(words)[ZSTR_LEN(words)] = '\0';
	ZEND_TRY_ASSIGN_REF_STR(out, words);
}

ZEND_FUNCTION(glslang_program_SPIRV_get_ptr)
{
	zval *program;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	RETURN_LONG((zend_long) (uintptr_t) glslang_program_SPIRV_get_ptr(p));
}

ZEND_FUNCTION(glslang_program_SPIRV_get_messages)
{
	zval *program;
	glslang_program_t *p;
	const char *messages;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	messages = glslang_program_SPIRV_get_messages(p);
	if (messages == NULL) {
		RETURN_NULL();
	}
	RETURN_STRING(messages);
}

ZEND_FUNCTION(glslang_program_get_info_log)
{
	zval *program;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	RETURN_STRING(glslang_program_get_info_log(p));
}

ZEND_FUNCTION(glslang_program_get_info_debug_log)
{
	zval *program;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	RETURN_STRING(glslang_program_get_info_debug_log(p));
}

ZEND_FUNCTION(glslang_glsl_mapper_create)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpglslang_box(return_value, glslang_glsl_mapper_create(), phpglslang_ce_glslang_mapper_t);
}

ZEND_FUNCTION(glslang_glsl_mapper_delete)
{
	zval *mapper;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(mapper, phpglslang_ce_glslang_mapper_t)
	ZEND_PARSE_PARAMETERS_END();

	/* glslang_glsl_mapper_delete takes NULL as a no-op. */
	glslang_glsl_mapper_delete(phpglslang_handle_ptr(mapper));
	phpglslang_release(Z_OBJ_P(mapper));
}

ZEND_FUNCTION(glslang_glsl_resolver_create)
{
	zval *program;
	zend_long stage;
	glslang_program_t *p;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(program, phpglslang_ce_glslang_program_t)
		Z_PARAM_LONG(stage)
	ZEND_PARSE_PARAMETERS_END();

	PHPGLSLANG_LIVE(p, program, 1);
	if (!phpglslang_program_shaders(p, 1) || !phpglslang_program_link_ok(p, 1) || !phpglslang_program_stage(p, stage, 2)) {
		RETURN_THROWS();
	}
	phpglslang_box(return_value, glslang_glsl_resolver_create(p, (glslang_stage_t) stage), phpglslang_ce_glslang_resolver_t);
}

ZEND_FUNCTION(glslang_glsl_resolver_delete)
{
	zval *resolver;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(resolver, phpglslang_ce_glslang_resolver_t)
	ZEND_PARSE_PARAMETERS_END();

	/* glslang_glsl_resolver_delete takes NULL as a no-op. */
	glslang_glsl_resolver_delete(phpglslang_handle_ptr(resolver));
	phpglslang_release(Z_OBJ_P(resolver));
}

void phpglslang_register_glslang_program(int module_number)
{
	(void) module_number;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
	phpglslang_ce_glslang_program_t = register_class_glslang_program_t();
	phpglslang_handle_setup(phpglslang_ce_glslang_program_t);
	phpglslang_ce_glslang_mapper_t = register_class_glslang_mapper_t();
	phpglslang_handle_setup(phpglslang_ce_glslang_mapper_t);
	phpglslang_ce_glslang_resolver_t = register_class_glslang_resolver_t();
	phpglslang_handle_setup(phpglslang_ce_glslang_resolver_t);
	phpglslang_ce_glslang_spv_options_t = register_class_glslang_spv_options_t();
	phpglslang_struct_setup(phpglslang_ce_glslang_spv_options_t);
}
