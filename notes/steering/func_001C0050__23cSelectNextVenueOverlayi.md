# func_001C0050__23cSelectNextVenueOverlayi

- Address: 0x001BB678
- Unit: ui/overlayman (w14)
- Without: 92.9%; with: match
- What it changes: the loop that sets Unknown474 steps two pointers and counts down, as in retail; the index form multiplies by 0x50 every time.
- Why it is not on the branch: a local pointer to a global that is only there for the code it gives (bulletin 103).
- Tried without it: a size for D_003CE378 (13 to 15), `&D_003CE378[i][0]`, a struct for the text, the counter outside the loop, an inline for the text; 991111b gives the same.

```diff
--- without (on the branch)
+++ with
+    unsigned short (*text)[0x28] = D_003CE378;
     for (int i = 0; i < Unknown438; i++) {
-        Unknown474[i] = D_003CE378[i];
+        Unknown474[i] = *text++;
```

w07, 2026-12-24: why it works. GCSE puts the address of D_003CE378 between the loop's note and its label, and the loop pass then skips the loop as "phony" (dump.loop). With the address taken outside the loop that doesn't happen.
The pointer isn't a second name for the global here: it moves by one text per line, as retail's does. An inline helper taking the array gives 98.55, so it isn't a way round. For the user to decide.
