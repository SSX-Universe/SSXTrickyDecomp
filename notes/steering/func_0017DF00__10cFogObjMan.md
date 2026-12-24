# func_0017DF00__10cFogObjMan

> 2026-12-23, w08: back on the branch in 7d493e21 (bulletin 111); it matches.

- Address: 0x001C9D58
- Unit: render/fogman (w08)
- Without: 92.6%; with: 100% (991111b)
- What it changes: a named intermediate value with one use.
- Why it is not on the branch: bulletin 104. It is taken out in a commit of its own on w08-onsplit, which can be dropped.

```diff
--- without (on the branch)
+++ with
@@ -171,3 +171,4 @@
                 }
-                t4Vector offset = t4Vector((instance->m_fvMin + instance->m_fvMax) * 0.5f, 1.0f) - camera;
+                t4Vector centre((instance->m_fvMin + instance->m_fvMax) * 0.5f, 1.0f);
+                t4Vector offset = centre - camera;
                 offset.Vector.W = 0.0f;
```
