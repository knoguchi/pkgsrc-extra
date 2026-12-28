$NetBSD$

Add explicit instantiation definitions for the FunctionComparison specializations that other
translation units declare as extern template. Without them
the constructors are undefined at link time.

Not needed from 26.9.

--- src/Functions/less.cpp
+++ src/Functions/less.cpp
@@ -80,4 +80,8 @@
         input_rows_count);
 }
 
+
+/// Explicit instantiation definition for the extern template declared in other TUs.
+template class FunctionComparison<LessOp, NameLess>;
+
 }
