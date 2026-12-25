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

// Descriptive name: one column of a matrix, X to W.
#define SET_COLUMN(matrix, column, value0, value1, value2, value3) \
    { \
        matrix.Rows[0].Vector.column = value0; \
        matrix.Rows[1].Vector.column = value1; \
        matrix.Rows[2].Vector.column = value2; \
        matrix.Rows[3].Vector.column = value3; \
    }

INCLUDE_ASM("render/lightman", setLightMats__FP10tLightMatsPC8t4VectorT1T1T1T1T1T1);
#ifdef SKIP_ASM
// The directions are the columns of the first matrix, the colours the rows of the second; a colour's first component goes
// last.
void setLightMats(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2, const t4Vector* colour2)
{
    SET_COLUMN(mats->Directions, X, direction0->Vector.X, direction0->Vector.Y, direction0->Vector.Z, 0.0f);
    SET_COLUMN(mats->Directions, Y, direction1->Vector.X, direction1->Vector.Y, direction1->Vector.Z, 0.0f);
    SET_COLUMN(mats->Directions, Z, direction2->Vector.X, direction2->Vector.Y, direction2->Vector.Z, 0.0f);
    SET_COLUMN(mats->Directions, W, 0.0f, 0.0f, 0.0f, 1.0f);
    SET_COLUMN(mats->Colours, X, colour0->Vector.Y, colour1->Vector.Y, colour2->Vector.Y, ambient->Vector.Y);
    SET_COLUMN(mats->Colours, Y, colour0->Vector.Z, colour1->Vector.Z, colour2->Vector.Z, ambient->Vector.Z);
    SET_COLUMN(mats->Colours, Z, colour0->Vector.W, colour1->Vector.W, colour2->Vector.W, ambient->Vector.W);
    SET_COLUMN(mats->Colours, W, colour0->Vector.X, colour1->Vector.X, colour2->Vector.X, ambient->Vector.X);
    mats->Colours *= 128.0f;
}
#endif

INCLUDE_ASM("render/lightman", clearLightMats__FP10tLightMats);
#ifdef SKIP_ASM
// Clears the light directions and sets the colours to full ambient.
void clearLightMats(tLightMats* mats)
{
    SET_COLUMN(mats->Directions, X, 0.0f, 0.0f, 0.0f, 0.0f);
    SET_COLUMN(mats->Directions, Y, 0.0f, 0.0f, 0.0f, 0.0f);
    SET_COLUMN(mats->Directions, Z, 0.0f, 0.0f, 0.0f, 0.0f);
    SET_COLUMN(mats->Directions, W, 0.0f, 0.0f, 0.0f, 1.0f);
    SET_COLUMN(mats->Colours, X, 0.0f, 0.0f, 0.0f, 128.0f);
    SET_COLUMN(mats->Colours, Y, 0.0f, 0.0f, 0.0f, 128.0f);
    SET_COLUMN(mats->Colours, Z, 0.0f, 0.0f, 0.0f, 128.0f);
    SET_COLUMN(mats->Colours, W, 0.0f, 0.0f, 0.0f, 128.0f);
}
#endif

INCLUDE_ASM("render/lightman", turnLightMats__FP10tLightMatsPC8t4Matrix);
#ifdef SKIP_ASM
// Turns the light directions by a model's matrix, whose position is left out.
void turnLightMats(tLightMats* mats, const t4Matrix* transform)
{
    {
        t4Matrix product = *transform * mats->Directions;
        mats->Directions.Rows[0] = product.Rows[0];
        mats->Directions.Rows[1] = product.Rows[1];
        mats->Directions.Rows[2] = product.Rows[2];
    }
    mats->Directions.Rows[3] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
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
