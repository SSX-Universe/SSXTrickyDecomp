// The speech library's globals, in a file without code (doc/evidence/data_only_units.md).
#include "common.h"
#include "spch_internal.h"

// Read and written only by lib/spch/spchevnt's last three functions. Which file owns them is a guess: in retail they lie
// right before the rest of this file's data, behind a gap after lib/spch/spchpick's, so they start a file's data.
int gSpchPostedParm = 0;
int gSpchPostedMask = 0;
int gSPCH_Initialized = 0;
VOXBANKHDR** gVoxBanks = 0;
int gNumBanks = 0;
void (*gSPCH_AddEvent)(int first, int count, ...) = 0;
int gClearCycle = 1;
SpchCallbacks gCallbacks = { 0 };
unsigned int (*gExtVecs[3])(void) = { 0 }; // only the last is called, the clock; the type of the others is a guess
EventDat gEventDats[SPCH_MAXEVENTDATS] = { { 0 } };
VoxEvents gVoxEvents = { { 0 } };
VoxInGame gVoxInGame[SPCH_MAXCHANNELS] = { { 0 } };
int gGameNum = 0;
int gDataRate = 0;
int gFilterSetting[SPCH_MAXCHANNELS] = { 0 };
int gPreLoadTicks = 0;
unsigned int gLastTick = 0;
unsigned short gLastSubTick = 0;
