# func_00159D88__16cBoarderSequencei

- Address: 0x00159D88
- Unit: _Unknown/tu_00157DA0 (w03)
- Without: 97.0%; with: full match
- Why it is not on the branch: a named value that is used once and only changes the order or the registers (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
-        frames = Animations[0]->Frames->Count - (static_cast<int>(Frames[0]) + 1);
+        int count = Animations[0]->Frames->Count;
+        int frame = static_cast<int>(Frames[0]) + 1;
+        frames = count - frame;
```
