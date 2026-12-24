# func_0029BAA0__18cFE3DStateVenueSel

- Address: 0x0029BAA0
- Unit: fe/fe3dstates_title (w05)
- Without: 97.0%; with: full match
- Why it is not on the branch: a named value that is used once and only changes the order or the registers (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
-        func_00269BE8(D_00337C58->Unknown734->UnknownFC[i], 2, unlocked ? 1.0f : 0.0f);
+        cFE3DThing* thing = D_00337C58->Unknown734->UnknownFC[i];
+        func_00269BE8(thing, 2, unlocked ? 1.0f : 0.0f);
```
