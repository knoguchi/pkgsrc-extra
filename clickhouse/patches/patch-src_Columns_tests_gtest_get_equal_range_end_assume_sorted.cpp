$NetBSD$

MultiColumnHelperIgnoresCollation needs ICU. Skip it when ICU is disabled
(ENABLE_LIBRARIES=OFF).
From https://github.com/ClickHouse/ClickHouse/pull/146748 (issue 146727),
ported to 26.8.

Merged; not needed from 27.1.

--- src/Columns/tests/gtest_get_equal_range_end_assume_sorted.cpp
+++ src/Columns/tests/gtest_get_equal_range_end_assume_sorted.cpp
@@ -27,6 +27,8 @@
 
 #include <gtest/gtest.h>
 
+#include "config.h"
+
 using namespace DB;
 
 namespace
@@ -611,6 +613,7 @@ TEST(SortedEqualRuns, ColumnConstDefaultPath)
     }
 }
 
+#if USE_ICU
 TEST(SortedEqualRuns, MultiColumnHelperIgnoresCollation)
 {
     auto col = ColumnString::create();
@@ -629,6 +632,7 @@ TEST(SortedEqualRuns, MultiColumnHelperIgnoresCollation)
 
     EXPECT_EQ(getEqualRangeEndAssumeSorted(cols, descr, 0, col->size()), 1u);
 }
+#endif
 
 TEST(SortedEqualRuns, ColumnNullableNonCanonicalNullMap)
 {
