// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "main/memcard.h"
#include "ai/aiworld.h"
#include "object/railmannode.h"
#include "camera/camera.h"
#include "sound/soundsys.h"
#include "main/game.h"
#endif
#include "camera/bxcamera.h"
#include "math/eamath.h"
#include "intersect/aifwddiff.h"
#include "object/objunknown346488.h"

// Descriptive name.
static inline int getMin(const int& a, const int& b)
{
    return a < b ? a : b;
}

// Descriptive name.
static inline int getMax(const int& a, const int& b)
{
    return a < b ? b : a;
}

// Descriptive name.
static inline int clamp(int value, int low, int high)
{
    return value < low ? low : (high < value ? high : value);
}

// Descriptive name: the object with an id of the table, 0 for the id 0xFFFF.
static inline void* getObject(const cCourseRefMan& man, int id)
{
    if (id == 0xFFFF) {
        return 0;
    }
    return man.Table->TGroups[id].Group;
}

// Descriptive name: the number of the grid cell at a column and row, both kept inside the grid.
static inline int getCell(const cCourseRefMan& man, int x, int y)
{
    x = clamp(x, 0, man.Table->TGroupWidth - 1);
    y = clamp(y, 0, man.Table->TGroupHeigth - 1);
    return y * man.Table->TGroupWidth + x;
}

INCLUDE_ASM("ai/aiworld", func_00115DB8__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00115DB8(cAIWorld* world)
{
    world->clear();
}
#endif

INCLUDE_ASM("ai/aiworld", resetWorld__FP8cAIWorld);
#ifdef SKIP_ASM
void resetWorld(cAIWorld* world)
{
    world->clear();
    resetObjects(world);
}
#endif

INCLUDE_ASM("ai/aiworld", func_00115DE8__FP8cAIWorld);
#ifdef SKIP_ASM
void func_00115DE8(cAIWorld* world)
{
    world->clear();
}
#endif

INCLUDE_ASM("ai/aiworld", clear__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::clear()
{
    tAIWorldEntry* entry = Entries;
    int* slot = Slots;
    for (int i = 0; i < 0x6C; i++) {
        entry->Object = 0;
        entry->Count = 0;
        entry->Flag = 0;
        *slot = -1;
        entry++;
        slot++;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", update__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::update()
{
    gCourseData.FwdDiffCache.ageHits();
    int i;
    for (i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
        cAppMan::TheAppMan->Game->AI->Boarders[i]->updateGridCell();
    }
    int count = cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated;
    int useCamera = 0;
    for (i = 0; i < count; i++) {
        if (cAppMan::TheAppMan->Game->AI->Boarders[i]->PrevGridCell !=
            cAppMan::TheAppMan->Game->AI->Boarders[i]->GridCell) {
            break;
        }
        if (cAppMan::TheAppMan->Game->AI->CurrentAIState < AIS_StartRace) {
            useCamera = 1;
            break;
        }
    }
    if (i < count) {
        ageEntries();
        for (i = 0; i < count; i++) {
            requestCellsAround(cAppMan::TheAppMan->Game->AI->Boarders[i]->Position);
        }
        if (useCamera) {
            requestCellsAround(t4Vector(cAppMan::TheAppMan->Game->Views[0].Camera->getSharedShot()->Position,
                1.0f));
        }
        func_001162F8();
    }
}
#endif

INCLUDE_ASM("ai/aiworld", resetObjects__FP8cAIWorld);
#ifdef SKIP_ASM
void resetObjects(cAIWorld* world)
{
    int i = 0;
    if (i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated) {
        do {
            cAppMan::TheAppMan->Game->AI->Boarders[i]->PrevGridCell = -1;
            i++;
        } while (i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated);
    }
    int count = gCourseData.Resolver.RefMan.Header->NumInstances;
    for (int j = 0; j < count; j++) {
        tInstanceRecord* item = gCourseData.Resolver.RefMan.getInstance(j);
        int flags = item->m_iFlags & 0xFFFF0000;
        flags |= flags >> 16;
        item->m_iFlags = flags | 2;
        if (item->m_pActiveNode) {
            delete item->m_pActiveNode;
            item->m_pActiveNode = 0;
        }
    }
    cUVScrollNode::clearUVScrollModels();
}
#endif

INCLUDE_ASM("ai/aiworld", requestCellsAround__8cAIWorldRC6t4vect);
#ifdef SKIP_ASM
void cAIWorld::requestCellsAround(const t4vect& position)
{
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            request(getCell(gCourseData.Resolver.RefMan, i, j));
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", ageEntries__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::ageEntries()
{
    for (int i = 0; i < 0x6C; i++) {
        if (Entries[i].Object) {
            Entries[i].Count--;
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", func_001162F8__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::func_001162F8()
{
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        void* object = e->Object;
        n--;
        if (object) {
            if (e->Flag) {
                activateGroup(&gCourseData.Resolver.RefMan, object);
                e->Flag = 0;
            } else if (e->Count <= 0) {
                deactivateGroup(&gCourseData.Resolver.RefMan, object);
                e->Object = 0;
                *slot = -1;
            }
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", dropAll__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::dropAll()
{
    tAIWorldEntry* e = Entries;
    int* slot = Slots;
    int n = 0x6B;
    do {
        void* object = e->Object;
        n--;
        if (object) {
            deactivateGroup(&gCourseData.Resolver.RefMan, object);
            e->Object = 0;
            *slot = -1;
        }
        e++;
        slot++;
    } while (n >= 0);
}
#endif

INCLUDE_ASM("ai/aiworld", request__8cAIWorldi);
#ifdef SKIP_ASM
void cAIWorld::request(int id)
{
    void* object = getObject(gCourseData.Resolver.RefMan, id);
    if (object) {
        tAIWorldEntry* freeEntry = 0;
        int* freeSlot = 0;
        tAIWorldEntry* entry = Entries;
        int* slot = Slots;
        for (int i = 0; i < 0x6C; i++) {
            if (entry->Object == object) {
                entry->Count = 1;
                return;
            }
            if (!freeEntry && !entry->Object) {
                freeEntry = entry;
                freeSlot = slot;
            }
            entry++;
            slot++;
        }
        *freeSlot = id;
        freeEntry->Object = object;
        freeEntry->Count = 1;
        freeEntry->Flag = 1;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", writeToReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Slots), 0x1B0);
}
#endif

INCLUDE_ASM("ai/aiworld", readFromReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::readFromReplayFrame(cBxReplayFrame* data)
{
    dropAll();
    resetObjects(this);
    data->read(reinterpret_cast<char*>(Slots), sizeof(Slots));
    int* slot = Slots;
    tAIWorldEntry* entry = Entries;
    for (int i = 0; i < 0x6C; i++, entry++) {
        int id = *slot++;
        if (id != -1) {
            cCourseRefMan& man = gCourseData.Resolver.RefMan;
            void* object = getObject(man, id);
            entry->Object = object;
            entry->Count = 1;
            markGroupActive(&man, object);
            entry->Flag = 0;
        } else {
            entry->Object = 0;
            entry->Count = 0;
            entry->Flag = 0;
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", _GLOBAL_$I$func_00115DB8__FP8cAIWorld);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("ai/aiworld", restartWorld__8cAIWorld);

// The destructor and the constructor are inline in ai/aiworld.h.
INCLUDE_ASM("ai/aiworld", _$_8cAIWorld);

INCLUDE_ASM("ai/aiworld", __8cAIWorldi);

INCLUDE_RODATA("ai/aiworld", D_00365788);

INCLUDE_RODATA("ai/aiworld", D_00365798);

INCLUDE_ASM("ai/aiworld", __tf8cAIWorld);
