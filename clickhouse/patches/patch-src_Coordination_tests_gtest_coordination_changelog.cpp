$NetBSD$

The keeper_changelog_preallocate_no_space failpoint is built only with
the fallocate path, which illumos does not build (Changelog.cpp), so the
test cannot make preallocation fail.

Not needed from 27.1, which has
https://github.com/ClickHouse/ClickHouse/pull/143436.

--- src/Coordination/tests/gtest_coordination_changelog.cpp
+++ src/Coordination/tests/gtest_coordination_changelog.cpp
@@ -353,6 +353,9 @@ TEST_P(CoordinationTestWithCompression, ChangelogTestFlushThrottling)
 /// the destroyed file buffer.
 TEST_P(CoordinationTestWithCompression, ChangelogTestAppendAfterPreallocationFailure)
 {
+#if defined(OS_SUNOS)
+    GTEST_SKIP() << "the preallocation failpoint is not built on illumos (Changelog.cpp)";
+#endif
     ChangelogDirTest test("./logs");
     this->setLogDirectory("./logs");
 
