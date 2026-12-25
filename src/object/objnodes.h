#ifndef OBJECT_OBJNODES_H
#define OBJECT_OBJNODES_H

#include "common.h"
#include "bx/bxobjnode.h"
#include "object/objunknown346488.h"
#include "util/courseresolve.h"

class cGame;

class cRenderView;
// Descriptive name: draws the models of the world.
void renderModels(cCourseData* courseData);
// Descriptive name: draws the terrain patches.
void renderPatches(cCourseData* courseData);
// Descriptive name: lists the groups around the view.
void listGroupsNear(cCourseData* courseData, const cRenderView* view, int distance);
// Descriptive name: works out which of the listed groups and their nodes are in view. It doesn't read farZ.
void clipGroups(cCourseData* courseData, const cRenderView* view, float farZ);

class cModelNameList;

struct tModelRecord;

// The match needs the classes in this order.

// A world node for the terrain.
class cTerrainObjNode : public cBxObjNode {
public:
    cTerrainObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cTerrainObjNode() {}
    virtual void render();
};

// A world node for the course's models.
class cModelsObjNode : public cBxObjNode {
public:
    cModelsObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cModelsObjNode() {}
    virtual void render();
};

// The node that draws the sky box.
class cSkyBoxObjNode : public cBxObjNode {
public:
    cSkyBoxObjNode(int bucket);
    virtual ~cSkyBoxObjNode();
    virtual void render();

    /* 0x0C */ tModelRecord* Model;
};

// Descriptive name: draws the game: each view, then the menu, the lessons and the overlays over the whole screen.
void renderGame(cGame* game);

#endif /* OBJECT_OBJNODES_H */
