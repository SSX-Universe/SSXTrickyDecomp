#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern void (*D_00348DD4)(int first, int count, ...);
extern int D_00348DF8[3];
#endif

INCLUDE_ASM("lib/spch/spchinit", iSPCH_InitInGame);
#ifdef SKIP_ASM
void iSPCH_InitInGame(void)
{
    for (long i = 0; i < 8; i++) {
        D_003494B0[(int)i].id = 0xFFFF;
        D_003494B0[(int)i].value = 0;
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
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DE0.getRule = reinterpret_cast<int (*)(EventKey*, int, int, int)>(a);
        D_00348DE0.setRule = reinterpret_cast<void (*)(EventKey*, int, int, int)>(b);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAEB8);
#ifdef SKIP_ASM
void func_002BAEB8(void)
{
    D_00348DF8[0] = 0;
    D_00348DF8[1] = 0;
    D_00348DF8[2] = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAED0);
#ifdef SKIP_ASM
void func_002BAED0(void)
{
    D_00348DE0.sample = 0;
    D_00348DE0.getRule = 0;
    D_00348DE0.setRule = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAEE8);
#ifdef SKIP_ASM
void func_002BAEE8(int callback)
{
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DE0.reparm = reinterpret_cast<int (*)(int, int*)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", func_002BAF10);
#ifdef SKIP_ASM
void func_002BAF10(int callback)
{
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DE0.eventRule = reinterpret_cast<int (*)(int)>(callback);
    }
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Init);
#ifdef SKIP_ASM
int SPCH_Init(int (*sampleRequest)(int), int gameSeed, int sampleDataRate)
{
    func_002BAED0();
    func_002BAEB8();
    D_00348DE0.sample = reinterpret_cast<int (*)(SamplePlayInfo*)>(sampleRequest);
    D_003494F0 = gameSeed;
    D_003494F4 = sampleDataRate;
    D_00348DD4 = SPCH_AddEventV;
    func_002BE8C8(gameSeed);
    iSPCH_InitSentenceChoice();
    func_002BE208(0);
    for (int i = 7; i >= 0; i--) {
        D_003494F8[i] = 0;
    }
    iSPCH_InitEventDat();
    iSPCH_InitInGame();
    func_002BB060();
    iSPCH_InitEventQueue();
    D_00348DC8 = SN114LIB_INIT_MAGIC;
    return 1;
}
#endif

INCLUDE_ASM("lib/spch/spchinit", SPCH_Deinit);
#ifdef SKIP_ASM
void SPCH_Deinit(void)
{
    if (D_00348DC8 == SN114LIB_INIT_MAGIC) {
        D_00348DC8 = 0;
        func_002BAED0();
        func_002BB078();
        iSPCH_InitEventDat();
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#ifndef SKIP_ASM
#include "spch_internal.h"
#endif

int D_00348DD0 = 0;
void (*D_00348DD4)(int first, int count, ...) = 0;
int D_00348DD8 = 1;
SpchCallbacks D_00348DE0 = { 0 };
int D_00348DF8[3] = { 0 };
