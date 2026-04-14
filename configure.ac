AC_INIT([System], [1.0])
AM_INIT_AUTOMAKE([-Wall foreign])

AC_PROG_CC

dnl =========================
dnl Detect Termux vs Linux
dnl =========================

AC_MSG_CHECKING([for Termux environment])

if test -n "$PREFIX" && test -d "$PREFIX/bin"; then
    AC_MSG_RESULT([yes])
    DEFAULT_PREFIX="$PREFIX"
else
    AC_MSG_RESULT([no])
    DEFAULT_PREFIX="/usr"
fi

dnl Set prefix ONLY if user did not specify one
if test "x$prefix" = "xNONE"; then
    prefix="$DEFAULT_PREFIX"
fi

AC_SUBST(prefix)

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
