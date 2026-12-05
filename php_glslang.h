#ifndef PHP_GLSLANG_H
#define PHP_GLSLANG_H

extern zend_module_entry glslang_module_entry;
#define phpext_glslang_ptr &glslang_module_entry

#define PHP_GLSLANG_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_GLSLANG)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
