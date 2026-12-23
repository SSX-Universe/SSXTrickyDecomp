#ifndef OBJECT_OBJNODES_H
#define OBJECT_OBJNODES_H

#pragma interface

#include "common.h"
#include "ai/ai.h"
#include "object/objunknown346488.h"
#include "util/courseresolve.h"

// The object the terrain node draws through (unnamed; a global at 0x346488).
class cAIUnknownView;
void func_00200390(cObjUnknown346488* obj);
void func_002008F8(cObjUnknown346488* obj);
void func_00260278(cObjUnknown346488* obj, const cAIUnknownView* view, int count);
void func_00260458(cObjUnknown346488* obj, const cAIUnknownView* view, float value);

class cAIUnknown64;

// What the course resolver hands out for a sky box (unnamed).
class cSkyBoxData {
public:
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ void* Unknown0C;
};

const char* func_00186350(cAIUnknown64* list, int index);
// The names of the sky boxes the course data can ask for.

// A world node that draws the sky box. The node header of cBxObjNode is 0xC bytes (vtable pointer at 8). Only what
// decompiled code uses is declared.
class cSkyBoxObjNode : public cBxObjNode {
public:
    cSkyBoxObjNode(int bucket);
    virtual ~cSkyBoxObjNode();
    virtual void func_0017DF00();

    /* 0x0C */ cSkyBoxData* Data;
};

// A world node for the course's models (RTTI name).
class cModelsObjNode : public cBxObjNode {
public:
    cModelsObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cModelsObjNode();
    virtual void func_0017DF00();
};

// A world node for the terrain (RTTI name).
class cTerrainObjNode : public cBxObjNode {
public:
    cTerrainObjNode(int bucket) : cBxObjNode(bucket) {}
    virtual ~cTerrainObjNode();
    virtual void func_0017DF00();
};

#endif /* OBJECT_OBJNODES_H */
