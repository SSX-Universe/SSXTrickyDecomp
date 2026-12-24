#include "common.h"
#include "intersect/tree.h"
#ifdef SKIP_ASM
#include "realmem.h"
#endif

INCLUDE_ASM("intersect/spheretreebufcache", initCache__18SphereTreeBufCacheiiii);
#ifdef SKIP_ASM
// Allocates the node buffers shared by the trees: each holds every node of a tree down to the given depth (SSX 3 name).
void SphereTreeBufCache::initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth)
{
    bigBufDepth = bigDepth;
    int size = 0;
    int bigSize = 0;
    int i;
    int levelSize = 1; // the nodes of one level: each has eight children
    for (i = 0; i <= depth; i++) {
        size += levelSize;
        levelSize *= 8;
    }
    levelSize = 1;
    for (i = 0; i <= bigBufDepth; i++) {
        bigSize += levelSize;
        levelSize *= 8;
    }
    buffers = 0;
    bufID = 0;
    bigBuffers = 0;
    bigBufID = 0;
    if (numBuffers != 0) {
        buffers = new ("SphereTreeCache", 0) unsigned char*[numBuffers];
        bufID = new ("SphereTreeCache", 0) int[numBuffers];
    }
    if (numBigBuffers != 0) {
        bigBuffers = new ("SphereTreeCache", 0) unsigned char*[numBigBuffers];
        bigBufID = new ("SphereTreeCache", 0) int[numBigBuffers];
    }
    for (i = 0; i < numBuffers; i++) {
        buffers[i] = new ("SphereTreeCache", 0) unsigned char[size];
        bufID[i] = -1;
    }
    for (i = 0; i < numBigBuffers; i++) {
        bigBuffers[i] = new ("SphereTreeCache", 0) unsigned char[bigSize];
        bigBufID[i] = -1;
    }
    bufNum = numBuffers;
    bufPtr = 0;
    bigBufNum = numBigBuffers;
    bigBufPtr = 0;
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", purgeCache__18SphereTreeBufCache);
#ifdef SKIP_ASM
void SphereTreeBufCache::purgeCache()
{
    if (buffers) {
        for (int i = 0; i < bufNum; i++) {
            if (buffers[i]) {
                delete[] buffers[i];
            }
        }
        delete[] buffers;
        buffers = 0;
    }
    if (bufID) {
        delete[] bufID;
        bufID = 0;
    }
    if (bigBuffers) {
        for (int i = 0; i < bigBufNum; i++) {
            if (bigBuffers[i]) {
                delete[] bigBuffers[i];
            }
        }
        delete[] bigBuffers;
        bigBuffers = 0;
    }
    if (bigBufID) {
        delete[] bigBufID;
        bigBufID = 0;
    }
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", AllocBuf__18SphereTreeBufCacheP12tSphTreeInfo);
#ifdef SKIP_ASM
// Returns the tree's unpacked bits from the cache (the small one, or the big one for deep trees), unpacking it into the
// next buffer round-robin when its last buffer has been reused.
unsigned char* SphereTreeBufCache::AllocBuf(tSphTreeInfo* info)
{
    int treeID = info->treeID;
    int* last = &info->lastBufID;
    if (info->depth < bigBufDepth) {
        if (bufID[*last] == treeID) {
            return buffers[*last];
        }
        for (int i = 0; i < bufNum; i++) {
            if (bufID[i] == treeID) {
                *last = i;
                return buffers[i];
            }
        }
        sphTreeUnRLE(buffers[bufPtr], info->cmpTree);
        bufID[bufPtr] = treeID;
        *last = bufPtr;
        bufPtr++;
        bufPtr %= bufNum;
        return buffers[*last];
    } else {
        if (bigBufID[*last] == treeID) {
            return bigBuffers[*last];
        }
        for (int i = 0; i < bigBufNum; i++) {
            if (bigBufID[i] == treeID) {
                *last = i;
                return bigBuffers[i];
            }
        }
        sphTreeUnRLE(bigBuffers[bigBufPtr], info->cmpTree);
        bigBufID[bigBufPtr] = treeID;
        *last = bigBufPtr;
        bigBufPtr++;
        bigBufPtr %= bigBufNum;
        return bigBuffers[*last];
    }
}
#endif

INCLUDE_ASM("intersect/spheretreebufcache", freeTreeBlock__FPv);
#ifdef SKIP_ASM
// Descriptive name: frees a block, with the same code as operator delete. Nothing calls it.
void freeTreeBlock(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        MemPool_Free(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
unsigned char** SphereTreeBufCache::buffers = 0;
int* SphereTreeBufCache::bufID = 0;
int SphereTreeBufCache::bufNum = 0;
int SphereTreeBufCache::bufPtr = 0;
unsigned char** SphereTreeBufCache::bigBuffers = 0;
int* SphereTreeBufCache::bigBufID = 0;
int SphereTreeBufCache::bigBufNum = 0;
int SphereTreeBufCache::bigBufPtr = 0;
int SphereTreeBufCache::bigBufDepth = 0;
