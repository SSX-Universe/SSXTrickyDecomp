#ifndef AI_AIWORLD_H
#define AI_AIWORLD_H

// The inline members have out-of-line copies in ai/aiworld: it defines cAIWorld::update, the first virtual function that is not
// inline.

#include "ai/airefman.h"
#include "object/objunknown346488.h"

struct tPS2TGroup;
class cAIWorld;

// Descriptive name: forgets the active groups and puts the course's objects back as they were.
void resetWorld(cAIWorld* world);

// Descriptive names, in all of this file but cAIWorld. The course is a grid of groups of instances (tPS2TGroup). Only the groups
// near a rider are active: their scripts run, and the riders can touch their instances.
// Marks a group's instances as active without starting anything.
void markGroupActive(cCourseRefMan* man, void* object);
// Marks a group's instances as active and starts their scripts.
void activateGroup(cCourseRefMan* man, void* object);
// Marks a group's instances as inactive and runs their end scripts.
void deactivateGroup(cCourseRefMan* man, void* object);

// An active group.
struct tAIWorldEntry {
    /* 0x0 */ tPS2TGroup* Group; // 0 for a free entry
    /* 0x4 */ short Count; // set to 1 when a rider needs the group and counted down at each update; it goes at 0
    /* 0x6 */ short IsNew; // whether its scripts have still to be started
};

// The node that keeps the groups near the riders active (RTTI name).
class cAIWorld : public cBxObjNode {
public:
    cAIWorld(int bucket) : cBxObjNode(bucket) {}
    virtual ~cAIWorld() {}
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
    virtual void readFromReplayFrame(cBxReplayFrame* frame);

    // Forgets every active group.
    void clear();
    // Asks for the groups around a position.
    void requestGroupsAround(const t4vect& position);
    // Counts every active group down.
    void ageEntries();
    // Starts the groups that are new and stops those that nobody has asked for.
    void updateGroups();
    // Stops every active group.
    void dropAll();
    // Asks for a group by its number.
    void request(int id);
    // A member, unlike the function it calls: it is out of line only in ai/aiworld, although main/game calls it.
    void restartWorld() { resetWorld(this); }

    enum { kMaxGroups = 108 };

    /* 0x00C */ tAIWorldEntry Entries[kMaxGroups];
    /* 0x36C */ int GroupIds[kMaxGroups]; // the number of each entry's group, -1 for none; the replay keeps these
};

// Called when a course is loaded and when it is left.
void initWorld(cAIWorld* world);
void shutdownWorld(cAIWorld* world);
// Puts the course's objects back as they were, and frees what was made for them. It doesn't use world.
void resetObjects(cAIWorld* world);

#endif /* AI_AIWORLD_H */
