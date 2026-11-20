$NetBSD$

Add explicit instantiation definitions for the FunctionComparison specializations that other
translation units declare as extern template. Upstream master adds these in PR #130912 (fc0c675d6e5),
which is not in v26.8.39.19-lts. Without them the constructors are undefined at link time.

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
