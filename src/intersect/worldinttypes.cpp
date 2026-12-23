#include "intersect/worldinttypes.h"

INCLUDE_ASM("intersect/worldinttypes", func_0025C7C8);

INCLUDE_ASM("intersect/worldinttypes", func_0025D3D8__19cWorldIntersectTypePC14tPolyModelMeshbP8t4VectorT3Pf);
#ifdef SKIP_ASM
// 96.4%, see doc/problematic_functions.md
bool cWorldIntersectType::func_0025D3D8(const tPolyModelMesh* mesh, bool is2Sided, t4Vector* point, t4Vector* hitNormal,
                                        float* param)
{
    t4Vector hitPoint;
    t4Vector hitDir;
    float t;
    int i = 0;
    float ideal = GetIdealParam();
    float best = 1.0e30f;
    if (mesh->NumFaces > 0) {
        do {
            const int* face = mesh->Face[i];
            const t4Vector* v0 = &mesh->Vertex[face[0]];
            const t4Vector* v1 = &mesh->Vertex[face[1]];
            const t4Vector* v2 = &mesh->Vertex[face[2]];
            const t4Vector* normal = &mesh->Normal[i];
            bool hit;
            if (is2Sided) {
                hit = Is2SidedTriInt(*v0, *v1, *v2, *normal, hitPoint, hitDir, t);
            } else {
                hit = IsTriInt(*v0, *v1, *v2, *normal, hitPoint, hitDir, t);
            }
            if (hit) {
                if (__builtin_fabsf(t - ideal) < __builtin_fabsf(best - ideal)) {
                    *point = hitPoint;
                    *hitNormal = hitDir;
                    *param = t;
                    if (ideal < 0.0f) {
                        return true;
                    }
                }
                best = t;
            }
            i++;
        } while (i < mesh->NumFaces);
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
#ifdef SKIP_ASM
bool cWorldIntersectType::IsInBox(const t4Vector& bMin, const t4Vector& bMax) const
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

INCLUDE_ASM("intersect/worldinttypes", func_0025D7A0__19cWorldIntersectType);
#ifdef SKIP_ASM
void cWorldIntersectType::func_0025D7A0()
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
