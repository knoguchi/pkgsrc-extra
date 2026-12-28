$NetBSD$

These tests need the ANTLR4 grammars. Skip them when they are disabled
(ENABLE_LIBRARIES=OFF).
From https://github.com/ClickHouse/ClickHouse/pull/146748 (issue 146727),
ported to 26.8.

Merged; not needed from 27.1.

--- src/Parsers/Prometheus/tests/gtest_PromQLParser.cpp
+++ src/Parsers/Prometheus/tests/gtest_PromQLParser.cpp
@@ -4,8 +4,11 @@
 
 #include <fmt/format.h>
 
+#include "config.h"
+
 using namespace DB;
 
+#if USE_ANTLR4_GRAMMARS
 namespace
 {
     String parse(std::string_view input)
@@ -1651,3 +1654,5 @@ TEST(PromQLParser, RejectUnicodeSurrogateEscapes)
     EXPECT_EQ(parseStringLiteral(R"("\U00010000")"), "\xF0\x90\x80\x80");
     EXPECT_EQ(parseStringLiteral(R"("\U0010FFFF")"), "\xF4\x8F\xBF\xBF");
 }
+
+#endif
