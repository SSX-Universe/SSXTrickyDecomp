# cBoarder::func_0012AE18 (_Unknown/tu_00128470), 97.2% without this form

Matches (w01, round 3, 991111b) with, behind the call of func_002083D8:

    t4Matrix* board = getMatrices(Unknown79C.Unknown3CF8[1]);
    float align = 1.0f;
    if (align > 0.0f && Unknown424 == 2) {

`!= 0.0f` matches too; the two conditions the other way round leave 2 rows, the local further up 8.
Not used: the test is always true and retail has no compare for it. For it: SSX 3 has `if (BoardAlign.Value != 0.0f)` at
the same place (ai/rider.cpp), a slider that goes to 1 on the ground and to 0 off it, and retail loads 1.0 and 0.0 just
before the test of 0x424. A tuning constant that the original tests would give this code. Whether that's enough is a decision.
Not better: align = (Unknown424 == 2 ? 1.0f : 0.0f) in 12 forms, with and without the products by align.

## 2026-12-25 (sp3): cBoarder::poseBoard, decided: stays out
Matches as well with the function's own parameter, which updateSkeleton fills with GroundAmount and retail never reads:

    void cBoarder::poseBoard(float amount)
    ...
    amount = 1.0f;
    if (amount != 0.0f && MotionState == MS_Ground) {

with or without `* amount` on both turns. Retail has the 1 and the 0 in registers before the test, but no comparison, and uses both later.
Three sources match, so none is proved. Trials: doc/partials_behaviour.md.
