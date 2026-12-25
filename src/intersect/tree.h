#ifndef INTERSECT_TREE_H
#define INTERSECT_TREE_H

#include "intersect/treedef.h"
#include "math/matrix3.h"
#include "math/vector.h"

class cBoarderSphereTree;
struct tSphTreeInfo;

// The names in this file are SSX 3's and its PSP build's; SphereTree and bxSphereTree are RTTI names as well.

// Run-length encodes len bytes of in into out; returns the encoded size.
int sphTreeRLE(unsigned char* out, unsigned char* in, int len, int minRun);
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
    void initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth); // in intersect/spheretreebufcache
    void purgeCache(); // frees what initCache allocates
    virtual ~SphereTreeBufCache() {}
    // The tree's unpacked bits, from the cache or unpacked into it.
    unsigned char* AllocBuf(tSphTreeInfo* info);

protected:
    // SSX 3's names, which has them in SphereTree.
    static unsigned char** buffers;    // the small buffers
    static int* bufID;                 // the tree that each holds
    static int bufNum;                 // how many there are
    static int bufPtr;                 // the next one to use
    static unsigned char** bigBuffers; // the same for the trees of bigBufDepth levels and more
    static int* bigBufID;
    static int bigBufNum;
    static int bigBufPtr;
    static int bigBufDepth;
};

// A tree of bounding spheres. Unlike SSX 3's it has no scale. Size 0xD0.
class SphereTree : protected SphereTreeBufCache {
public:
    SphereTree();
    virtual ~SphereTree();
    void TransformRel(const t4Matrix& matrix);
    void TransformAbs(const t4Matrix& matrix);
    void AddOffset(const t4Vector& offset);
    // Descriptive name: Moves the transformed centre of the tree by the offset.
    void addOffset(const t4Vector& offset); // SSX 3's MoveOffset
    // They fill in the way out of the overlap and the contact point (SSX 3 has the names in cRiderSphereTree).
    bool IsSphereCollision(const t4Vector& center, float radius, t4Vector& overlap, t4Vector& ipos);
    bool IsTreeCollision(SphereTree& other, t4Vector& overlap, t4Vector& ipos);
    // plane is the first of two vectors: the normal, then one whose x is the plane's distance along it.
    bool IsPlaneCollision(const t4Vector& plane, t4Vector& overlap, t4Vector& ipos);
    bool IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                        t4Vector& overlap, t4Vector& ipos);
    bool IsBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, t4Vector& overlap, t4Vector& ipos);
    const t3Vector& GetCenterOfMass() const { return treeInfo->centerOfMass; }
    const t3Matrix& GetMomentOfInertia() const { return treeInfo->momentOfInertia; }
    const t3Matrix& GetInvMomentOfInertia() const { return treeInfo->invMomentOfInertia; }
    float GetRadius() const;
    const t4Vector& GetCenter() const { return transCenter; }
    bool isSphereCollision(const t4Vector& center, float radius, const t4Vector& nodeCenter, int level, int node,
                           t4Vector& overlap, t4Vector& ipos) const;
    bool isBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& nodeCenter, int level,
                        int node, t4Vector& overlap, t4Vector& ipos) const;
    bool isTreeCollision(const SphereTree& other, const t4Vector& nodeCenter, int level, int node, t4Vector& overlap,
                         t4Vector& ipos) const;
    void checkTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                           const t4Vector& nodeCenter, int level, int node, t4Vector& overlap, t4Vector& ipos);
    void checkPlaneCollision(const t4Vector& plane, const t4Vector& nodeCenter, int level, int node, t4Vector& overlap,
                             t4Vector& ipos);
    bool isSphereInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& center,
                           float) const
    {
        return gIsPointInsideTri(a, b, c, center, 0.0001f);
    }
    void populateSortAxis(const t4Vector& direction);

    /* 0x10 */ t4Vector axis[8];
    /* 0x90 */ t4Vector transCenter;
    /* 0xA0 */ tSphTreeInfo* treeInfo;
    /* 0xA4 */ float worstCase; // the deepest overlap that the current test has found, as a number below 0
    /* 0xA8 */ int sortAxis[8]; // the axes in the order in which their children are tested
};

#include "intersect/bxtree.h"

#endif /* INTERSECT_TREE_H */
