# func_001CC190__14cLensFXObjNode

> 2026-12-23, w08, bulletin 111: would match with `screenFront`. `front` is back on the branch (7d493e21, 99.6%). `screenFront` is the
> screen position of `front`; GetScreenCoord beside it says the same, so it stays out. For the user to look at at the end.

- Address: 0x001CC190
- Unit: _Unknown/tu_001CBDB8 (w08)
- Without: 98.5%; with: 100% (991111b)
- What it changes: a named intermediate value with one use.
- Why it is not on the branch: bulletin 104. It is taken out in a commit of its own on w08-onsplit, which can be dropped.

```diff
--- without (on the branch)
+++ with
@@ -174,3 +174,5 @@
                           Views[Buffer][View].mViewMat.Rows[2].Vector.Z);
-        halo->Unknown20 = graphics->GetScreenCoord(position - t4Vector(toCamera * depth, 0.0f)).z();
+        t4Vector front = position - t4Vector(toCamera * depth, 0.0f);
+        t4Vector screenFront = graphics->GetScreenCoord(front);
+        halo->Unknown20 = screenFront.z();
 
```
