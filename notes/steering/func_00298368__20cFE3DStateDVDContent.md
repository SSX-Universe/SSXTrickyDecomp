# func_00298368__20cFE3DStateDVDContent

- Address: 0x00298368
- Unit: fe/fe3dstates_title (w05)
- Without: 89.7%; with: 92.3%; w05: a match with the constructor of 64dd7c9c
- Why it is not on the branch: a local that is used once and only steers the compiler (coordinator, 2026-12-23). func_00297FA0 in the same unit has the same form on main.

```diff
--- without (on the branch)
+++ with
+    float spacing = D_00348030;
     cFE3DWList* list = new ("f3DVDcharLst", 0) cFE3DWList(this, 0, 0, 0, 1);
-    list->Unknown15C = D_00348030;
+    list->Unknown15C = spacing;
```
