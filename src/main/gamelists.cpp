// Descriptive file name (the real one isn't known). Only data: see doc/evidence/data_only_units.md.
#include "common.h"
// The type names in its .rodata show these, in this order.
#include "ai/boardercache.h"
#include "bx/appman.h"
#include "_Unknown/tu_00201B50.h"
#include "ai/aistatehandler.h"
#include "main/gamelists.h"

tRiderId kFrontEndRiderOrder[12] = {
    (tRiderId)3, (tRiderId)4, (tRiderId)7, (tRiderId)0, (tRiderId)10, (tRiderId)5,
    (tRiderId)6, (tRiderId)1, (tRiderId)11, (tRiderId)8, (tRiderId)9, (tRiderId)2,
};

const int kNumRaceVenues = 8;
const int kNumShowoffVenues = 8;
const int kNumVenues = 10;
