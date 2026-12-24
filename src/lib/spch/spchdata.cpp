// The speech library's globals, in a file without code. FIFA 2005's linker map has it (spchdata.o in libspchz.a), and SSX 3's
// matched file has the same variables; retail's order here is its own (doc/evidence/data_only_units.md).
#include "common.h"
#include "spch_internal.h"

int gSPCH_Initialized = 0;
VOXBANKHDR** gVoxBanks = 0;
int gNumBanks = 0;
void (*gSPCH_AddEvent)(int first, int count, ...) = 0;
int gClearCycle = 1;
SpchCallbacks gCallbacks = { 0 };
unsigned int (*gExtVecs[3])(void) = { 0 }; // only the last is called, the clock; the type of the others is a guess
EventDat gEventDats[8] = { { 0 } };
VoxEvents gVoxEvents = { { 0 } };
VoxInGame gVoxInGame[8] = { { 0 } };
int gGameNum = 0;
int gDataRate = 0;
int gFilterSetting[8] = { 0 };
int gPreLoadTicks = 0;
unsigned int gLastTick = 0;
unsigned short gLastSubTick = 0;
