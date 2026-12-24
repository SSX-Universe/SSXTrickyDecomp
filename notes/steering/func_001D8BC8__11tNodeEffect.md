# func_001D8BC8__11tNodeEffect

- Address: 0x001D8BC8
- Unit: _Unknown/tu_001D8BC8 (w08)
- Without: 87.6%; with: 100% (991111b)
- What it changes: a named intermediate value with one use.
- Why it is not on the branch: bulletin 104. It is taken out in a commit of its own on w08-onsplit, which can be dropped.

```diff
--- without (on the branch)
+++ with
@@ -26,3 +26,4 @@
     }
-    int blendMode = D_00392CF8[bracket(0, BlendMode, 10)];
+    int index = bracket(0, BlendMode, 10);
+    int blendMode = D_00392CF8[index];
     graphics->func_001E94E8(1);
```
