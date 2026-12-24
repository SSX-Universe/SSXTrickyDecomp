# func_00176F38__9cBxCamera

- Address: 0x00176F38
- Unit: _Unknown/tu_00175450 (w04)
- Without: 87.21%; with: full match
- What it changes: the address of the roster stays in $s5 across the inner loop, next to the table's in $s6; that also gives the separate `i + 1` copies.
- Why it is not on the branch: the local is used once, in the loop's condition, and its only effect is on the registers (coordinator, 2026-12-23).
- Tried without the local: getRoster() in the condition as for, while and do loops, and with the resource by index or pointer; an inline getCount() on the roster (all 87.21% or less).

```diff
--- without (on the branch)
+++ with
@@
         for (int i = 0; i < 8; i++) {
             if ((Resources + i)->Unknown10) {
-                for (int j = 0; j < D_0032B390.getRoster()->Count; j++) {
+                tAIUnknownRoster* roster = D_0032B390.getRoster();
+                for (int j = 0; j < roster->Count; j++) {
                     D_00337C58->Unknown730->func_001814A8(j)->Unknown46C0.func_0015EE30();
                 }
```

## Matching version (w04, 2026-12-23)

87.2% in the source. MATCH with the roster's address as a local in front of the inner loop (the full version is in 25f191d3):

    const tAIUnknownRoster* roster = D_0032B390.getRoster();
    for (int j = 0; j < roster->Count; j++) {
