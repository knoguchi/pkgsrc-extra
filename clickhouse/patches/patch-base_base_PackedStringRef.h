$NetBSD$

PackedStringRef keeps the pointer of medium and large keys in the low 56
bits. illumos amd64 puts user mappings such as the stack in the upper
half (0xfffffc7f...), so those pointers lost their top byte and GROUP BY
on a String key could crash. Sign-extend bit 47 when decoding on illumos
amd64.
The change proposed in https://github.com/ClickHouse/ClickHouse/pull/146684,
ported to 26.8 (issue https://github.com/ClickHouse/ClickHouse/issues/146651).

Not needed once that PR is merged and in the packaged release.

--- base/base/PackedStringRef.h
+++ base/base/PackedStringRef.h
@@ -65,6 +65,17 @@
     /// truncation lossy; the setters assert the invariant in debug builds.
     static constexpr uint64_t POINTER_MASK = (uint64_t(1) << (PACKED_POINTER_BYTES * 8)) - 1;
 
+    /// Decode the low 56 bits of a word as a pointer. On illumos amd64 user mappings can be in
+    /// the upper half (e.g. `0xfffffc7f...`), where the top byte is a sign extension of bit 47.
+    static ALWAYS_INLINE const char * unpackPointer(uint64_t word)
+    {
+#if defined(OS_SUNOS) && defined(__x86_64__)
+        return reinterpret_cast<const char *>(static_cast<int64_t>(word << 16) >> 16);
+#else
+        return reinterpret_cast<const char *>(word & POINTER_MASK);
+#endif
+    }
+
 private:
     ALWAYS_INLINE uint8_t * rawBytes() { return reinterpret_cast<uint8_t *>(this); }
     ALWAYS_INLINE const uint8_t * rawBytes() const { return reinterpret_cast<const uint8_t *>(this); }
@@ -146,7 +157,7 @@
 
     ALWAYS_INLINE const char * getMediumPtr() const
     {
-        return reinterpret_cast<const char *>(loadLE(rawBytes() + sizeof(uint64_t), PACKED_POINTER_BYTES));
+        return unpackPointer(loadLE(rawBytes() + sizeof(uint64_t), sizeof(uint64_t)));
     }
 
     ALWAYS_INLINE uint64_t getLargeSize() const
@@ -156,7 +167,7 @@
 
     ALWAYS_INLINE const char * getLargePtr() const
     {
-        return reinterpret_cast<const char *>(loadLE(rawBytes() + sizeof(uint64_t), PACKED_POINTER_BYTES));
+        return unpackPointer(loadLE(rawBytes() + sizeof(uint64_t), sizeof(uint64_t)));
     }
 
     ALWAYS_INLINE uint32_t getHash() const
@@ -193,7 +204,7 @@
     /// Used by `keyHolderPersistKey` to rebind the key to arena-owned memory.
     ALWAYS_INLINE void setMediumPointer(const char * ptr)
     {
-        chassert((reinterpret_cast<uintptr_t>(ptr) >> (PACKED_POINTER_BYTES * 8)) == 0);
+        chassert(unpackPointer(reinterpret_cast<uintptr_t>(ptr)) == ptr);
         storeLE(rawBytes() + sizeof(uint64_t), reinterpret_cast<uintptr_t>(ptr), PACKED_POINTER_BYTES);
         rawBytes()[TAG_BYTE_OFFSET] = 0;
     }
@@ -201,7 +212,7 @@
     /// Set the large-string pointer (low 56 bits) and set the LARGE tag byte.
     ALWAYS_INLINE void setLargePointer(const char * ptr)
     {
-        chassert((reinterpret_cast<uintptr_t>(ptr) >> (PACKED_POINTER_BYTES * 8)) == 0);
+        chassert(unpackPointer(reinterpret_cast<uintptr_t>(ptr)) == ptr);
         storeLE(rawBytes() + sizeof(uint64_t), reinterpret_cast<uintptr_t>(ptr), PACKED_POINTER_BYTES);
         rawBytes()[TAG_BYTE_OFFSET] = LARGE_TAG_BYTE;
     }
@@ -311,8 +322,8 @@
         if (lhs_tag != rhs_tag || (lhs_tag & PackedStringRef::SMALL_LEN_NIBBLE_MASK))
             return false;
 
-        const char * lhs_ptr = reinterpret_cast<const char *>(lhs.high & PackedStringRef::POINTER_MASK);
-        const char * rhs_ptr = reinterpret_cast<const char *>(rhs.high & PackedStringRef::POINTER_MASK);
+        const char * lhs_ptr = PackedStringRef::unpackPointer(lhs.high);
+        const char * rhs_ptr = PackedStringRef::unpackPointer(rhs.high);
         const size_t size = (lhs_tag & PackedStringRef::LARGE_TAG_BYTE) ? lhs.low : (lhs.low >> 32);
 #if defined(__SSE2__) || (defined(__aarch64__) && defined(__ARM_NEON))
         return memequalWide(lhs_ptr, rhs_ptr, size);
