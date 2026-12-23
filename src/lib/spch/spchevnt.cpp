#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#include <stdarg.h>

extern int D_00348900;
extern unsigned int D_0034951C;
extern unsigned short D_00349520;

struct VoxEvent {
    unsigned short id;
    unsigned short timeout;
    unsigned short level;
};

struct Voice {
    unsigned int age;
    unsigned short sub;
    unsigned char active;
    unsigned char slot;
    short busy;
    short next;
    VoxEvent* sound;
    int data[20];
};

struct UnkIdList {
    int count;
    unsigned short* ids;
};

extern int (*D_00348DEC)(int);

extern int D_00348DC0;
extern int D_00348DC4;
extern int D_003494F8[];

struct EventKey {
    unsigned short id;
    unsigned char b2;
    unsigned char b3;
};

struct VoxEvents {
    int counts[8];
    int a[8];
    int b[8];
    int stolen;
    Voice voices[16];
};

extern VoxEvents D_00348E48;
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_SearchEventDat);
#ifdef SKIP_ASM
unsigned short* iSPCH_SearchEventDat(VoxDat* b, unsigned int id)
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
int iSPCH_FindEventDatInfo(EventKey* key, EventDat** out)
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
#ifdef SKIP_ASM
unsigned short* func_002BB6B0(EventKey* key)
{
    EventDat* entry;
    unsigned short* result = 0;

    if (iSPCH_FindEventDatInfo(key, &entry)) {
        result = iSPCH_SearchEventDat(entry->bank, key->id);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BB700);
#ifdef SKIP_ASM
int func_002BB700(EventKey* key, int* out)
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
int func_002BB750(EventKey* key, int* out)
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
#ifdef SKIP_ASM
// 70.0%, see doc/problematic_functions.md
void iSPCH_InitEventDat(void)
{
    EventDat* entry = D_00348E08;
    for (int i = 7; i >= 0; i--) {
        entry->bank = 0;
        entry->value = 0;
        entry++;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BB7D0);
#ifdef SKIP_ASM
int func_002BB7D0(EventKey* key)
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
#ifdef SKIP_ASM
void iSPCH_InitEventQueue(void)
{
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        D_00348E48.counts[i] = 0;
        D_00348E48.a[i] = -1;
        D_00348E48.b[i] = -1;
    }
    D_00348E48.stolen = 0;
    for (i = 0; i < 16; i++) {
        D_00348E48.voices[i].active = 0;
        D_00348E48.voices[i].sub = 0;
        D_00348E48.voices[i].age = 0;
        D_00348E48.voices[i].sound = 0;
        D_00348E48.voices[i].slot = 0xFF;
        for (j = 19; j >= 0; j--) {
            D_00348E48.voices[i].data[j] = 0;
        }
    }
    D_0034951C = 0;
    D_00349520 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEventSlot);
#ifdef SKIP_ASM
int iSPCH_FindEventSlot(unsigned int level, int slot, int flag)
{
    int result = -1;
    int skip = -1;
    unsigned int now;
    int i;

    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].active == 0) {
            result = i;
            return result;
        }
    }
    if (flag) {
        skip = D_00348E48.b[slot];
    }
    now = func_002BEBB0();
    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].busy == 0) {
            unsigned int t = D_00348E48.voices[i].sound->timeout;
            if (t != 0 && t < now - D_00348E48.voices[i].age && skip != i) {
                iSPCH_ClearEvent(i);
                result = i;
                return result;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = D_00348E48.voices[i].sound->level;
            vs = D_00348E48.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                D_00348E48.voices[i].active = 0;
                result = i;
                D_00348E48.counts[vs]--;
                break;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_CheckLastEventIndex);
#ifdef SKIP_ASM
int iSPCH_CheckLastEventIndex(int index)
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
#ifdef SKIP_ASM
void SPCH_AddEventV(int first, int count, ...)
{
    int args[20];
    int* p;
    va_list ap;

    args[0] = first;
    va_start(ap, count);
    if (count > 0) {
        p = &args[1];
        do {
            count--;
            *p++ = va_arg(ap, int);
        } while (count != 0);
    }
    va_end(ap);
    func_002BBA80(args);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BBD68);
#ifdef SKIP_ASM
void func_002BBD68(EventDat* entry)
{
    entry->bank = 0;
    entry->value = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_EventInFollowGroup);
#ifdef SKIP_ASM
int iSPCH_EventInFollowGroup(unsigned short id, UnkIdList* list)
{
    int found = 0;
    int i;

    for (i = 0; i < list->count; i++) {
        if (list->ids[i] == id) {
            found = 1;
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BBDD0);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC048);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC170);
#ifdef SKIP_ASM
void func_002BC170(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].active) {
            D_00348E48.voices[i].active = 0;
            D_00348E48.counts[D_00348E48.voices[i].slot]--;
        }
    }
    for (i = 0; i < 8; i++) {
        if (D_00348E48.counts[i]) {
            D_00348E48.counts[i] = 0;
        }
    }
    iSPCH_InitInGame();
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC1E8);
#ifdef SKIP_ASM
int func_002BC1E8(int index)
{
    return D_00348E48.counts[index];
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearEvent);
#ifdef SKIP_ASM
void iSPCH_ClearEvent(unsigned int index)
{
    int slot;
    int next = -1;

    if (index < 16) {
        if (D_00348E48.voices[index].busy == 0) {
            slot = D_00348E48.voices[index].slot;
            D_00348E48.voices[index].active = 0;
            if (index == D_00348E48.b[slot]) {
                D_00348E48.b[slot] = -1;
            }
            if (index == D_00348E48.a[slot]) {
                D_00348E48.a[slot] = -1;
            }
            next = D_00348E48.voices[index].next;
            while (next != -1) {
                if ((unsigned int)next >= 16) {
                    break;
                }
                if (D_00348E48.voices[next].busy != 0 && D_00348E48.voices[next].active != 0) {
                    if (next == D_00348E48.a[slot]) {
                        D_00348E48.a[slot] = -1;
                    }
                    D_00348E48.voices[next].active = 0;
                    next = D_00348E48.voices[next].next;
                } else {
                    next = -1;
                }
            }
            if (D_00348E48.voices[index].busy == 0) {
                D_00348E48.counts[slot]--;
            }
            if (D_00348E48.counts[slot] < 0) {
                D_00348E48.counts[slot] = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC320);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC490);
#ifdef SKIP_ASM
int func_002BC490(int a)
{
    int result = 1;

    if (D_00348DEC != 0) {
        result = D_00348DEC(a);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC4C0);
#ifdef SKIP_ASM
void func_002BC4C0(int index)
{
    if (iSPCH_CheckLastEventIndex(index)) {
        int last = D_00348E48.b[index];
        iSPCH_InitSentenceChoice();
        int chosen = func_002BE140(last);
        iSPCH_ClearEvent(last);
        if (chosen) {
            func_002BDC98(index);
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC548);
#ifdef SKIP_ASM
int func_002BC548(int key)
{
    int result = 0;

    if (!D_00348900) {
        D_00348900 = 1;
        if (iSPCH_OneChosen(key)) {
            result = func_002BDC98(key);
        } else if (func_002BC5E0(key)) {
            result = func_002BDC98(key);
        }
    }
    D_00348900 = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC5D8);
#ifdef SKIP_ASM
void func_002BC5D8(void)
{
    func_002BC548(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC5E0);

INCLUDE_ASM("lib/spch/spchevnt", func_002BC700);
#ifdef SKIP_ASM
int func_002BC700(void)
{
    return func_002BC5E0(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC720);
#ifdef SKIP_ASM
void func_002BC720(int value, int index)
{
    D_003494F8[index] = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC738);
#ifdef SKIP_ASM
void func_002BC738(VoxDat* bank, int* a, int* b)
{
    *a = bank->b8;
    *b = bank->b9;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC750);
#ifdef SKIP_ASM
void func_002BC750(int key, int value)
{
    D_00348DC0 = key;
    D_00348DC4 = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC768);
#ifdef SKIP_ASM
int func_002BC768(int key)
{
    int result = 0;

    if (D_00348DC0 == key) {
        result = D_00348DC4;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC788);
#ifdef SKIP_ASM
void func_002BC788(void)
{
    D_00348DC0 = -1;
    D_00348DC4 = 0;
}
#endif
