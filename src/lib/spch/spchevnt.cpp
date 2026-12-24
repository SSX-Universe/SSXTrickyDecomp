#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"
#include <stdarg.h>

extern int gAddEventStatus;
extern int gSPCHPlayStatus;
extern unsigned int gLastTick;
extern unsigned short gLastSubTick;

struct UnkIdList {
    int count;
    unsigned short* ids;
};

// Descriptive name: The speech parameter whose mask was noted.
extern int gSpchNotedParm;
// Descriptive name: The mask of the noted speech parameter.
extern int gSpchNotedMask;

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
    EventDat* entry = gEventDats;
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

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_FindEvent);
#ifdef SKIP_ASM
unsigned short* iSPCH_FindEvent(EventKey* key)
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

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_GetDatID);
#ifdef SKIP_ASM
int iSPCH_GetDatID(EventKey* key, int* out)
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
void iSPCH_InitEventDat(void)
{
    EventDat* entry = gEventDats;
    for (int i = 7; i >= 0; i--) {
        entry->bank = 0;
        entry->value = 0;
        entry++;
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_GetFilterLength);
#ifdef SKIP_ASM
int iSPCH_GetFilterLength(EventKey* key)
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
        gVoxEvents.counts[i] = 0;
        gVoxEvents.a[i] = -1;
        gVoxEvents.b[i] = -1;
    }
    gVoxEvents.stolen = 0;
    for (i = 0; i < 16; i++) {
        gVoxEvents.voices[i].active = 0;
        gVoxEvents.voices[i].sub = 0;
        gVoxEvents.voices[i].age = 0;
        gVoxEvents.voices[i].sound = 0;
        gVoxEvents.voices[i].slot = 0xFF;
        for (j = 19; j >= 0; j--) {
            gVoxEvents.voices[i].data[j] = 0;
        }
    }
    gLastTick = 0;
    gLastSubTick = 0;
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
        if (gVoxEvents.voices[i].active == 0) {
            result = i;
            return result;
        }
    }
    if (flag) {
        skip = gVoxEvents.b[slot];
    }
    now = SPCHEXT_gettick();
    for (i = 0; i < 16; i++) {
        if (gVoxEvents.voices[i].busy == 0) {
            unsigned int t = gVoxEvents.voices[i].sound->timeout;
            if (t != 0 && t < now - gVoxEvents.voices[i].age && skip != i) {
                iSPCH_ClearEvent(i);
                result = i;
                return result;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        if (gVoxEvents.voices[i].busy == 0) {
            unsigned int vs;
            unsigned int lv = gVoxEvents.voices[i].sound->level;
            vs = gVoxEvents.voices[i].slot;
            if (!(level < lv) && vs == slot && i != skip) {
                gVoxEvents.voices[i].active = 0;
                result = i;
                gVoxEvents.counts[vs]--;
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
    int ok = (unsigned int)gVoxEvents.a[index] < 16;

    if ((unsigned int)gVoxEvents.b[index] >= 16) {
        ok = 0;
    }
    return ok;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_AddEvent);
#ifdef SKIP_ASM
// 94.8%, see doc/problematic_functions.md
int iSPCH_AddEvent(int* data)
{
    EventKey key;
    int slot;
    int ok = 0;
    int prev = -1;
    int last = -1;

    if (gAddEventStatus == 0) {
        UnkEventRec* rec;

        gAddEventStatus = 1;
        key = *reinterpret_cast<EventKey*>(data);
        rec = reinterpret_cast<UnkEventRec*>(iSPCH_FindEvent(&key));
        if (rec != 0 && func_002BB700(&key, &slot)) {
            int linked = (rec->flags >> 5) & 1;
            int level;
            int index;
            unsigned int now;
            int i;

            if (linked) {
                if (!iSPCH_CheckLastEventIndex(slot)) {
                    gAddEventStatus = 0;
                    return ok;
                }
                last = gVoxEvents.b[slot];
                prev = gVoxEvents.a[slot];
                level = gVoxEvents.voices[last].sound->level;
            } else {
                if (rec->priority < iSPCH_Rand(100, -1)) {
                    gAddEventStatus = 0;
                    return ok;
                }
                level = rec->level;
            }
            index = iSPCH_FindEventSlot(level, slot, linked);
            if (index < 0) {
                if (linked) {
                    iSPCH_ClearEvent(last);
                }
                gAddEventStatus = 0;
                return ok;
            }
            now = SPCHEXT_gettick();
            if (now == gLastTick) {
                gLastSubTick++;
            } else {
                gLastSubTick = 0;
            }
            gLastTick = now;
            gVoxEvents.voices[index].sound = rec;
            gVoxEvents.voices[index].slot = slot;
            gVoxEvents.voices[index].sub = gLastSubTick;
            gVoxEvents.voices[index].age = now;
            gVoxEvents.voices[index].next = -1;
            gVoxEvents.voices[index].busy = linked;
            if (linked) {
                gVoxEvents.voices[prev].next = index;
            }
            for (i = 0; i < 20; i++) {
                gVoxEvents.voices[index].data[i] = data[i];
            }
            if (!linked) {
                gVoxEvents.counts[slot]++;
            }
            gVoxEvents.voices[index].active = 1;
            gVoxEvents.a[slot] = index;
            if (!linked) {
                gVoxEvents.b[slot] = index;
            }
            ok = 1;
        }
    }
    gAddEventStatus = 0;
    return ok;
}
#endif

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
    iSPCH_AddEvent(args);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_InitFollowData);
#ifdef SKIP_ASM
void iSPCH_InitFollowData(UnkIdList* list)
{
    list->count = 0;
    list->ids = 0;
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

    now = SPCHEXT_gettick() + gPreLoadTicks;
    for (i = 0; i < 16; i++) {
        if (gVoxEvents.voices[i].active != 0 && gVoxEvents.voices[i].slot == slot && gVoxEvents.voices[i].busy == 0) {
            UnkEventRec* rec = gVoxEvents.voices[i].sound;
            int timedOut = 0;
            int locked = 0;
            int listed = 1;
            unsigned int age;

            if (follow != 0) {
                listed = iSPCH_EventInFollowGroup(rec->id, follow);
            }
            age = now - gVoxEvents.voices[i].age;
            if (rec->timeout != 0 && rec->timeout < age) {
                timedOut = 1;
            }
            if (gFilterSetting[slot] == 1 && (rec->flags & 1)) {
                // Whether the event's level is below the one its bank sets.
                EventKey key;
                EventDat* entry;
                int below = 0;

                key = *reinterpret_cast<EventKey*>(gVoxEvents.voices[i].data);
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
                    bestSub = gVoxEvents.voices[best].sub;
                } else if (rec->level == bestLevel) {
                    if (age < bestAge || (age == bestAge && bestSub < gVoxEvents.voices[i].sub)) {
                        best = i;
                        bestAge = age;
                        bestSub = gVoxEvents.voices[best].sub;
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

    iSPCH_InitFollowData(&follow);
    if (gVoxInGame[slot].id != 0xFFFF) {
        UnkEventRec* rec =
            reinterpret_cast<UnkEventRec*>(iSPCH_FindEvent(reinterpret_cast<EventKey*>(&gVoxInGame[slot])));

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

INCLUDE_ASM("lib/spch/spchevnt", SPCH_ClearEventQueue);
#ifdef SKIP_ASM
void SPCH_ClearEventQueue(void)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (gVoxEvents.voices[i].active) {
            gVoxEvents.voices[i].active = 0;
            gVoxEvents.counts[gVoxEvents.voices[i].slot]--;
        }
    }
    for (i = 0; i < 8; i++) {
        if (gVoxEvents.counts[i]) {
            gVoxEvents.counts[i] = 0;
        }
    }
    iSPCH_InitInGame();
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_GetEventCount);
#ifdef SKIP_ASM
int SPCH_GetEventCount(int index)
{
    return gVoxEvents.counts[index];
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_ClearEvent);
#ifdef SKIP_ASM
void iSPCH_ClearEvent(unsigned int index)
{
    int slot;
    int next = -1;

    if (index < 16) {
        if (gVoxEvents.voices[index].busy == 0) {
            slot = gVoxEvents.voices[index].slot;
            gVoxEvents.voices[index].active = 0;
            if (index == gVoxEvents.b[slot]) {
                gVoxEvents.b[slot] = -1;
            }
            if (index == gVoxEvents.a[slot]) {
                gVoxEvents.a[slot] = -1;
            }
            next = gVoxEvents.voices[index].next;
            while (next != -1) {
                if ((unsigned int)next >= 16) {
                    break;
                }
                if (gVoxEvents.voices[next].busy != 0 && gVoxEvents.voices[next].active != 0) {
                    if (next == gVoxEvents.a[slot]) {
                        gVoxEvents.a[slot] = -1;
                    }
                    gVoxEvents.voices[next].active = 0;
                    next = gVoxEvents.voices[next].next;
                } else {
                    next = -1;
                }
            }
            if (gVoxEvents.voices[index].busy == 0) {
                gVoxEvents.counts[slot]--;
            }
            if (gVoxEvents.counts[slot] < 0) {
                gVoxEvents.counts[slot] = 0;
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

    age = gVoxEvents.voices[index].age;
    slot = gVoxEvents.voices[index].slot;
    sub = gVoxEvents.voices[index].sub;
    gVoxEvents.stolen = 0;
    for (i = 0; i < 16; i++) {
        if (i == index) {
            continue;
        }
        if (!gVoxEvents.voices[i].active || gVoxEvents.voices[i].slot != slot || gVoxEvents.voices[i].busy != 0) {
            continue;
        }
        unsigned int otherAge = gVoxEvents.voices[i].age;
        unsigned int otherSub = gVoxEvents.voices[i].sub;
        if (otherAge < age || (otherAge == age && otherSub < sub)) {
            if (((gVoxEvents.voices[i].sound->flags >> 2) & 1) == 0) {
                iSPCH_ClearEvent(i);
            }
        } else if (gVoxEvents.voices[i].sound->priority == 100) {
            if (gVoxEvents.voices[i].slot == slot) {
                gVoxEvents.stolen = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", iSPCH_Callback_EventRule);
#ifdef SKIP_ASM
int iSPCH_Callback_EventRule(int a)
{
    int result = 1;

    if (gCallbacks.eventRule != 0) {
        result = gCallbacks.eventRule(a);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_PlayLastEvent);
#ifdef SKIP_ASM
void SPCH_PlayLastEvent(int index)
{
    if (iSPCH_CheckLastEventIndex(index)) {
        int last = gVoxEvents.b[index];
        iSPCH_InitSentenceChoice();
        int chosen = iSPCH_ChooseSingleSentence(last);
        iSPCH_ClearEvent(last);
        if (chosen) {
            iSPCH_PlayChosen(index);
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_Play);
#ifdef SKIP_ASM
int SPCH_Play(int key)
{
    int result = 0;

    if (!gSPCHPlayStatus) {
        gSPCHPlayStatus = 1;
        if (iSPCH_OneChosen(key)) {
            result = iSPCH_PlayChosen(key);
        } else if (SPCH_Choose(key)) {
            result = iSPCH_PlayChosen(key);
        }
    }
    gSPCHPlayStatus = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_PlaySpeech);
#ifdef SKIP_ASM
void SPCH_PlaySpeech(void)
{
    SPCH_Play(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_Choose);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
int SPCH_Choose(int slot)
{
    int done = 0;
    int result = 0;

    if (gVoxEvents.counts[slot] != 0) {
        int event;
        int next;

        do {
            EventKey key;

            event = iSPCH_ChooseEvent(slot);
            if (event < 0) {
                return result;
            }
            key = *reinterpret_cast<EventKey*>(gVoxEvents.voices[event].data);
            if (iSPCH_Callback_EventRule(reinterpret_cast<int>(&key)) == 1) {
                done = 1;
            } else {
                iSPCH_ClearEvent(event);
            }
        } while (!done);
        iSPCH_ClearOldEvents(event);
        next = event;
        iSPCH_InitSentenceChoice();
        do {
            result = iSPCH_ChooseSingleSentence(next);
            next = gVoxEvents.voices[next].next;
        } while (next != -1 && result != 0);
        iSPCH_ClearEvent(event);
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_ChooseSpeech);
#ifdef SKIP_ASM
int SPCH_ChooseSpeech(void)
{
    return SPCH_Choose(0);
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_SetFilter);
#ifdef SKIP_ASM
void SPCH_SetFilter(int value, int index)
{
    gFilterSetting[index] = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", SPCH_GetEventDatInfo);
#ifdef SKIP_ASM
void SPCH_GetEventDatInfo(VoxDat* bank, int* a, int* b)
{
    *a = bank->b8;
    *b = bank->b9;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC750);
#ifdef SKIP_ASM
void func_002BC750(int key, int value)
{
    gSpchNotedParm = key;
    gSpchNotedMask = value;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC768);
#ifdef SKIP_ASM
int func_002BC768(int key)
{
    int result = 0;

    if (gSpchNotedParm == key) {
        result = gSpchNotedMask;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchevnt", func_002BC788);
#ifdef SKIP_ASM
void func_002BC788(void)
{
    gSpchNotedParm = -1;
    gSpchNotedMask = 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
int gAddEventStatus = 0; // iSPCH_AddEvent is running
int gSPCHPlayStatus = 0; // SPCH_Play is running
