$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, so
system.asynchronous_metrics has MemoryVirtual, MemoryResident,
MemoryResidentWithoutPageCache and MemoryResidentMax, and MemoryTracker
gets its RSS updates. 26.8 reads them only on Linux and FreeBSD.
ru_maxrss is in pages on illumos. From jperkin/ClickHouse 2561525ebe8.

--- src/Common/MemoryStatisticsOS.h
+++ src/Common/MemoryStatisticsOS.h
@@ -1,5 +1,5 @@
 #pragma once
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if defined(OS_LINUX) || defined(OS_FREEBSD) || defined(OS_SUNOS)
 #include <cstdint>
 #if defined(OS_FREEBSD)
 #include <unistd.h>
@@ -29,8 +29,11 @@
 #if defined(OS_LINUX)
         uint64_t shared;
 #endif
+#if !defined(OS_SUNOS)
+        /// psinfo on illumos provides no code / data-and-stack breakdown.
         uint64_t code;
         uint64_t data_and_stack;
+#endif
     };
 
     MemoryStatisticsOS();
@@ -40,7 +43,7 @@
     Data get() const;
 
 private:
-#if defined(OS_LINUX)
+#if defined(OS_LINUX) || defined(OS_SUNOS)
     int fd;
 #endif
 #if defined(OS_FREEBSD)
