$NetBSD$

illumos declares struct winsize in termios.h, not sys/ioctl.h, so the openPty declaration
fails to parse there. Include termios.h as the 26.7 illumos fork does (d7bba9679c2).

Not needed from 26.9, which has
https://github.com/ClickHouse/ClickHouse/pull/117363.

--- base/base/openpty.h
+++ base/base/openpty.h
@@ -1,6 +1,7 @@
 #pragma once
 
 #include <sys/ioctl.h>
+#include <termios.h>
 
 
 /// Portable replacement for libc's `openpty` using POSIX `posix_openpt`/`grantpt`/`unlockpt`.
