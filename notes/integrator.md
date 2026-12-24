# Integrator: state on 2026-12-23, end of day

Worktree ~/tricky-land, branch land/early-3, clean. Objects are left in the link configuration (after a gate).

- land/early-1 = eb2d480f and land/early-2r = 819a350c are on main (gates 23 and 24). land/early-2 (65297728) has the
  same tree as 819a350c with one old commit subject; it isn't needed.
- land/early-3 = cbd2823e2ae0ee7226c58fdc69f5eb12f51f6f74, 31 commits on 6151a407. Gate 25 PASS, 5,805 -> 5,848 matching.
  Log: /home/glitcher/tricky-land-gate25.log. The coordinator pushes it.
- In it: w13 0b169d63 and 152371df, w06-open 414a392c, w11 188b3216, w15 bb637a6e, w07-filter 41a44aa3, w07-parts
  ff465d4c, w12 e1c0f3b2, w16 b4c87815 and 6d528f82, w09 c7883c24, w03 04cb4849, w10 ca3d7cff.

## Next

- Rider line: branch land/riders 3d17968a (w01-riders 93eaa7a3 + w09's four, w02's six, w12's func_0011F3B8). 6,019 matching,
  link OK, no full gate. Report: ~/tricky-land/.scratch/MATCHING_riders.md.
- w05 moves split-stack onto cbd2823e and sends its tip. Then on top of it: w12's 128bb4cd, then 894bb7f4..land/riders
  (894bb7f4 as the base, not 2f177eb1: the four commits below it are the interim split, which main has in its final form).
  ff6cddb1 and 68f63e82 drop out there. One full gate on the final tip.
- split-stack's side wins in the places w05 lists in its message; see also notes/w01.md, "Next on top", item 4.

## Open points

- cHiScoreRecordOverlay::func_001C0058 fell 99.28 -> 98.60, probably from the bool at the text's 0x20 (w09). Not tested.
- cBoarderHandler::func_001364D0 fell 98.12 -> 98.00, probably from func_001E9448's return type (w07). Not tested.
- About 24 older rows of doc/problematic_functions.md name functions that have another name now; nothing checks that.
- ~/tricky-workers/renames.tsv has the old name of 0x0026EC40 (w13 told me; I haven't changed it).
- iSPCH_SentenceLength's `picked` hasn't been looked at again under the rule for named values.

## 2026-12-24, 2cbf5964 (land/final): not pushed, waits for w10's commit on __tf8cAIState
- 2cbf5964 = cbd2823e + split-stack bc46a141 + w12's 128bb4cd + the rider line + d3c2bc19 (tools/check_data.py).
- Gate 27 (~/tricky-land-gate27.log): FAIL, only for `DROP _Unknown/tu_00114C00 14 13` and `LOST-MATCH cAIState type_info function`. 7,508 matching, link OK.
- The 81 "renamed, moved or gone" names all match at the same address in the new report.
- Next: w10's commit on top of land/final, regenerate the reports, one more gate against cbd2823e, hash to the coordinator.
- No exception in the gate, no `#pragma implementation "boarder.h"` in tu_00114C00.
- Untraced falls: cGame::Init 98.07 -> 97.44, cFE3DStateRiderProfile::func_00285230 98.95 -> 98.91, func_0021AE90 99.32 -> 99.30.
- land/final-gate26 keeps 39b0d77c, the tip before the tool fix.

## 2026-12-24, 52e02209 (land/final): gate 28 PASS, the coordinator pushes it
- = 2cbf5964 + w10's cb97c361 and 3f09533d + the reports. 5,848 -> 7,542 matching, 253 partial, link OK, no FAIL, LOST or DROP.
- Log: ~/tricky-land-gate28.log. The 81 renamed names all match at the same address.
