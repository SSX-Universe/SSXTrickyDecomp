# update__18cGateLaunchControlRC11tControlCmd

- Address: 0x001062B0
- Unit: _Unknown/tu_00105DC0 (w12)
- Without: 98.79%; with: full match (both compilers)
- What it changes: the second pointer to the same rider keeps a copy in $v1 for the speed test, while $s0 holds the rider; without it ours has the rider in $a0 there.
- Why it is not on the branch: `other` is always equal to `rider`, so its only effect is on the registers (coordinator, 2026-12-23).
- Tried without the local: one local, one per block, the members directly, references to the value (98.0%) and to the velocity (99.5%), inline getters for the speed, the velocity and the value, *= and * without the memory clobber. SSX 3's doGateLaunch has no inline that explains it.

```diff
--- without (on the branch)
+++ with
@@ -116,9 +116,10 @@
 // 98.8%, see doc/problematic_functions.md
 void cGateLaunchControl::update(const tControlCmd& cmd)
 {
-    Unknown238.update();
     cBoarder* rider = this;
-    if (~Unknown150 == 0.0f) {
+    cBoarder* other = this;
+    rider->Unknown238.update();
+    if (~other->Unknown150 == 0.0f) {
         if (rider->Unknown46C0.func_0015FDE0(2, 0) <= rider->Unknown238.X) {
             cBoarder* mover = this;
             mover->Unknown150 = mover->Unknown180 *
```
