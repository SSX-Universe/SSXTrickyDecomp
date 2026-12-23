#ifdef SKIP_ASM
#pragma implementation "worldinttypes.h"
#endif
#include "intersect/worldinttypes.h"
#include "intersect/aifwddiff.h"
#include "math/eamath.h"

INCLUDE_ASM("intersect/worldinttypes", IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfP8tIntHint);
#ifdef SKIP_ASM
// The cross product (SSX 3 name).
inline t4Vector operator%(const t4Vector& a, const t4Vector& b)
{
    t4Vector result;
    asm("lqc2 $vf4, %1\n"
        "lqc2 $vf5, %2\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vsub.w $vf6, $vf6, $vf6\n"
        "sqc2 $vf6, %0"
        : "=m"(result)
        : "o"(a), "o"(b));
    return result;
}

// Descriptive names (the bodies are inlined several times in each other).
inline float minOf(float a, float b) { return a < b ? a : b; }
inline float maxOf(float a, float b) { return a > b ? a : b; }

// Sets a cell's bounding box from its four corners on first use, 1.0e10 meaning not built (gGenPatchMinMax in the PSP
// build of SSX 3, which does it in VU0 code).
inline void gGenPatchMinMax(tAIFwdInfo* cell, const t4Vector* v00, const t4Vector* v10, const t4Vector* v01,
                            const t4Vector* v11)
{
    if (cell->mMin.Vector.X == 1.0e10f) {
        cell->mMin.Vector.X = minOf(minOf(v00->Vector.X, v10->Vector.X), minOf(v01->Vector.X, v11->Vector.X));
        cell->mMin.Vector.Y = minOf(minOf(v00->Vector.Y, v10->Vector.Y), minOf(v01->Vector.Y, v11->Vector.Y));
        cell->mMin.Vector.Z = minOf(minOf(v00->Vector.Z, v10->Vector.Z), minOf(v01->Vector.Z, v11->Vector.Z));
        cell->mMax.Vector.X = maxOf(maxOf(v00->Vector.X, v10->Vector.X), maxOf(v01->Vector.X, v11->Vector.X));
        cell->mMax.Vector.Y = maxOf(maxOf(v00->Vector.Y, v10->Vector.Y), maxOf(v01->Vector.Y, v11->Vector.Y));
        cell->mMax.Vector.Z = maxOf(maxOf(v00->Vector.Z, v10->Vector.Z), maxOf(v01->Vector.Z, v11->Vector.Z));
    }
}

// Builds the unit normal of the triangle a, b, c on first use, 1.0e10 meaning not built (gGenPatchNormal in the PSP build of SSX 3).
inline void gGenPatchNormal(t4Vector& normal, const t4Vector& a, const t4Vector& b, const t4Vector& c)
{
    if (normal.Vector.X == 1.0e10f) {
        t4Vector edge0 = a - b;
        t4Vector edge1 = b - c;
        normal = !(edge0 % edge1);
    }
}

// 99.3%, see doc/problematic_functions.md
bool cWorldIntersectType::IsPatchInt(const tPatchRecord* patch, tAIFwdDiff* diff, t4Vector& point, t4Vector& normal,
                                     float& t, tIntHint* hint)
{
    int rowStep;
    int step;
    int cells;
    int rowSkip;
    float uvScale;
    float uvOffset;
    tAIFwdInfo* cell;
    if (Precision == kIntPrecision_Low) {
        step = 3;
        rowStep = 3;
        rowSkip = 21;
        cells = 3;
        uvScale = 1.0f / 3.0f;
        uvOffset = 1.0f / 6.0f;
        cell = &diff->mLowInfo[0][0];
    } else {
        step = 1;
        rowStep = 1;
        rowSkip = 1;
        cells = 9;
        uvScale = 1.0f / 9.0f;
        uvOffset = 1.0f / 18.0f;
        cell = &diff->mInfo[0][0];
    }
    if (hint && hint->mPatch == patch && hint->mPrecision == Precision) {
        tAIFwdInfo* cachedCell;
        if (hint->mPrecision == kIntPrecision_Low) {
            cachedCell = &diff->mLowInfo[hint->mU][hint->mV];
        } else {
            cachedCell = &diff->mInfo[hint->mU][hint->mV];
        }
        const t4Vector* v00 = &diff->mVertex[hint->mU * rowStep][hint->mV * step];
        const t4Vector* v10 = v00 + step * 10;
        const t4Vector* v01 = v00 + step;
        const t4Vector* v11 = v10 + step;
        gGenPatchMinMax(cachedCell, v00, v10, v01, v11);
        if (hint->mFirstTri) {
            gGenPatchNormal(cachedCell->mNorm0, *v11, *v10, *v01);
            if (IsTriInt(*v11, *v10, *v01, cachedCell->mNorm0, point, normal, t)) {
                if (Precision == kIntPrecision_High) {
                    IntersectSubPatch(patch, hint->mU * uvScale + uvOffset, hint->mV * uvScale + uvOffset, point, normal, t);
                }
                return true;
            }
        } else {
            gGenPatchNormal(cachedCell->mNorm1, *v01, *v10, *v00);
            if (IsTriInt(*v01, *v10, *v00, cachedCell->mNorm1, point, normal, t)) {
                if (Precision == kIntPrecision_High) {
                    IntersectSubPatch(patch, hint->mU * uvScale + uvOffset, hint->mV * uvScale + uvOffset, point, normal, t);
                }
                return true;
            }
        }
        hint->Clear();
    }
    const t4Vector* v00 = &diff->mVertex[0][0];
    for (int i = 0; i < cells; i++) {
        const t4Vector* v10 = v00 + step * 10;
        const t4Vector* v01 = v00 + step;
        const t4Vector* v11 = v10 + step;
        for (int j = 0; j < cells; j++) {
            const t4Vector& min = cell->mMin;
            gGenPatchMinMax(cell, v00, v10, v01, v11);
            if (IsInBox(min, cell->mMax)) {
                gGenPatchNormal(cell->mNorm0, *v11, *v10, *v01);
                if (IsTriInt(*v11, *v10, *v01, cell->mNorm0, point, normal, t)) {
                    if (Precision == kIntPrecision_High) {
                        IntersectSubPatch(patch, i * uvScale + uvOffset, j * uvScale + uvOffset, point, normal, t);
                    }
                    if (hint) {
                        hint->mPatch = patch;
                        hint->mU = i;
                        hint->mV = j;
                        hint->mFirstTri = true;
                        hint->mPrecision = Precision;
                    }
                    return true;
                }
                gGenPatchNormal(cell->mNorm1, *v01, *v10, *v00);
                if (IsTriInt(*v01, *v10, *v00, cell->mNorm1, point, normal, t)) {
                    if (Precision == kIntPrecision_High) {
                        IntersectSubPatch(patch, i * uvScale + uvOffset, j * uvScale + uvOffset, point, normal, t);
                    }
                    if (hint) {
                        hint->mPatch = patch;
                        hint->mU = i;
                        hint->mV = j;
                        hint->mFirstTri = false;
                        hint->mPrecision = Precision;
                    }
                    return true;
                }
            }
            v00 += step;
            v10 += step;
            v01 += step;
            v11 += step;
            cell++;
        }
        v00 += rowSkip;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IsMeshInt__19cWorldIntersectTypePC14tPolyModelMeshbP8t4VectorT3Pf);
#ifdef SKIP_ASM
// 96.4%, see doc/problematic_functions.md
bool cWorldIntersectType::IsMeshInt(const tPolyModelMesh* mesh, bool is2Sided, t4Vector* point, t4Vector* hitNormal,
                                        float* param)
{
    t4Vector hitPoint;
    t4Vector hitDir;
    float t;
    float ideal = GetIdealParam();
    float best = 1.0e30f;
    for (int i = 0; i < mesh->NumFaces; i++) {
            const t4Vector& normal = mesh->Normal[i];
            const t4Vector& v0 = mesh->Vertex[mesh->Face[i][0]];
            const t4Vector& v1 = mesh->Vertex[mesh->Face[i][1]];
            const t4Vector& v2 = mesh->Vertex[mesh->Face[i][2]];
            bool hit;
            if (is2Sided) {
                hit = Is2SidedTriInt(v0, v1, v2, normal, hitPoint, hitDir, t);
            } else {
                hit = IsTriInt(v0, v1, v2, normal, hitPoint, hitDir, t);
            }
            if (hit) {
                if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal)) {
                    *point = hitPoint;
                    *hitNormal = hitDir;
                    *param = t;
                    if (ideal < 0.0f) {
                        return true;
                    }
                }
                best = t;
            }
    }
    return best != 1.0e30f;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", func_0025D5B8__C19cWorldIntersectType);
#ifdef SKIP_ASM
const t4Vector* cWorldIntersectType::func_0025D5B8() const
{
    return &boxCenter;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IsInBox__C19cWorldIntersectTypeRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldIntersectType::IsInBox(const t3Vector& bMin, const t3Vector& bMax) const
{
    const t4Vector& max = boxMax;
    if (max.Vector.X > bMin.Vector.X) {
        const t4Vector& min = boxMin;
        if (min.Vector.X < bMax.Vector.X && max.Vector.Y > bMin.Vector.Y && min.Vector.Y < bMax.Vector.Y &&
            max.Vector.Z > bMin.Vector.Z && min.Vector.Z < bMax.Vector.Z) {
            return true;
        }
    }
    return false;
}

#endif

INCLUDE_ASM("intersect/worldinttypes", IsInBox__C19cWorldIntersectTypeRC8t4VectorT1);

INCLUDE_ASM("intersect/worldinttypes", func_0025D700__C19cWorldIntersectTypeRC8t4VectorT1);
#ifdef SKIP_ASM
bool cWorldIntersectType::func_0025D700(const t4Vector& bMin, const t4Vector& bMax) const
{
    const t4Vector& max = boxMax;
    if (max.Vector.X > bMin.Vector.X) {
        const t4Vector& min = boxMin;
        if (min.Vector.X < bMax.Vector.X && max.Vector.Y > bMin.Vector.Y && min.Vector.Y < bMax.Vector.Y &&
            max.Vector.Z > bMin.Vector.Z && min.Vector.Z < bMax.Vector.Z) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldinttypes", IntersectSubPatch__C19cWorldIntersectTypePC12tPatchRecordffR8t4VectorT4Rf);
#ifdef SKIP_ASM
void cWorldIntersectType::IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point,
                                            t4Vector& normal, float& t) const
{
}
#endif

INCLUDE_ASM("intersect/worldinttypes", func_0025D7A8__19cWorldIntersectTypeRC8t4Vector);
#ifdef SKIP_ASM
bool cWorldIntersectType::func_0025D7A8(const t4Vector& vector)
{
    return false;
}
#endif
