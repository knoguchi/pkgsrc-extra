$NetBSD$

Two test files defined different global ResourceTest fixtures, and the
linker used one destructor for both, crashing unit_tests_dbms.
From https://github.com/ClickHouse/ClickHouse/pull/132058.

Merged; not needed from 26.11.

--- src/Common/Scheduler/Nodes/tests/gtest_time_shared_scheduler.cpp
+++ src/Common/Scheduler/Nodes/tests/gtest_time_shared_scheduler.cpp
@@ -14,6 +14,9 @@
 
 using namespace DB;
 
+namespace
+{
+
 struct ResourceTest : public ResourceTestBase
 {
     TimeSharedScheduler scheduler;
@@ -40,6 +43,8 @@ struct ResourceTest : public ResourceTestBase
     }
 };
 
+}
+
 struct ResourceHolder
 {
     ResourceTest & t;
