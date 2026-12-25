$NetBSD$

Streaming exchange is not built on illumos
(QueryPlanOptimizationSettings.cpp), so test only the Persisted exchange.

--- src/Server/DistributedQuery/tests/gtest_distributed_query.cpp
+++ src/Server/DistributedQuery/tests/gtest_distributed_query.cpp
@@ -579,7 +579,10 @@ catch (Exception & e)
 TEST_F(DistributedQueryTest, ShuffleHashJoin)
 {
     executeTestWithExchangeKind("Persisted");
+#if !defined(OS_SUNOS)
+    /// Streaming exchange is not built on illumos (QueryPlanOptimizationSettings.cpp).
     executeTestWithExchangeKind("Streaming");
+#endif
 }
 
 /// A stream with no columns (case of `SELECT count()`) carries only row counts, so its chunks are
