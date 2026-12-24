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
        Unknown10 = 0xFFFF;
        Unknown12 = 0xFFFF;
        Unknown14 = 0xFFFF;
        mFirstTri = false;
        mPrecision = kIntPrecision_Low;
    }

    /* 0x00 */ const tPatchRecord* mPatch;
    /* 0x04 */ unsigned short mU;
    /* 0x06 */ unsigned short mV;
    /* 0x08 */ bool mFirstTri;
    /* 0x0C */ tIntPrecision mPrecision;
    /* 0x10 */ unsigned short Unknown10;
    /* 0x12 */ unsigned short Unknown12;
    /* 0x14 */ unsigned short Unknown14;
};

#endif /* INTERSECT_INTHINT_H */
