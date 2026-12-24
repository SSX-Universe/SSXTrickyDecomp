# cBoarder::putAtPath (ai/boarder), 98.4% without this form (w10, round 4, base 66e5efd4)

Matches with a pointer to the roster, before `riders` or right before the first loop:

    tAIUnknownRoster* roster = D_0032B390.getRoster();
    for (int i = 0; i < roster->getCount(); i++) {

Not used: the pointer is a copy of a global's address that is used once (bulletin 111 keeps those out).
For it: retail has the address of the roster in s2 for the whole loop, and cBoarder::resetToPath, the function above it in
the same unit, has this very local and this very loop on main.
Not better: 32 forms of the limit without it (getters on the table, the roster and free ones, by reference, a while).
