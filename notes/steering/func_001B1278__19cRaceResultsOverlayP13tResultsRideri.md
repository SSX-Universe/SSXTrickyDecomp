# func_001B1278__19cRaceResultsOverlayP13tResultsRideri

- Unit: ui/overlayman (w06, round 3)
- Without: 84.9%; with: match
- What it changes: the address of D_0032B390.Roster is formed anew for the last cell, and the record is addressed from the results' address.
- Why it is not on the branch: `roster` is used twice and `results` once; both are pointers to a global (bulletins 103, 111).
- Tried without it: every mix of Roster / getRoster(), Unknown3264 / getResults(), getRecord() / index, and a reference to the roster entry; none is closer.
- Decide together with func_001B16F0__19cRaceResultsOverlay: main already has matches with the same local used twice (func_001A88F8__17cPopFinishOverlay, func_001B1BA8__19cRaceResultsOverlay, func_001B44C0__16cNextRaceOverlay, func_001C0050__20cViewHiScoresOverlayi).

```diff
--- without (on the branch)
+++ with
@@ -2,5 +2,6 @@
 #ifdef SKIP_ASM
-// 84.9%, see doc/problematic_functions.md
 int cRaceResultsOverlay::func_001B1278(tResultsRider* rider, int line)
 {
+    tAIUnknownRoster* roster = D_0032B390.getRoster();
+    tAIUnknown3264* results = D_0032B390.getResults();
     int group = rider->Unknown04;
@@ -8,5 +9,3 @@
     int entry = D_0032B390.func_00166598(rider->Unknown00);
-    int index = D_0032B390.Roster.Entries[entry].Index;
-    tAIUnknown3264* results = &D_0032B390.Unknown3264;
-    tAIUnknown3294* stats = &results->Unknown30[index];
+    tAIUnknown3294* stats = results->getRecord(roster->Entries[entry].Index);
     func_001BFA30(group, line++, appText(0xDE6));
@@ -39,3 +38,3 @@
     func_001BFA50(group, line++, "");
-    func_001A6BA0(D_0032B390.Unknown3264.Unknown18[D_0032B390.Roster.Entries[entry].Index], func_001BFA70(group, line++));
+    func_001A6BA0(D_0032B390.getResults()->Unknown18[roster->Entries[entry].Index], func_001BFA70(group, line++));
     return line;
```

- Ruling (coordinator, round 3): stays partial, bulletin 111; the user decides at the end. Checked on w06-r3 79a01451 (w06): still a match.
