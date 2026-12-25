$NetBSD$

The test runs "hostname -i", which illumos hostname does not support.

--- src/Common/tests/gtest_local_address.cpp
+++ src/Common/tests/gtest_local_address.cpp
@@ -7,6 +7,9 @@
 
 TEST(LocalAddress, SmokeTest)
 {
+#if defined(OS_SUNOS)
+    GTEST_SKIP() << "illumos hostname has no -i option";
+#endif
     DB::ShellCommand::Config config("/bin/hostname");
     config.arguments = {"-i"};
     auto cmd = DB::ShellCommand::executeDirect(config);
