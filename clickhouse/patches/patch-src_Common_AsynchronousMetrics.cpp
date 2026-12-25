$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, so
system.asynchronous_metrics has MemoryVirtual, MemoryResident,
MemoryResidentWithoutPageCache and MemoryResidentMax, and MemoryTracker
gets its RSS updates. 26.8 reads them only on Linux and FreeBSD.
ru_maxrss is in pages on illumos. From jperkin/ClickHouse 2561525ebe8.

--- src/Common/AsynchronousMetrics.cpp
+++ src/Common/AsynchronousMetrics.cpp
@@ -6,6 +6,7 @@
 #include <Interpreters/Context.h>
 #include <base/cgroupsv2.h>
 #include <base/find_symbols.h>
+#include <base/getPageSize.h>
 #include <sys/resource.h>
 #include <Common/AsynchronousMetrics.h>
 #include <Common/Exception.h>
@@ -1301,7 +1302,7 @@
         "The difference in time the thread for calculation of the asynchronous metrics was scheduled to wake up and the time it was in fact, woken up."
         " A proxy-indicator of overall system latency and responsiveness." };
 
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if defined(OS_LINUX) || defined(OS_FREEBSD) || defined(OS_SUNOS)
     MemoryStatisticsOS::Data memory_statistics_data = memory_stat.get();
 #endif
 
@@ -1496,7 +1497,7 @@
 #endif
 
     /// Process process memory usage according to OS
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if defined(OS_LINUX) || defined(OS_FREEBSD) || defined(OS_SUNOS)
     {
         MemoryStatisticsOS::Data & data = memory_statistics_data;
 
@@ -1522,18 +1523,20 @@
             "When userspace page cache is disabled, this value equals MemoryResident."
         };
 
-#if !defined(OS_FREEBSD)
+#if defined(OS_LINUX)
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
@@ -1543,7 +1546,13 @@
         struct rusage rusage{};
         if (!getrusage(RUSAGE_SELF, &rusage))
         {
-            new_values["MemoryResidentMax"] = { rusage.ru_maxrss * 1024 /* KiB -> bytes */,
+#if defined(OS_SUNOS)
+            /// On illumos, ru_maxrss is in pages, not kilobytes.
+            UInt64 max_rss = rusage.ru_maxrss * getPageSize();
+#else
+            UInt64 max_rss = rusage.ru_maxrss * 1024; /// KiB -> bytes
+#endif
+            new_values["MemoryResidentMax"] = { max_rss,
                 "Maximum amount of physical memory used by the server process, in bytes." };
         }
         else
