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

// Descriptive names, in all of this file.
static inline int getMin(const int& a, const int& b)
{
    return a < b ? a : b;
}

static inline int getMax(const int& a, const int& b)
{
    return a < b ? b : a;
}

static inline int clamp(int value, int low, int high)
{
    return value < low ? low : (high < value ? high : value);
}

// The group with this number, 0 for the number 0xFFFF.
static inline tPS2TGroup* getGroup(const cCourseRefMan& man, int id)
{
    if (id == 0xFFFF) {
        return 0;
    }
    return man.Table->TGroups[id].Group;
}

// The number of the group at a column and row, both kept inside the grid.
static inline int getGroupId(const cCourseRefMan& man, int x, int y)
{
    x = clamp(x, 0, man.Table->TGroupWidth - 1);
    y = clamp(y, 0, man.Table->TGroupHeigth - 1);
    return y * man.Table->TGroupWidth + x;
}

INCLUDE_ASM("ai/aiworld", initWorld__FP8cAIWorld);
#ifdef SKIP_ASM
void initWorld(cAIWorld* world)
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

INCLUDE_ASM("ai/aiworld", shutdownWorld__FP8cAIWorld);
#ifdef SKIP_ASM
void shutdownWorld(cAIWorld* world)
{
    world->clear();
}
#endif

INCLUDE_ASM("ai/aiworld", clear__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::clear()
{
    tAIWorldEntry* entry = Entries;
    int* groupId = GroupIds;
    for (int i = 0; i < kMaxGroups; i++, entry++, groupId++) {
        entry->Group = 0;
        entry->Count = 0;
        entry->IsNew = 0;
        *groupId = -1;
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
            requestGroupsAround(cAppMan::TheAppMan->Game->AI->Boarders[i]->Position);
        }
        if (useCamera) {
            requestGroupsAround(t4Vector(cAppMan::TheAppMan->Game->Views[0].Camera->getSharedShot()->Position,
                1.0f));
        }
        updateGroups();
    }
}
#endif

INCLUDE_ASM("ai/aiworld", resetObjects__FP8cAIWorld);
#ifdef SKIP_ASM
void resetObjects(cAIWorld* world)
{
    for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
        cAppMan::TheAppMan->Game->AI->Boarders[i]->PrevGridCell = -1;
    }
    int count = gCourseData.Resolver.RefMan.Header->NumInstances;
    for (int j = 0; j < count; j++) {
        tInstanceRecord* instance = gCourseData.Resolver.RefMan.getInstance(j);
        int flags = instance->m_iFlags & INST_START_FLAGS; // the upper half keeps the flags the lower half starts with
        flags |= flags >> INST_START_SHIFT;
        instance->m_iFlags = flags | INST_DRAWN_BY_COURSE;
        if (instance->m_pActiveNode) {
            delete instance->m_pActiveNode;
            instance->m_pActiveNode = 0;
        }
    }
    cUVScrollNode::clearUVScrollModels();
}
#endif

INCLUDE_ASM("ai/aiworld", requestGroupsAround__8cAIWorldRC6t4vect);
#ifdef SKIP_ASM
void cAIWorld::requestGroupsAround(const t4vect& position)
{
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            request(getGroupId(gCourseData.Resolver.RefMan, i, j));
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", ageEntries__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::ageEntries()
{
    for (int i = 0; i < kMaxGroups; i++) {
        if (Entries[i].Group) {
            Entries[i].Count--;
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", updateGroups__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::updateGroups()
{
    tAIWorldEntry* entry = Entries;
    int* groupId = GroupIds;
    for (int i = 0; i < kMaxGroups; i++, entry++, groupId++) {
        tPS2TGroup* group = entry->Group;
        if (group) {
            if (entry->IsNew) {
                activateGroup(&gCourseData.Resolver.RefMan, group);
                entry->IsNew = 0;
            } else if (entry->Count <= 0) {
                deactivateGroup(&gCourseData.Resolver.RefMan, group);
                entry->Group = 0;
                *groupId = -1;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", dropAll__8cAIWorld);
#ifdef SKIP_ASM
void cAIWorld::dropAll()
{
    tAIWorldEntry* entry = Entries;
    int* groupId = GroupIds;
    for (int i = 0; i < kMaxGroups; i++, entry++, groupId++) {
        tPS2TGroup* group = entry->Group;
        if (group) {
            deactivateGroup(&gCourseData.Resolver.RefMan, group);
            entry->Group = 0;
            *groupId = -1;
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", request__8cAIWorldi);
#ifdef SKIP_ASM
void cAIWorld::request(int id)
{
    tPS2TGroup* group = getGroup(gCourseData.Resolver.RefMan, id);
    if (group) {
        tAIWorldEntry* freeEntry = 0;
        int* freeId = 0;
        tAIWorldEntry* entry = Entries;
        int* groupId = GroupIds;
        for (int i = 0; i < kMaxGroups; i++, entry++, groupId++) {
            if (entry->Group == group) {
                entry->Count = 1;
                return;
            }
            if (!freeEntry && !entry->Group) {
                freeEntry = entry;
                freeId = groupId;
            }
        }
        *freeId = id;
        freeEntry->Group = group;
        freeEntry->Count = 1;
        freeEntry->IsNew = 1;
    }
}
#endif

INCLUDE_ASM("ai/aiworld", writeToReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(GroupIds), sizeof(GroupIds));
}
#endif

INCLUDE_ASM("ai/aiworld", readFromReplayFrame__8cAIWorldP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIWorld::readFromReplayFrame(cBxReplayFrame* frame)
{
    dropAll();
    resetObjects(this);
    frame->read(reinterpret_cast<char*>(GroupIds), sizeof(GroupIds));
    int* groupId = GroupIds;
    tAIWorldEntry* entry = Entries;
    for (int i = 0; i < kMaxGroups; i++, entry++) {
        int id = *groupId++;
        if (id != -1) {
            cCourseRefMan& man = gCourseData.Resolver.RefMan;
            tPS2TGroup* group = getGroup(man, id);
            entry->Group = group;
            entry->Count = 1;
            markGroupActive(&man, group);
            entry->IsNew = 0;
        } else {
            entry->Group = 0;
            entry->Count = 0;
            entry->IsNew = 0;
        }
    }
}
#endif

INCLUDE_ASM("ai/aiworld", _GLOBAL_$I$initWorld__FP8cAIWorld);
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
