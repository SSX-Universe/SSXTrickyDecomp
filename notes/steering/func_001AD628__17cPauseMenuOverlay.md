# func_001AD628__17cPauseMenuOverlay (ui/overlayman): KEPT in the source, for the user to see at the end

A constant in a local, close to the line of bulletin 111: `float x = 305.0f;`, the column of the values, used by five draws.
- With it: matches. With 305.0f in every call: 95.7%.
- Why it was kept (coordinator, 2026-12-23): it is the column of five draws, and retail loads 305.0f separately for two
  calls in one block, where it shares 135.0f and 0.55f. That points to a variable.
- One more 305.0f, in `width + 305.0f + 5.0f` (the right arrow), has to stay written out: with x there, 95.7%.
