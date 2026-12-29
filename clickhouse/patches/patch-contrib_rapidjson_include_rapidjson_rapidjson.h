$NetBSD$

RapidJSON keeps only the low 48 bits of a pointer and clears the rest when
it reads it back. illumos amd64 puts user mappings such as the stack in the
upper half (0xfffffc7f...), so with allow_simdjson=0 the JSON functions
returned 0 or Null, or crashed.

--- contrib/rapidjson/include/rapidjson/rapidjson.h
+++ contrib/rapidjson/include/rapidjson/rapidjson.h
@@ -332,7 +332,7 @@
     \c GenericValue uses this optimization to reduce its size form 24 bytes to 16 bytes in 64-bit architecture.
 */
 #ifndef RAPIDJSON_48BITPOINTER_OPTIMIZATION
-#if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) || defined(__x86_64) || defined(_M_X64) || defined(_M_AMD64)
+#if !defined(__sun) && (defined(__amd64__) || defined(__amd64) || defined(__x86_64__) || defined(__x86_64) || defined(_M_X64) || defined(_M_AMD64))
 #define RAPIDJSON_48BITPOINTER_OPTIMIZATION 1
 #else
 #define RAPIDJSON_48BITPOINTER_OPTIMIZATION 0
