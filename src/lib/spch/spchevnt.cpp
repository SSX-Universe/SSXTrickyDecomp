#include "common.h"

#ifdef SKIP_ASM
extern int D_00348DC0;
extern int D_00348DC4;
extern int D_003494F8[];

struct VoxDat {
    char pad0[8];
    unsigned char b8;
    unsigned char b9;
    char padA[6];
    unsigned short count;
    char pad12[2];
    unsigned short filterLength;
    char pad16[2];
    unsigned short index[1];
};

struct EventKey {
    char pad0[2];
    unsigned char b2;
    unsigned char b3;
};

struct VoxEvents {
    int values[8];
    int a[8];
    int b[8];
};

extern VoxEvents D_00348E48;

struct EventDat {
    VoxDat* bank;
    int value;
};

extern EventDat D_00348E08[];
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_SearchEventDat);
#ifdef SKIP_ASM
extern "C" unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id)
{
    unsigned short* record;
    int count = b->count;
    int i;

    for (i = 0; i < count; i++) {
        record = (unsigned short*)((char*)b + b->index[i] * 4);
        if (*record == id) {
            return record;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventDatInfo);
#ifdef SKIP_ASM
extern "C" int iSPCH_FindEventDatInfo(EventKey* key, EventDat** out)
{
    EventDat* entry = D_00348E08;
    int found = 0;
    int i;

    i = 0;
    do {
        if (entry->bank != 0 && entry->bank->b9 == key->b2 && entry->bank->b8 == key->b3) {
            *out = entry;
            found = 1;
            break;
        }
        i++;
        entry++;
    } while (i < 8);
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BB6B0);

INCLUDE_ASM("lib/spch/spchevnt", func_002BB700);
#ifdef SKIP_ASM
extern "C" int func_002BB700(EventKey* key, int* out)
{
    EventDat* entry;
    int found = 0;

    if (iSPCH_FindEventDatInfo(key, &entry)) {
        *out = entry->value;
        found = 1;
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BB750);
#ifdef SKIP_ASM
extern "C" int func_002BB750(EventKey* key, int* out)
{
    EventDat* entry;
    int found = 0;

    if (iSPCH_FindEventDatInfo(key, &entry)) {
        *out = entry->bank->b9;
        found = 1;
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitEventDat);

INCLUDE_ASM("lib/spch/spchevnt", func_002BB7D0);
#ifdef SKIP_ASM
extern "C" int func_002BB7D0(EventKey* key)
{
    EventDat* entry;
    int result = 0;

    if (iSPCH_FindEventDatInfo(key, &entry)) {
        result = entry->bank->filterLength;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitEventQueue);

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventSlot);

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_CheckLastEventIndex);
#ifdef SKIP_ASM
extern "C" int iSPCH_CheckLastEventIndex(int index)
{
    int ok = (unsigned int)D_00348E48.a[index] < 16;

    if ((unsigned int)D_00348E48.b[index] >= 16) {
        ok = 0;
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BBA80);

INCLUDE_ASM("lib/spch/spchevnt", SPCH_AddEventV);

INCLUDE_ASM("lib/spch/spchevnt", func_002BBD68);
#ifdef SKIP_ASM
extern "C" void func_002BBD68(EventDat* entry)
{
    entry->bank = 0;
    entry->value = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_EventInFollowGroup);

INCLUDE_ASM("lib/spch/spchevnt", func_002BBDD0);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC048);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC170);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC1E8);
#ifdef SKIP_ASM
extern "C" int func_002BC1E8(int index)
{
    return D_00348E48.values[index];
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearEvent);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC320);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC490);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC4C0);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC548);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC5D8);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC5E0);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC700);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC720);
#ifdef SKIP_ASM
extern "C" void func_002BC720(int value, int index)
{
    D_003494F8[index] = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC738);
#ifdef SKIP_ASM
extern "C" void func_002BC738(VoxDat* bank, int* a, int* b)
{
    *a = bank->b8;
    *b = bank->b9;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC750);
#ifdef SKIP_ASM
extern "C" void func_002BC750(int key, int value)
{
    D_00348DC0 = key;
    D_00348DC4 = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC768);
#ifdef SKIP_ASM
extern "C" int func_002BC768(int key)
{
    int result = 0;

    if (D_00348DC0 == key) {
        result = D_00348DC4;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC788);
