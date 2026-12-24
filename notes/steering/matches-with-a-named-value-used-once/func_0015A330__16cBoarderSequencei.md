# func_0015A330__16cBoarderSequencei

- Address: 0x0015A330
- Unit: _Unknown/tu_00157DA0 (w03)
- Without: 83.0%; with: full match
- Why it is not on the branch: a named value that is used once and only changes the order or the registers (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
-        Unknown6C = Animations[0]->Frames->Count - (frames + 1);
+        int next = frames + 1;
+        Unknown6C = Animations[0]->Frames->Count - next;
```
