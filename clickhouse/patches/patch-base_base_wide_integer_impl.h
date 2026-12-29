$NetBSD$

Call std::floor. illumos <math.h> declares only the double version in the
global namespace, so floor() on a long double lost the low bits, and
converting a double near the Int128 limits gave a different result than on
Linux.

--- base/base/wide_integer_impl.h
+++ base/base/wide_integer_impl.h
@@ -627,7 +627,7 @@
         // Calculate remainder: t - floor(alpha) * max_int
         // On platforms with >64-bit mantissa, round the multiplication to 64-bit precision
         // to match x86's 80-bit extended behavior
-        T remainder_subtrahend = floor(alpha) * static_cast<T>(max_int);
+        T remainder_subtrahend = std::floor(alpha) * static_cast<T>(max_int);
 #if (LDBL_MANT_DIG > 64)
         if constexpr (std::is_same_v<T, FromDoubleIntermediateType>)
         {
