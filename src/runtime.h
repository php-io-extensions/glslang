#ifndef PHPGLSLANG_RUNTIME_H
#define PHPGLSLANG_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_glslang.h"
#include <glslang/build_info.h>
#include <glslang/Include/glslang_c_interface.h>
#include <glslang/Public/resource_limits_c.h>

ZEND_BEGIN_MODULE_GLOBALS(glslang)
	HashTable boxes;               /* (native address, class) => zend_object*, live handles only, not refcounted */
ZEND_END_MODULE_GLOBALS(glslang)

ZEND_EXTERN_MODULE_GLOBALS(glslang)
#define PHPGLSLANG_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(glslang, v)

typedef struct {
	void *ptr;                     /* the native object; NULL once deleted, or from fromPointer(0) */
	zend_object std;
} phpglslang_handle;

static zend_always_inline phpglslang_handle *phpglslang_handle_from(zend_object *obj)
{
	return (phpglslang_handle *) ((char *) obj - XtOffsetOf(phpglslang_handle, std));
}

/*
 * What a native shader keeps by pointer, owned by the binding for the shader's life (until
 * glslang_shader_delete), whatever PHP objects box it: glslang_shader_create keeps the address of the
 * input's code field and reads it at preprocess, and glslang_shader_set_preamble keeps its string.
 * Process-wide, so a shader boxed on another thread through fromPointer() reads the same memory.
 */
typedef struct {
	glslang_input_t input;         /* the input glslang_shader_create was given; input.code is code */
	char *code;
	char *preamble;
	zend_ulong serial;             /* tells this shader from a later one glslang allocates at the same address */
	bool stage_known;              /* input.stage is the shader's stage: it was made through the binding */
} phpglslang_shader_data;

/* A shader a program was given: glslang keeps its pointer and reads it at link, map and generate. */
typedef struct {
	glslang_shader_t *shader;
	zend_ulong serial;
	glslang_stage_t stage;
	bool stage_known;
} phpglslang_program_shader;

/* Handle class setup: object layout, no clone, not serializable, final. */
void phpglslang_handle_setup(zend_class_entry *ce);
/* Struct class setup: final, no clone, not serializable. */
void phpglslang_struct_setup(zend_class_entry *ce);
/* The PHP object holding ptr, or a new one of class ce; NULL ptr → null. */
void phpglslang_box(zval *rv, void *ptr, zend_class_entry *ce);
/* The native pointer a handle holds (NULL once deleted, or from fromPointer(0)). */
void *phpglslang_handle_ptr(zval *zv);
/* The native object is gone: pointer cleared, identity entry dropped. */
void phpglslang_release(zend_object *obj);

/* The data the binding owns for a shader, made on first use. */
phpglslang_shader_data *phpglslang_shader_data_for(glslang_shader_t *shader);
/* Makes data, which glslang_shader_create was given the input of, the data of the shader it made. */
void phpglslang_shader_data_attach(glslang_shader_t *shader, phpglslang_shader_data *data);
/* Frees the data of a shader glslang_shader_delete has deleted. */
void phpglslang_shader_data_drop(glslang_shader_t *shader);
/* The native pointer of handle parameter arg_num for a glslang call that dereferences it: NULL, with a
 * ValueError, when the handle holds NULL. */
void *phpglslang_live_ptr(zval *zv, uint32_t arg_num);
/* var = the live pointer of handle zv, or return from the ZEND_FUNCTION with its ValueError. */
#define PHPGLSLANG_LIVE(var, zv, arg_num) do { \
		(var) = phpglslang_live_ptr((zv), (arg_num)); \
		if (EG(exception)) { RETURN_THROWS(); } \
	} while (0)

/* Program bookkeeping: the shaders glslang_program_add_shader gave it, and whether it was linked. */
void phpglslang_program_add(glslang_program_t *program, glslang_shader_t *shader);
void phpglslang_program_linked(glslang_program_t *program, int ok);
void phpglslang_program_drop(glslang_program_t *program);
/* false, with a ValueError, when a shader the program was given has been deleted since. */
bool phpglslang_program_shaders(glslang_program_t *program, uint32_t arg_num);
/* false, with a ValueError, when the program has no intermediate for stage: a stage outside
 * glslang_stage_t, a program not linked, or a stage none of its shaders has. */
bool phpglslang_program_stage(glslang_program_t *program, zend_long stage, uint32_t arg_num);
/* false, with a ValueError, when the program's link failed. */
bool phpglslang_program_link_ok(glslang_program_t *program, uint32_t arg_num);

/* A persistent copy of s, NUL-terminated: what glslang may read after the call returns. */
char *phpglslang_strdup(const char *s, size_t len);

/* A typed property's value (rv holds it when it is not a slot): Error, and NULL, when it was unset. */
zval *phpglslang_prop(zend_object *obj, const char *name, size_t len, zval *rv);
zend_long phpglslang_long_prop(zend_object *obj, const char *name, size_t len);
bool phpglslang_bool_prop(zend_object *obj, const char *name, size_t len);

/* glslang_resource_t: from a PHP glslang_resource_t, and into one. */
void phpglslang_resource_in(zend_object *obj, glslang_resource_t *out);
void phpglslang_resource_out(zval *rv, const glslang_resource_t *in);

#ifdef PHPGLSLANG_PROBES
bool phpglslang_probe_off(const char *id);
# define PHPGLSLANG_PROBE_OFF(id) phpglslang_probe_off(id)
#else
# define PHPGLSLANG_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0) answers a
 * handle that holds NULL, which glslang receives as NULL. Any other address is trusted. */
#define PHPGLSLANG_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpglslang_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		zend_class_entry *scope = zend_get_called_scope(execute_data); \
		if (p == 0) { object_init_ex(return_value, scope); return; } \
		phpglslang_box(return_value, (void *) (uintptr_t) p, scope); }

extern zend_class_entry *phpglslang_ce_glslang_resource_t;
extern zend_class_entry *phpglslang_ce_glslang_limits_t;
extern zend_class_entry *phpglslang_ce_glslang_shader_t;

void phpglslang_register_glslang_resource(int module_number);
void phpglslang_register_glslang_shader(int module_number);
void phpglslang_register_glslang_program(int module_number);

void phpglslang_runtime_startup(void);
void phpglslang_runtime_shutdown(void);

#define PHPGLSLANG_SET_LONG(rv, field, value) zend_update_property_long(Z_OBJCE_P(rv), Z_OBJ_P(rv), field, sizeof(field) - 1, (zend_long) (value))
#define PHPGLSLANG_SET_BOOL(rv, field, value) zend_update_property_bool(Z_OBJCE_P(rv), Z_OBJ_P(rv), field, sizeof(field) - 1, (zend_long) (value))

#endif
