# func_00159E80__16cBoarderSequence

- Address: 0x00159E80
- Unit: _Unknown/tu_00157DA0 (w03)
- Without: 90.2%; with: full match (both with 991111b)
- Why it is not on the branch: a named value that is used once and only changes the order or the registers (bulletin 104).

```diff
--- without (on the branch)
+++ with
@@
     float last = Animations[0]->Frames->Count - 1;
+    float frame = Frames[0];
     if (last == 0.0f) {
         last = 1.0f;
     }
     if (Unknown10 < 0.0f) {
-        return (last - Frames[0]) / last;
+        return (last - frame) / last;
     }
-    return Frames[0] / last;
+    return frame / last;
```
