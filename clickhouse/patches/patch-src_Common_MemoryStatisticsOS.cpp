$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, for
system.asynchronous_metrics and for MemoryWorker, which corrects the
memory tracker from RSS. Backport of ClickHouse PR 117757 (in 26.9) and
PR 127616 (in 26.11).

Not needed from 26.11.

--- src/Common/MemoryStatisticsOS.cpp
+++ src/Common/MemoryStatisticsOS.cpp
@@ -1,4 +1,6 @@
-#if defined(OS_LINUX) || defined(OS_FREEBSD)
+#include <Common/MemoryStatisticsOS.h>
+
+#if HAS_MEMORY_STATISTICS_OS
 
 #include <sys/types.h>
 #include <sys/stat.h>
@@ -6,11 +8,12 @@
 #include <sys/sysctl.h>
 #include <sys/user.h>
 #endif
+#if defined(OS_SUNOS)
+#include <procfs.h>
+#endif
 #include <fcntl.h>
 #include <unistd.h>
 
-#include <Common/MemoryStatisticsOS.h>
-
 #include <Common/logger_useful.h>
 #include <base/getPageSize.h>
 #include <Common/Exception.h>
@@ -22,16 +25,17 @@
 namespace DB
 {
 
-#if defined(OS_LINUX)
-
 namespace ErrorCodes
 {
     extern const int FILE_DOESNT_EXIST;
     extern const int CANNOT_OPEN_FILE;
     extern const int CANNOT_READ_FROM_FILE_DESCRIPTOR;
     extern const int CANNOT_CLOSE_FILE;
+    extern const int SYSTEM_ERROR;
 }
 
+#if defined(OS_LINUX)
+
 static constexpr auto filename = "/proc/self/statm";
 
 MemoryStatisticsOS::MemoryStatisticsOS()
@@ -113,11 +117,6 @@ MemoryStatisticsOS::Data MemoryStatisticsOS::get() const
 
 #if defined(OS_FREEBSD)
 
-namespace ErrorCodes
-{
-    extern const int SYSTEM_ERROR;
-}
-
 MemoryStatisticsOS::MemoryStatisticsOS()
 {
     pagesize = static_cast<size_t>(::getPageSize());
@@ -156,6 +155,66 @@ MemoryStatisticsOS::Data MemoryStatisticsOS::get() const
 
 #endif
 
+#if defined(OS_SUNOS)
+
+static constexpr auto filename = "/proc/self/psinfo";
+
+MemoryStatisticsOS::MemoryStatisticsOS()
+{
+    psinfo_fd = ::open(filename, O_RDONLY | O_CLOEXEC);
+
+    if (-1 == psinfo_fd)
+        ErrnoException::throwFromPath(
+            errno == ENOENT ? ErrorCodes::FILE_DOESNT_EXIST : ErrorCodes::CANNOT_OPEN_FILE, filename, "Cannot open file {}", filename);
+}
+
+MemoryStatisticsOS::~MemoryStatisticsOS()
+{
+    if (0 != ::close(psinfo_fd))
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
+    psinfo_t info{};
+    ssize_t bytes_read;
+
+    do
+    {
+        bytes_read = ::pread(psinfo_fd, &info, sizeof(info), 0);
+    } while (bytes_read == -1 && errno == EINTR);
+
+    if (bytes_read == -1)
+        ErrnoException::throwFromPath(
+            ErrorCodes::CANNOT_READ_FROM_FILE_DESCRIPTOR, filename, "Cannot read from file {}", filename);
+
+    if (static_cast<size_t>(bytes_read) != sizeof(info))
+        throw DB::Exception(
+            ErrorCodes::CANNOT_READ_FROM_FILE_DESCRIPTOR,
+            "Cannot read from file {}: expected {} bytes, got {}",
+            filename,
+            sizeof(info),
+            bytes_read);
+
+    Data data{};
+    data.virt = static_cast<uint64_t>(info.pr_size) * 1024;
+    data.resident = static_cast<uint64_t>(info.pr_rssize) * 1024;
+
+    return data;
+}
+
+#endif
+
 }
 
 #endif
