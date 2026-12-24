# SNDSTRMI_parsedata

- Address: 0x002D1E88
- Unit: snd/cmn/sst (w06)
- Without: 95.3%; with: 98.0%
- Why it is not on the branch: a local that is used once and only steers the compiler (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
-    if (packet.numframes == 0) {
+    int numframes = packet.numframes;
+    if (numframes == 0) {
```
