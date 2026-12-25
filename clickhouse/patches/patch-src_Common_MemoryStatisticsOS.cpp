$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, so
system.asynchronous_metrics has MemoryVirtual, MemoryResident,
MemoryResidentWithoutPageCache and MemoryResidentMax, and MemoryTracker
gets its RSS updates. 26.8 reads them only on Linux and FreeBSD.
ru_maxrss is in pages on illumos. From jperkin/ClickHouse 2561525ebe8.

--- src/Common/MemoryStatisticsOS.cpp
+++ src/Common/MemoryStatisticsOS.cpp
@@ -1,4 +1,4 @@
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#if defined(OS_LINUX) || defined(OS_FREEBSD) || defined(OS_SUNOS)
 
 #include <sys/types.h>
 #include <sys/stat.h>
@@ -6,6 +6,9 @@
 #include <sys/sysctl.h>
 #include <sys/user.h>
 #endif
+#if defined(OS_SUNOS)
+#include <procfs.h>
+#endif
 #include <fcntl.h>
 #include <unistd.h>
 
@@ -153,6 +156,63 @@
 
     return data;
 }
+
+#endif
+
+#if defined(OS_SUNOS)
+
+namespace ErrorCodes
+{
+    extern const int FILE_DOESNT_EXIST;
+    extern const int CANNOT_OPEN_FILE;
+    extern const int CANNOT_READ_FROM_FILE_DESCRIPTOR;
+    extern const int CANNOT_CLOSE_FILE;
+}
+
+static constexpr auto filename = "/proc/self/psinfo";
+
+MemoryStatisticsOS::MemoryStatisticsOS()
+{
+    fd = ::open(filename, O_RDONLY | O_CLOEXEC);
+
+    if (-1 == fd)
+        ErrnoException::throwFromPath(
+            errno == ENOENT ? ErrorCodes::FILE_DOESNT_EXIST : ErrorCodes::CANNOT_OPEN_FILE, filename, "Cannot open file {}", filename);
+}
+
+MemoryStatisticsOS::~MemoryStatisticsOS()
+{
+    if (0 != ::close(fd))
+    {
+        try
+        {
+            ErrnoException::throwFromPath(
+                ErrorCodes::CANNOT_CLOSE_FILE, filename, "File descriptor for '{}' could not be closed", filename);
+        }
+        catch (const ErrnoException &)
+        {
+            DB::tryLogCurrentException(__PRETTY_FUNCTION__);
+        }
+    }
+}
+
+MemoryStatisticsOS::Data MemoryStatisticsOS::get() const
+{
+    psinfo_t psinfo;
+
+    ssize_t res = ::pread(fd, &psinfo, sizeof(psinfo), 0);
+    if (-1 == res)
+        ErrnoException::throwFromPath(ErrorCodes::CANNOT_READ_FROM_FILE_DESCRIPTOR, filename, "Cannot read from file {}", filename);
+    if (res != static_cast<ssize_t>(sizeof(psinfo)))
+        throw Exception(ErrorCodes::CANNOT_READ_FROM_FILE_DESCRIPTOR, "Short read of {}: {} out of {} bytes", filename, res, sizeof(psinfo));
+
+    Data data;
+    /// psinfo sizes are in kilobytes.
+    data.virt = psinfo.pr_size * 1024;
+    data.resident = psinfo.pr_rssize * 1024;
+
+    return data;
+}
 
 #endif
 
