$NetBSD$

Give the threads ClickHouse creates an 8 MiB stack on illumos, as it already does on macOS.
illumos threads get 2 MiB by default, where Linux follows RLIMIT_STACK (normally 8 MiB). The
parser calls checkStackSize only every 8192 levels of nesting, and 2 MiB runs out before the
first check: with max_parser_depth raised, a type nested 3000 levels deep crashed the server
(test 02985_parser_check_stack_size). This size also applies to the server's connection threads.
Not submitted upstream.

--- src/Common/ThreadStackSize.h.orig
+++ src/Common/ThreadStackSize.h
@@ -15,7 +15,7 @@
 ///
 /// To avoid this, on Darwin we explicitly request an 8 MiB stack, matching the usual Linux default.
 /// A value of 0 means "use the OS default" and is used on every other platform.
-#if defined(OS_DARWIN)
+#if defined(OS_DARWIN) || defined(OS_SUNOS)
 inline constexpr size_t DEFAULT_THREAD_STACK_SIZE = 8 * 1024 * 1024;
 #else
 inline constexpr size_t DEFAULT_THREAD_STACK_SIZE = 0;
