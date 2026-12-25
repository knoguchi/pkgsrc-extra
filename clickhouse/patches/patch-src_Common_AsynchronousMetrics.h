$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, so
system.asynchronous_metrics has MemoryVirtual, MemoryResident,
MemoryResidentWithoutPageCache and MemoryResidentMax, and MemoryTracker
gets its RSS updates. 26.8 reads them only on Linux and FreeBSD.
ru_maxrss is in pages on illumos. From jperkin/ClickHouse 2561525ebe8.

--- src/Common/AsynchronousMetrics.h
+++ src/Common/AsynchronousMetrics.h
@@ -160,7 +160,7 @@
     /// Values store the result of the last update prepared for reading.
     AsynchronousMetricValues values TSA_GUARDED_BY(values_mutex);
 
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if defined(OS_LINUX) || defined(OS_FREEBSD) || defined(OS_SUNOS)
     MemoryStatisticsOS memory_stat TSA_GUARDED_BY(data_mutex);
 #endif
 
