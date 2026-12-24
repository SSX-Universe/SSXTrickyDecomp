#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern void (*gSPCH_AddEvent)(int first, int count, ...);
extern unsigned int (*gExtVecs[3])(void); // only the last is called, the clock; the type of the others is a guess
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_InitInGame);
#ifdef SKIP_ASM
void iSPCH_InitInGame(void)
{
    for (long i = 0; i < SPCH_MAXCHANNELS; i++) {
        gVoxInGame[(int)i].id = 0xFFFF;
        gVoxInGame[(int)i].repeats = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_GetSampleDataRate);
#ifdef SKIP_ASM
// The bytes that a second of samples takes, by the way they are packed.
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
        size = size * 2 / 7; // 28 samples of 16 bits in 16 bytes
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitRuleCallbacks);
#ifdef SKIP_ASM
void SPCH_InitRuleCallbacks(int getRule, int setRule)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gCallbacks.getRule = reinterpret_cast<int (*)(EventKey*, int, int, int)>(getRule);
        gCallbacks.setRule = reinterpret_cast<void (*)(EventKey*, int, int, int)>(setRule);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_ClearExtVecs);
#ifdef SKIP_ASM
void iSPCH_ClearExtVecs(void)
{
    gExtVecs[0] = 0;
    gExtVecs[1] = 0;
    gExtVecs[2] = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_ClearCallbacks);
#ifdef SKIP_ASM
void iSPCH_ClearCallbacks(void)
{
    gCallbacks.sample = 0;
    gCallbacks.getRule = 0;
    gCallbacks.setRule = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitReparmCallback);
#ifdef SKIP_ASM
void SPCH_InitReparmCallback(int callback)
{
    if (gSPCH_Initialized == SN114LIB_INIT_MAGIC) {
        gCallbacks.reparm = reinterpret_cast<int (*)(int, int*)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_InitEventRuleCallback);
#ifdef SKIP_ASM
void SPCH_InitEventRuleCallback(int callback)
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
    iSPCH_ClearCallbacks();
    iSPCH_ClearExtVecs();
    gCallbacks.sample = reinterpret_cast<int (*)(SamplePlayInfo*)>(sampleRequest);
    gGameNum = gameSeed;
    gDataRate = sampleDataRate;
    gSPCH_AddEvent = SPCH_AddEventV;
    iSPCH_InitRandom(gameSeed);
    iSPCH_InitSentenceChoice();
    SPCH_SetPreLoadTicks(0);
    for (int i = SPCH_MAXCHANNELS - 1; i >= 0; i--) {
        gFilterSetting[i] = 0;
    }
    iSPCH_InitEventDat();
    iSPCH_InitInGame();
    iSPCH_InitBanks();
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
        iSPCH_ClearCallbacks();
        iSPCH_DisposeBanks();
        iSPCH_InitEventDat();
    }
}
#endif
