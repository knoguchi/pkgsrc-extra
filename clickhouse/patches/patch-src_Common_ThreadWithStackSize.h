$NetBSD$

Build the std::thread replacement that sets the stack size on illumos too. See
patch-src_Common_ThreadStackSize.h.
Not submitted upstream.

--- src/Common/ThreadWithStackSize.h.orig
+++ src/Common/ThreadWithStackSize.h
@@ -2,7 +2,7 @@
 
 #include <Common/ThreadStackSize.h>
 
-#if defined(OS_DARWIN)
+#if defined(OS_DARWIN) || defined(OS_SUNOS)
 
 #include <cerrno>
 #include <exception>
