#include "common.h"
#include "main/gamedata.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0016B9A0.h"

// Descriptive name: The venue of each index.
extern const tVenue kVenues[10];
extern bool gPrize6Given; // whether the prize of number 6 was given
extern bool gPrize7Given; // the same for 7
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", getRaceVenue__Fi);
#ifdef SKIP_ASM
tVenue getRaceVenue(int index)
{
    if (index < 0 || index >= 8) {
        return kVenueNone;
    }
    return kCourseOrder[index].Course;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", getShowoffVenue__Fi);
#ifdef SKIP_ASM
tVenue getShowoffVenue(int index)
{
    if (index < 0 || index >= 8) {
        return kVenueNone;
    }
    return kShowoffCourseOrder[index].Course;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", getVenue__Fi);
#ifdef SKIP_ASM
tVenue getVenue(int index)
{
    if (index < 0 || index >= 10) {
        return kVenueNone;
    }
    return kVenues[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", findRaceOrder__FiPi);
#ifdef SKIP_ASM
tCourseOrder* findRaceOrder(int course, int* index)
{
    for (*index = 0; *index < 8; (*index)++) {
        if (kCourseOrder[*index].Course == course) {
            return &kCourseOrder[*index];
        }
    }
    return &kCourseOrder[7];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", findShowoffOrder__FiPi);
#ifdef SKIP_ASM
tCourseOrder* findShowoffOrder(int course, int* index)
{
    for (*index = 0; *index < 8; (*index)++) {
        if (kShowoffCourseOrder[*index].Course == course) {
            return &kShowoffCourseOrder[*index];
        }
    }
    return &kShowoffCourseOrder[7];
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", getShowoffMedal__Fii);
#ifdef SKIP_ASM
int getShowoffMedal(int score, int course)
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
    tCourseOrder* order = findShowoffOrder(course, &index);
    for (int i = 0; i < 3; i++) {
        if (score >= order->Values[i]) {
            return i;
        }
    }
    return 3;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", getRaceMedal__Fi);
#ifdef SKIP_ASM
int getRaceMedal(int value)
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

INCLUDE_ASM("_Unknown/tu_0016B9A0", init__14tAIUnknown320CP11tPlayerSlot);
#ifdef SKIP_ASM
void tAIUnknown320C::init(tPlayerSlot* slot)
{
    Slot = slot;
    Unknown14 = RIVAL_RACE_FIRST;
    Options = gGameData.getOptions();
    Roster = &gGameData.Roster;
    Results = &gGameData.Unknown3264;
    Unknown18 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", isLastCourse__14tAIUnknown320C);
#ifdef SKIP_ASM
// Whether the course is the last one of its kind of race.
bool tAIUnknown320C::isLastCourse()
{
    int index;
    if (Roster->Mode == 4) {
        findRaceOrder(Roster->Course, &index);
        return index == 7;
    }
    if (Roster->Mode == 5) {
        findShowoffOrder(Roster->Course, &index);
        return index == 7;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BC30__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016BC30()
{
    return gPrize7Given;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", func_0016BC40__14tAIUnknown320C);
#ifdef SKIP_ASM
bool tAIUnknown320C::func_0016BC40()
{
    return gPrize6Given;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", setup__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::setup()
{
    for (int i = 0; i < 12; i++) {
        Values[i] = -1;
    }
    Unknown18 = 0.0f;
    if (Roster->Mode == 4) {
        setupRace();
    } else {
        setupShowoff();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0016B9A0", resetRivalRace__14tAIUnknown320C);
#ifdef SKIP_ASM
void tAIUnknown320C::resetRivalRace()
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
extern const tVenue kVenues[10] = {
    kVenueGaribaldi, kVenueSnowdream, kVenueElysiumAlps, kVenueMesablanca, kVenueMerquryCity,
    kVenueTokyoMegaplex, kVenueAlohaIceJam, kVenueAlaska, kVenueUntracked, kVenuePipedream,
};

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "_Unknown/tu_0016B9A0.h"

tCourseOrder kCourseOrder[8] = {
    { (tVenue)0, { 1, 2, 3 } },
    { (tVenue)1, { 1, 2, 3 } },
    { (tVenue)2, { 1, 2, 3 } },
    { (tVenue)3, { 1, 2, 3 } },
    { (tVenue)4, { 1, 2, 3 } },
    { (tVenue)8, { 1, 2, 3 } },
    { (tVenue)5, { 1, 2, 3 } },
    { (tVenue)11, { 1, 2, 3 } },
};
tCourseOrder kShowoffCourseOrder[8] = {
    { (tVenue)0, { 55000, 40000, 25000 } },
    { (tVenue)1, { 95000, 65000, 35000 } },
    { (tVenue)2, { 225000, 150000, 75000 } },
    { (tVenue)3, { 225000, 150000, 75000 } },
    { (tVenue)4, { 275000, 175000, 125000 } },
    { (tVenue)8, { 350000, 225000, 100000 } },
    { (tVenue)5, { 175000, 115000, 75000 } },
    { (tVenue)11, { 500000, 300000, 150000 } },
};
