# File borders and names below 0x170000

The 54 placeholder units become 35 new files, and two whole units and half of a third go into the existing ai/player and main/gamedata. None stays in src/_Unknown.
The rows with addresses, proofs and objections are in split-proposals-2a.tsv. Nothing was built or changed for this.
SSX 3 names are candidates from the same class and functions. "Descriptive" names are ours.

## Proven (two independent signs in retail)

- **intersect/overlapman** = tu_0014F608 + tu_0014FA00. The first half calls operator delete, and the copies are at the end of the second. One type-name list.
- **tu_00150670 is two files.** 0x150A60 is the copy of isSecond that cBroadPhaseBox needs at its end. cPadRumble behind it goes to ai/player. This was open until now.
- **ai/boarderanim** = tu_0015ADA8 + tu_0015F060. The second half's colours come before the first half's arrays in .bss. One type-name list.
- **main/gamedata** also holds tu_00161720 and tu_00166840. Its own variables come behind tu_00166840's object 0x32B390 in .data. Three lists for three initialisers.
- **main/raceprogress** = tu_0016B9A0 + tu_0016BCB0. Five variables that only these two read, and one list.
- **unk_00106DC0** is the first function of the rail slide file behind it.
- **0x154578** (2 instructions) is the last copy of tu_001537D0.

## Likely

- Joins with a file in SSX 3 but only one kind of proof in retail: finishlinecontrol (3 units), railslidecontrol (3), airmotion (2), staticmotion (2), aistate (2), boardercontrol (3).
  Test for each: build the joined file, compare all of its .rodata up to the end of the list, 0 lost.
- 21 units stay whole and only get a name. They can start now. Their .rodata borders are a separate step.

## Open, ask first

If these stay apart, the tsv has a name for each part.

- gatecontrol (tu_00105BC0 + tu_00105DC0) and camera/offlineobject (tu_0016DF80 + tu_0016E4C0 + tu_0016E518): one kind of proof, no SSX 3 file. The same test would add to it, not settle it.
- ai/trickinfo (tu_00154578 + tu_00154688): only the order in .data speaks for it. It would be settled by who defines the table 0x31E210, and by which file writes the four type names at 0x36F910.
- tu_0016E870 is only a static initialiser. Its name is a stopgap.
