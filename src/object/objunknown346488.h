#ifndef OBJECT_OBJUNKNOWN346488_H
#define OBJECT_OBJUNKNOWN346488_H

#include "ai/airefman.h"
#include "intersect/aifwddiff.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "util/courseresolve.h"
#include "util/menu.h"
#include "intersect/tree.h"

struct t4Matrix;
struct tCourseScripts;
struct tInstanceRecord;
struct tLightMats;
struct tPS2INode;
struct tPS2TGroup;
class bxSphereTree;

// Descriptive name: the collision trees of one model.
struct tModelTrees {
    /* 0x0 */ bxSphereTree* Trees;
    /* 0x4 */ int Count;
};

// Descriptive name: the collision meshes of one model.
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

// Descriptive name: how many terrain groups the list of those in view has room for.
enum { MAX_GROUPS_IN_VIEW = 162 };

// Descriptive name: a list of the terrain's patch groups.
class cPatchGroupList {
public:
    cPatchGroupList();
    ~cPatchGroupList() {}
    // Descriptive name: Empties the list of patch groups.
    void clear();
    // Descriptive name: Returns the patch group with the index.
    tPS2TGroup* getGroup(int index);
    // Descriptive name: Adds a patch group to the list.
    void addGroup(tPS2TGroup* group);

    /* 0x000 */ tPS2TGroup* Groups[MAX_GROUPS_IN_VIEW]; // 0 behind the last one
    /* 0x288 */ int Count;
};

// Descriptive name: the sphere trees of one model.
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

    // Descriptive name: the node of the grid that a point is in, or 0. x and y get its cell, counted over the whole course.
    tPS2INode* getINodeAt(const t4Vector& position, int* x, int* y);
    // Descriptive name: Returns the patch node in a column and row of the whole course, 0 outside.
    tPS2INode* getINode(int x, int y);
    tSphereTreeList* getSphereTreeInfo(const tInstanceRecord* inst);
    // Descriptive name: a group's node at a point given from the group's centre. A point outside gives the nearest one.
    tPS2INode* getINodeInGroup(const tPS2TGroup* group, float x, float y);
    // Descriptive name: looks a patch up in the forward difference cache.
    void getFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff);
    // Descriptive name: Empties the list of patch groups to draw.
    void clearGroups();
    // Descriptive name: Adds a patch group to the list to draw.
    void addGroup(tPS2TGroup* group);

    /* 0x00 */ cCourseResolve Resolver;
    /* 0x14 */ tCourseScripts* Scripts;
    /* 0x18 */ tSphereTreeList* SphereTrees;
    /* 0x1C */ bxSphereTree* AllSphereTrees; // the trees that the entries of SphereTrees share out
    /* 0x20 */ tPolyModelMeshList* PolyModelMeshes;
    /* 0x24 */ tPolyModelMesh* AllPolyModelMeshes; // the same for PolyModelMeshes
    /* 0x28 */ cAIFwdDiffCache FwdDiffCache;
    /* 0x3C */ cPatchGroupList GroupsInView; // the groups in view
    /* 0x2C8 */ int Unknown2C8[512]; // -1 when the course is loaded and when it is freed
    /* 0xAC8 */ int UnknownAC8; // 0 when the course is loaded
    /* 0xACC */ char UnknownACC[4];
    /* 0xAD0 */ cWorldSound* WorldSound;
};
// Descriptive name: the loaded course.
extern cCourseData gCourseData;

// The columns and rows of terrain groups a test can touch. Descriptive names.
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
    const tPS2TGroupData* table = gCourseData.Resolver.RefMan.Table;
    int column = EA::Math::floatToInt((x - table->BBoxMin[0] + table->TGroupSize) / table->TGroupSize);
    int row = EA::Math::floatToInt((y - table->BBoxMin[1] + table->TGroupSize) / table->TGroupSize);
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
    if (table->TGroupWidth - 1 < maxX) {
        maxX = table->TGroupWidth - 1;
    }
    if (minY < 0) {
        minY = 0;
    }
    if (table->TGroupHeigth - 1 < maxY) {
        maxY = table->TGroupHeigth - 1;
    }
}

#endif /* OBJECT_OBJUNKNOWN346488_H */
