$NetBSD$

Two test files defined different global ResourceTest fixtures, and the
linker used one destructor for both, crashing unit_tests_dbms.
From https://github.com/ClickHouse/ClickHouse/pull/132058.

Merged; not needed from 26.11.

--- src/Common/Scheduler/Nodes/tests/gtest_workload_resource_manager.cpp
+++ src/Common/Scheduler/Nodes/tests/gtest_workload_resource_manager.cpp
@@ -200,6 +200,9 @@ private:
     }
 };
 
+namespace
+{
+
 struct ResourceTest : ResourceTestManager<WorkloadResourceManager>
 {
     WorkloadEntityTestStorage storage;
@@ -324,6 +327,8 @@ struct ResourceTest : ResourceTestManager<WorkloadResourceManager>
     }
 };
 
+}
+
 using TestGuard = ResourceTest::Guard;
 
 TEST(SchedulerWorkloadResourceManager, Smoke)
