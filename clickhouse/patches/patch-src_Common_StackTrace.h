$NetBSD$

illumos regset.h defines unprefixed i386 gregset_t index macros, including
ERR and FS, which conflict with ProgressOption::ERR and the FS namespace.
ClickHouse uses only the REG_-prefixed names, so undefine the two on SunOS.
Taken from Josh Carp's illumos portability commit ce835522b20.

Not needed from 26.9, which has
https://github.com/ClickHouse/ClickHouse/pull/117363.

--- src/Common/StackTrace.h
+++ src/Common/StackTrace.h
@@ -29,6 +29,14 @@
 #   define _XOPEN_SOURCE 700
 #endif
 #include <ucontext.h>
+
+#if defined(OS_SUNOS)
+/** illumos regset.h includes unprefixed macros for i386 gregset_t indices. These macros aren't used
+  * in ClickHouse, and conflict with `ProgressOption::ERR` and the `FS` namespace.
+  */
+#undef ERR
+#undef FS
+#endif
 #endif
 
 /** The stack trace of the throw that created an exception, recorded inside the `std::exception`
