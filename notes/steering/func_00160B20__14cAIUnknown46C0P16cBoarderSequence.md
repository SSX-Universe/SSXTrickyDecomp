# func_00160B20__14cAIUnknown46C0P16cBoarderSequence

- Address: 0x00160B20
- Unit: _Unknown/tu_0015F060 (w03)
- Without: 97.7%; with: 98.9% with the compiler of today, full match with 991111b
- Matches with 991111b only with this.
- What it changes: retail has the 0 for `rest` in $f20 before the tests.
- Why it is not on the branch: every branch sets `rest`, so the 0 is a dead store (coordinator, 2026-12-23).

```diff
--- without (on the branch)
+++ with
@@
     float angle = Unknown24->Unknown1B4 ? EA::Math::fATan2(-y, -x) : EA::Math::fATan2(y, x);
-    float rest;
+    float rest = 0.0f;
     if (angle >= 2.3561945f) {
         rest = angle - 2.3561945f;
```

## w03, round 3
The initial 0 needn't be dead: with `float rest = 0.0f;` and `rest = angle - rest;` in the two branches that measure from 0,
it is read, and the function matches with 991111b. Left out, as it reads like the dead store in disguise; for the coordinator
to decide.
