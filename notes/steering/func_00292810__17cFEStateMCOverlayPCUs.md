# func_00292810__17cFEStateMCOverlayPCUs

- Address: 0x00292810
- Unit: fe/fe3dstatemcoverlay (w13)
- Without: 88.4%; with: match
- What it changes: the frame is 0x20 bigger and the last call is a jal with a normal return instead of a tail jump.
- Why it is not on the branch: the two locals are never used (BRIEF: no unused locals). The only hint for them is the sister func_00291E00, which uses two such vectors.
- Tried without them: func_002B4E60 inline.

```diff
--- without (on the branch)
+++ with
 void cFEStateMCOverlay::func_00292810(const unsigned short* text)
 {
+    t4Vector size;
+    t4Vector position;
     Unknown2C7C->func_002B0F18(text);
```
