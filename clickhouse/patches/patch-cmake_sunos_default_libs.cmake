$NetBSD$

Link the static libgcc on illumos, not libgcc_s. -lgcc_s records a runtime dependency on
libgcc_s.so.1, which resolves to the platform copy in /usr/lib rather than the compiler's own,
which pkgsrc rejects. ClickHouse needs libgcc only for builtins; unwinding comes from the
bundled libunwind, so the shared copy would add a second unwinder. Reasoning from 9cb5562d549
(26.7 illumos fork), kept as in that commit.

--- cmake/sunos/default_libs.cmake
+++ cmake/sunos/default_libs.cmake
@@ -10,8 +10,9 @@
 set (DEFAULT_LIBS "-nodefaultlibs")
 
 # On SunOS/illumos, building compiler-rt from source is not yet supported
-# (no toolchain file in contrib/compiler-rt-cmake/), so we use -lgcc_s.
-set (BUILTINS_LIBRARY "-lgcc_s")
+# (no toolchain file in contrib/compiler-rt-cmake/), so the builtins come
+# from the static libgcc; unwinding comes from the bundled libunwind.
+set (BUILTINS_LIBRARY "-lgcc")
 
 set (DEFAULT_LIBS "${DEFAULT_LIBS} ${BUILTINS_LIBRARY} -lc -lm -lrt -lpthread -ldl -lsocket -lnsl -lsendfile -lproc -lumem")
 
