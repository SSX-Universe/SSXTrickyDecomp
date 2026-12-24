# func_001B0BB8__19cRaceResultsOverlay

- Unit: ui/overlayman (w06, round 3)
- Without: 96.0%; with: match
- What it changes: the address for the first record's score, and with it the registers and the order at the top.
- Why it is not on the branch: `results` is a pointer to a global used once (bulletin 111). `roster` is used 11 times and stays.
- Tried without it: getResults() in place, getRecord() on the member, a reference to the record, results in the loops too (worse).

```diff
3046c3046
< // 94.0%, see doc/problematic_functions.md
---
> // 85.1%, see doc/problematic_functions.md
3049a3050
>     tAIUnknown3264* results = D_0032B390.getResults();
3101c3102
<         Unknown1C = func_0016BAA8(D_0032B390.Unknown3264.getRecord(0)->Unknown7C, roster->Unknown31C);
---
>         Unknown1C = func_0016BAA8(results->getRecord(0)->Unknown7C, roster->Unknown31C);
```

- Ruling (coordinator, round 3): stays partial, bulletin 111; the user decides at the end. Checked on w06-r3 79a01451 (w06): still a match.
