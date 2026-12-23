#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0023B520.h"
#include "realmem.h"

// The buffers and big buffers of the cache, the tree each holds, how many there are and the next to use (SSX 3's
// buffers, bufID, bufNum, bufPtr, bigBuffers, bigBufID, bigBufNum, bigBufPtr and bigBufDepth).
extern unsigned char** D_003439A0;
extern int* D_003439A4;
extern int D_003439A8;
extern int D_003439AC;
extern unsigned char** D_003439B0;
extern int* D_003439B4;
extern int D_003439B8;
extern int D_003439BC;
extern int D_003439C0;
#endif

INCLUDE_ASM("_Unknown/tu_00238AF0", initCache__18SphereTreeBufCacheiiii);
#ifdef SKIP_ASM
// Allocates the node buffers shared by the trees: each holds every node of a tree down to the given depth (SSX 3 name).
void SphereTreeBufCache::initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth)
{
    D_003439C0 = bigDepth;
    int size = 0;
    int bigSize = 0;
    int i;
    int levelSize = 1;
    for (i = 0; i <= depth; i++) {
        size += levelSize;
        levelSize *= 8;
    }
    levelSize = 1;
    for (i = 0; i <= D_003439C0; i++) {
        bigSize += levelSize;
        levelSize *= 8;
    }
    D_003439A0 = 0;
    D_003439A4 = 0;
    D_003439B0 = 0;
    D_003439B4 = 0;
    if (numBuffers != 0) {
        D_003439A0 = new ("SphereTreeCache", 0) unsigned char*[numBuffers];
        D_003439A4 = new ("SphereTreeCache", 0) int[numBuffers];
    }
    if (numBigBuffers != 0) {
        D_003439B0 = new ("SphereTreeCache", 0) unsigned char*[numBigBuffers];
        D_003439B4 = new ("SphereTreeCache", 0) int[numBigBuffers];
    }
    for (i = 0; i < numBuffers; i++) {
        D_003439A0[i] = new ("SphereTreeCache", 0) unsigned char[size];
        D_003439A4[i] = -1;
    }
    for (i = 0; i < numBigBuffers; i++) {
        D_003439B0[i] = new ("SphereTreeCache", 0) unsigned char[bigSize];
        D_003439B4[i] = -1;
    }
    D_003439A8 = numBuffers;
    D_003439AC = 0;
    D_003439B8 = numBigBuffers;
    D_003439BC = 0;
}
#endif
