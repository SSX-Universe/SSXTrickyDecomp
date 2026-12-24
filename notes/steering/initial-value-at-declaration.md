# Four functions that match only with an initial value at a declaration (p2, all run on 9b8b70c2)

Allowed by the user on 2026-12-24 (limits in the bulletin) and landed on main, batch 25.

| Function | Unit | Without | With | The line |
|---|---|---|---|---|
| createStartScreen__Fv (0x00184318) | main/loadscreens | 84.4% | MATCH | `cStartScreenSingle* screen = 0;` then `screen = new ...` |
| createNextState__25cFE3DStateCharacterAccept | fe/fe3dstates_character | 88.1% | MATCH | `cFE3DState* next = 0;` then `next = new ...` |
| func_00160B20__14cAIUnknown46C0P16cBoarderSequence | _Unknown/tu_0015F060 | 98.9% | MATCH | `float rest = 0.0f;` |
| updateAirTurn__14cAIUnknown46C0P16cBoarderSequence | _Unknown/tu_0015F060 | 98.8% | MATCH | `float rest = 0.0f;` |

For it:
- func_00160B20 and updateAirTurn: retail loads the 0 into $f20 (rest's register) before the first test, and uses that register where
  the source has 0.0f later.
- The two `new` cases: retail copies the object to a second register after its constructor and goes on with the copy. GCC's cse does that
  only if the new variable was mentioned before the block began or outlives it (read from its behaviour; the rule is from memory of cse.c).
- cFE3DStateCharacterModify::createNextState, a match, begins with `cFE3DState* next = 0;`, and needs it: one path never sets `next`.
Against: in these four every path sets the variable, so the first value is a dead store.
