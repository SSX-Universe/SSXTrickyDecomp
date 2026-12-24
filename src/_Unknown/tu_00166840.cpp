#include "common.h"
#ifdef SKIP_ASM
#include "main/game.h"
#include "ai/boarder.h"
#include "main/gamedata.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "replay/replay.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00166840", freeReplayFile__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::freeReplayFile()
{
    REAL__MEM_free(Unknown36FC);
    Unknown36FC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", useReplayRoster__15tAIUnknownTable);
#ifdef SKIP_ASM
// Descriptive name: memcpy on top of MEM_copy. Retail calls MEM_copy and returns; without the copy's own result our compiler
// ends the function with a jump to it.
inline void* copyMemory(void* dest, const void* source, unsigned int size)
{
    MEM_copy(dest, source, size);
    return dest;
}

void tAIUnknownTable::useReplayRoster()
{
    Unknown3710 = 1;
    copyMemory(&Roster, Unknown36FC, sizeof(Roster));
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", loadReplay__15tAIUnknownTable);
#ifdef SKIP_ASM
// Loads the replay that was read after the roster at 0x36FC, and frees both.
void tAIUnknownTable::loadReplay()
{
    if (Unknown36FC) {
        char* data = static_cast<char*>(Unknown36FC) + sizeof(Roster);
        cAppMan::TheAppMan->Unknown730->Unknown40->load(&data);
        freeReplayFile();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", init__20tAIUnknownCoursePartibi);
#ifdef SKIP_ASM
void tAIUnknownCoursePart::init(int a, bool b, int count)
{
    Unknown68 = a;
    Unknown6C = b;
    Count = count;
    for (int i = 0; i < 5; i++) {
        tAIUnknownCourseEntry* entry = &Entries[i];
        entry->Unknown00[0] = 0;
        entry->Unknown10 = 0;
        entry->Unknown0C = BXrand() % 12;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", insertRecord__FP20tAIUnknownCoursePartiPC21tAIUnknownCourseEntry);
#ifdef SKIP_ASM
// Puts an entry in its place by its value; returns where, or 0 if it isn't good enough.
// Descriptive name: puts an entry in its place in a table of bests.
tAIUnknownCourseEntry* insertRecord(tAIUnknownCoursePart* part, int value, const tAIUnknownCourseEntry* entry)
{
    for (int i = 0; i < part->Count; i++) {
        tAIUnknownCourseEntry* place = &part->Entries[i];
        if (part->Unknown68 ? place->Unknown10 < value : value < place->Unknown10) {
            for (int j = part->Count - 2; j >= i; j--) {
                part->Entries[j + 1] = part->Entries[j];
            }
            *place = *entry;
            place->Unknown10 = value;
            return place;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", setupStatPoints__15tAIUnknownTable);
#ifdef SKIP_ASM
// The points of the pads' riders, their stats and what these can be raised to.
void tAIUnknownTable::setupStatPoints()
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            tAIUnknownSlotExtra* extra = Slots[i].Unknown18;
            PointScale[i] = extra->ScaledPoints;
            AvailablePoints[i] = static_cast<int>(PointScale[i] * 0.4f + 0.5f);
            Unknown3840[i] = AvailablePoints[i];
            if (gCheatMaxAttrib) {
                AvailablePoints[i] = 0;
                Unknown3840[i] = 0;
            }
            int total = 0;
            for (int j = 0; j < 4; j++) {
                MinStats[i][j] = extra->Stats[j];
                CurrentStats[i][j] = MinStats[i][j];
                MaxStats[i][j] = static_cast<int>(gRiderRecords[Slots[i].Unknown14->Unknown00].StatScale[j] * 0.4f + 0.5f);
                if (gCheatMaxAttrib) {
                    CurrentStats[i][j] = MaxStats[i][j];
                    MinStats[i][j] = MaxStats[i][j];
                }
                total += MaxStats[i][j] - CurrentStats[i][j];
            }
            if (total < Unknown3840[i]) {
                Unknown3840[i] = total;
                AvailablePoints[i] = total;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", func_00166C70__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00166C70()
{
    for (int i = 0; i < 13; i++) {
        Options.Unknown00F8[i].Unknown14 = i;
        Options.Unknown00F8[i].Unknown18 = 0;
        Options.Unknown00F8[i].Unknown1C = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", updateRiderRecords__15tAIUnknownTableiG14tAIUnknown3294i);
#ifdef SKIP_ASM
// Keeps a rider's bests, and the course each was made on.
void tAIUnknownTable::updateRiderRecords(int rider, tAIUnknown3294 results, int course)
{
    if (Options.Unknown00F8[rider].Unknown60.Unknown00[0].Value < results.Unknown48) {
        Options.Unknown00F8[rider].Unknown60.Unknown00[0].Value = results.Unknown48;
        Options.Unknown00F8[rider].Unknown60.Unknown00[0].Track = static_cast<tCourseId>(course);
    }
    if (Options.Unknown00F8[rider].Unknown60.Unknown00[1].Value < results.Unknown1C) {
        Options.Unknown00F8[rider].Unknown60.Unknown00[1].Value = results.Unknown1C;
        Options.Unknown00F8[rider].Unknown60.Unknown00[1].Track = static_cast<tCourseId>(course);
    }
    if (Options.Unknown00F8[rider].Unknown60.Unknown00[2].Value < results.Unknown10) {
        Options.Unknown00F8[rider].Unknown60.Unknown00[2].Value = results.Unknown10;
        Options.Unknown00F8[rider].Unknown60.Unknown00[2].Track = static_cast<tCourseId>(course);
    }
    if (Options.Unknown00F8[rider].Unknown60.Unknown00[3].Value < results.Unknown14) {
        Options.Unknown00F8[rider].Unknown60.Unknown00[3].Value = results.Unknown14;
        Options.Unknown00F8[rider].Unknown60.Unknown00[3].Track = static_cast<tCourseId>(course);
    }
    if (Options.Unknown00F8[rider].Unknown60.Unknown20[0].Value < results.Unknown5C) {
        Options.Unknown00F8[rider].Unknown60.Unknown20[0].Value = results.Unknown5C;
        Options.Unknown00F8[rider].Unknown60.Unknown20[0].Track = static_cast<tCourseId>(course);
    }
    if (Options.Unknown00F8[rider].Unknown60.Unknown20[1].Value < results.Unknown60) {
        Options.Unknown00F8[rider].Unknown60.Unknown20[1].Value = results.Unknown60;
        Options.Unknown00F8[rider].Unknown60.Unknown20[1].Track = static_cast<tCourseId>(course);
    }
    if (Options.Unknown00F8[rider].Unknown60.Unknown20[2].Value < results.Unknown64) {
        Options.Unknown00F8[rider].Unknown60.Unknown20[2].Value = results.Unknown64;
        Options.Unknown00F8[rider].Unknown60.Unknown20[2].Track = static_cast<tCourseId>(course);
    }
    for (int i = 0; i < 6; i++) {
        if (results.Unknown84[i] > Options.Unknown00F8[rider].Unknown60.Unknown6C[i].Value) {
            Options.Unknown00F8[rider].Unknown60.Unknown6C[i].Value = results.Unknown84[i];
            Options.Unknown00F8[rider].Unknown60.Unknown6C[i].Track = static_cast<tCourseId>(course);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", func_00166FA0__15tAIUnknownTableiii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00166FA0(int id, int course, int value)
{
    if (value < Options.Unknown00F8[id].UnknownFC[course] || Options.Unknown00F8[id].UnknownFC[course] == -1) {
        Options.Unknown00F8[id].UnknownFC[course] = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", func_00166FE0__15tAIUnknownTableiii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00166FE0(int id, int course, int value)
{
    if (Options.Unknown00F8[id].Unknown130[course] < value) {
        Options.Unknown00F8[id].Unknown130[course] = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", func_00167010__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00167010(int id, int index)
{
    Options.Unknown00F8[id].Unknown60.Unknown38[index]++;
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", func_00167038__15tAIUnknownTablei);
#ifdef SKIP_ASM
bool tAIUnknownTable::func_00167038(int id)
{
    return func_00164DC0(id) == 6;
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", setSinglePad__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::setSinglePad(int pad)
{
    int i;
    for (i = 0; i < 4; i++) {
        D_0032B390.clearSlot(i);
    }
    D_0032B390.setupSlot(0, pad, 0);
    for (i = 0; i < D_0032B390.getRoster()->Count; i++) {
        if (D_0032B390.getRoster()->Entries[i].Unknown65 == pad) {
            break;
        }
    }
    if (i >= D_0032B390.getRoster()->Count) {
        int pads[2];
        pads[0] = pad;
        pads[1] = 0;
        if (pad == 0) {
            pads[1] = 1;
        }
        int next = 0;
        for (i = 0; i < D_0032B390.getRoster()->Count; i++) {
            if (D_0032B390.getRoster()->Entries[i].Unknown65 != -1) {
                D_0032B390.getRoster()->Entries[i].Unknown65 = pads[next++];
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00166840", _GLOBAL_$D$freeReplayFile__15tAIUnknownTable);

INCLUDE_ASM("_Unknown/tu_00166840", _GLOBAL_$I$freeReplayFile__15tAIUnknownTable);
#ifdef SKIP_ASM
tAIUnknownTable D_0032B390; // its constructor and the colours make the initialiser
tAIUnknown32ECA0 gBeatenRecords[5] = { { 0 } };
#endif
