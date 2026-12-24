#ifndef INTERSECT_INTHINT_H
#define INTERSECT_INTHINT_H

// A header of its own, with a descriptive file name: intersect/worldinttypes writes the inline functions of worldinttypes.h
// (#pragma implementation), but retail has no copy of Clear there.

struct tPatchRecord;

enum tIntPrecision {
    kIntPrecision_Low = 0,
    kIntPrecision_Med = 1,
    kIntPrecision_High = 2,
};

// A remembered patch for the next intersection test (SSX 3 name; Tricky's has three more members). Size 0x18.
struct tIntHint {
    void Clear()
    {
        mPatch = 0;
        mU = 0;
        mV = 0;
        GroupIndex = 0xFFFF;
        INodeIndex = 0xFFFF;
        PatchIndex = 0xFFFF;
        mFirstTri = false;
        mPrecision = kIntPrecision_Low;
    }

    /* 0x00 */ const tPatchRecord* mPatch;
    /* 0x04 */ unsigned short mU;
    /* 0x06 */ unsigned short mV;
    /* 0x08 */ bool mFirstTri;
    /* 0x0C */ tIntPrecision mPrecision;
    // Descriptive names: where the patch is in the course, 0xFFFF for none.
    /* 0x10 */ unsigned short GroupIndex;
    /* 0x12 */ unsigned short INodeIndex;
    /* 0x14 */ unsigned short PatchIndex; // in the inode's list
};

#endif /* INTERSECT_INTHINT_H */
