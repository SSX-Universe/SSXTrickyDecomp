# func_001F0F48__14cUnknown1F0E58

> 2026-12-23, w08, bulletin 111: would match with `value`. `wave` and `range` are back on the branch (7d493e21, 91.8%). `value` is the
> result of the wave, worked out before the test of Count and returned right after it, so it stays out. For the user to look at at the end.

- Address: 0x001F0F48
- Unit: _Unknown/tu_001F08D0 (w08)
- Without: 61.3%; with: 100% (991111b)
- What it changes: a named intermediate value with one use.
- Why it is not on the branch: bulletin 104. It is taken out in a commit of its own on w08-onsplit, which can be dropped.

```diff
--- without (on the branch)
+++ with
@@ -128,3 +128,5 @@
         float base = static_cast<float>(Base) / 1000.0f;
+        float wave = func_00250D60(static_cast<float>(Count) / Rate * 6.28318f);
         float middle = (end + base) * 0.5f;
+        float value = middle + wave * (end - middle);
         if (Count == 0) {
@@ -132,3 +134,3 @@
         }
-        return middle + func_00250D60(static_cast<float>(Count) / Rate * 6.28318f) * (end - middle);
+        return value;
     }
@@ -137,2 +139,3 @@
         float base = static_cast<float>(Base) / 1000.0f;
+        float range = end - base;
         float part = static_cast<float>(Count) / Rate;
@@ -141,3 +144,3 @@
         }
-        return base + (end - base) * part;
+        return base + range * part;
     }
```
