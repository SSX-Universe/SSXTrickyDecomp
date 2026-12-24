# func_001B16F0__19cRaceResultsOverlay

- Address: 0x001B16F0
- Unit: ui/overlayman (w14)
- Without: 96.7%; with: match
- What it changes: the address of D_0032B390.Roster (0x0032DB6C) is formed anew before each of the two tests, instead of %hi(D_0032B390) being kept in s6.
- Why it is not on the branch: a local pointer to a global that is only there for the code it gives (bulletin 103).
- Tried without it: getRoster() in both tests (96.7), a getCount() of the roster (96.1 to 96.7); 991111b gives the same.

```diff
--- without (on the branch)
+++ with
+    tAIUnknownRoster* roster = &D_0032B390.Roster;
     int i;
```
In the two tests, `D_0032B390.Roster.Count` becomes `roster->Count`.

- Ruling (coordinator, round 3): stays partial, bulletin 111; the user decides at the end. Checked on w06-r3 79a01451 (w06): still a match.
- Position: checked with the pointer declared right after `int i;`, following the func_001AAE10 call. At the top of the function it gives 99.8%.
