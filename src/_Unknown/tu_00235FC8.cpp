#include "common.h"

#ifdef SKIP_ASM
#include "intersect/worldboarder.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", __18cBoarderSphereTree);
#ifdef SKIP_ASM
cBoarderSphereTree::cBoarderSphereTree()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", __18cBoarderSphereTreeRC18cBoarderSphereTree);
#ifdef SKIP_ASM
cBoarderSphereTree::cBoarderSphereTree(const cBoarderSphereTree& other)
{
    *this = other;
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", func_00236050__18cBoarderSphereTreef);
#ifdef SKIP_ASM
// Sets the spheres' radii and turns them all on; the bounding sphere's radius is 100 times size.
void cBoarderSphereTree::func_00236050(float size)
{
    sphMask = 0xFFFFFFFF;
    Count = 18;
    MEM_fill(Spheres, 0, sizeof(Spheres));
    Spheres[0].Radius = 25.0f;
    Spheres[1].Radius = 20.0f;
    Spheres[2].Radius = 15.0f;
    Spheres[3].Radius = 15.0f;
    Spheres[4].Radius = 15.0f;
    Spheres[5].Radius = 15.0f;
    Spheres[6].Radius = 10.0f;
    Spheres[7].Radius = 10.0f;
    Spheres[8].Radius = 25.0f;
    Spheres[9].Radius = 25.0f;
    Spheres[10].Radius = 20.0f;
    Spheres[11].Radius = 20.0f;
    Spheres[12].Radius = 30.0f;
    Spheres[13].Radius = 30.0f;
    Spheres[14].Radius = 20.0f;
    Spheres[15].Radius = 20.0f;
    Spheres[16].Radius = 20.0f;
    Spheres[17].Radius = 20.0f;
    boundRad = size * 100.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", func_00236128__18cBoarderSphereTreeP8t4Matrix);
#ifdef SKIP_ASM
void cBoarderSphereTree::func_00236128(t4Matrix* bones)
{
    Bones = bones;
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", __as__18cBoarderSphereTreeRC18cBoarderSphereTree);
#ifdef SKIP_ASM
// Copies the bounding sphere and all 18 spheres.
cBoarderSphereTree& cBoarderSphereTree::operator=(const cBoarderSphereTree& other)
{
    Bones = other.Bones;
    boundRad = other.boundRad;
    boundCen = other.boundCen;
    Count = other.Count;
    sphMask = other.sphMask;
    MEM_copy(Spheres, other.Spheres, sizeof(Spheres));
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", _$_18cBoarderSphereTree);
#ifdef SKIP_ASM
cBoarderSphereTree::~cBoarderSphereTree()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", Update__18cBoarderSphereTree);
#ifdef SKIP_ASM
// Descriptive name: where a bone is.
static inline t4Vector bonePosition(const t4Matrix& bone)
{
    t4Vector position = bone.Rows[3];
    return position;
}

// Descriptive name: the point halfway between two.
static inline t4Vector midpoint(const t4Vector& a, const t4Vector& b)
{
    return 0.5f * (a + b);
}

// Descriptive name: the point at a distance from another in a direction.
static inline t4Vector pointAlong(const t4Vector& start, const t4Vector& direction, float distance)
{
    return start + distance * direction;
}

// Moves the spheres to the bones; the last four lie on the line through spheres 12 and 13.
void cBoarderSphereTree::Update()
{
    Spheres[0].Center = bonePosition(Bones[2]);
    Spheres[1].Center = bonePosition(Bones[4]);
    Spheres[2].Center = bonePosition(Bones[6]);
    Spheres[3].Center = bonePosition(Bones[10]);
    Spheres[4].Center = bonePosition(Bones[7]);
    Spheres[5].Center = bonePosition(Bones[11]);
    Spheres[6].Center = bonePosition(Bones[8]);
    Spheres[7].Center = bonePosition(Bones[12]);
    Spheres[8].Center = bonePosition(Bones[13]);
    Spheres[9].Center = bonePosition(Bones[16]);
    Spheres[10].Center = bonePosition(Bones[14]);
    Spheres[11].Center = bonePosition(Bones[17]);
    Spheres[12].Center = bonePosition(Bones[15]);
    Spheres[13].Center = bonePosition(Bones[18]);
    boundCen = midpoint(Spheres[8].Center, Spheres[9].Center);
    t4Vector direction = !(Spheres[12].Center - Spheres[13].Center);
    t4Vector middle = midpoint(Spheres[12].Center, Spheres[13].Center);
    Spheres[14].Center = pointAlong(middle, direction, 70.0f);
    Spheres[15].Center = pointAlong(middle, direction, -70.0f);
    Spheres[16].Center = pointAlong(middle, direction, 45.0f);
    Spheres[17].Center = pointAlong(middle, direction, -45.0f);
    for (int i = 0; i < Count; i++) {
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", ApplyOffset__18cBoarderSphereTreeRC8t4Vector);
#ifdef SKIP_ASM
void cBoarderSphereTree::ApplyOffset(const t4Vector& offset)
{
    boundCen += offset;
    for (int i = 0; i < Count; i++) {
        Spheres[i].Center += offset;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00235FC8", ApplyTransform__18cBoarderSphereTreeRC8t4Matrix);
#ifdef SKIP_ASM
// Moves the bounding sphere and every collision sphere by a matrix.
void cBoarderSphereTree::ApplyTransform(const t4Matrix& matrix)
{
    boundCen = matrix * boundCen;
    for (int i = 0; i < Count; i++) {
        Spheres[i].Center = matrix * Spheres[i].Center;
    }
}
#endif
