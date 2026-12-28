$NetBSD$

RowRefList packs the pointer to its row list into the low 48 bits of a
word and the row count into the bits above. illumos amd64 puts mmap'ed
memory in the upper half (0xfffffc7f...), so a JOIN with duplicate keys
failed with "Arena pointer does not fit in 48 bits" when the heap is there
(UMEM_OPTIONS=backend=mmap). Mask the pointer when packing, and sign-extend
bit 47 when decoding on illumos amd64.
The change proposed in https://github.com/ClickHouse/ClickHouse/pull/146684,
ported to 26.8 (issue https://github.com/ClickHouse/ClickHouse/issues/146651).

Not needed once that PR is merged and in the packaged release.

--- src/Interpreters/RowRefs.h
+++ src/Interpreters/RowRefs.h
@@ -157,7 +157,7 @@
     const Batch * asBatch() const
     {
         chassert(word != 0 && !isInline());
-        return reinterpret_cast<const Batch *>(word & PTR_MASK); /// NOLINT(performance-no-int-to-ptr)
+        return reinterpret_cast<const Batch *>(unpackBatchPointer(word)); /// NOLINT(performance-no-int-to-ptr)
     }
 
     /// Not const on purpose: a const-qualified version returning a mutable `Batch *` would leak
@@ -166,7 +166,7 @@
     Batch * asBatch() /// NOLINT(readability-make-member-function-const)
     {
         chassert(word != 0 && !isInline());
-        return reinterpret_cast<Batch *>(word & PTR_MASK); /// NOLINT(performance-no-int-to-ptr)
+        return reinterpret_cast<Batch *>(unpackBatchPointer(word)); /// NOLINT(performance-no-int-to-ptr)
     }
 
     /// Total number of rows for this key. Load-free unless the count saturated.
@@ -363,15 +363,25 @@
     std::default_sentinel_t end() const { return {}; } /// NOLINT(readability-convert-member-functions-to-static)
 
 private:
+    static UInt64 unpackBatchPointer(UInt64 value)
+    {
+#if defined(OS_SUNOS) && defined(__x86_64__)
+        /// Discard the count and restore the high bits of upper-half mappings on illumos.
+        return static_cast<UInt64>(static_cast<Int64>(value << 16) >> 16);
+#else
+        return value & PTR_MASK;
+#endif
+    }
+
     /// Repoint `word` at `b` with the saturating row count in bits 62..48. The cell-node pointer is
     /// stable across inserts, so this only rewrites the count bits of an already-resident cache line.
     void setListWord(Batch * b, UInt64 total_rows_)
     {
         const UInt64 ptr = reinterpret_cast<UInt64>(b);
-        if (ptr & ~PTR_MASK) [[unlikely]]
+        if (unpackBatchPointer(ptr) != ptr) [[unlikely]]
             throwRowRefPointerTooLarge();
         const UInt64 count = total_rows_ < COUNT_SAT ? total_rows_ : COUNT_SAT;
-        word = ptr | (count << COUNT_SHIFT);
+        word = (ptr & PTR_MASK) | (count << COUNT_SHIFT);
     }
 };
 
