# func_002A7FD8__17cFE3DStateOptions

- Address: 0x002A7FD8
- Unit: fe/fe3dstates_options (w13)
- Without: 92.1%; with: match
- What it changes: %hi(D_00337C58) is loaded into a saved register at the top and kept for the three uses.
- Why it is not on the branch: a reference to a global only so that its address stays in a register (coordinator, 2026-12-23).
- Tried without it: an inline that returns the global by value or by reference, an inline that returns the font (all 92.1%).

```diff
--- without (on the branch)
+++ with
     cFE3DMenu* menu = Unknown7C[3].Unknown4;
+    cApplication*& app = D_00337C58;
     menu->Unknown154 = 0;
```
In the three `new` lines, `D_00337C58->Unknown60` becomes `app->Unknown60`.
