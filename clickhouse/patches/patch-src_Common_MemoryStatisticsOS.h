$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, for
system.asynchronous_metrics and for MemoryWorker, which corrects the
memory tracker from RSS. Backport of ClickHouse PR 117757 (in 26.9) and
PR 127616 (in 26.11).

Not needed from 26.11.

--- src/Common/MemoryStatisticsOS.h
+++ src/Common/MemoryStatisticsOS.h
@@ -1,5 +1,12 @@
 #pragma once
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+
+#if defined(OS_LINUX) || defined(OS_FREEBSD) || defined(OS_SUNOS)
+#    define HAS_MEMORY_STATISTICS_OS 1
+#else
+#    define HAS_MEMORY_STATISTICS_OS 0
+#endif
+
+#if HAS_MEMORY_STATISTICS_OS
 #include <cstdint>
 #if defined(OS_FREEBSD)
 #include <unistd.h>
@@ -47,6 +54,9 @@ private:
     size_t pagesize;
     pid_t self;
 #endif
+#if defined(OS_SUNOS)
+    int psinfo_fd;
+#endif
 };
 
 }
