$NetBSD$

The PRQL tests need Rust (ENABLE_RUST=OFF). Guard them with USE_PRQL, as
upstream master does.

Not needed from 26.11.

--- src/Parsers/tests/gtest_Parser.cpp
+++ src/Parsers/tests/gtest_Parser.cpp
@@ -28,6 +28,8 @@
 #include <Parsers/tests/gtest_common.h>
 #include <boost/algorithm/string/replace.hpp>
 
+#include "config.h"
+
 
 namespace
 {
@@ -1061,6 +1063,7 @@ TEST(ParserRenameQueryDeathTest, FormatNullToDatabaseAborts)
 }
 #endif
 
+#if USE_PRQL
 static constexpr size_t kDummyMaxQuerySize = 256 * 1024;
 static constexpr size_t kDummyMaxParserDepth = 256;
 static constexpr size_t kDummyMaxParserBacktracks = 1000000;
@@ -1080,6 +1083,7 @@ INSTANTIATE_TEST_SUITE_P(
                 "WITH\n    table_0 AS\n    (\n        SELECT\n            country,\n            city,\n            AVG(c + some_derived_value) AS _expr_0,\n            MAX(c + some_derived_value) AS aggr\n        FROM matches\n        WHERE (start_date > toDate('2023-05-30')) AND ((c + some_derived_value) > 0)\n        GROUP BY\n            country,\n            city\n    )\nSELECT\n    country,\n    city,\n    _expr_0,\n    aggr,\n    CONCAT(city, ' in ', country) AS place,\n    LEFT(country, 2) AS country_code\nFROM table_0\nORDER BY\n    aggr ASC,\n    country DESC\nLIMIT 20",
             },
         })));
+#endif
 
 namespace
 {
