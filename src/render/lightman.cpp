#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "render/lightman.h"
#include "render/lightmangeneric.h"
#include "render/graphicsman.h"
#include "math/matrix.h"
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

INCLUDE_ASM("render/lightman", setLightMats__FP10tLightMatsPC8t4VectorT1T1T1T1T1T1);
#ifdef SKIP_ASM
// The directions are the columns of the first matrix, the colours the rows of the second; a colour's first component goes
// last.
void setLightMats(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2, const t4Vector* colour2)
{
    mats->Matrix0.Rows[0].Vector.X = direction0->Vector.X;
    mats->Matrix0.Rows[1].Vector.X = direction0->Vector.Y;
    mats->Matrix0.Rows[2].Vector.X = direction0->Vector.Z;
    mats->Matrix0.Rows[3].Vector.X = 0.0f;
    mats->Matrix0.Rows[0].Vector.Y = direction1->Vector.X;
    mats->Matrix0.Rows[1].Vector.Y = direction1->Vector.Y;
    mats->Matrix0.Rows[2].Vector.Y = direction1->Vector.Z;
    mats->Matrix0.Rows[3].Vector.Y = 0.0f;
    mats->Matrix0.Rows[0].Vector.Z = direction2->Vector.X;
    mats->Matrix0.Rows[1].Vector.Z = direction2->Vector.Y;
    mats->Matrix0.Rows[2].Vector.Z = direction2->Vector.Z;
    mats->Matrix0.Rows[3].Vector.Z = 0.0f;
    mats->Matrix0.Rows[0].Vector.W = 0.0f;
    mats->Matrix0.Rows[1].Vector.W = 0.0f;
    mats->Matrix0.Rows[2].Vector.W = 0.0f;
    mats->Matrix0.Rows[3].Vector.W = 1.0f;
    mats->Matrix1.Rows[0].Vector.X = colour0->Vector.Y;
    mats->Matrix1.Rows[1].Vector.X = colour1->Vector.Y;
    mats->Matrix1.Rows[2].Vector.X = colour2->Vector.Y;
    mats->Matrix1.Rows[3].Vector.X = ambient->Vector.Y;
    mats->Matrix1.Rows[0].Vector.Y = colour0->Vector.Z;
    mats->Matrix1.Rows[1].Vector.Y = colour1->Vector.Z;
    mats->Matrix1.Rows[2].Vector.Y = colour2->Vector.Z;
    mats->Matrix1.Rows[3].Vector.Y = ambient->Vector.Z;
    mats->Matrix1.Rows[0].Vector.Z = colour0->Vector.W;
    mats->Matrix1.Rows[1].Vector.Z = colour1->Vector.W;
    mats->Matrix1.Rows[2].Vector.Z = colour2->Vector.W;
    mats->Matrix1.Rows[3].Vector.Z = ambient->Vector.W;
    mats->Matrix1.Rows[0].Vector.W = colour0->Vector.X;
    mats->Matrix1.Rows[1].Vector.W = colour1->Vector.X;
    mats->Matrix1.Rows[2].Vector.W = colour2->Vector.X;
    mats->Matrix1.Rows[3].Vector.W = ambient->Vector.X;
    mats->Matrix1 *= 128.0f;
}
#endif

INCLUDE_ASM("render/lightman", clearLightMats__FP10tLightMats);
#ifdef SKIP_ASM
// Clears the light directions and sets the colours to full ambient.
void clearLightMats(tLightMats* mats)
{
    mats->Matrix0.Rows[0].Vector.X = 0.0f;
    mats->Matrix0.Rows[1].Vector.X = 0.0f;
    mats->Matrix0.Rows[2].Vector.X = 0.0f;
    mats->Matrix0.Rows[3].Vector.X = 0.0f;
    mats->Matrix0.Rows[0].Vector.Y = 0.0f;
    mats->Matrix0.Rows[1].Vector.Y = 0.0f;
    mats->Matrix0.Rows[2].Vector.Y = 0.0f;
    mats->Matrix0.Rows[3].Vector.Y = 0.0f;
    mats->Matrix0.Rows[0].Vector.Z = 0.0f;
    mats->Matrix0.Rows[1].Vector.Z = 0.0f;
    mats->Matrix0.Rows[2].Vector.Z = 0.0f;
    mats->Matrix0.Rows[3].Vector.Z = 0.0f;
    mats->Matrix0.Rows[0].Vector.W = 0.0f;
    mats->Matrix0.Rows[1].Vector.W = 0.0f;
    mats->Matrix0.Rows[2].Vector.W = 0.0f;
    mats->Matrix0.Rows[3].Vector.W = 1.0f;
    mats->Matrix1.Rows[0].Vector.X = 0.0f;
    mats->Matrix1.Rows[1].Vector.X = 0.0f;
    mats->Matrix1.Rows[2].Vector.X = 0.0f;
    mats->Matrix1.Rows[3].Vector.X = 128.0f;
    mats->Matrix1.Rows[0].Vector.Y = 0.0f;
    mats->Matrix1.Rows[1].Vector.Y = 0.0f;
    mats->Matrix1.Rows[2].Vector.Y = 0.0f;
    mats->Matrix1.Rows[3].Vector.Y = 128.0f;
    mats->Matrix1.Rows[0].Vector.Z = 0.0f;
    mats->Matrix1.Rows[1].Vector.Z = 0.0f;
    mats->Matrix1.Rows[2].Vector.Z = 0.0f;
    mats->Matrix1.Rows[3].Vector.Z = 128.0f;
    mats->Matrix1.Rows[0].Vector.W = 0.0f;
    mats->Matrix1.Rows[1].Vector.W = 0.0f;
    mats->Matrix1.Rows[2].Vector.W = 0.0f;
    mats->Matrix1.Rows[3].Vector.W = 128.0f;
}
#endif

INCLUDE_ASM("render/lightman", turnLightMats__FP10tLightMatsPC8t4Matrix);
#ifdef SKIP_ASM
// Turns the light directions by a model's matrix, whose position is left out.
void turnLightMats(tLightMats* mats, const t4Matrix* transform)
{
    {
        t4Matrix product = *transform * mats->Matrix0;
        mats->Matrix0.Rows[0] = product.Rows[0];
        mats->Matrix0.Rows[1] = product.Rows[1];
        mats->Matrix0.Rows[2] = product.Rows[2];
    }
    mats->Matrix0.Rows[3] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("render/lightman", ClearChannel__9cLightMani);

INCLUDE_ASM("render/lightman", SetChannel__9cLightManii);

INCLUDE_ASM("render/lightman", LoadLight__9cLightManii);

INCLUDE_ASM("render/lightman", CreateAmbient__9cLightManiRC5tARGBf);

INCLUDE_ASM("render/lightman", getTheLightMan__9cLightMan);

INCLUDE_RODATA("render/lightman", _vt$9cLightMan);

INCLUDE_ASM("render/lightman", __tf9cLightMan);

INCLUDE_ASM("render/lightman", func_001CE450);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "render/lightman.h"

cLightMan* cLightMan::TheLightMan = 0;
