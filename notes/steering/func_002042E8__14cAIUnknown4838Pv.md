# func_002042E8__14cAIUnknown4838Pv

- Address: 0x002042E8
- Unit: _Unknown/tu_00203E98 (w11's unit, tried by w12)
- Without: 97.50%; with: full match (both compilers)
- What it changes: the address of the name is hoisted out of the loop before the one of D_00337C58, so they get $s6 and $s5 as in retail.
- Why it is not on the branch: `name` is used once, for a literal, so its only effect is on the registers.
- Tried without the local: the result in a local (97.50%).

```diff
--- without (on the branch)
+++ with
@@ -123,7 +123,8 @@
     for (int i = 0; i < NumTextures; i++) {
         SHAPE* shape = SHAPE_locatez(shapes, Names[i]);
         if (shape) {
-            TextureIds[i] = D_00337C58->Unknown724->AddTexture(shape, "plr", GM_TEXTYPE_DYNAMIC);
+            const char* name = "plr";
+            TextureIds[i] = D_00337C58->Unknown724->AddTexture(shape, name, GM_TEXTYPE_DYNAMIC);
         }
     }
 }
```
