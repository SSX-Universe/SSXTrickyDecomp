#include "common.h"
#include "math/vector.h"
#include "render/lightman.h"

INCLUDE_ASM("render/lightman", func_001CD040);

INCLUDE_ASM("render/lightman", func_001CDC78);

INCLUDE_ASM("render/lightman", func_001CDC80);

INCLUDE_ASM("render/lightman", func_001CDFC0);

INCLUDE_ASM("render/lightman", func_001CE000);

INCLUDE_ASM("render/lightman", __tf14cLensFXObjNode);

INCLUDE_ASM("render/lightman", func_001CE058);

INCLUDE_ASM("render/lightman", __dv__C8t3Vectorf);
#ifdef SKIP_ASM
// 86%, see doc/problematic_functions.md
t3Vector t3Vector::operator/(float scale) const
{
    float inverse = 1.0f / scale;
    return t3Vector(Vector.X * inverse, Vector.Y * inverse, Vector.Z * inverse);
}
#endif

INCLUDE_ASM("render/lightman", __ml__C8t3VectorRC8t3Vector);
#ifdef SKIP_ASM
float t3Vector::operator*(const t3Vector& v) const
{
    return Vector.X * v.Vector.X + Vector.Y * v.Vector.Y + Vector.Z * v.Vector.Z;
}
#endif

INCLUDE_ASM("render/lightman", __9cLightMan);
#ifdef SKIP_ASM
cLightMan::cLightMan()
{
    TheLightMan = this;
}
#endif

INCLUDE_ASM("render/lightman", _$_9cLightMan);
#ifdef SKIP_ASM
cLightMan::~cLightMan()
{
    TheLightMan = 0;
}
#endif

INCLUDE_ASM("render/lightman", func_001CE140);

INCLUDE_ASM("render/lightman", func_001CE278);

INCLUDE_ASM("render/lightman", func_001CE310);

void func_001CE3E0()
{
}

void func_001CE3E8()
{
}

void func_001CE3F0()
{
}

void func_001CE3F8()
{
}
