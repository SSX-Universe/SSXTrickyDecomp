# func_00133940__13cAIUnknown3E4P8cBoarder (ai/boarderrender): kept

`float top = 0.0f;` beside `bottom`, `lower` and `upper`: the four rows of the texture. It is used twice, but it is a constant in a local
and the match depends on it (89.9% with 0.0f written in place). The coordinator let it stay (2026-12-23); listed so that the user can see it.
