$NetBSD$

illumos rmdir(2) returns EEXIST for a directory that still has files
(POSIX allows EEXIST or ENOTEMPTY). Stop removing parent directories on
EEXIST too, instead of throwing CANNOT_RMDIR after the object is unlinked.
From jperkin/ClickHouse b6649fe1b31.

Not needed once https://github.com/ClickHouse/ClickHouse/pull/147854
is merged and in the packaged release.

--- src/Disks/DiskObjectStorage/ObjectStorages/Local/LocalObjectStorage.cpp
+++ src/Disks/DiskObjectStorage/ObjectStorages/Local/LocalObjectStorage.cpp
@@ -692,7 +692,7 @@
         std::string dir_str = dir;
         if (0 != rmdir(dir_str.data()))
         {
-            if (errno == ENOTDIR || errno == ENOTEMPTY)
+            if (errno == ENOTDIR || errno == ENOTEMPTY || errno == EEXIST)
                 break;
             ErrnoException::throwFromPath(ErrorCodes::CANNOT_RMDIR, dir_str, "Cannot remove directory {}", dir_str);
         }
