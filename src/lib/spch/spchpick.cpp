#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern int D_003494F4;
extern int D_00349518;

struct PhraseKey {
    unsigned short id;
    unsigned char b2;
    unsigned char b3;
};

struct UnkSlotRef {
    short slot;
    short sub;
};

struct UnkEventRec {
    unsigned short id;
    char Unknown02[6];
    signed char need;
};

struct VoxSentence {
    char Unknown00[3];
    unsigned char b3;
};

struct PhrasePickInfo {
    short id;
    short row;
    unsigned char start;
    unsigned char count;
    unsigned char sel;
    unsigned char flag;
};

struct SentencePickInfo {
    PhrasePickInfo entries[12];
    unsigned char b60;
    unsigned char used;
    unsigned char buf[200];
};

struct ChoiceEntry {
    short a, b, c, d;
};

struct ChoiceRecord {
    int w0;
    VoxSentence* w4;
    char b8, b9, UnknownA, bB;
    int data[20];
};

struct ChoiceState {
    int key;
    int value;
    int w8;
    ChoiceEntry entries[48];
    ChoiceRecord records[8];
};

extern int D_00348930[8];
extern ChoiceState D_00348950;
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BC7A0);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_GetPhraseBank);
#ifdef SKIP_ASM
int iSPCH_GetPhraseBank(PhraseKey* key, unsigned int* table, UnkSlotRef* out)
{
    unsigned int sel = key->b2;
    unsigned int mode = key->b3;
    unsigned int id = key->id;
    int slot;
    int none = -1;

    out->sub = none;
    out->slot = none;
    switch (mode) {
    case 0:
        out->slot = iSPCH_FindBank(id);
        break;
    case 1:
        if (sel >= 20) {
            out->slot = none;
        } else {
            out->slot = iSPCH_FindSubBank(id, *(unsigned short*)&table[sel]);
        }
        break;
    case 2:
        slot = iSPCH_FindBank(id);
        if (iSPCH_TestSubBankBounds(slot, table[sel])) {
            out->sub = *(unsigned short*)&table[sel];
        } else {
            slot = -1;
        }
        out->slot = slot;
        break;
    }
    return out->slot > -1;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_ClearCycleBit);
#ifdef SKIP_ASM
void iSPCH_ClearCycleBit(VOXBANKHDR* bank, int bit)
{
    unsigned char* data = slotData(bank);
    data += (bit / 8 + 1);
    *data &= ~(1 << (bit % 8));
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_TestBit);
#ifdef SKIP_ASM
int iSPCH_TestBit(unsigned char* map, int bit)
{
    unsigned char mask = 1 << (bit % 8);
    return map[bit / 8] & mask;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BC9D8);

INCLUDE_ASM("lib/spch/spchpick", func_002BCA80);

INCLUDE_ASM("lib/spch/spchpick", func_002BCB30);

INCLUDE_ASM("lib/spch/spchpick", func_002BCCD0);
#ifdef SKIP_ASM
int func_002BCCD0(int a)
{
    int result = 0;

    if (D_003494F4 != 0) {
        result = a * 100 / D_003494F4;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BCD08);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_DecodeWeight);
#ifdef SKIP_ASM
int iSPCH_DecodeWeight(unsigned char a)
{
    return (a & 0x1F) * D_00348930[a >> 5];
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BCDD8);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_RepeatEvent);
#ifdef SKIP_ASM
int iSPCH_RepeatEvent(UnkEventRec* rec, int channel)
{
    int result = 1;

    if (rec->id == D_003494B0[channel].id) {
        int need = rec->need;
        if (need > 0 && D_003494B0[channel].value >= need) {
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BCF90);
#ifdef SKIP_ASM
int func_002BCF90(VoxSentence* r, int kind)
{
    unsigned int mode = r->b3 & 3;

    int result = 0;
    if ((mode == 1 && kind == 2) || (mode == 2 && kind != 2) || mode == 0) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BCFD8);

INCLUDE_ASM("lib/spch/spchpick", func_002BD078);

INCLUDE_ASM("lib/spch/spchpick", func_002BD198);
#ifdef SKIP_ASM
void func_002BD198(unsigned char* order, int count)
{
    for (int i = 0; i < count / 2; i++) {
        int j = func_002BE908(count, count);
        unsigned char tmp = order[i];
        order[i] = order[j];
        order[j] = tmp;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BD218);

INCLUDE_ASM("lib/spch/spchpick", iSPCH_IterateChoice);
#ifdef SKIP_ASM
int iSPCH_IterateChoice(VoxSentence* r, PhrasePickInfo* entries)
{
    int wrapped = 0;
    int stop = 0;
    int k = (r->b3 >> 2) - 1;
    PhrasePickInfo* e = &entries[k];
    int t = e->count;
    int end = e->start + t;
    do {
        if (++e->sel < end) {
            stop = 1;
        } else {
            e->sel = e->start;
            if (--k < 0) {
                stop = 1;
                wrapped = 1;
            } else {
                e = &entries[k];
                t = e->count;
                end = e->start + t;
            }
        }
    } while (!stop);
    return wrapped;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BD370);

INCLUDE_ASM("lib/spch/spchpick", func_002BD430);

INCLUDE_ASM("lib/spch/spchpick", func_002BD6A8);

INCLUDE_ASM("lib/spch/spchpick", func_002BD798);

INCLUDE_ASM("lib/spch/spchpick", func_002BD928);

INCLUDE_ASM("lib/spch/spchpick", func_002BDAD0);
#ifdef SKIP_ASM
void func_002BDAD0(SentencePickInfo* q)
{
    q->used = 0;
    q->b60 = 0;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_InitSentenceChoice);
#ifdef SKIP_ASM
void iSPCH_InitSentenceChoice(void)
{
    int i;

    D_00348950.key = -1;
    D_00348950.value = 0;
    D_00348950.w8 = 0;
    for (i = 0; i < 8; i++) {
        D_00348950.records[i].w0 = 0;
        D_00348950.records[i].w4 = 0;
        D_00348950.records[i].b8 = 0;
        D_00348950.records[i].b9 = 0;
        D_00348950.records[i].bB = 0;
    }
    for (i = 0; i < 48; i++) {
        D_00348950.entries[i].a = -1;
        D_00348950.entries[i].b = -1;
        D_00348950.entries[i].c = 0;
        D_00348950.entries[i].d = 0;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_SaveChosenSentence);
#ifdef SKIP_ASM
void iSPCH_SaveChosenSentence(SentencePickInfo* q, int key, int w0, VoxSentence* rec, int b8, int* data)
{
    int n;
    int i;
    int m;
    int j;

    if (D_00348950.key < 0 || D_00348950.key == key) {
        n = D_00348950.value++;
        if (n < 8) {
            D_00348950.key = key;
            D_00348950.records[n].w0 = w0;
            D_00348950.records[n].w4 = rec;
            D_00348950.records[n].b8 = b8;
            for (i = 0; i < 20; i++) {
                D_00348950.records[n].data[i] = data[i];
            }
            D_00348950.records[n].b9 = 1;
            m = rec->b3 >> 2;
            j = D_00348950.w8;
            for (i = 0; i < m; i++) {
                D_00348950.entries[j + i].a = q->entries[i].id;
                D_00348950.entries[j + i].b = q->entries[i].row;
                D_00348950.entries[j + i].c = q->buf[q->entries[i].sel];
            }
            D_00348950.w8 += m;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchpick", iSPCH_OneChosen);
#ifdef SKIP_ASM
int iSPCH_OneChosen(int a)
{
    int result = 0;

    if (D_00348950.key == a) {
        result = D_00348950.value > 0;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BDC98);

INCLUDE_ASM("lib/spch/spchpick", func_002BDDF0);
#ifdef SKIP_ASM
int func_002BDDF0(unsigned int word, unsigned int v, int j)
{
    int match = 0;

    switch ((word >> (j * 2)) & 3) {
    case 1:
        if (v != 0) {
            match = 1;
        }
        break;
    case 2:
        if (~v != 0) {
            match = 1;
        }
        break;
    }
    return match;
}
#endif

INCLUDE_ASM("lib/spch/spchpick", func_002BDE40);

INCLUDE_ASM("lib/spch/spchpick", func_002BE140);

INCLUDE_ASM("lib/spch/spchpick", func_002BE208);
#ifdef SKIP_ASM
void func_002BE208(int value)
{
    D_00349518 = value;
}
#endif
