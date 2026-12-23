#include "common.h"
#include "main/gamedata.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0016B9A0.h"
#include "ui/overlayman_callees.h"

extern const tVenue D_0037EE18[10];
extern bool D_003353F0; // whether the prize of number 6 was given
extern bool D_003353F4; // the same for 7
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016B9A0__Fi);
#ifdef SKIP_ASM
tVenue func_0016B9A0(int index)
{
    if (index < 0 || index >= 8) {
        return kVenueNone;
    }
    return D_003352F0[index].Course;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016B9C8__Fi);
#ifdef SKIP_ASM
tVenue func_0016B9C8(int index)
{
    if (index < 0 || index >= 8) {
        return kVenueNone;
    }
    return D_00335370[index].Course;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016B9F0__Fi);
#ifdef SKIP_ASM
tVenue func_0016B9F0(int index)
{
    if (index < 0 || index >= 10) {
        return kVenueNone;
    }
    return D_0037EE18[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BA18__FiPi);
#ifdef SKIP_ASM
tCourseOrder* func_0016BA18(int course, int* index)
{
    for (*index = 0; *index < 8; (*index)++) {
        if (D_003352F0[*index].Course == course) {
            return &D_003352F0[*index];
        }
    }
    return &D_003352F0[7];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BA60__FiPi);
#ifdef SKIP_ASM
tCourseOrder* func_0016BA60(int course, int* index)
{
    for (*index = 0; *index < 8; (*index)++) {
        if (D_00335370[*index].Course == course) {
            return &D_00335370[*index];
        }
    }
    return &D_00335370[7];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BAA8__Fii);
#ifdef SKIP_ASM
int func_0016BAA8(int score, int course)
{
    if (course == 6) {
        if (score >= 800000) {
            return 0;
        }
        if (score >= 500000) {
            return 1;
        }
        if (score >= 250000) {
            return 2;
        }
        return 3;
    }
    int index;
    tCourseOrder* order = func_0016BA60(course, &index);
    for (int i = 0; i < 3; i++) {
        if (score >= order->Values[i]) {
            return i;
        }
    }
    return 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BB58__Fi);
#ifdef SKIP_ASM
int func_0016BB58(int value)
{
    int medal = 3;
    if (value <= 2) {
        medal = value;
    }
    return medal;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", __14tAIUnknown320C);
#ifdef SKIP_ASM
tAIUnknown320C::tAIUnknown320C()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", _$_14tAIUnknown320C);
#ifdef SKIP_ASM
tAIUnknown320C::~tAIUnknown320C()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BBA0__14tAIUnknown320CP19tAIUnknownTableSlot);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016BBA0(tAIUnknownTableSlot* slot)
{
    Slot = slot;
    Unknown14 = RIVAL_RACE_FIRST;
    Options = D_0032B390.getOptions();
    Roster = &D_0032B390.Roster;
    Results = &D_0032B390.Unknown3264;
    Unknown18 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BBD0__14tAIUnknown320C);
#ifdef SKIP_ASM
// Whether the course is the last one of its kind of race.
bool tAIUnknown320C::func_0016BBD0()
{
    int index;
    if (Roster->Unknown320 == 4) {
        func_0016BA18(Roster->Unknown31C, &index);
        return index == 7;
    }
    if (Roster->Unknown320 == 5) {
        func_0016BA60(Roster->Unknown31C, &index);
        return index == 7;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BC30__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016BC30()
{
    return D_003353F4;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BC40__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016BC40()
{
    return D_003353F0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BC50__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016BC50()
{
    for (int i = 0; i < 12; i++) {
        Values[i] = -1;
    }
    Unknown18 = 0.0f;
    if (Roster->Unknown320 == 4) {
        func_0016D300();
    } else {
        func_0016D230();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BCA0__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016BCA0()
{
    Unknown14 = RIVAL_RACE_FIRST;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BCA8__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::func_0016BCA8()
{
    Unknown14 = RIVAL_RACE_FIRST;
}
#endif

// The venue of each index.
extern const tVenue D_0037EE18[10] = {
    kVenueGaribaldi, kVenueSnowdream, kVenueElysiumAlps, kVenueMesablanca, kVenueMerquryCity,
    kVenueTokyoMegaplex, kVenueAlohaIceJam, kVenueAlaska, kVenueUntracked, kVenuePipedream,
};

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "_Unknown/tu_0016B9A0.h"

tCourseOrder D_003352F0[8] = {
    { (tVenue)0, { 1, 2, 3 } },
    { (tVenue)1, { 1, 2, 3 } },
    { (tVenue)2, { 1, 2, 3 } },
    { (tVenue)3, { 1, 2, 3 } },
    { (tVenue)4, { 1, 2, 3 } },
    { (tVenue)8, { 1, 2, 3 } },
    { (tVenue)5, { 1, 2, 3 } },
    { (tVenue)11, { 1, 2, 3 } },
};
tCourseOrder D_00335370[8] = {
    { (tVenue)0, { 55000, 40000, 25000 } },
    { (tVenue)1, { 95000, 65000, 35000 } },
    { (tVenue)2, { 225000, 150000, 75000 } },
    { (tVenue)3, { 225000, 150000, 75000 } },
    { (tVenue)4, { 275000, 175000, 125000 } },
    { (tVenue)8, { 350000, 225000, 100000 } },
    { (tVenue)5, { 175000, 115000, 75000 } },
    { (tVenue)11, { 500000, 300000, 150000 } },
};
