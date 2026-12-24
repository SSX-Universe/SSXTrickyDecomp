# func_0024A188__9c1PFELoad

- Address: 0x0024A188
- Unit: main/loadmodules (w11)
- Without: 98.85%; with: 99.88% (the one real difference left is the raw -0x4C70 at 0x24A2A0, which main's config/us/reloc_addrs.txt covers)
- What it changes: The address of the roster is made on its own (lui/addiu of D_0032DB6C) after the calls instead of as an offset of D_0032B390.
- Why it is not on the branch: the local is used once, and its only effect is when the address is loaded (coordinator, 2026-12-23).
- Tried without a local: direct access, getMode(&...), getRoster().

```diff
--- without (on the branch)
+++ with
@@ -2,6 +2,7 @@
 {
     int rider = D_0032B390.func_00164330(D_0032B390.func_00166580(0));
+    const tAIUnknownRoster* roster = &D_0032B390.Roster;
     tAIUnknown3294* record = getRecord(0);
-    switch (getMode(&D_0032B390.Roster)) {
+    switch (getMode(roster)) {
     case 1:
         func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE7D));
```

## getRecord (2026-12-23, w11)

With `tAIUnknown3264* records = &D_0032B390.Unknown3264; return records->getRecord(...)` in the inline getRecord: 98.85%. Plain, as in the source: 98.42%.
