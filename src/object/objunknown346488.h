#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

#include "ai/airefman.h"
#include "intersect/aifwddiff.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "util/courseresolve.h"
#include "util/menu.h"
#include "intersect/tree.h"

// The course data the world nodes read (unnamed global gCourseData): the sky box, models, terrain, script and fog nodes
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

// A list of up to 0xA2 terrain groups (the functions at 0x0025EC60-0x0025ECC8). A null entry ends it.
// Descriptive name: A list of the terrain's patch groups.
class cPatchGroupList {
public:
    cPatchGroupList();
    ~cPatchGroupList() {}
    // Descriptive name: Empties the list of patch groups.
    void clear(); // empties it
    // Descriptive name: Returns the patch group with the index.
    tPS2TGroup* getGroup(int index);
    // Descriptive name: Adds a patch group to the list.
    void addGroup(tPS2TGroup* group); // adds one

    /* 0x000 */ tPS2TGroup* Groups[0xA2];
    /* 0x288 */ int Count;
};

// An entry of the table at 0x18 (unnamed): an array of sphere trees.
class bxSphereTree;
struct tSphereTreeList {
    tSphereTreeList()
    {
        Count = 0;
        Trees = 0;
    }
    ~tSphereTreeList() {}

    /* 0x0 */ bxSphereTree* Trees;
    /* 0x4 */ int Count;
};

class cWorldSound;

// Descriptive name: The loaded course: its resolver, scripts, sphere trees and the patch groups to draw.
class cCourseData {
public:
    cCourseData();
    ~cCourseData();

    // The node of the grid the point is in, or 0; x and y are set to its cell, counted over the whole course.
    // Descriptive name: Returns the patch node under a position and its column and row.
    tPS2INode* getINodeAt(const t4Vector& position, int* x, int* y);
    // Descriptive name: Returns the patch node in a column and row of the whole course, 0 outside.
    tPS2INode* getINode(int x, int y);
    tSphereTreeList* getSphereTreeInfo(const tInstanceRecord* inst);
    // The group's node at x and y, which are relative to the group's centre and kept inside the group.
    // Descriptive name: Returns the node of a patch group that holds a point given relative to the group's centre.
    tPS2INode* getINodeInGroup(const tPS2TGroup* group, float x, float y);
    // Descriptive name: looks a patch up in the forward difference cache.
    void getFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff); // looks the patch up in FwdDiffCache
    // Descriptive name: Empties the list of patch groups to draw.
    void clearGroups(); // empties the list at 0x3C
    // Descriptive name: Adds a patch group to the list to draw.
    void addGroup(tPS2TGroup* group); // adds to it

    // The resolver (its tables are in RefMan).
    /* 0x00 */ cCourseResolve Resolver;
    /* 0x14 */ tCourseScripts* Scripts; // also subtracted from a script pointer when it is saved
    /* 0x18 */ tSphereTreeList* SphereTrees; // also subtracted from the pointer in a pose
    /* 0x1C */ bxSphereTree* AllSphereTrees; // the trees the entries of SphereTrees share out (descriptive name)
    /* 0x20 */ tPolyModelMeshList* PolyModelMeshes;
    /* 0x24 */ tPolyModelMesh* AllPolyModelMeshes; // the same for PolyModelMeshes (descriptive name)
    /* 0x28 */ cAIFwdDiffCache FwdDiffCache; // descriptive name
    /* 0x3C */ cPatchGroupList Unknown3C; // the groups in view
    /* 0x2C8 */ int Unknown2C8[512]; // -1 when the course is loaded and when it is freed
    /* 0xAC8 */ int UnknownAC8; // 0 when the course is loaded
    /* 0xACC */ char UnknownACC[4];
    /* 0xAD0 */ cWorldSound* WorldSound; // descriptive name
};
// Descriptive name: The loaded course's shared data that the world nodes read.
extern cCourseData gCourseData;

// The columns and rows of terrain groups a test can touch. Descriptive names; cAIWorld::requestCellsAround and three
// functions of _Unknown/tu_00257DC0 have them in line.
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
    const cPatchGroupTable* table = gCourseData.Resolver.RefMan.Table;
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
// Descriptive name: works out the ambient light and the three brightest lights at a point.
void getLightsAt(cCourseData* object, const t4vect* position, struct tBoarderRenderVector* ambient,
                   struct tBoarderRenderVector* colours, struct tBoarderRenderVector* directions);

// Draws an instance with a transform and lights of the caller's.
// Descriptive name: Renders one instance.
void renderInstance(cCourseData* data, tInstanceRecord* instance, const t4Matrix* transform, tLightMats* lights);

#endif /* OBJECT_OBJUNKNOWN346488_H */
