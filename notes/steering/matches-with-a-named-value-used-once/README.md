# Matches with a named value that is used once

The user decided on 2026-12-23 (bulletin 111, doc/styleguide.md "Code layout"): such a value may stay if its name says
something true that a programmer would want named and a reader would miss it. Copies of something that has a name stay out.

| Function | Unit | Without | Now |
|---|---|---|---|
| func_00159D88 | _Unknown/tu_00157DA0 | 97.0% | partial: it also needs a copy of the frame count |
| func_0015A330 | _Unknown/tu_00157DA0 | 83.0% | matches in land/early-3 (`next`) |
| func_00159E80 | _Unknown/tu_00157DA0 | 90.2% | matches in land/early-3 (`frame`) |
| func_00164398, func_001644E8 | main/gamedata | 97.1%, 98.3% | match in land/early-3 (`ratio`) |
| cFE3DStateVenueSel::func_0029BAA0 | fe/fe3dstates_title | 97.0% | matches in land/early-3 (`movie`) |
| iSPCH_SentenceLength (0x002BCD08) | lib/spch/spchpick | not measured | on main with `picked`; not looked at again under the new rule |
