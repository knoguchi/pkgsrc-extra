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

--- src/Common/AsynchronousMetrics.cpp
+++ src/Common/AsynchronousMetrics.cpp
@@ -1301,7 +1301,7 @@ void AsynchronousMetrics::update(TimePoint update_time, bool force_update)
         "The difference in time the thread for calculation of the asynchronous metrics was scheduled to wake up and the time it was in fact, woken up."
         " A proxy-indicator of overall system latency and responsiveness." };
 
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if HAS_MEMORY_STATISTICS_OS
     MemoryStatisticsOS::Data memory_statistics_data = memory_stat.get();
 #endif
 
@@ -1496,7 +1496,7 @@ void AsynchronousMetrics::update(TimePoint update_time, bool force_update)
 #endif
 
     /// Process process memory usage according to OS
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if HAS_MEMORY_STATISTICS_OS
     {
         MemoryStatisticsOS::Data & data = memory_statistics_data;
 
@@ -1522,24 +1522,33 @@ void AsynchronousMetrics::update(TimePoint update_time, bool force_update)
             "When userspace page cache is disabled, this value equals MemoryResident."
         };
 
-#if !defined(OS_FREEBSD)
+#if !defined(OS_FREEBSD) && !defined(OS_SUNOS)
         new_values["MemoryShared"] = { data.shared,
             "The amount of memory used by the server process, that is also shared by another processes, in bytes."
             " ClickHouse does not use shared memory, but some memory can be labeled by OS as shared for its own reasons."
             " This metric does not make a lot of sense to watch, and it exists only for completeness reasons."};
 #endif
+#if !defined(OS_SUNOS)
         new_values["MemoryCode"] = { data.code,
             "The amount of virtual memory mapped for the pages of machine code of the server process, in bytes." };
         new_values["MemoryDataAndStack"] = { data.data_and_stack,
             "The amount of virtual memory mapped for the use of stack and for the allocated memory, in bytes."
             " It is unspecified whether it includes the per-thread stacks and most of the allocated memory, that is allocated with the 'mmap' system call."
             " This metric exists only for completeness reasons. I recommend to use the `MemoryResident` metric for monitoring."};
+#endif
 
         if (update_rss)
             MemoryTracker::updateRSS(data.resident);
     }
 
     {
+#if defined(OS_SUNOS)
+        /// illumos getrusage(3C) sets ru_maxrss to 0, and procfs keeps no peak,
+        /// so report the highest resident set size seen by these updates.
+        max_resident = std::max(max_resident, memory_statistics_data.resident);
+        new_values["MemoryResidentMax"] = { max_resident,
+            "Maximum amount of physical memory used by the server process, in bytes." };
+#else
         struct rusage rusage{};
         if (!getrusage(RUSAGE_SELF, &rusage))
         {
@@ -1550,6 +1559,7 @@ void AsynchronousMetrics::update(TimePoint update_time, bool force_update)
         {
             LOG_ERROR(log, "Cannot obtain resource usage: {}", errnoToString(errno));
         }
+#endif
     }
 #endif
 
