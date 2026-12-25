#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/boarder.h"
#include "render/ps2graphicsman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "main/gamedata.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/bxshadow.h"

// Descriptive name.
#define FLOAT_MAX 3.40282347e+38f

// Descriptive name: how much larger than the bones and the board the shadow's area is, on each side.
#define SHADOW_MARGIN 20.0f

// Descriptive name: The bones a player's shadow has to cover.
static const int kShadowBones[6] = {
    kRiderJoint_Head, kRiderJoint_Hand0, kRiderJoint_Hand1, kRiderJoint_Foot0, kRiderJoint_Foot1, 0, // the last is the hips
};
// Descriptive name: The corners of the board a player's shadow has to cover.
static const int kShadowBoardCorners[4] = { 0, 1, 2, 3 };

static inline bool operator==(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z;
}

// Descriptive name.
static inline float dot(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("render/bxshadow", CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector);
#ifdef SKIP_ASM
// Descriptive name: a vector, or a row of a matrix.
#define SET_VECTOR(vector, X, Y, Z, W) \
    { \
        vector.x() = X; \
        vector.y() = Y; \
        vector.z() = Z; \
        vector.w() = W; \
    }

// Descriptive name: widens a range so that it holds the value.
#define EXTEND_BOUNDS(min, max, value) \
    { \
        if (value < min) { \
            min = value; \
        } \
        if (max < value) { \
            max = value; \
        } \
    }

// Projects the shadow along lightDir onto a plane through pos: builds the light's view (mProjMat), fits it to the bones
// and the board with a margin, and builds the clip, UV and texel projections from it.
void cPlayerShadow::CalculateShadowProjection(const t3Vector& pos, const t3Vector& up, const t3Vector& lightDir,
                                              const t4Matrix* skelMatrices, const t4Vector* boardCorners)
{
    mObjUp = !up;
    mProjNorm = !lightDir;
    // The plane is moved along the normal by a distance that is always 0.
    mProjPos = pos - mProjNorm * 0.0f;
    mProjD = dot(-mProjNorm, mProjPos);
    if (mObjUp == mProjNorm || mObjUp == -mProjNorm) {
        mObjUp.Vector.X += 0.01f;
    } else {
        mProjRight = !(mObjUp % mProjNorm);
        mProjUp = !(mProjNorm % mProjRight);
    }

    SET_VECTOR(mProjMat.Rows[0], mProjRight.Vector.X, mProjRight.Vector.Y, mProjRight.Vector.Z, 0.0f);
    SET_VECTOR(mProjMat.Rows[1], mProjUp.Vector.X, mProjUp.Vector.Y, mProjUp.Vector.Z, 0.0f);
    SET_VECTOR(mProjMat.Rows[2], mProjNorm.Vector.X, mProjNorm.Vector.Y, mProjNorm.Vector.Z, 0.0f);
    SET_VECTOR(mProjMat.Rows[3], 0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector trans;
    trans = transform(mProjMat, t4Vector(mProjPos, 1.0f));
    mProjMat.Rows[0].w() = -trans.x();
    mProjMat.Rows[1].w() = -trans.y();
    mProjMat.Rows[2].w() = -trans.z();

    float minX = FLOAT_MAX;
    float minY = FLOAT_MAX;
    float minZ = FLOAT_MAX;
    float maxX = -FLOAT_MAX;
    float maxY = -FLOAT_MAX;
    float maxZ = -FLOAT_MAX;
    t4Vector point;
    int i;
    for (i = 0; i < 6; i++) {
        point = transform(mProjMat, skelMatrices[kShadowBones[i]].getOffset());
        EXTEND_BOUNDS(minX, maxX, point.x());
        EXTEND_BOUNDS(minY, maxY, point.y());
        EXTEND_BOUNDS(minZ, maxZ, point.z());
    }
    for (i = 0; i < 4; i++) {
        point = transform(mProjMat, boardCorners[kShadowBoardCorners[i]]);
        EXTEND_BOUNDS(minX, maxX, point.x());
        EXTEND_BOUNDS(minY, maxY, point.y());
        EXTEND_BOUNDS(minZ, maxZ, point.z());
    }
    mDXL = minX - SHADOW_MARGIN;
    mDXR = maxX + SHADOW_MARGIN;
    mDYD = minY - SHADOW_MARGIN;
    mDYU = maxY + SHADOW_MARGIN;

    // The depths go from -100 to 3000.
    t4Matrix projection;
    SET_VECTOR(projection.Rows[0], 2.0f / (mDXR - mDXL), 0.0f, 0.0f, -(mDXR + mDXL) / (mDXR - mDXL));
    SET_VECTOR(projection.Rows[1], 0.0f, 2.0f / (mDYU - mDYD), 0.0f, -(mDYU + mDYD) / (mDYU - mDYD));
    SET_VECTOR(projection.Rows[2], 0.0f, 0.0f, 2.0f / 3100.0f, -2900.0f / 3100.0f);
    SET_VECTOR(projection.Rows[3], 0.0f, 0.0f, 0.0f, 1.0f);
    mCProjMat = projection * mProjMat;

    SET_VECTOR(projection.Rows[0], 1.0f / (mDXR - mDXL), 0.0f, 0.0f, -mDXL / (mDXR - mDXL));
    SET_VECTOR(projection.Rows[1], 0.0f, -1.0f / (mDYU - mDYD), 0.0f, mDYD / (mDYU - mDYD) + 1.0f);
    SET_VECTOR(projection.Rows[2], 0.0f, 0.0f, 0.0f, 1.0f);
    SET_VECTOR(projection.Rows[3], 0.0f, 0.0f, 0.0f, 1.0f);
    mUVProjMat = projection * mProjMat;

    SET_VECTOR(projection.Rows[0], 2.0f / (mDXR - mDXL), 0.0f, 0.0f, -(mDXR + mDXL) / (mDXR - mDXL));
    SET_VECTOR(projection.Rows[1], 0.0f, -2.0f / (mDYU - mDYD), 0.0f, (mDYU + mDYD) / (mDYU - mDYD));
    SET_VECTOR(projection.Rows[2], 0.0f, 0.0f, 0.0f, 1.0f);
    SET_VECTOR(projection.Rows[3], 0.0f, 0.0f, 0.0f, 1.0f);
    mTUVProjMat = projection * mProjMat;

    SET_VECTOR(mTUVScale, mShadowTexWidth * 0.5f, mShadowTexHeight * 0.5f, 0.0f, 0.0f);
    SET_VECTOR(mTUVTrans, 2048.0f, 2048.0f, 0.0f, 0.0f);

    mCProjMat.transpose();
    mUVProjMat.transpose();
    mTUVProjMat.transpose();
}
#endif

INCLUDE_ASM("render/bxshadow", AddShadow__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::AddShadow()
{
    cAppMan::TheAppMan->GraphicsMan->AddProjectiveTexture(&t4Vector(mProjPos, 1.0f), &mCProjMat, &mUVProjMat, 1.0f,
        mLockTexture);
}
#endif

INCLUDE_ASM("render/bxshadow", __13cPlayerShadow);
#ifdef SKIP_ASM
cPlayerShadow::cPlayerShadow()
{
    mLockTexture = -1;
    if (gGameData.Roster.Count == 1) {
        mShadowTexWidth = 256;
        mShadowTexHeight = 256;
    } else {
        mShadowTexWidth = 128;
        mShadowTexHeight = 128;
    }
}
#endif

INCLUDE_ASM("render/bxshadow", LockShadowTexture__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::LockShadowTexture()
{
    if (mLockTexture < 0) {
        mLockTexture = cAppMan::TheAppMan->GraphicsMan->AddLockedFrameTexture(mShadowTexWidth, mShadowTexHeight,
            GM_TEXEL_ARGB1555);
    }
}
#endif

INCLUDE_ASM("render/bxshadow", _GLOBAL_$I$CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("render/bxshadow", func_001C8D50);

INCLUDE_ASM("render/bxshadow", func_001C8D88);

INCLUDE_RODATA("render/bxshadow", D_0039145C);

INCLUDE_RODATA("render/bxshadow", kShadowBones);

INCLUDE_RODATA("render/bxshadow", kShadowBoardCorners);
