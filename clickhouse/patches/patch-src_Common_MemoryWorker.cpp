$NetBSD$

Read process memory statistics from /proc/self/psinfo on illumos, for
system.asynchronous_metrics and for MemoryWorker, which corrects the
memory tracker from RSS. Backport of ClickHouse PR 117757 (in 26.9) and
PR 127616 (in 26.11).

26.8's getMemoryUsage returns the resident size instead of a MemoryUsage
struct, so the OS case returns it directly.

Not needed from 26.11.

--- src/Common/MemoryWorker.cpp
+++ src/Common/MemoryWorker.cpp
@@ -328,6 +328,7 @@ std::string_view sourceToString(MemoryWorker::MemoryUsageSource source)
     {
         case MemoryWorker::MemoryUsageSource::Cgroups: return "Cgroups";
         case MemoryWorker::MemoryUsageSource::Jemalloc: return "Jemalloc";
+        case MemoryWorker::MemoryUsageSource::OS: return "OS";
         case MemoryWorker::MemoryUsageSource::None: return "None";
     }
 }
@@ -338,6 +339,7 @@ std::string_view sourceToString(MemoryWorker::MemoryUsageSource source)
 /// Supported sources in order of priority
 /// - reading from cgroups' pseudo-files (fastest and most accurate)
 /// - reading jemalloc's resident stat (doesn't take into account allocations that didn't use jemalloc)
+/// - reading process RSS when cgroups and jemalloc are unavailable
 /// Also, different tick rates are used because not all options are equally fast
 MemoryWorker::MemoryWorker(
     MemoryWorkerConfig config,
@@ -486,6 +488,13 @@ MemoryWorker::MemoryWorker(
     source = MemoryUsageSource::Jemalloc;
     if (rss_update_period_ms == 0)
         rss_update_period_ms = jemalloc_memory_usage_tick_ms;
+#elif HAS_MEMORY_STATISTICS_OS
+    static constexpr uint64_t os_memory_usage_tick_ms{100};
+
+    os_memory_statistics = std::make_unique<MemoryStatisticsOS>();
+    source = MemoryUsageSource::OS;
+    if (rss_update_period_ms == 0)
+        rss_update_period_ms = os_memory_usage_tick_ms;
 #endif
 }
 
@@ -557,6 +566,12 @@ uint64_t MemoryWorker::getMemoryUsage(bool log_error)
 #else
             [[fallthrough]];
 #endif
+        case MemoryUsageSource::OS:
+#if HAS_MEMORY_STATISTICS_OS
+            if (os_memory_statistics != nullptr)
+                return os_memory_statistics->get().resident;
+#endif
+            [[fallthrough]];
         case MemoryUsageSource::None:
         {
             if (log_error)
