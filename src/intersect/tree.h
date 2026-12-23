#ifndef INTERSECT_TREE_H
#define INTERSECT_TREE_H

#include "math/matrix3.h"
#include "math/vector.h"

#ifdef SKIP_ASM
#pragma interface
#endif

class cBoarderSphereTree;
struct tSphTreeInfo;

// The names in this file are SSX 3's and its PSP build's; SphereTree and bxSphereTree are RTTI names as well.

bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);

// Run-length encodes len bytes of in into out; returns the encoded size.
int func_00239960(unsigned char* out, unsigned char* in, int len, int minRun);
// Unpacks a run-length encoded tree into dest; returns the unpacked size.
int sphTreeUnRLE(unsigned char* dest, unsigned char* src);

// One level of a sphere tree. Size 0xC.
struct tLevel {
    /* 0x0 */ float radius;
    /* 0x4 */ float cenOffset;
    /* 0x8 */ int indexOffset;
};

// A sphere tree's shared data. Size 0x80.
struct tSphTreeInfo {
    /* 0x00 */ int treeID;
    /* 0x04 */ int lastBufID;
    /* 0x08 */ int isCompressed;
    /* 0x0C */ int depth;
    /* 0x10 */ int refCount;
    /* 0x14 */ t3Vector rootCenter;
    /* 0x20 */ tLevel* levels;
    /* 0x24 */ unsigned char* cmpTree;
    /* 0x28 */ unsigned char* bitTree;
    /* 0x2C */ t3Vector centerOfMass;
    /* 0x38 */ t3Matrix momentOfInertia;
    /* 0x5C */ t3Matrix invMomentOfInertia;
};

// The buffers SphereTree unpacks its trees into, SphereTree's base class. Named by its type info; its vtable has only
// the destructor. The method names are SSX 3's, which has them in SphereTree.
class SphereTreeBufCache {
public:
    void initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth); // in _Unknown/tu_00238AF0
    void purgeCache(); // frees what initCache allocates
    virtual ~SphereTreeBufCache();
    // The tree's unpacked bits, from the cache or unpacked into it.
    unsigned char* AllocBuf(tSphTreeInfo* info);
};

// A tree of bounding spheres. Unlike SSX 3's it has no scale. Size 0xD0.
class SphereTree : protected SphereTreeBufCache {
public:
    SphereTree();
    virtual ~SphereTree();
    void TransformRel(const t4Matrix& matrix);
    void func_00239D60(const t4Matrix& matrix); // SSX 3's TransformAbs
    void AddOffset(const t4Vector& offset);
    void func_00239D18(const t4Vector& offset); // SSX 3's MoveOffset
    bool IsSphereCollision(const t4Vector& center, float radius, t4Vector& hitPos, t4Vector& hitNorm);
    bool IsTreeCollision(SphereTree& other, t4Vector& hitPos, t4Vector& hitNorm);
    bool IsPlaneCollision(const t4Vector& plane, t4Vector& hitPos, t4Vector& hitNorm);
    bool IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                        t4Vector& hitPos, t4Vector& hitNorm);
    bool IsBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, t4Vector& hitPos, t4Vector& hitNorm);
    const t3Vector& GetCenterOfMass() const { return treeInfo->centerOfMass; }
    const t3Matrix& GetMomentOfInertia() const { return treeInfo->momentOfInertia; }
    const t3Matrix& GetInvMomentOfInertia() const { return treeInfo->invMomentOfInertia; }
    float GetRadius() const;
    const t4Vector& GetCenter() const { return transCenter; }
    bool isSphereCollision(const t4Vector& center, float radius, const t4Vector& nodeCenter, int level, int node,
                           t4Vector& hitPos, t4Vector& hitNorm) const;
    bool isBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& nodeCenter, int level,
                        int node, t4Vector& hitPos, t4Vector& hitNorm) const;
    bool isTreeCollision(const SphereTree& other, const t4Vector& nodeCenter, int level, int node, t4Vector& hitPos,
                         t4Vector& hitNorm) const;
    void checkTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                           const t4Vector& nodeCenter, int level, int node, t4Vector& hitPos, t4Vector& hitNorm);
    void checkPlaneCollision(const t4Vector& plane, const t4Vector& nodeCenter, int level, int node, t4Vector& hitPos,
                             t4Vector& hitNorm);
    bool isSphereInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& center,
                           float) const
    {
        return gIsPointInsideTri(a, b, c, center, 0.0001f);
    }
    void populateSortAxis(const t4Vector& direction);

    // Compressed trees are unpacked into a cache buffer before use.
    void decompressTree()
    {
        if (treeInfo->isCompressed) {
            treeInfo->bitTree = AllocBuf(treeInfo);
        }
    }

    /* 0x10 */ t4Vector axis[8];
    /* 0x90 */ t4Vector transCenter;
    /* 0xA0 */ tSphTreeInfo* treeInfo;
    /* 0xA4 */ float worstCase;
    /* 0xA8 */ int sortAxis[8];
};

// A sphere tree with its own copy of the tree's information. Size 0x150.
class bxSphereTree : public SphereTree {
public:
    bxSphereTree() {}
    virtual ~bxSphereTree();
    bxSphereTree& operator=(const bxSphereTree& other);
    // Reads the tree from data; returns the number of bytes read (0 if data is null).
    int Load(unsigned char* data, int treeID);
    // Whether a boarder's collision spheres touch the tree.
    bool IsRiderTreeCollision(const cBoarderSphereTree* rider, t4Vector& hitPos, t4Vector& hitNorm);
    bool Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                              t4Vector& hitPos, t4Vector& hitNorm);
    void Draw();
    void drawLeaves(int depth, const t4Vector& center, int level, int node);

    /* 0xD0 */ tSphTreeInfo staticInfo;
};

#endif /* INTERSECT_TREE_H */
