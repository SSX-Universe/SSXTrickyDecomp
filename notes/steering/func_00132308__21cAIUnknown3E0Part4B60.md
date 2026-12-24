# func_00132308__21cAIUnknown3E0Part4B60 (_Unknown/tu_0012C0E8), 99.8%

Matches only with an early read of the ring's count that nothing uses: a dead value, so it is not on a branch.
At the loop's end retail loads the count (0x0) before the graphics vtable (0x10), ours after. GCSE's PRE inserts its copies
in the order in which the expressions first occur, so retail's source reads the count before the first vtable load.

Matching forms (all with a dead value):

    int i = Unknown0000;                  // overwritten by the loop's i = 0
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    ...
    for (i = 0; i < Unknown0000; i++) {

or `int n = Unknown0000;` before `graphics` and `n = Unknown0000;` again before the loop.
About 25 natural forms stay at 99.8% or lower. func_0012F178 and func_0012FB40 have the same difference (and one more).
