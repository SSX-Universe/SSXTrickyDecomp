#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "main/gamedata.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_001C7E90.h"

extern t3Vector D_003D0D70;
extern t3Vector D_003D0D80;
extern t3Vector D_003D0D90;

// The bones and the corners of the board that the shadow has to cover.
extern const int D_00391590[6];
extern const int D_003915A8[4];
extern const float D_00391458; // the largest float
extern const float D_0039145C; // and its negative

// The operators below are SSX 3's (t3vect's in the PSP build); retail has them in line here.
static inline t3Vector operator-(const t3Vector& v) { return t3Vector(-v.Vector.X, -v.Vector.Y, -v.Vector.Z); }

static inline bool operator==(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X == b.Vector.X && a.Vector.Y == b.Vector.Y && a.Vector.Z == b.Vector.Z;
}

// The unit vector, or the vector itself when its length is 0.
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Descriptive name: the dot product, which retail has in line here on a temporary.
static inline float dot(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}

// SSX 3's (from bxshadow.cpp): v times the matrix's columns.
static inline t4Vector transform(const t4Matrix& m, const t4Vector& v)
{
    return t4Vector(v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                        v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W,
                    v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                        v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W,
                    v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                        v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W,
                    v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                        v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W);
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", CalculateShadowProjection__13cPlayerShadowRC8t3VectorT1T1PC8t4MatrixPC8t4Vector);
#ifdef SKIP_ASM
// Projects the shadow along lightDir onto a plane through pos: builds the light's view (mProjMat), fits it to the bones
// and the board with a margin of 20 units, and builds the clip, UV and texel projections from it.
void cPlayerShadow::CalculateShadowProjection(const t3Vector& pos, const t3Vector& up, const t3Vector& lightDir,
                                              const t4Matrix* skelMatrices, const t4Vector* boardCorners)
{
    mObjUp = !up;
    mProjNorm = !lightDir;
    // The plane is moved along the normal by a distance that is always 0 (as in the PSP build of SSX 3).
    mProjPos = pos - mProjNorm * 0.0f;
    mProjD = dot(-mProjNorm, mProjPos);
    if (mObjUp == mProjNorm || mObjUp == -mProjNorm) {
        mObjUp.Vector.X += 0.01f;
    } else {
        mProjRight = !(mObjUp % mProjNorm);
        mProjUp = !(mProjNorm % mProjRight);
    }

    mProjMat.Rows[0].x() = mProjRight.Vector.X;
    mProjMat.Rows[0].y() = mProjRight.Vector.Y;
    mProjMat.Rows[0].z() = mProjRight.Vector.Z;
    mProjMat.Rows[0].w() = 0.0f;
    mProjMat.Rows[1].x() = mProjUp.Vector.X;
    mProjMat.Rows[1].y() = mProjUp.Vector.Y;
    mProjMat.Rows[1].z() = mProjUp.Vector.Z;
    mProjMat.Rows[1].w() = 0.0f;
    mProjMat.Rows[2].x() = mProjNorm.Vector.X;
    mProjMat.Rows[2].y() = mProjNorm.Vector.Y;
    mProjMat.Rows[2].z() = mProjNorm.Vector.Z;
    mProjMat.Rows[2].w() = 0.0f;
    mProjMat.Rows[3].x() = 0.0f;
    mProjMat.Rows[3].y() = 0.0f;
    mProjMat.Rows[3].z() = 0.0f;
    mProjMat.Rows[3].w() = 1.0f;
    t4Vector trans;
    trans = transform(mProjMat, t4Vector(mProjPos, 1.0f));
    mProjMat.Rows[0].w() = -trans.x();
    mProjMat.Rows[1].w() = -trans.y();
    mProjMat.Rows[2].w() = -trans.z();

    float minX = D_00391458;
    float minY = D_00391458;
    float minZ = D_00391458;
    float maxX = D_0039145C;
    float maxY = D_0039145C;
    float maxZ = D_0039145C;
    t4Vector p;
    int i;
    for (i = 0; i < 6; i++) {
        p = transform(mProjMat, skelMatrices[D_00391590[i]].getOffset());
        if (p.x() < minX) {
            minX = p.x();
        }
        if (maxX < p.x()) {
            maxX = p.x();
        }
        if (p.y() < minY) {
            minY = p.y();
        }
        if (maxY < p.y()) {
            maxY = p.y();
        }
        if (p.z() < minZ) {
            minZ = p.z();
        }
        if (maxZ < p.z()) {
            maxZ = p.z();
        }
    }
    for (i = 0; i < 4; i++) {
        p = transform(mProjMat, boardCorners[D_003915A8[i]]);
        if (p.x() < minX) {
            minX = p.x();
        }
        if (maxX < p.x()) {
            maxX = p.x();
        }
        if (p.y() < minY) {
            minY = p.y();
        }
        if (maxY < p.y()) {
            maxY = p.y();
        }
        if (p.z() < minZ) {
            minZ = p.z();
        }
        if (maxZ < p.z()) {
            maxZ = p.z();
        }
    }
    mDXL = minX - 20.0f;
    mDXR = maxX + 20.0f;
    mDYD = minY - 20.0f;
    mDYU = maxY + 20.0f;

    t4Matrix m;
    m.Rows[0].x() = 2.0f / (mDXR - mDXL);
    m.Rows[0].y() = 0.0f;
    m.Rows[0].z() = 0.0f;
    m.Rows[0].w() = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Rows[1].x() = 0.0f;
    m.Rows[1].y() = 2.0f / (mDYU - mDYD);
    m.Rows[1].z() = 0.0f;
    m.Rows[1].w() = -(mDYU + mDYD) / (mDYU - mDYD);
    m.Rows[2].x() = 0.0f;
    m.Rows[2].y() = 0.0f;
    m.Rows[2].z() = 2.0f / 3100.0f;
    m.Rows[2].w() = -2900.0f / 3100.0f;
    m.Rows[3].x() = 0.0f;
    m.Rows[3].y() = 0.0f;
    m.Rows[3].z() = 0.0f;
    m.Rows[3].w() = 1.0f;
    mCProjMat = m * mProjMat;

    m.Rows[0].x() = 1.0f / (mDXR - mDXL);
    m.Rows[0].y() = 0.0f;
    m.Rows[0].z() = 0.0f;
    m.Rows[0].w() = -mDXL / (mDXR - mDXL);
    m.Rows[1].x() = 0.0f;
    m.Rows[1].y() = -1.0f / (mDYU - mDYD);
    m.Rows[1].z() = 0.0f;
    m.Rows[1].w() = mDYD / (mDYU - mDYD) + 1.0f;
    m.Rows[2].x() = 0.0f;
    m.Rows[2].y() = 0.0f;
    m.Rows[2].z() = 0.0f;
    m.Rows[2].w() = 1.0f;
    m.Rows[3].x() = 0.0f;
    m.Rows[3].y() = 0.0f;
    m.Rows[3].z() = 0.0f;
    m.Rows[3].w() = 1.0f;
    mUVProjMat = m * mProjMat;

    m.Rows[0].x() = 2.0f / (mDXR - mDXL);
    m.Rows[0].y() = 0.0f;
    m.Rows[0].z() = 0.0f;
    m.Rows[0].w() = -(mDXR + mDXL) / (mDXR - mDXL);
    m.Rows[1].x() = 0.0f;
    m.Rows[1].y() = -2.0f / (mDYU - mDYD);
    m.Rows[1].z() = 0.0f;
    m.Rows[1].w() = (mDYU + mDYD) / (mDYU - mDYD);
    m.Rows[2].x() = 0.0f;
    m.Rows[2].y() = 0.0f;
    m.Rows[2].z() = 0.0f;
    m.Rows[2].w() = 1.0f;
    m.Rows[3].x() = 0.0f;
    m.Rows[3].y() = 0.0f;
    m.Rows[3].z() = 0.0f;
    m.Rows[3].w() = 1.0f;
    mTUVProjMat = m * mProjMat;

    mTUVScale.x() = mShadowTexWidth * 0.5f;
    mTUVScale.y() = mShadowTexHeight * 0.5f;
    mTUVScale.z() = 0.0f;
    mTUVScale.w() = 0.0f;
    mTUVTrans.x() = 2048.0f;
    mTUVTrans.y() = 2048.0f;
    mTUVTrans.z() = 0.0f;
    mTUVTrans.w() = 0.0f;

    mCProjMat.transpose();
    mUVProjMat.transpose();
    mTUVProjMat.transpose();
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", AddShadow__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::AddShadow()
{
    D_00337C58->Unknown724->func_001E8FD8(&t4Vector(mProjPos, 1.0f), &mCProjMat, &mUVProjMat, 1.0f, mLockTexture);
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", __13cPlayerShadow);
#ifdef SKIP_ASM
cPlayerShadow::cPlayerShadow()
{
    mLockTexture = -1;
    if (D_0032B390.Roster.Count == 1) {
        mShadowTexWidth = 0x100;
        mShadowTexHeight = 0x100;
    } else {
        mShadowTexWidth = 0x80;
        mShadowTexHeight = 0x80;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", LockShadowTexture__13cPlayerShadow);
#ifdef SKIP_ASM
void cPlayerShadow::LockShadowTexture()
{
    if (mLockTexture < 0) {
        mLockTexture = D_00337C58->Unknown724->AddLockedFrameTexture(mShadowTexWidth, mShadowTexHeight, 2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8CD0__Fv);
#ifdef SKIP_ASM
// Sets three vectors (unnamed globals).
void func_001C8CD0()
{
    D_003D0D90.Vector.X = 1.0f;
    D_003D0D90.Vector.Y = 0.0758f;
    D_003D0D90.Vector.Z = 0.002f;
    D_003D0D80.Vector.X = 1.0f;
    D_003D0D80.Vector.Y = 0.4746f;
    D_003D0D80.Vector.Z = 0.0f;
    D_003D0D70.Vector.X = 1.0f;
    D_003D0D70.Vector.Y = 0.9645f;
    D_003D0D70.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8D50);

INCLUDE_ASM("_Unknown/tu_001C7E90", func_001C8D88);
