PHP_ARG_ENABLE([glslang],
  [whether to enable glslang support],
  [AS_HELP_STRING([--enable-glslang], [Enable the glslang bindings])],
  [no])

PHP_ARG_WITH([glslang-dir],
  [for the glslang installation prefix],
  [AS_HELP_STRING([--with-glslang-dir=DIR],
    [The prefix glslang is installed under (DIR/include/glslang). Default: /opt/homebrew, /usr/local, then /usr])],
  [no],
  [no])

PHP_ARG_ENABLE([glslang-probes],
  [whether to build the glslang probe switch],
  [AS_HELP_STRING([--enable-glslang-probes],
    [Build the PHPGLSLANG_PROBE_OFF switch that tests/Probes drives: env PHPGLSLANG_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_GLSLANG" != "no"; then
  if test "$PHP_GLSLANG_PROBES" != "no"; then
    AC_DEFINE([PHPGLSLANG_PROBES], [1], [Kept refusal sites can be turned off through env PHPGLSLANG_PROBE_OFF])
  fi

  dnl glslang installs no pkg-config file of its own (Homebrew has CMake files only, and Debian's
  dnl patched glslang.pc leaves out SPIRV-Tools-opt and the C++ runtime): the prefix is found by its
  dnl generated build_info.h.
  AC_MSG_CHECKING([for glslang headers])
  GLSLANG_DIR=""
  for glslang_prefix in $PHP_GLSLANG_DIR /opt/homebrew /usr/local /usr; do
    if test "$glslang_prefix" != "no" && test -r "$glslang_prefix/include/glslang/build_info.h"; then
      GLSLANG_DIR=$glslang_prefix
      break
    fi
  done
  if test -z "$GLSLANG_DIR"; then
    AC_MSG_RESULT([not found])
    AC_MSG_ERROR([glslang headers not found: install glslang (Homebrew: brew install glslang; Debian and Ubuntu: apt install glslang-dev spirv-tools), or pass --with-glslang-dir=DIR])
  fi
  AC_MSG_RESULT([$GLSLANG_DIR])

  glslang_saved_CPPFLAGS=$CPPFLAGS
  CPPFLAGS="$CPPFLAGS -I$GLSLANG_DIR/include"

  dnl glslang 15.1.0 is the floor: Ubuntu 24.04 and Debian trixie ship it. The stubs bind its C API.
  AC_MSG_CHECKING([for glslang 15.1.0 or newer])
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#include <glslang/build_info.h>
#if !GLSLANG_VERSION_GREATER_OR_EQUAL_TO(15, 1, 0)
#error glslang older than 15.1.0
#endif
  ]], [[]])],
    [AC_MSG_RESULT([yes])],
    [AC_MSG_RESULT([no])
     AC_MSG_ERROR([ext-glslang needs glslang 15.1.0 or newer])])

  dnl A shared glslang (Homebrew) carries its own dependencies. The static archives Debian and
  dnl Ubuntu ship do not: SPIRV-Tools-opt, the C++ runtime and threads are linked with them.
  if test "$GLSLANG_DIR" = "/usr"; then
    GLSLANG_LDFLAGS=""
  else
    GLSLANG_LDFLAGS="-L$GLSLANG_DIR/$PHP_LIBDIR"
  fi
  glslang_saved_LIBS=$LIBS
  GLSLANG_LIBS=""
  AC_MSG_CHECKING([for the libraries glslang links with])
  for glslang_extra in "" "-lSPIRV-Tools-opt -lSPIRV-Tools -lstdc++ -lpthread -lm"; do
    LIBS="$GLSLANG_LDFLAGS -lglslang-default-resource-limits -lglslang $glslang_extra $glslang_saved_LIBS"
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#include <glslang/Include/glslang_c_interface.h>
#include <glslang/Public/resource_limits_c.h>
    ]], [[
glslang_initialize_process();
return glslang_default_resource() == 0;
    ]])], [GLSLANG_LIBS="$GLSLANG_LDFLAGS -lglslang-default-resource-limits -lglslang $glslang_extra"])
    if test -n "$GLSLANG_LIBS"; then
      break
    fi
  done
  LIBS=$glslang_saved_LIBS
  CPPFLAGS=$glslang_saved_CPPFLAGS
  if test -z "$GLSLANG_LIBS"; then
    AC_MSG_RESULT([none])
    AC_MSG_ERROR([glslang does not link: on Debian and Ubuntu install spirv-tools as well as glslang-dev])
  fi
  AC_MSG_RESULT([$GLSLANG_LIBS])

  PHP_ADD_INCLUDE([$GLSLANG_DIR/include])
  PHP_EVAL_LIBLINE([$GLSLANG_LIBS], [GLSLANG_SHARED_LIBADD])

  dnl Export get_module only (ext-pixman's lesson): the glslang and SPIRV-Tools a static link
  dnl brings in stay local, so another copy loaded in the same process never takes their calls.
  case $host_os in
    darwin*)
      GLSLANG_SHARED_LIBADD="$GLSLANG_SHARED_LIBADD -Wl,-exported_symbol,_get_module"
      ;;
    *)
      GLSLANG_SHARED_LIBADD="$GLSLANG_SHARED_LIBADD -Wl,--version-script=$ext_srcdir/src/glslang.map"
      ;;
  esac
  PHP_SUBST([GLSLANG_SHARED_LIBADD])

  PHP_NEW_EXTENSION([glslang],
    [src/glslang.c src/runtime.c src/glslang_resource.c src/glslang_shader.c src/glslang_program.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
