#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern void (*gSPCH_AddEvent)(int first, int count, ...);
extern int gExtVecs[3];
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_InitInGame);
#ifdef SKIP_ASM
void iSPCH_InitInGame(void)
{
    for (long i = 0; i < 8; i++) {
        gVoxInGame[(int)i].id = 0xFFFF;
        gVoxInGame[(int)i].value = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_GetSampleDataRate);
#ifdef SKIP_ASM
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, unsigned int mode)
{
    int size = (sampleRate * sampleBits) / 8;

    switch (mode) {
    case 0:
        break;
    case 1:
        size = size / 10;
        break;
    case 2:
        size = size * 2 / 7;
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitRuleCallbacks);
#ifdef SKIP_ASM
void SPCH_InitRuleCallbacks(int a, int b)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gCallbacks.getRule = reinterpret_cast<int (*)(EventKey*, int, int, int)>(a);
        gCallbacks.setRule = reinterpret_cast<void (*)(EventKey*, int, int, int)>(b);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAEB8);
#ifdef SKIP_ASM
void func_002BAEB8(void)
{
    gExtVecs[0] = 0;
    gExtVecs[1] = 0;
    gExtVecs[2] = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAED0);
#ifdef SKIP_ASM
void func_002BAED0(void)
{
    gCallbacks.sample = 0;
    gCallbacks.getRule = 0;
    gCallbacks.setRule = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAEE8);
#ifdef SKIP_ASM
void func_002BAEE8(int callback)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gCallbacks.reparm = reinterpret_cast<int (*)(int, int*)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAF10);
#ifdef SKIP_ASM
void func_002BAF10(int callback)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gCallbacks.eventRule = reinterpret_cast<int (*)(int)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Init);
#ifdef SKIP_ASM
int SPCH_Init(int (*sampleRequest)(int), int gameSeed, int sampleDataRate)
{
    func_002BAED0();
    func_002BAEB8();
    gCallbacks.sample = reinterpret_cast<int (*)(SamplePlayInfo*)>(sampleRequest);
    gGameNum = gameSeed;
    gDataRate = sampleDataRate;
    gSPCH_AddEvent = SPCH_AddEventV;
    func_002BE8C8(gameSeed);
    iSPCH_InitSentenceChoice();
    func_002BE208(0);
    for (int i = 7; i >= 0; i--) {
        gFilterSetting[i] = 0;
    }
    iSPCH_InitEventDat();
    iSPCH_InitInGame();
    func_002BB060();
    iSPCH_InitEventQueue();
    gSPCH_Initialized = SN114LIB_INIT_MAGIC;
    return 1;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Deinit);
#ifdef SKIP_ASM
void SPCH_Deinit(void)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gSPCH_Initialized = 0;
        func_002BAED0();
        func_002BB078();
        iSPCH_InitEventDat();
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "spch_internal.h"

int gNumBanks = 0;
void (*gSPCH_AddEvent)(int first, int count, ...) = 0;
int gClearCycle = 1;
SpchCallbacks gCallbacks = { 0 };
