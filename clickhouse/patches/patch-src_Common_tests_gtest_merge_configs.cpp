$NetBSD$

These tests parse YAML. Skip them when yaml-cpp is disabled
(ENABLE_LIBRARIES=OFF).
From https://github.com/ClickHouse/ClickHouse/pull/146748 (issue 146727),
ported to 26.8.

Merged; not needed from 27.1.

--- src/Common/tests/gtest_merge_configs.cpp
+++ src/Common/tests/gtest_merge_configs.cpp
@@ -1,3 +1,6 @@
+#include "config.h"
+
+#if USE_YAML_CPP
 #include <gtest/gtest.h>
 
 #include <filesystem>
@@ -137,3 +140,5 @@ clickhouse:
     ASSERT_EQ("ENGINE MergeTree", configuration->getString("clickhouse.text_log.engine"));
     ASSERT_FALSE(configuration->has("clickhouse.text_log.partition_by"));
 }
+
+#endif
