#include "common.h"

#ifdef SKIP_ASM
#include "_Unknown/tu_0023B520.h"
#include "intersect/tree.h"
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

INCLUDE_ASM("_Unknown/tu_00238DD0", purgeCache__18SphereTreeBufCache);
#ifdef SKIP_ASM
void SphereTreeBufCache::purgeCache()
{
    if (D_003439A0) {
        for (int i = 0; i < D_003439A8; i++) {
            if (D_003439A0[i]) {
                delete[] D_003439A0[i];
            }
        }
        delete[] D_003439A0;
        D_003439A0 = 0;
    }
    if (D_003439A4) {
        delete[] D_003439A4;
        D_003439A4 = 0;
    }
    if (D_003439B0) {
        for (int i = 0; i < D_003439B8; i++) {
            if (D_003439B0[i]) {
                delete[] D_003439B0[i];
            }
        }
        delete[] D_003439B0;
        D_003439B0 = 0;
    }
    if (D_003439B4) {
        delete[] D_003439B4;
        D_003439B4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00238DD0", AllocBuf__18SphereTreeBufCacheP12tSphTreeInfo);
#ifdef SKIP_ASM
// Returns the tree's unpacked bits from the cache (the small one, or the big one for deep trees), unpacking it into the
// next buffer round-robin when its last buffer has been reused.
unsigned char* SphereTreeBufCache::AllocBuf(tSphTreeInfo* info)
{
    int treeID = info->treeID;
    int* last = &info->lastBufID;
    if (info->depth < D_003439C0) {
        if (D_003439A4[*last] == treeID) {
            return D_003439A0[*last];
        }
        for (int i = 0; i < D_003439A8; i++) {
            if (D_003439A4[i] == treeID) {
                *last = i;
                return D_003439A0[i];
            }
        }
        sphTreeUnRLE(D_003439A0[D_003439AC], info->cmpTree);
        D_003439A4[D_003439AC] = treeID;
        *last = D_003439AC;
        D_003439AC++;
        D_003439AC %= D_003439A8;
        return D_003439A0[*last];
    } else {
        if (D_003439B4[*last] == treeID) {
            return D_003439B0[*last];
        }
        for (int i = 0; i < D_003439B8; i++) {
            if (D_003439B4[i] == treeID) {
                *last = i;
                return D_003439B0[i];
            }
        }
        sphTreeUnRLE(D_003439B0[D_003439BC], info->cmpTree);
        D_003439B4[D_003439BC] = treeID;
        *last = D_003439BC;
        D_003439BC++;
        D_003439BC %= D_003439B8;
        return D_003439B0[*last];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00238DD0", func_00239188__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00239188(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
