$NetBSD$

Without jemalloc, malloc and realloc are not intercepted (malloc.cpp),
so the two tests that expect the tracker to count them cannot pass.

--- src/Common/tests/gtest_allocation_interceptors.cpp
+++ src/Common/tests/gtest_allocation_interceptors.cpp
@@ -78,6 +78,9 @@ void checkMemory(auto allocation_callback, auto deallocation_callback)
 
 TEST(AllocationInterceptors, MallocIncreasesTheMemoryTracker)
 {
+#if defined(OS_SUNOS)
+    GTEST_SKIP() << "malloc is intercepted only with jemalloc (malloc.cpp)";
+#endif
     checkMemory([&]()
     {
         /// Several tricks to ensure the compiler doesn't optimize the allocation out.
@@ -102,6 +105,9 @@ TEST(AllocationInterceptors, NewDeleteIncreasesTheMemoryTracker)
 
 TEST(AllocationInterceptors, FailedReallocPreservesOldAllocationAccounting)
 {
+#if defined(OS_SUNOS)
+    GTEST_SKIP() << "malloc is intercepted only with jemalloc (malloc.cpp)";
+#endif
     MainThreadStatus::getInstance();
     total_memory_tracker.resetCounters();
     CurrentThread::get().memory_tracker.resetCounters();
