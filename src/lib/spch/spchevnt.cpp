#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#include <stdarg.h>

extern int D_003488FC;
extern int D_00348900;
extern unsigned int D_0034951C;
extern unsigned short D_00349520;

struct UnkIdList {
    int count;
    unsigned short* ids;
};

extern int D_00348DC0;
extern int D_00348DC4;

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
// 79.8%, see doc/problematic_functions.md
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
// 92.9%, see doc/problematic_functions.md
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
#ifdef SKIP_ASM
// 92.1%, see doc/problematic_functions.md
int func_002BBA80(int* data)
{
    EventKey key;
    int slot;
    int ok = 0;
    int prev = -1;
    int last = -1;

    if (D_003488FC == 0) {
        UnkEventRec* rec;

        D_003488FC = 1;
        key = *reinterpret_cast<EventKey*>(data);
        rec = reinterpret_cast<UnkEventRec*>(func_002BB6B0(&key));
        if (rec != 0 && func_002BB700(&key, &slot)) {
            int linked = (rec->flags >> 5) & 1;
            int level;
            int index;
            unsigned int now;
            int i;

            if (linked) {
                if (!iSPCH_CheckLastEventIndex(slot)) {
                    D_003488FC = 0;
                    return ok;
                }
                last = D_00348E48.b[slot];
                prev = D_00348E48.a[slot];
                level = D_00348E48.voices[last].sound->level;
            } else {
                if (rec->priority < func_002BE908(100, -1)) {
                    D_003488FC = 0;
                    return ok;
                }
                level = rec->level;
            }
            index = iSPCH_FindEventSlot(level, slot, linked);
            if (index < 0) {
                if (linked) {
                    iSPCH_ClearEvent(last);
                }
                D_003488FC = 0;
                return ok;
            }
            now = func_002BEBB0();
            if (now == D_0034951C) {
                D_00349520++;
            } else {
                D_00349520 = 0;
            }
            D_0034951C = now;
            D_00348E48.voices[index].sound = rec;
            D_00348E48.voices[index].slot = slot;
            D_00348E48.voices[index].sub = D_00349520;
            D_00348E48.voices[index].age = now;
            D_00348E48.voices[index].next = -1;
            D_00348E48.voices[index].busy = linked;
            if (linked) {
                D_00348E48.voices[prev].next = index;
            }
            for (i = 0; i < 20; i++) {
                D_00348E48.voices[index].data[i] = data[i];
            }
            if (!linked) {
                D_00348E48.counts[slot]++;
            }
            D_00348E48.voices[index].active = 1;
            D_00348E48.a[slot] = index;
            if (!linked) {
                D_00348E48.b[slot] = index;
            }
            ok = 1;
        }
    }
    D_003488FC = 0;
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_AddEventV);
#ifdef SKIP_ASM
// 76.4%, see doc/problematic_functions.md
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

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ChooseEventSearch);
#ifdef SKIP_ASM
// The best waiting event of a slot (highest level, then newest), only from the follow list when one is given.
int iSPCH_ChooseEventSearch(UnkIdList* follow, int slot)
{
    unsigned int now;
    int i;
    unsigned int bestAge = 0xFFFFFFFF;
    int bestLevel;
    int best;
    unsigned int bestSub;

    best = -1;
    bestLevel = 0;
    bestSub = 0;

    now = func_002BEBB0() + D_00349518;
    for (i = 0; i < 16; i++) {
        if (D_00348E48.voices[i].active != 0 && D_00348E48.voices[i].slot == slot && D_00348E48.voices[i].busy == 0) {
            UnkEventRec* rec = D_00348E48.voices[i].sound;
            int timedOut = 0;
            int locked = 0;
            int listed = 1;
            unsigned int age;

            if (follow != 0) {
                listed = iSPCH_EventInFollowGroup(rec->id, follow);
            }
            age = now - D_00348E48.voices[i].age;
            if (rec->timeout != 0 && rec->timeout < age) {
                timedOut = 1;
            }
            if (D_003494F8[slot] == 1 && (rec->flags & 1)) {
                // Whether the event's level is below the one its bank sets.
                EventKey key;
                EventDat* entry;
                int below = 0;

                key = *reinterpret_cast<EventKey*>(D_00348E48.voices[i].data);
                if (iSPCH_FindEventDatInfo(&key, &entry)) {
                    if (rec->level < entry->bank->level) {
                        below = 1;
                    }
                }
                locked = below;
            }
            if (timedOut) {
                iSPCH_ClearEvent(i);
            } else if (listed && !locked) {
                if (bestLevel < rec->level) {
                    best = i;
                    bestAge = age;
                    bestLevel = rec->level;
                    bestSub = D_00348E48.voices[best].sub;
                } else if (rec->level == bestLevel) {
                    if (age < bestAge || (age == bestAge && bestSub < D_00348E48.voices[i].sub)) {
                        best = i;
                        bestAge = age;
                        bestSub = D_00348E48.voices[best].sub;
                    }
                }
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ChooseEvent);
#ifdef SKIP_ASM
int iSPCH_ChooseEvent(int slot)
{
    UnkIdList follow;
    int listed = 0;
    int event;

    func_002BBD68(reinterpret_cast<EventDat*>(&follow));
    if (D_003494B0[slot].id != 0xFFFF) {
        UnkEventRec* rec =
            reinterpret_cast<UnkEventRec*>(func_002BB6B0(reinterpret_cast<EventKey*>(&D_003494B0[slot])));

        if (rec != 0) {
            int found = 0;

            if ((rec->flags >> 4) & 1) {
                unsigned char* p = reinterpret_cast<unsigned char*>(rec) + (((rec->count * 2 + 3) & 0xFFFFFFFC) + 0xC);
                p += (rec->extra * 3 + 3) & ~3;

                found = 1;
                if ((rec->flags >> 3) & 1) {
                    p += (rec->count * 2 + 7) & 0xFFFFFFFC;
                }
                follow.count = p[0];
                follow.ids = reinterpret_cast<unsigned short*>(p + 2);
            }
            listed = found;
        }
    }
    if (listed) {
        event = iSPCH_ChooseEventSearch(&follow, slot);
    } else {
        event = iSPCH_ChooseEventSearch(0, slot);
    }
    if (listed && event < 0) {
        event = iSPCH_ChooseEventSearch(0, slot);
    }
    return event;
}
#endif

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

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearOldEvents);
#ifdef SKIP_ASM
// Drops the events of a slot that are older than the given one, unless they ask to be kept.
void iSPCH_ClearOldEvents(int index)
{
    unsigned int age;
    unsigned int slot;
    unsigned int sub;
    int i;

    age = D_00348E48.voices[index].age;
    slot = D_00348E48.voices[index].slot;
    sub = D_00348E48.voices[index].sub;
    D_00348E48.stolen = 0;
    for (i = 0; i < 16; i++) {
        if (i == index) {
            continue;
        }
        if (!D_00348E48.voices[i].active || D_00348E48.voices[i].slot != slot || D_00348E48.voices[i].busy != 0) {
            continue;
        }
        unsigned int otherAge = D_00348E48.voices[i].age;
        unsigned int otherSub = D_00348E48.voices[i].sub;
        if (otherAge < age || (otherAge == age && otherSub < sub)) {
            if (((D_00348E48.voices[i].sound->flags >> 2) & 1) == 0) {
                iSPCH_ClearEvent(i);
            }
        } else if (D_00348E48.voices[i].sound->priority == 100) {
            if (D_00348E48.voices[i].slot == slot) {
                D_00348E48.stolen = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC490);
#ifdef SKIP_ASM
int func_002BC490(int a)
{
    int result = 1;

    if (D_00348DE0.eventRule != 0) {
        result = D_00348DE0.eventRule(a);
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
#ifdef SKIP_ASM
// 90.4%, see doc/problematic_functions.md
int func_002BC5E0(int slot)
{
    int result = 0;
    int done = 0;

    if (D_00348E48.counts[slot] != 0) {
        int event;
        int next;

        do {
            EventKey key;

            event = iSPCH_ChooseEvent(slot);
            if (event < 0) {
                return result;
            }
            key = *reinterpret_cast<EventKey*>(D_00348E48.voices[event].data);
            if (func_002BC490(reinterpret_cast<int>(&key)) == 1) {
                done = 1;
            } else {
                iSPCH_ClearEvent(event);
            }
        } while (!done);
        iSPCH_ClearOldEvents(event);
        next = event;
        iSPCH_InitSentenceChoice();
        do {
            result = func_002BE140(next);
            next = D_00348E48.voices[next].next;
        } while (next != -1 && result != 0);
        iSPCH_ClearEvent(event);
    }
    return result;
}
#endif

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
