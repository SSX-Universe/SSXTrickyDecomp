# setVelocity__16tParticleEmitterRC8t4Vectorf

> 2026-12-23, w08: back on the branch in 7d493e21 (bulletin 111); it matches.

- Address: 0x001D5570
- Unit: _Unknown/tu_001D50B0 (w08)
- Without: 83.8%; with: 100% (991111b)
- What it changes: a named intermediate value with one use.
- Why it is not on the branch: bulletin 104. It is taken out in a commit of its own on w08-onsplit, which can be dropped.

```diff
--- without (on the branch)
+++ with
@@ -123,5 +123,6 @@
     V0 = velocity / Damp;
+    float speed = ~V0;
     t4Vector side = !(velocity.x() != 0.0f ? velocity % t4Vector(0.0f, 1.0f, 0.0f, 0.0f)
                                            : velocity % t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
-    Vr0 = side * spread * ~V0;
+    Vr0 = side * spread * speed;
     Vr1 = V0 % side * spread;
```
