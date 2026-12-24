# func_0024BBD0__9c2PFELoad

- Address: 0x0024BBD0
- Unit: main/loadmodules (w13)
- Without: 99.5%; with: match
- What it changes: the roster's address (table + 0x27DC) is computed at the start and kept in s3 for the first switch.
- Why it is not on the branch: the local is used once, and the rest of the function reads the roster through the global, so it is there only to keep an address in a register (coordinator's rule on references to globals). For it: retail computes the address before the first call and uses it only there, as a pointer set at the top would.
- Tried without it: getMode(), getRoster()->getMode() in one or both switches.

```diff
--- without (on the branch)
+++ with
+    tAIUnknownRoster* roster = D_0032B390.getRoster();
     tAIUnknown3294* record0 = getRecord(0);
...
-    switch (getMode(&D_0032B390.Roster)) {
+    switch (roster->getMode()) {
```
