# EnumerateDisplayModes__15cPS2GraphicsMan

- Address: 0x001E04B8
- Unit: render/ps2graphicsman (w07)
- Without: 91.3%; with: 97.1%
- Why it is not on the branch: a local that is used once and only steers the compiler (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
+    const char* format = "%dx%dx%d (%.2fk)";
     for (int i = 0; i < NumDisplayModes; i++, mode++) {
-        sprintf(mode->Name, "%dx%dx%d (%.2fk)", modes[i].FrameWidth, modes[i].FrameHeight, bpp, size);
+        sprintf(mode->Name, format, modes[i].FrameWidth, modes[i].FrameHeight, bpp, size);
```
