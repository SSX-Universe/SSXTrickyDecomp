# func_001EDEF0__21cReplayControlOverlay

> 2026-12-23, w08: matches on w08-onsplit without this form, through an accessor on the counted object (count() in replay/replay.h).

- Address: 0x001EDEF0
- Unit: ui/replayoverlay (w08)
- Without: 99.2%; with: 100% (991111b)
- What it changes: the list (0x3EC) is loaded again after its first use, as in retail.
- Why it is not on the branch: a `for` loop written as a `do` loop behind an `if` only to steer the compiler (bulletin 103).

```diff
--- without (on the branch)
+++ with
-            for (int i = 1; i < Unknown378.Unknown74->Unknown000; i++) {
-                ...
-            }
+            int i = 1;
+            if (i < Unknown378.Unknown74->Unknown000) do {
+                ...
+                i++;
+            } while (i < Unknown378.Unknown74->Unknown000);
```
