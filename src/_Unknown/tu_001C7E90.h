#ifndef UNKNOWN_TU_001C7E90_H
#define UNKNOWN_TU_001C7E90_H

#include "math/matrix.h"
#include "math/vector.h"

// The rider's shadow, with a frame texture of its own (SSX 3's cPlayerShadow, from render/bxshadow: the class, member and function names are SSX 3's). Tricky's
// allocation calls it "BoaderShadow". Size 0x180.
class cPlayerShadow {
public:
    cPlayerShadow();
    void CalculateShadowProjection(const t3Vector& pos, const t3Vector& up, const t3Vector& lightDir,
                                   const t4Matrix* skelMatrices, const t4Vector* boardCorners);
    void AddShadow(); // queues it with the graphics manager's patch manager
    void LockShadowTexture(); // makes its texture if it has none
    int GetShadowLockTID() const { return mLockTexture; } // PSP name (from SSX 3)

    /* 0x000 */ t3Vector mObjUp;
    /* 0x00C */ t3Vector mProjPos;
    /* 0x018 */ t3Vector mProjNorm;
    /* 0x024 */ float mProjD;
    /* 0x028 */ t3Vector mProjUp;
    /* 0x034 */ t3Vector mProjRight;
    /* 0x040 */ float mDXL;
    /* 0x044 */ float mDXR;
    /* 0x048 */ float mDYU;
    /* 0x04C */ float mDYD;
    /* 0x050 */ t4Matrix mProjMat;
    /* 0x090 */ t4Matrix mCProjMat;
    /* 0x0D0 */ t4Matrix mUVProjMat;
    /* 0x110 */ t4Matrix mTUVProjMat;
    /* 0x150 */ t4Vector mTUVScale;
    /* 0x160 */ t4Vector mTUVTrans;
    /* 0x170 */ int mLockTexture; // -1 until it is made
    /* 0x174 */ int mShadowTexWidth;
    /* 0x178 */ int mShadowTexHeight;
};

#endif /* UNKNOWN_TU_001C7E90_H */
