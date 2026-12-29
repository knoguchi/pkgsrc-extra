$NetBSD$

Use threads with the explicit stack size for the global thread pool on illumos too. See
patch-src_Common_ThreadStackSize.h.
Not submitted upstream.

--- src/Common/ThreadPool.h.orig
+++ src/Common/ThreadPool.h
@@ -278,7 +278,7 @@
 /// stack than the small 512 KiB default (see ThreadStackSize.h); elsewhere plain std::thread, whose
 /// default stack already follows RLIMIT_STACK. `std::is_same_v<Thread, GlobalThreadType>` is used
 /// across ThreadPoolImpl to tell the global pool apart from local (ThreadFromGlobalPool) pools.
-#if defined(OS_DARWIN)
+#if defined(OS_DARWIN) || defined(OS_SUNOS)
 using GlobalThreadType = DB::ThreadWithStackSize;
 #else
 using GlobalThreadType = std::thread;
