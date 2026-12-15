PHP_ARG_WITH([hailo],
  [for HailoRT support],
  [AS_HELP_STRING([--with-hailo[=DIR]], [Enable the HailoRT bindings. DIR holds include/hailo/hailort.h])],
  [no])

PHP_ARG_ENABLE([hailo-probes],
  [whether to build the hailo probe switch],
  [AS_HELP_STRING([--enable-hailo-probes], [Build the probe switch. Never for a release build])],
  [no],
  [no])

if test "$PHP_HAILO" != "no"; then
  PHP_REQUIRE_CXX()

  if test "$PHP_HAILO_PROBES" != "no"; then
    AC_DEFINE([HAILO_PROBES], [1], [Probe builds can turn a refusal off through PHP_HAILO_PROBE_OFF])
  fi

  AC_MSG_CHECKING([for HailoRT])
  HAILO_DIR=
  for i in "$PHP_HAILO" "$HOME/.local" /usr/local /usr /opt/homebrew; do
    if test "$i" != "yes" && test -r "$i/include/hailo/hailort.h"; then
      HAILO_DIR=$i
      break
    fi
  done
  if test -z "$HAILO_DIR"; then
    AC_MSG_RESULT([not found])
    AC_MSG_ERROR([include/hailo/hailort.h not found. Pass --with-hailo=DIR])
  fi
  AC_MSG_RESULT([$HAILO_DIR])

  HAILO_LIBDIR=$HAILO_DIR/$PHP_LIBDIR
  if test ! -e "$HAILO_LIBDIR/libhailort.so" && test ! -e "$HAILO_LIBDIR/libhailort.dylib"; then
    HAILO_LIBDIR=$HAILO_DIR/lib
  fi

  PHP_CHECK_LIBRARY([hailort], [hailo_vdevice_dma_map_dmabuf],
    [
      PHP_ADD_INCLUDE([$HAILO_DIR/include])
      PHP_ADD_LIBRARY_WITH_PATH([hailort], [$HAILO_LIBDIR], [HAILO_SHARED_LIBADD])
    ],
    [AC_MSG_ERROR([HailoRT found at $HAILO_DIR but hailo_vdevice_dma_map_dmabuf does not link. HailoRT 5.3.0 or newer is required])],
    [-L$HAILO_LIBDIR])

  dnl The clock frequency calls came after 5.3.0.
  PHP_CHECK_LIBRARY([hailort], [hailo_get_nominal_clock_frequency],
    [AC_DEFINE([HAVE_HAILO_CLOCK_FREQUENCIES], [1], [HailoRT has the clock frequency calls])],
    [],
    [-L$HAILO_LIBDIR])
  PHP_SUBST([HAILO_SHARED_LIBADD])

  PHP_NEW_EXTENSION([hailo],
    [src/hailo.c src/runtime.c src/constants.c src/types.c src/functions.c src/callbacks.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])

  dnl HailoRT's C++ API needs C++14. PHP's own C++ rule carries no standard, so this one does.
  if test "$ext_shared" = "no"; then
    PHP_ADD_SOURCES(PHP_EXT_DIR(hailo), [src/infer.cpp src/genai.cpp], [-std=c++17 -DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])
  else
    PHP_ADD_SOURCES_X(PHP_EXT_DIR(hailo), [src/infer.cpp src/genai.cpp], [-std=c++17 -DZEND_ENABLE_STATIC_TSRMLS_CACHE=1], [shared_objects_hailo], [yes])
  fi
  case $host_os in
    darwin*) ;;
    *) PHP_ADD_LIBRARY([stdc++],, [HAILO_SHARED_LIBADD]) ;;
  esac
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
