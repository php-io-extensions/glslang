#include "runtime.h"

static zend_object_handlers phpglslang_handle_handlers;
static zend_object_handlers phpglslang_struct_handlers;

/* Shader address => phpglslang_shader_data*, and program address => phpglslang_program_data*, for the
 * process: native objects outlive the PHP objects and threads that made them. */
typedef struct {
	phpglslang_program_shader *shaders;
	uint32_t count;
	bool linked;
	bool link_failed;
} phpglslang_program_data;

static HashTable phpglslang_shaders;
static HashTable phpglslang_programs;
static zend_ulong phpglslang_serial;
#ifdef ZTS
static MUTEX_T phpglslang_lock;
# define PHPGLSLANG_SHADERS_LOCK() tsrm_mutex_lock(phpglslang_lock)
# define PHPGLSLANG_SHADERS_UNLOCK() tsrm_mutex_unlock(phpglslang_lock)
#else
# define PHPGLSLANG_SHADERS_LOCK()
# define PHPGLSLANG_SHADERS_UNLOCK()
#endif

static zend_object *phpglslang_create_object(zend_class_entry *ce)
{
	phpglslang_handle *intern = zend_object_alloc(sizeof(phpglslang_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = &phpglslang_handle_handlers;
	intern->ptr = NULL;

	return &intern->std;
}

/* The boxes key: one PHP object per native address and class, so a fromPointer() of another class at the
 * same address does not clear a live handle. */
typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phpglslang_box_key;

static void phpglslang_forget(phpglslang_handle *intern)
{
	phpglslang_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPGLSLANG_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPGLSLANG_G(boxes), (const char *) &key, sizeof(key));
	}
}

static void phpglslang_free_object(zend_object *object)
{
	phpglslang_handle *intern = phpglslang_handle_from(object);

	phpglslang_forget(intern);
	intern->ptr = NULL;
	zend_object_std_dtor(object);
}

void phpglslang_handle_setup(zend_class_entry *ce)
{
	static bool ready = false;

	if (!ready) {
		memcpy(&phpglslang_handle_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phpglslang_handle_handlers.offset = XtOffsetOf(phpglslang_handle, std);
		phpglslang_handle_handlers.free_obj = phpglslang_free_object;
		phpglslang_handle_handlers.clone_obj = NULL;
		ready = true;
	}
	ce->create_object = phpglslang_create_object;
	ce->default_object_handlers = &phpglslang_handle_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phpglslang_struct_setup(zend_class_entry *ce)
{
	static bool ready = false;

	if (!ready) {
		memcpy(&phpglslang_struct_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phpglslang_struct_handlers.clone_obj = NULL;
		ready = true;
	}
	ce->default_object_handlers = &phpglslang_struct_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phpglslang_box(zval *rv, void *ptr, zend_class_entry *ce)
{
	phpglslang_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPGLSLANG_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
		return;
	}
	object_init_ex(rv, ce);
	phpglslang_handle_from(Z_OBJ_P(rv))->ptr = ptr;
	zend_hash_str_update_ptr(&PHPGLSLANG_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
}

void *phpglslang_handle_ptr(zval *zv)
{
	return phpglslang_handle_from(Z_OBJ_P(zv))->ptr;
}

void phpglslang_release(zend_object *obj)
{
	phpglslang_handle *intern = phpglslang_handle_from(obj);

	phpglslang_forget(intern);
	intern->ptr = NULL;
}

char *phpglslang_strdup(const char *s, size_t len)
{
	char *copy = pemalloc(len + 1, 1);

	memcpy(copy, s, len);
	copy[len] = '\0';

	return copy;
}

static void phpglslang_shader_data_free(zval *zv)
{
	phpglslang_shader_data *data = Z_PTR_P(zv);

	pefree(data->code, 1);
	if (data->preamble != NULL) {
		pefree(data->preamble, 1);
	}
	pefree(data, 1);
}

phpglslang_shader_data *phpglslang_shader_data_for(glslang_shader_t *shader)
{
	zend_ulong key = (zend_ulong) (uintptr_t) shader;
	phpglslang_shader_data *data;

	PHPGLSLANG_SHADERS_LOCK();
	data = zend_hash_index_find_ptr(&phpglslang_shaders, key);
	if (data == NULL) {
		/* A shader made outside the binding and boxed through fromPointer(): its stage is not known. */
		data = pecalloc(1, sizeof(*data), 1);
		data->code = phpglslang_strdup("", 0);
		data->input.code = data->code;
		data->serial = ++phpglslang_serial;
		zend_hash_index_add_new_ptr(&phpglslang_shaders, key, data);
	}
	PHPGLSLANG_SHADERS_UNLOCK();

	return data;
}

void phpglslang_shader_data_attach(glslang_shader_t *shader, phpglslang_shader_data *data)
{
	PHPGLSLANG_SHADERS_LOCK();
	data->serial = ++phpglslang_serial;
	data->stage_known = true;
	zend_hash_index_update_ptr(&phpglslang_shaders, (zend_ulong) (uintptr_t) shader, data);
	PHPGLSLANG_SHADERS_UNLOCK();
}

void phpglslang_shader_data_drop(glslang_shader_t *shader)
{
	PHPGLSLANG_SHADERS_LOCK();
	zend_hash_index_del(&phpglslang_shaders, (zend_ulong) (uintptr_t) shader);
	PHPGLSLANG_SHADERS_UNLOCK();
}

void *phpglslang_live_ptr(zval *zv, uint32_t arg_num)
{
	void *ptr = phpglslang_handle_ptr(zv);

	if (!PHPGLSLANG_PROBE_OFF("glslang-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: it was deleted, or made from address 0"); /* binding:glslang-null-handle */
	}
	return ptr;
}

static void phpglslang_program_data_free(zval *zv)
{
	phpglslang_program_data *data = Z_PTR_P(zv);

	if (data->shaders != NULL) {
		pefree(data->shaders, 1);
	}
	pefree(data, 1);
}

/* The program's bookkeeping, made on first use; the lock is held. */
static phpglslang_program_data *phpglslang_program_data_for(glslang_program_t *program)
{
	zend_ulong key = (zend_ulong) (uintptr_t) program;
	phpglslang_program_data *data = zend_hash_index_find_ptr(&phpglslang_programs, key);

	if (data == NULL) {
		data = pecalloc(1, sizeof(*data), 1);
		zend_hash_index_add_new_ptr(&phpglslang_programs, key, data);
	}
	return data;
}

void phpglslang_program_add(glslang_program_t *program, glslang_shader_t *shader)
{
	phpglslang_shader_data *shader_data = phpglslang_shader_data_for(shader);
	phpglslang_program_data *data;
	phpglslang_program_shader *entry;

	PHPGLSLANG_SHADERS_LOCK();
	data = phpglslang_program_data_for(program);
	data->shaders = perealloc(data->shaders, (data->count + 1) * sizeof(*data->shaders), 1);
	entry = &data->shaders[data->count++];
	entry->shader = shader;
	entry->serial = shader_data->serial;
	entry->stage = shader_data->input.stage;
	entry->stage_known = shader_data->stage_known;
	PHPGLSLANG_SHADERS_UNLOCK();
}

void phpglslang_program_linked(glslang_program_t *program, int ok)
{
	phpglslang_program_data *data;

	PHPGLSLANG_SHADERS_LOCK();
	data = phpglslang_program_data_for(program);
	/* glslang links a program once: a later link answers 0 and leaves the intermediates as they are. */
	if (!data->linked) {
		data->linked = true;
		data->link_failed = !ok;
	}
	PHPGLSLANG_SHADERS_UNLOCK();
}

bool phpglslang_program_link_ok(glslang_program_t *program, uint32_t arg_num)
{
	phpglslang_program_data *data;
	bool failed;

	PHPGLSLANG_SHADERS_LOCK();
	data = zend_hash_index_find_ptr(&phpglslang_programs, (zend_ulong) (uintptr_t) program);
	failed = data != NULL && data->link_failed;
	PHPGLSLANG_SHADERS_UNLOCK();

	/* A failed link can leave a stage's intermediate unset, and glslang reads it unchecked;
	 * glslangValidator and shaderc never generate after a failed link. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-program-link-failed") && failed) {
		zend_argument_value_error(arg_num, "is a program whose link failed: glslang generates nothing from a failed link"); /* binding:glslang-program-link-failed */
		return false;
	}
	return true;
}

void phpglslang_program_drop(glslang_program_t *program)
{
	PHPGLSLANG_SHADERS_LOCK();
	zend_hash_index_del(&phpglslang_programs, (zend_ulong) (uintptr_t) program);
	PHPGLSLANG_SHADERS_UNLOCK();
}

bool phpglslang_program_shaders(glslang_program_t *program, uint32_t arg_num)
{
	phpglslang_program_data *data;
	phpglslang_shader_data *shader_data;
	bool deleted = false;

	PHPGLSLANG_SHADERS_LOCK();
	data = zend_hash_index_find_ptr(&phpglslang_programs, (zend_ulong) (uintptr_t) program);
	for (uint32_t i = 0; data != NULL && i < data->count && !deleted; i++) {
		shader_data = zend_hash_index_find_ptr(&phpglslang_shaders, (zend_ulong) (uintptr_t) data->shaders[i].shader);
		deleted = shader_data == NULL || shader_data->serial != data->shaders[i].serial;
	}
	PHPGLSLANG_SHADERS_UNLOCK();

	/* The program reads the TShader of each shader it was given, and links into their intermediates. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-program-shader-deleted") && deleted) {
		zend_argument_value_error(arg_num, "was given a shader that glslang_shader_delete() has deleted since"); /* binding:glslang-program-shader-deleted */
		return false;
	}
	return true;
}

bool phpglslang_program_stage(glslang_program_t *program, zend_long stage, uint32_t arg_num)
{
	phpglslang_program_data *data;
	bool has = false;

	PHPGLSLANG_SHADERS_LOCK();
	data = zend_hash_index_find_ptr(&phpglslang_programs, (zend_ulong) (uintptr_t) program);
	if (stage >= 0 && stage < GLSLANG_STAGE_COUNT && data != NULL && data->linked) {
		for (uint32_t i = 0; i < data->count && !has; i++) {
			has = !data->shaders[i].stage_known || (zend_long) data->shaders[i].stage == stage;
		}
	}
	PHPGLSLANG_SHADERS_UNLOCK();

	/* glslang indexes its intermediates by stage, unchecked, and dereferences the one it finds: link fills
	 * one for each stage the program has a shader of. */
	if (!PHPGLSLANG_PROBE_OFF("glslang-program-stage") && !has) {
		zend_argument_value_error(arg_num, "is a stage the program has no intermediate for: link a shader of that stage first"); /* binding:glslang-program-stage */
		return false;
	}
	return true;
}

zval *phpglslang_prop(zend_object *obj, const char *name, size_t len, zval *rv)
{
	zval *value = zend_read_property(obj->ce, obj, name, len, false, rv);

	if (EG(exception)) {
		return NULL;
	}
	ZVAL_DEREF(value);

	return value;
}

zend_long phpglslang_long_prop(zend_object *obj, const char *name, size_t len)
{
	zval rv;
	zval *value = phpglslang_prop(obj, name, len, &rv);

	return value != NULL ? zval_get_long(value) : 0;
}

bool phpglslang_bool_prop(zend_object *obj, const char *name, size_t len)
{
	zval rv;
	zval *value = phpglslang_prop(obj, name, len, &rv);

	return value != NULL && zend_is_true(value);
}

void phpglslang_runtime_startup(void)
{
	zend_hash_init(&phpglslang_shaders, 16, NULL, phpglslang_shader_data_free, 1);
	zend_hash_init(&phpglslang_programs, 16, NULL, phpglslang_program_data_free, 1);
#ifdef ZTS
	phpglslang_lock = tsrm_mutex_alloc();
#endif
}

void phpglslang_runtime_shutdown(void)
{
	zend_hash_destroy(&phpglslang_programs);
	zend_hash_destroy(&phpglslang_shaders);
#ifdef ZTS
	tsrm_mutex_free(phpglslang_lock);
#endif
}

#ifdef PHPGLSLANG_PROBES
bool phpglslang_probe_off(const char *id)
{
	const char *off = getenv("PHPGLSLANG_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
