# func_0016E900__8tCamDataP8tCamShotP10tCamTargetiPf

- Address: 0x0016E900
- Unit: _Unknown/tu_0016E8F0 (w03)
- Without: 97.3%; with: full match (991111b)
- Why it is not on the branch: a named value that is used once and only changes the order (bulletin 104).
- The diff is of the whole unit.

```diff
--- without (on the branch)
+++ with
@@ -23,10 +23,4 @@
 {
     return reinterpret_cast<const t3Vector&>(v);
-}
-
-// Descriptive name: the bones of a set, or none without a set. Only here to say it once; it costs no match.
-static inline t4Matrix* getBones(cAIUnknown3CF8* set)
-{
-    return set ? set->Unknown4 : 0;
 }
 
@@ -102,8 +96,8 @@
         if (Unknown11C->Unknown0FC && Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder &&
             Unknown11C->Unknown02C != -1 && Unknown11C->Unknown02C != -2) {
+            cAIUnknown3CF8* set = targets[Unknown11C->Unknown004].Boarder->Unknown79C.Unknown3CF8;
+            t4Matrix* bones = set ? set->Unknown4 : 0;
             t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
-            direction =
-                getBones(targets[Unknown11C->Unknown004].Boarder->Unknown79C.Unknown3CF8)[Unknown11C->Unknown02C] *
-                direction;
+            direction = bones[Unknown11C->Unknown02C] * direction;
             pitch += EA::Math::fATan2(direction.Vector.Z, EA::Math::fSqrt(direction.Vector.X * direction.Vector.X +
                                                                          direction.Vector.Y * direction.Vector.Y));
@@ -140,8 +134,8 @@
         if (Unknown11C->Unknown0D8 && Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder &&
             Unknown11C->Unknown02C != -1 && Unknown11C->Unknown02C != -2) {
+            cAIUnknown3CF8* set = targets[Unknown11C->Unknown004].Boarder->Unknown79C.Unknown3CF8;
+            t4Matrix* bones = set ? set->Unknown4 : 0;
             t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
-            direction =
-                getBones(targets[Unknown11C->Unknown004].Boarder->Unknown79C.Unknown3CF8)[Unknown11C->Unknown02C] *
-                direction;
+            direction = bones[Unknown11C->Unknown02C] * direction;
             yaw -= EA::Math::fATan2(direction.Vector.X, direction.Vector.Y);
             follows = 1;
@@ -170,5 +164,7 @@
             cBoarder* boarder = targets[Unknown11C->Unknown004].Boarder;
             if (Unknown11C->Unknown02C != -1 && Unknown11C->Unknown02C != -2) {
-                offset += asVector3(getBones(boarder->Unknown79C.Unknown3CF8)[Unknown11C->Unknown02C].getOffset());
+                cAIUnknown3CF8* set = boarder->Unknown79C.Unknown3CF8;
+                t4Matrix* bones = set ? set->Unknown4 : 0;
+                offset += asVector3(bones[Unknown11C->Unknown02C].getOffset());
                 offset -= targets[Unknown11C->Unknown004].Position;
             } else if (Unknown11C->Unknown02C == -1) {
@@ -177,5 +173,7 @@
                           targets[Unknown11C->Unknown004].Position;
             } else {
-                offset += asVector3(getBones(boarder->Unknown79C.Unknown3CFC)->getOffset());
+                cAIUnknown3CF8* set = boarder->Unknown79C.Unknown3CFC;
+                t4Matrix* bones = set ? set->Unknown4 : 0;
+                offset += asVector3(bones->getOffset());
                 offset -= targets[Unknown11C->Unknown004].Position;
             }
@@ -200,6 +198,7 @@
     shot->Unknown00 = offset;
     if (Unknown11C->Unknown0B8 > 0.0f) {
-        shot->Unknown00 += t3Vector(D_00337798[D_00335718] * Unknown11C->Unknown0C4, 0.0f,
-                                    D_00337798[D_0033571C] * Unknown11C->Unknown0C4);
+        t3Vector shake(D_00337798[D_00335718] * Unknown11C->Unknown0C4, 0.0f,
+                       D_00337798[D_0033571C] * Unknown11C->Unknown0C4);
+        shot->Unknown00 += shake;
         D_00335718 += 3;
         if (D_00335718 >= 189) {
@@ -223,6 +222,7 @@
 {
     t4Vector from(*position, 1.0f);
-    t4Vector front = !(t4Vector(*target, 1.0f) - from);
     tIntersectInfo info;
+    t4Vector between = t4Vector(*target, 1.0f) - from;
+    t4Vector front = !between;
     t4Vector up(0.0f, 0.0f, 1.0f, 0.0f);
     up = !(up - (up * front) * front);
@@ -261,5 +261,6 @@
         line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
         if (func_0025C690(&D_00346488, &line, &info)) {
-            *position -= asVector3(((from - info.Ipos) * info.Inorm) * info.Inorm);
+            t4Vector behind = from - info.Ipos;
+            *position -= asVector3((behind * info.Inorm) * info.Inorm);
             from = t4Vector(*position, 1.0f);
             line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
```
