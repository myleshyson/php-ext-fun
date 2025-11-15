dnl Autotools config.m4 for PHP extension sdphp

dnl Comments in this file start with the string 'dnl' (discard to next line).
dnl Remove where necessary.

dnl Auto-detect CBLAS and enable by default if found
PHP_ARG_WITH([sdphp],
  [for sdphp support],
  [AS_HELP_STRING([--with-sdphp],
    [Include sdphp support. Requires CBLAS/OpenBLAS library.])],
  [yes])

AS_VAR_IF([PHP_SDPHP], [no],, [
  dnl This section is executed when extension is enabled
  dnl Auto-detect CBLAS library
  AC_MSG_CHECKING([for CBLAS library])

  dnl Try OpenBLAS first
  PHP_CHECK_LIBRARY([openblas], [cblas_dgemm], [
    PHP_ADD_LIBRARY([openblas],, [SDPHP_SHARED_LIBADD])
    AC_MSG_RESULT([found OpenBLAS])
  ], [
    dnl Try standard CBLAS
    PHP_CHECK_LIBRARY([cblas], [cblas_dgemm], [
      PHP_ADD_LIBRARY([cblas],, [SDPHP_SHARED_LIBADD])
      AC_MSG_RESULT([found CBLAS])
    ], [
      dnl Check for blas (reference implementation)
      PHP_CHECK_LIBRARY([blas], [cblas_dgemm], [
        PHP_ADD_LIBRARY([blas],, [SDPHP_SHARED_LIBADD])
        AC_MSG_RESULT([found reference BLAS])
      ], [
        AC_MSG_RESULT([not found])
        AC_MSG_ERROR([
**************************************************************************
CBLAS library not found. The sdphp extension requires CBLAS/OpenBLAS.

To install:
  - Debian/Ubuntu: apt-get install libopenblas-dev
  - RHEL/Fedora:   dnf install openblas-devel
  - macOS:         brew install openblas

Then re-run: phpize && ./configure
**************************************************************************
        ])
      ])
    ])
  ])

  dnl Add linked libraries flags for shared extension to the generated Makefile.
  PHP_SUBST([SDPHP_SHARED_LIBADD])

  dnl Define a preprocessor macro to indicate that this PHP extension can
  dnl be dynamically loaded as a shared module or is statically built into PHP.
  AC_DEFINE([HAVE_SDPHP], [1],
    [Define to 1 if the PHP extension 'sdphp' is available.])

  dnl Configure extension sources and compilation flags.
  PHP_NEW_EXTENSION([sdphp],
    [sdphp.c],
    [$ext_shared],,
    [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])
])
