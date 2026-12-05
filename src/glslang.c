/*
 * glslang: 1:1 bindings of glslang's C API at the 15.1.0 floor. Functions, handles, structs and constants
 * keep their C names. Dropping the last PHP reference does not delete the native object.
 */

#include "runtime.h"
#include "ext/standard/info.h"
#include "../stubs/glslang_arginfo.h"

ZEND_DECLARE_MODULE_GLOBALS(glslang)

static zend_class_entry *phpglslang_ce_glslang_version_t;

ZEND_FUNCTION(glslang_get_version)
{
	zval *out, version_obj;
	glslang_version_t version;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(out)
	ZEND_PARSE_PARAMETERS_END();

	memset(&version, 0, sizeof(version));
	glslang_get_version(&version);

	object_init_ex(&version_obj, phpglslang_ce_glslang_version_t);
	PHPGLSLANG_SET_LONG(&version_obj, "major", version.major);
	PHPGLSLANG_SET_LONG(&version_obj, "minor", version.minor);
	PHPGLSLANG_SET_LONG(&version_obj, "patch", version.patch);
	zend_update_property_string(phpglslang_ce_glslang_version_t, Z_OBJ(version_obj), ZEND_STRL("flavor"), version.flavor != NULL ? version.flavor : "");
	ZEND_TRY_ASSIGN_REF_TMP(out, &version_obj);
}

ZEND_FUNCTION(glslang_initialize_process)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(glslang_initialize_process());
}

ZEND_FUNCTION(glslang_finalize_process)
{
	ZEND_PARSE_PARAMETERS_NONE();

	glslang_finalize_process();
}

static PHP_GINIT_FUNCTION(glslang)
{
#if defined(COMPILE_DL_GLSLANG) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&glslang_globals->boxes, 64, NULL, NULL, 1);
}

static PHP_GSHUTDOWN_FUNCTION(glslang)
{
	zend_hash_destroy(&glslang_globals->boxes);
}

PHP_MINIT_FUNCTION(glslang)
{
	register_glslang_symbols(module_number);
#ifdef PHPGLSLANG_PROBES
	/* A probe build: env PHPGLSLANG_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPGLSLANG_PROBES", true, CONST_PERSISTENT);
#endif
	phpglslang_runtime_startup();
	phpglslang_ce_glslang_version_t = register_class_glslang_version_t();
	phpglslang_struct_setup(phpglslang_ce_glslang_version_t);
	phpglslang_register_glslang_resource(module_number);
	phpglslang_register_glslang_shader(module_number);
	phpglslang_register_glslang_program(module_number);

	return SUCCESS;
}

PHP_MSHUTDOWN_FUNCTION(glslang)
{
	phpglslang_runtime_shutdown();

	return SUCCESS;
}

PHP_RINIT_FUNCTION(glslang)
{
#if defined(COMPILE_DL_GLSLANG) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_MINFO_FUNCTION(glslang)
{
	glslang_version_t version;
	char headers[64], library[64];

	memset(&version, 0, sizeof(version));
	glslang_get_version(&version);
	snprintf(headers, sizeof(headers), "%d.%d.%d%s", GLSLANG_VERSION_MAJOR, GLSLANG_VERSION_MINOR, GLSLANG_VERSION_PATCH, GLSLANG_VERSION_FLAVOR);
	snprintf(library, sizeof(library), "%d.%d.%d%s", version.major, version.minor, version.patch, version.flavor != NULL ? version.flavor : "");

	php_info_print_table_start();
	php_info_print_table_row(2, "glslang support", "enabled");
	php_info_print_table_row(2, "Version", PHP_GLSLANG_VERSION);
	php_info_print_table_row(2, "glslang headers", headers);
	php_info_print_table_row(2, "glslang library", library);
	php_info_print_table_end();
}

zend_module_entry glslang_module_entry = {
	STANDARD_MODULE_HEADER,
	"glslang",
	ext_functions,
	PHP_MINIT(glslang),
	PHP_MSHUTDOWN(glslang),
	PHP_RINIT(glslang),
	NULL,
	PHP_MINFO(glslang),
	PHP_GLSLANG_VERSION,
	PHP_MODULE_GLOBALS(glslang),
	PHP_GINIT(glslang),
	PHP_GSHUTDOWN(glslang),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_GLSLANG
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(glslang)
#endif
