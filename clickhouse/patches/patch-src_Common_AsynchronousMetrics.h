$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, for
system.asynchronous_metrics and for MemoryWorker, which corrects the
memory tracker from RSS. Backport of ClickHouse PR 117757 (in 26.9) and
PR 127616 (in 26.11).

Also report MemoryResidentMax on illumos as the highest MemoryResident seen
by the asynchronous metrics updates since the server started:
getrusage(3C) sets ru_maxrss to 0 there, and procfs keeps no peak.

Not needed once https://github.com/ClickHouse/ClickHouse/pull/146861
(MemoryResidentMax) is merged and in the packaged release.

--- src/Common/AsynchronousMetrics.h
+++ src/Common/AsynchronousMetrics.h
@@ -160,9 +160,13 @@ private:
     /// Values store the result of the last update prepared for reading.
     AsynchronousMetricValues values TSA_GUARDED_BY(values_mutex);
 
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if HAS_MEMORY_STATISTICS_OS
     MemoryStatisticsOS memory_stat TSA_GUARDED_BY(data_mutex);
 #endif
+#if defined(OS_SUNOS)
+    /// Highest MemoryResident seen by update(), reported as MemoryResidentMax.
+    UInt64 max_resident TSA_GUARDED_BY(data_mutex) = 0;
+#endif
 
     [[maybe_unused]] const bool update_jemalloc_epoch;
     [[maybe_unused]] const bool update_rss;
