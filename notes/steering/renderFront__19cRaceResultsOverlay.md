# renderFront__19cRaceResultsOverlay

- Address: 0x001B2428
- Unit: ui/overlayman (w03)
- Without: 99.4%; with: match
- What it changes: retail loads UnknownAC before UnknownA4 for each func_001A91C8 call.
- Why it is not on the branch: a copy of a member in a local (bulletin 103/111).

```diff
+                int to = results->Unknown30[entry].UnknownAC[0];
-                func_001A91C8(..., results->Unknown30[entry].UnknownA4[0], results->Unknown30[entry].UnknownAC[0], time);
+                func_001A91C8(..., results->Unknown30[entry].UnknownA4[0], to, time);
```
and the same with [1] in the second call.
