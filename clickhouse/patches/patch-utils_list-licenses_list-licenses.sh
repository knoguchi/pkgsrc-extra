$NetBSD$

Find the source root from the script location when no argument is given: upstream
asks git, and the release tarball is not a git repository. Scan libraries serially:
bash 4.3 on illumos does not see exported functions in xargs bash -c children
("process_library: command not found"). Without these two, configure fails.
Also fail when a find fails, instead of writing an empty or incomplete table.
Local patch, not submitted upstream.

--- utils/list-licenses/list-licenses.sh.orig
+++ utils/list-licenses/list-licenses.sh
@@ -12,7 +12,7 @@
 
 ROOT_PATH="${1:-}"
 if [[ -z "$ROOT_PATH" ]]; then
-    ROOT_PATH="$(git rev-parse --show-toplevel)"
+    ROOT_PATH="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
 fi
 
 LIBS_PATH="${ROOT_PATH}/contrib"
@@ -40,13 +40,14 @@
     local LIB_NAME=$(basename "$LIB")
 
     LIB_LICENSE=$(
+        set -o pipefail
         LC_ALL=C ${FIND_CMD} "$LIB" -type f -and '(' -iname 'LICENSE*' -or -iname 'COPYING*' -or -iname 'COPYRIGHT*' -or -iname 'NOTICE' ')' -and -not '(' -iname '*.html' -or -iname '*.htm' -or -iname '*.rtf' -or -name '*.cpp' -or -name '*.h' -or -iname '*.json' ')' -printf "%d\t%p\n" |
             LC_ALL=C sort | LC_ALL=C awk '
                 BEGIN { IGNORECASE=1; min_depth = 0 }
                 /LICENSE/ { if (!min_depth || $1 <= min_depth) { min_depth = $1; license = $2 } }
                 /COPY/    { if (!min_depth || $1 <= min_depth) { min_depth = $1; copying = $2 } }
                 /NOTICE/  { if (!min_depth || $1 <= min_depth) { min_depth = $1; notice = $2 } }
-                END { if (license) { print license } else if (copying) { print copying } else { print notice } }')
+                END { if (license) { print license } else if (copying) { print copying } else { print notice } }') || return 1
 
     if [ -n "$LIB_LICENSE" ]
     then
@@ -213,34 +214,29 @@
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
