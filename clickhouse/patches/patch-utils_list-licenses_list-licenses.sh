$NetBSD$

Find the source root from the script location when no argument is given, instead of
git rev-parse, which finds the enclosing repository in pkgsrc. Scan libraries serially:
illumos bash 4.3 does not see exported functions in xargs bash -c children, and a
failing find was ignored, yielding an empty table. Use ERE instead of PCRE: the pkgsrc
GNU grep here reports "program error" for -P, so CC0 files were classified Unknown.

--- utils/list-licenses/list-licenses.sh
+++ utils/list-licenses/list-licenses.sh
@@ -12,7 +12,7 @@
 
 ROOT_PATH="${1:-}"
 if [[ -z "$ROOT_PATH" ]]; then
-    ROOT_PATH="$(git rev-parse --show-toplevel)"
+    ROOT_PATH="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
 fi
 
 LIBS_PATH="${ROOT_PATH}/contrib"
@@ -55,7 +55,7 @@
          echo "Apache") ||
         (${GREP_CMD} -q -F 'Boost' "$LIB_LICENSE" &&
          echo "Boost") ||
-        (${GREP_CMD} -q -i -P 'public\s*domain|CC0 1\.0 Universal' "$LIB_LICENSE" &&
+        (${GREP_CMD} -q -i -E 'public[[:space:]]*domain|CC0 1\.0 Universal' "$LIB_LICENSE" &&
          echo "Public Domain") ||
         (${GREP_CMD} -q -F 'BSD' "$LIB_LICENSE" &&
          echo "BSD") ||
@@ -134,7 +134,7 @@
     NAME=$(echo "$CRATE" | rev | cut -f2- -d- | rev)
 
     LICENSE_TYPE=$(${GREP_CMD} 'license = "' "$dependency"  | cut -d '"' -f2)
-    if echo "${LICENSE_TYPE}" | ${GREP_CMD} -v -P 'MIT|Apache|MPL|ISC|BSD|Unicode|Zlib|CC0-1.0|CDLA-Permissive|BSL-1.0';
+    if echo "${LICENSE_TYPE}" | ${GREP_CMD} -v -E 'MIT|Apache|MPL|ISC|BSD|Unicode|Zlib|CC0-1.0|CDLA-Permissive|BSL-1.0';
     then
         echo "Fatal error: unrecognized licenses ($LICENSE_TYPE) in the Rust code" >&2
         exit 1
@@ -213,34 +213,29 @@
     echo -e "$NAME\t$LICENSE_TYPE\t$RELATIVE_PATH"
 }
 
-# Export functions and variables for parallel execution
-export -f to_relative_path process_library process_rust_crate
-export GREP_CMD FIND_CMD ROOT_PATH LIBS_PATH
-
-# Process C/C++ libraries in parallel
-libs=$(echo "${ROOT_PATH}/base/poco"; (${FIND_CMD} "${LIBS_PATH}" -mindepth 1 -maxdepth 1 -type d -not -name '*-cmake' -not -name 'rust_vendor' | LC_ALL=C sort) )
-
-# Use xargs for parallel processing (fall back to 4 jobs if nproc not available)
-JOBS=$(nproc 2>/dev/null || echo 4)
-
-# Process in parallel and preserve deterministic output.
-c_cpp_output=$(printf '%s\n' "$libs" | xargs -P "${JOBS}" -I {} bash -c 'process_library "$@"' _ {})
-c_cpp_status=$?
-if [ "${c_cpp_status}" -ne 0 ]
-then
-    exit "${c_cpp_status}"
-fi
+# Process libraries serially. Parallel xargs needs exported functions, and
+# bash on illumos (4.3) does not see them in `bash -c` children.
+
+# Each find must succeed: a missing tree must fail the run, not yield an empty table.
+libs_found=$(${FIND_CMD} "${LIBS_PATH}" -mindepth 1 -maxdepth 1 -type d -not -name '*-cmake' -not -name 'rust_vendor') || exit 1
+libs=$(echo "${ROOT_PATH}/base/poco"; echo "${libs_found}" | LC_ALL=C sort)
+
+c_cpp_output=$(printf '%s\n' "$libs" | while IFS= read -r lib
+do
+    [ -n "$lib" ] || continue
+    process_library "$lib" || exit 1
+done) || exit 1
 if [ -n "${c_cpp_output}" ]
 then
     printf '%s\n' "${c_cpp_output}" | LC_ALL=C sort
 fi
 
-rust_output=$(${FIND_CMD} "${LIBS_PATH}/rust_vendor/" -name 'Cargo.toml' | xargs -P "${JOBS}" -I {} bash -c 'process_rust_crate "$@"' _ {})
-rust_status=$?
-if [ "${rust_status}" -ne 0 ]
-then
-    exit "${rust_status}"
-fi
+rust_found=$(${FIND_CMD} "${LIBS_PATH}/rust_vendor/" -name 'Cargo.toml') || exit 1
+rust_output=$(printf '%s\n' "${rust_found}" | while IFS= read -r manifest
+do
+    [ -n "$manifest" ] || continue
+    process_rust_crate "$manifest" || exit 1
+done) || exit 1
 if [ -n "${rust_output}" ]
 then
     printf '%s\n' "${rust_output}" | LC_ALL=C sort
