# func_001644E8__15tAIUnknownTableii

- Address: 0x001644E8
- Unit: main/gamedata (w03)
- Without: 98.3%; with: full match
- Why it is not on the branch: a named value that is used once and only changes the order or the registers (bulletin 104).

```diff
--- without (on the branch)
+++ with
@@
-        Slots[index].Unknown18->ScaledPoints =
-            static_cast<int>((static_cast<float>(AvailablePoints[index]) / Unknown3840[index]) * PointScale[index]);
-        Slots[index].Unknown18->ScaledStats[stat] =
-            static_cast<int>((static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat]) *
-                  D_00331EA8[rider].StatScale[stat]);
+        float ratio = static_cast<float>(AvailablePoints[index]) / Unknown3840[index];
+        Slots[index].Unknown18->ScaledPoints = static_cast<int>(ratio * PointScale[index]);
+        ratio = static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat];
+        Slots[index].Unknown18->ScaledStats[stat] = static_cast<int>(ratio * D_00331EA8[rider].StatScale[stat]);
```
