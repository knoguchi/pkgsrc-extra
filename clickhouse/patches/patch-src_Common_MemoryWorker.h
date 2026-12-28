$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, for
system.asynchronous_metrics and for MemoryWorker, which corrects the
memory tracker from RSS. Backport of ClickHouse PR 117757 (in 26.9) and
PR 127616 (in 26.11).

Not needed from 26.11.

--- src/Common/MemoryWorker.h
+++ src/Common/MemoryWorker.h
@@ -3,6 +3,7 @@
 #include <Common/CgroupsMemoryUsageObserver.h>
 #include <Common/ThreadPool.h>
 #include <Common/Jemalloc.h>
+#include <Common/MemoryStatisticsOS.h>
 #include <Common/PageCache.h>
 #include <IO/ReadBufferFromFile.h>
 
@@ -107,7 +108,8 @@ public:
     {
         None,
         Cgroups,
-        Jemalloc
+        Jemalloc,
+        OS
     };
 
     MemoryUsageSource getSource();
@@ -242,6 +244,10 @@ private:
 
     std::shared_ptr<ICgroupsReader> cgroups_reader;
 
+#if HAS_MEMORY_STATISTICS_OS
+    std::unique_ptr<MemoryStatisticsOS> os_memory_statistics;
+#endif
+
     std::shared_ptr<PageCache> page_cache;
 
 #if USE_JEMALLOC
