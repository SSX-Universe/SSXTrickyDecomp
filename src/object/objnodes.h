#ifndef OBJECT_OBJNODES_H
#define OBJECT_OBJNODES_H

#include "common.h"
#include "ai/ai.h"
#include "object/objunknown346488.h"
#include "util/courseresolve.h"

// The object the terrain node draws through (unnamed; a global at 0x346488).
class cAIUnknownView;
// Descriptive name: Renders the models of the world.
void renderModels(cObjUnknown346488* obj);
// Descriptive name: Renders the terrain patches.
void renderPatches(cObjUnknown346488* obj);
// Descriptive name: lists the groups around the view.
void listGroupsNear(cObjUnknown346488* obj, const cAIUnknownView* view, int count);
// Descriptive name: works out which of the listed groups and their nodes are in view.
void clipGroups(cObjUnknown346488* obj, const cAIUnknownView* view, float value);

class cAIUnknown64;

struct tModelRecord;

// The names of the sky boxes the course data can ask for.

// The classes stand in the order that puts their destructors and type info in retail's order.

// A world node for the terrain (RTTI name).
class cTerrainObjNode : public cBxObjNode {
public:
    cTerrainObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cTerrainObjNode() {}
    virtual void render();
};

// A world node for the course's models (RTTI name).
class cModelsObjNode : public cBxObjNode {
public:
    cModelsObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cModelsObjNode() {}
    virtual void render();
};

// A world node that draws the sky box. The node header of cBxObjNode is 0xC bytes (vtable pointer at 8). Only what
// decompiled code uses is declared.
class cSkyBoxObjNode : public cBxObjNode {
public:
    cSkyBoxObjNode(int bucket);
    virtual ~cSkyBoxObjNode();
    virtual void render();

    /* 0x0C */ tModelRecord* Data;
};

#endif /* OBJECT_OBJNODES_H */
