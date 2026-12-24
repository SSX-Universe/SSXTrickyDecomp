# func_0015ADA8__FiP8cBoarder

- Address: 0x0015ADA8
- Unit: _Unknown/tu_0015ADA8 (w03)
- Without: 97.9%; with: full match (991111b)
- Why it is not on the branch: a named value that is used once and only changes the order (bulletin 104).

```diff
--- without (on the branch)
+++ with
@@
         tRiderSequenceVariants range = D_003BF180[id];
-        return (D_003BFD80 + range.First)[func_0023D4D8() % range.Count][rider->Unknown420];
+        int row = range.First + func_0023D4D8() % range.Count;
+        return D_003BFD80[row][rider->Unknown420];
```
