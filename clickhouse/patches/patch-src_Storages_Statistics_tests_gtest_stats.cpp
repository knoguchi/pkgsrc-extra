$NetBSD$

Statistics.Estimator creates a CountMinSketch statistic, which needs
DataSketches. Skip it when DataSketches is disabled (ENABLE_LIBRARIES=OFF).
From https://github.com/ClickHouse/ClickHouse/pull/146748 (issue 146727),
ported to 26.8.

Merged; not needed from 27.1.

--- src/Storages/Statistics/tests/gtest_stats.cpp
+++ src/Storages/Statistics/tests/gtest_stats.cpp
@@ -34,6 +34,8 @@
 #include <Parsers/parseQuery.h>
 #include <Parsers/ExpressionListParsers.h>
 
+#include "config.h"
+
 using namespace DB;
 
 namespace DB::ErrorCodes
@@ -108,6 +110,7 @@ TEST(Statistics, TryConvertToFloat64)
     EXPECT_FALSE(StatisticsUtils::tryConvertToFloat64(Field(Float64(1.0)), std::make_shared<DataTypeArray>(data_type)).has_value());
 }
 
+#if USE_DATASKETCHES
 TEST(Statistics, Estimator)
 {
     /// Register scalar functions used while interpreting estimator expressions so this
@@ -204,6 +207,7 @@ TEST(Statistics, Estimator)
     test_f("((a > 3 and a < 1000) or (a > 3 and a < 1011)) and (b = 500)", 503);
     test_f("a = 5 and a != 6", 1);
 }
+#endif
 
 TEST(Statistics, MinMaxEstimateLess)
 {
