# Init__15cPS2GraphicsMan

- Address: 0x001DBAD8
- Unit: render/ps2graphicsman (w07)
- Without: 97.3%; with: 99.8%; w07: a match once cPS2BezierMan has its full size
- Why it is not on the branch: a local that is used once and only steers the compiler (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
+    unsigned long* tag = reinterpret_cast<unsigned long*>(0x70000000);
     while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
     }
-    *reinterpret_cast<volatile int*>(0x10009010) = 0x80000000;
+    *reinterpret_cast<volatile int*>(0x10009010) = (reinterpret_cast<unsigned int>(tag) & 0x3FFF) | 0x80000000;
```
