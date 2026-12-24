# SSX Tricky decomp: notes and documents from the main PC, 2026-12-24

State: main = ce563e754dda8de0694948e5f82aa84ec9878b03 (batch 50, full gate passed twice). 8,177 functions matching (98.77% of EA's), 102 partial, 0 lost, 362 units linked. All workers are stopped (weekly limit); none starts again without the user's word.

Read first:
1. BULLETIN.md: all rules and what each batch brought. The ones in force for the work ahead: 182 (readable code), 206 (long functions first), 207 (degrees, km/h), 209 (flags of new), 210 (folding from three repetitions on, user), 211 (func_ names left), 215 (batch 50, how to go on).
2. notes/landing-4.md: the log of all landings since batch 16 or so; "USER LIST" = questions kept for the end; the last lines say where everything stands.
3. notes/readability.md: the measurement (66% of 150 functions read naturally on batch 46; 2 of 17 over 40 lines), worst functions and files with owners.
4. notes/func_left.tsv: every func_ name that is left, sorted by whether it can be named.

Tables: enums.tsv, name_check.tsv (names read against the code), cboarder_names.tsv, original_bugs.tsv (slips of the original game), port_findings.md, borders-done.tsv (file borders changed, with proof), degrees.tsv, state_markers.tsv, p2_copies.tsv, renames.tsv.
Per worker: notes/r3-<worker>.md, each with its next step.
Tried and kept out: notes/steering/ and notes/goto/ (they match, but break the rules; don't land them).
notes/tools/: small helper scripts the notes refer to (name_memflags.py and others).

In the repository itself, not repeated here: doc/problematic_functions.md, doc/partials_behaviour.md, doc/name_sources.md, doc/evidence/.
Left out: 177 MB of scratch files. No file, dump or text from the game disc and nothing from Sony's SDK is in here.
