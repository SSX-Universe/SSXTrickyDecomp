# func_001EF990__14cReplayOverlayi

> 2026-12-23, w08: back on the branch in 7d493e21 (bulletin 111); it matches.

- Address: 0x001EF990
- Unit: ui/replayoverlay (w08)
- Without: 98.1%; with: 100% (991111b)
- What it changes: a named intermediate value with one use.
- Why it is not on the branch: bulletin 104. It is taken out in a commit of its own on w08-onsplit, which can be dropped.

```diff
--- without (on the branch)
+++ with
@@ -1292,4 +1292,4 @@
                 D_00337C58->Unknown730->Unknown1C->Unknown8C[Unknown448]->Unknown0->Unknown464->Unknown65);
-            D_00337C58->Unknown730->Views[0].Unknown10->func_00173C50(
-                (D_00337C58->Unknown730->Views + view)->Unknown10->func_00174008());
+            cBoarder* rider = (D_00337C58->Unknown730->Views + view)->Unknown10->func_00174008();
+            D_00337C58->Unknown730->Views[0].Unknown10->func_00173C50(rider);
             if (!D_00337C58->Unknown730->Unknown40->EndReplay) {
```
