$NetBSD$

Add explicit instantiation definitions for the FunctionComparison specializations that other
translation units declare as extern template. Without them
the constructors are undefined at link time.

Not needed from 26.9.

--- src/Functions/isNotDistinctFrom.cpp
+++ src/Functions/isNotDistinctFrom.cpp
@@ -84,4 +84,8 @@
         input_rows_count);
 }
 
+
+/// Explicit instantiation definition for the extern template declared in other TUs.
+template class FunctionComparison<EqualsOp, NameEquals, true>;
+
 }
