#include "common.h"
#ifdef SKIP_ASM
#include "intersect/worldboarder.h"
#include "string.h"

extern const float D_003A3F68[18]; // the masses of a boarder's collision spheres
#endif

INCLUDE_ASM("_Unknown/tu_00236530", func_00236530__FPC18cBoarderSphereTreeRfR8t4VectorPf);
#ifdef SKIP_ASM
// Adds up a boarder's collision spheres: their mass, its centre and the inertia matrix about it.
void func_00236530(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia)
{
    mass = 0.0f;
    center = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    MEM_fill(inertia, 0, 9 * sizeof(float));
    for (int i = 0; i < spheres->Count; i++) {
        mass += D_003A3F68[i];
        center += spheres->Spheres[i].Center * D_003A3F68[i];
    }
    center /= mass;
    for (int i = 0; i < spheres->Count; i++) {
        float weight = D_003A3F68[i];
        t3vect at;
        t4Vector offset = spheres->Spheres[i].Center - center;
        at = *reinterpret_cast<const t3vect*>(&offset);
        inertia[0] += weight * (at.Vector.Y * at.Vector.Y + at.Vector.Z * at.Vector.Z);
        inertia[4] += weight * (at.Vector.Z * at.Vector.Z + at.Vector.X * at.Vector.X);
        inertia[8] += weight * (at.Vector.X * at.Vector.X + at.Vector.Y * at.Vector.Y);
        inertia[3] -= weight * (at.Vector.X * at.Vector.Y);
        inertia[6] -= weight * (at.Vector.X * at.Vector.Z);
        inertia[1] -= weight * (at.Vector.X * at.Vector.Y);
        inertia[7] -= weight * (at.Vector.Y * at.Vector.Z);
        inertia[2] -= weight * (at.Vector.X * at.Vector.Z);
        inertia[5] -= weight * (at.Vector.Y * at.Vector.Z);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00236530", D_003A3F68);

