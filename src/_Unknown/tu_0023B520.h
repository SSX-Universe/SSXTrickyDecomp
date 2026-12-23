#ifndef UNKNOWN_TU_0023B520_H
#define UNKNOWN_TU_0023B520_H

#include "common.h"

// The flags the file library allocates with (SSX 3's mb_default).
extern int D_003BB978;

// A mounted .big archive (SSX 3's cBigFile; Tricky's also keeps the file name). Named by its constructor's address.
// Size 0x8C.
class cUnknown23BB70 {
public:
    cUnknown23BB70();
    ~cUnknown23BB70();
    bool func_0023BC28(const char* path, int flags); // mounts it (SSX 3's open)
    bool func_0023BCC0(); // SSX 3's close

    void func_0023BBE8(); // clears every member

    /* 0x00 */ bool Mounted;
    /* 0x04 */ char Name[0x81];
    /* 0x88 */ int Handle;
};

struct tSphTreeInfo;

// The buffers SphereTree unpacks its trees into, SphereTree's base class. Named by its type info; its vtable has only
// the destructor. The method names are SSX 3's, which has them in SphereTree.
class SphereTreeBufCache {
public:
    void initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth); // in tu_00238AF0
    void purgeCache(); // frees what initCache allocates
    virtual ~SphereTreeBufCache();
    // The tree's unpacked bits, from the cache or unpacked into it.
    unsigned char* AllocBuf(tSphTreeInfo* info);
};

#endif /* UNKNOWN_TU_0023B520_H */
