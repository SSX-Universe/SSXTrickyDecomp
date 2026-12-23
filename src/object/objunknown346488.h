#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

#include "ai/airefman.h"
#include "intersect/aifwddiff.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "util/courseresolve.h"
#include "util/menu.h"
#include "intersect/tree.h"

// The course data the world nodes read (unnamed global D_00346488): the sky box, models, terrain, script and fog nodes
// all go through it. Only what decompiled code uses is declared.

struct t4Matrix;
struct tCourseScripts;
struct tInstanceRecord; // object/counternode.h
struct tLightMats;      // render/ps2graphicsman.h
struct tPS2INode;
struct tPS2TGroup;
class bxSphereTree;
struct tInstanceRecord;

// The collision trees of one model (unnamed). Size 0x8.
struct tModelTrees {
    /* 0x0 */ bxSphereTree* Trees;
    /* 0x4 */ int Count;
};

// An entry of the table at 0x18 (unnamed): an array of sphere trees.
class bxSphereTree;
struct tSphereTreeList {
    tSphereTreeList()
    {
        Count = 0;
        Trees = 0;
    }
    ~tSphereTreeList();

    /* 0x0 */ bxSphereTree* Trees;
    /* 0x4 */ int Count;
};

// An entry of the table at 0x20 (unnamed): an array of collision meshes.
struct tPolyModelMesh;
struct tPolyModelMeshList {
    tPolyModelMeshList()
    {
        Count = 0;
        Meshes = 0;
    }

    /* 0x0 */ tPolyModelMesh* Meshes;
    /* 0x4 */ int Count;
};

// A list of up to 0xA2 terrain groups (unnamed; the functions at 0x0025EC60-0x0025ECC8). A null entry ends it.
class cUnknown25EC60 {
public:
    cUnknown25EC60();
    ~cUnknown25EC60();
    void func_0025EC88(); // empties it
    tPS2TGroup* func_0025ECB8(int index);
    void func_0025ECC8(tPS2TGroup* group); // adds one

    /* 0x000 */ tPS2TGroup* Groups[0xA2];
    /* 0x288 */ int Count;
};

class cWorldSound;

class cObjUnknown346488 {
public:
    cObjUnknown346488();
    ~cObjUnknown346488();

    // The node of the grid the point is in, or 0; x and y are set to its cell, counted over the whole course.
    tPS2INode* func_00260B18(const t4Vector& position, int* x, int* y);
    tPS2INode* func_00260BA8(int x, int y);
    tSphereTreeList* func_00260CA0(const tInstanceRecord* inst);
    // The group's node at x and y, which are relative to the group's centre and kept inside the group.
    tPS2INode* func_00260D08(const tPS2TGroup* group, float x, float y);
    void func_0025C750(const tPatchRecord* patch, tAIFwdDiff** diff); // looks the patch up in FwdDiffCache
    void func_00260F90(); // empties the list at 0x3C
    void func_00260F98(tPS2TGroup* group); // adds to it

    // The resolver (its tables are in RefMan).
    /* 0x00 */ cCourseResolve Resolver;
    /* 0x14 */ tCourseScripts* Scripts; // also subtracted from a script pointer when it is saved
    /* 0x18 */ tSphereTreeList* SphereTrees; // also subtracted from the pointer in a pose
    /* 0x1C */ bxSphereTree* AllSphereTrees; // the trees the entries of SphereTrees share out (descriptive name)
    /* 0x20 */ tPolyModelMeshList* PolyModelMeshes;
    /* 0x24 */ tPolyModelMesh* AllPolyModelMeshes; // the same for PolyModelMeshes (descriptive name)
    /* 0x28 */ cAIFwdDiffCache FwdDiffCache; // descriptive name
    /* 0x3C */ cUnknown25EC60 Unknown3C; // the groups in view
    /* 0x2C8 */ int Unknown2C8[512]; // -1 when the course is loaded and when it is freed
    /* 0xAC8 */ int UnknownAC8; // 0 when the course is loaded
    /* 0xACC */ char UnknownACC[4];
    /* 0xAD0 */ cWorldSound* WorldSound; // descriptive name
};
extern cObjUnknown346488 D_00346488;

// The columns and rows of terrain groups a test can touch. Descriptive names; cAIWorld::func_001160F8 and three functions of
// _Unknown/tu_00257DC0 have them in line.
inline void resetCellRange(int& minX, int& minY, int& maxX, int& maxY)
{
    minX = 0x7FFFFFFF;
    minY = 0x7FFFFFFF;
    maxX = 0;
    maxY = 0;
}
// Adds a point's cell, counted from 1, and the two before it in each direction, and keeps the range inside the course.
inline void addToCellRange(float x, float y, int& minX, int& minY, int& maxX, int& maxY)
{
    const cAIUnknownRefTable* table = D_00346488.Resolver.RefMan.Table;
    int column = EA::Math::floatToInt((x - table->Unknown04 + table->Unknown28) / table->Unknown28);
    int row = EA::Math::floatToInt((y - table->Unknown08 + table->Unknown28) / table->Unknown28);
    if (column - 2 < minX) {
        minX = column - 2;
    }
    if (maxX < column) {
        maxX = column;
    }
    if (row - 2 < minY) {
        minY = row - 2;
    }
    if (maxY < row) {
        maxY = row;
    }
    if (minX < 0) {
        minX = 0;
    }
    if (table->Unknown2C - 1 < maxX) {
        maxX = table->Unknown2C - 1;
    }
    if (minY < 0) {
        minY = 0;
    }
    if (table->Unknown30 - 1 < maxY) {
        maxY = table->Unknown30 - 1;
    }
}

// The lights at a position: the ambient colour, and three colours and directions.
void func_0025A160(cObjUnknown346488* object, const t4vect* position, struct tBoarderRenderVector* ambient,
                   struct tBoarderRenderVector* colours, struct tBoarderRenderVector* directions);

// Draws an instance with a transform and lights of the caller's.
void func_00200680(cObjUnknown346488* data, tInstanceRecord* instance, const t4Matrix* transform, tLightMats* lights);

#endif /* OBJECT_OBJUNKNOWN346488_H */
