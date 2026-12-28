$NetBSD$

Give the unit-test context a configuration: without a Poco application,
Context::getConfigRef() threw "Null pointer".
From ClickHouse commit ba0d8d6dd8f5.

Not needed from 26.11, which has
https://github.com/ClickHouse/ClickHouse/pull/130128.

--- src/Common/tests/gtest_global_context.cpp
+++ src/Common/tests/gtest_global_context.cpp
@@ -2,6 +2,8 @@
 
 #include <Core/Settings.h>
 
+#include <Poco/Util/MapConfiguration.h>
+
 namespace DB::Setting
 {
 extern const SettingsString local_filesystem_read_method;
@@ -12,6 +14,8 @@ ContextHolder::ContextHolder()
     , context(DB::Context::createGlobal(shared_context.get()))
 {
     context->makeGlobalContext();
+    // Unit tests have no Poco application to provide a fallback configuration.
+    context->setConfig(new Poco::Util::MapConfiguration);
     context->setPath("./");
     const_cast<DB::Settings &>(context->getSettingsRef())[DB::Setting::local_filesystem_read_method] = "pread";
 }
