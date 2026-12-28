$NetBSD$

Destroying an AST with children could free an interior pointer when IAST
is a secondary base: dynamic_cast<void *> was taken after ~IAST().
From https://github.com/ClickHouse/ClickHouse/pull/127199.

Merged; not needed from 26.11.

--- src/Parsers/IAST.cpp
+++ src/Parsers/IAST.cpp
@@ -50,8 +50,9 @@ void intrusive_ptr_release(const IAST * p) noexcept
 
                 ASTs children;
                 children.swap(ptr->children);
+                void * storage = dynamic_cast<void *>(ptr);
                 ptr->~IAST();
-                LinkedList * elem = new (dynamic_cast<void *>(ptr)) LinkedList;
+                LinkedList * elem = new (storage) LinkedList;
                 elem->children.swap(children);
                 return elem;
             }
