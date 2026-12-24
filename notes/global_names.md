# Tricky's most used unnamed globals and their SSX 3 / PSP counterparts (w08)

Uses are D_ tokens in src on 46e1206c. Trials: the whole tree built with the name, compared function by function, then reverted
(991111 compiler, base 5,566). Branch w08-globals (from 46e1206c), three commits, not gated yet; the trials lost nothing.

| Address | Uses | Class | Name | Evidence | Effect of the name |
|---|---|---|---|---|---|
| 0x00337C58 | 1735 | cApplication* | cAppMan::TheAppMan (`_7cAppMan$TheAppMan`) | PSP map; asserts `TheAppMan != 0`; set by cAppMan's constructor | none. Not committed: 78 files. Run `notes/rename_globals.py` with the line `D_00337C58 _7cAppMan$TheAppMan cAppMan::TheAppMan` after the split; about 150 lines get longer than 120 |
| 0x00337FB8 | 25 | cPathSys | gPaths | PSP map | none (committed) |
| 0x00342C40/44/48 | - | cAsyncSys*, cBankManager*, cBankSys* | gpAsyncSys, gpBankManager, gBankSys | PSP map, assert | none (committed) |
| 0x00343120 | 65 | cCrowdSys* | gpCrowdSys | assert text | none (committed) |
| 0x00343128 | - | cMonitor* | gMonitor | PSP map | none (committed) |
| 0x00343150 | 23 | cMusicSys* | gMusicSys | assert text | none (committed) |
| 0x003436F8 | - | cSoundSys* | SoundSys | PSP map | none (committed) |
| 0x00343054-60 | - | float | gSFXScaling, gMusicScaling, gCharSpchScaling, gPASpchScaling | PSP map, and Tricky's own mix file keys | none (committed) |

## Open
- 0x00343050 (414, cBXAudio*): CLOSED WITHOUT A NAME (2026-12-23). The only source is SSX 3's gSSXAudio (PSP map; SSXAUDIO_Init sets it in
  both games), but there it points to a cSSXAudio, and Tricky's class is still cBXAudio. July 17's strings have the class name only; Tricky's have
  "BXAudioSystem", the allocation's label. gBXAudio is a guess from the class name, with no source. Retail's code speaks against both, on the split
  with 991111b (the two functions of _Unknown/tu_0017E0F8 that depend on the name):
  | name | func_00180A10__5cGame | func_00180B58 |
  |---|---|---|
  | D_00343050 | match | 98.1% |
  | gSSXAudio | 98.4% | 98.1% |
  | gBXAudio | 98.4% | match |
  With cAppMan::TheAppMan in place gSSXAudio gives the same and gBXAudio matches neither (97.9%), so its match was chance. func_00180B58
  stays a partial.
- 0x00343050 again (n4, 2026-12-24, on 14b0829f): gpBXAudio is in names/n4-desc.tsv as a plain descriptive name; the order of the loads is no
  evidence for it. Trials with n4's 111 + 188 globals and cAppMan::TheAppMan in place, the whole tree compared function by function:
  | name of 0x00343050 | func_00180A10__5cGame | func_00180B58 |
  |---|---|---|
  | gpBXAudio | match | 97.9% |
  | D_00343050 | 98.6% | 97.9% |
  | gAudioSystem, gAudioMan, g_BXAudio | 98.6% | 97.7% |
  | gBXAudio | 98.2% | 97.7% |
  With only the names that apply.py --desc takes (it refuses 25 whose declaration isn't unique, gpBXAudio among them), D_00343050 stays and both
  functions are as before (match, 98.1%). So the names around it matter too: check func_00180A10 whenever a global of that unit is renamed.
- 0x0032B390 (709, tAIUnknownTable): CLOSED WITHOUT A NAME (2026-12-23). In SSX 3 the back end does its work (cBE, one heap object at cBE::instance,
  with the data in cBELibrary's statics profileLib, highScores and characterDB): another class and another layout. No static object of
  its kind is in the PSP map, and neither executable has a string for it.
- 0x00337FE8 (522; SSX 3's G2D is a pointer to a heap object, this is a static object), 0x00346488, 0x00337E08: no counterpart found yet.
- 0x00343124 cMidiSys*, 0x00343700 cSpeechSys*: SSX 3's gpMidiSys and gpSpeechSys are descriptive names, not official.
- 0x00343064, 68, 6C: jukebox, uber and intro duck levels; SSX 3 has other values at these places, so the order proves nothing.
- 0x00345E48 (54, cBlockMan): PSP gBlockMan, and Tricky's own executable has the string "gBlockMan"; to be checked.
- EA library globals (0x00350FB8 sndgs and others): to do, by functions with the same name in both games.
