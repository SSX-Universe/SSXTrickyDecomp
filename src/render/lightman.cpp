#include "common.h"
#include "math/vector.h"
#include "object/lensfx.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("render/lightman", func_001CD040__14cLensFXObjNode);

INCLUDE_ASM("render/lightman", func_001CDC78__14cLensFXObjNode);
#ifdef SKIP_ASM
void cLensFXObjNode::func_001CDC78()
{
    func_001CDC80();
}
#endif

INCLUDE_ASM("render/lightman", func_001CDC80__14cLensFXObjNode);
#ifdef SKIP_ASM
// 98%, see doc/problematic_functions.md
// Tests the depth of the ready buffer's suns and halos, then draws them if any can be seen.
void cLensFXObjNode::func_001CDC80()
{
    int buffer = ReadyBuffer;
    if (buffer >= 0) {
        bool visible = false;
        for (int view = 0; view < NumViews[buffer]; view++) {
            tLensSun* sun = &Suns[buffer][view];
            if (sun->Active) {
                sun->Visibility = unknownSlot9(sun->Unknown20, sun->Unknown34, sun->Unknown24);
                if (sun->Visibility != 0.0f) {
                    visible = true;
                }
            }
            for (int i = 0; i < NumHalos[buffer][view]; i++) {
                tLensHalo* halo = &Halos[buffer][view][i];
                if (halo->Active) {
                    halo->Visibility = unknownSlot9(halo->Unknown20, halo->Unknown34, halo->Unknown24);
                    if (halo->Visibility != 0.0f) {
                        visible = true;
                    }
                }
            }
        }
        if (visible) {
            unknownSlot10();
            for (int view = 0; view < NumViews[buffer]; view++) {
                unknownSlot11(&Views[buffer][view]);
                tLensSun* sun = &Suns[buffer][view];
                if (sun->Active) {
                    unknownSlot13(sun);
                }
                for (int i = 0; i < NumHalos[buffer][view]; i++) {
                    unknownSlot12(&Halos[buffer][view][i]);
                }
                unknownSlot14();
            }
            unknownSlot15();
        }
    }
}
#endif

INCLUDE_ASM("render/lightman", func_001CDFC0__14cLensFXObjNodef);
#ifdef SKIP_ASM
// 30%, see doc/problematic_functions.md
void cLensFXObjNode::func_001CDFC0(float intensity)
{
    if (intensity < 0.0f) {
        intensity = 0.0f;
    } else if (1.0f < intensity) {
        intensity = 1.0f;
    }
    Intensity = intensity;
}
#endif

INCLUDE_ASM("render/lightman", func_001CE000__14cLensFXObjNode);
#ifdef SKIP_ASM
float cLensFXObjNode::func_001CE000()
{
    return Intensity;
}
#endif

INCLUDE_ASM("render/lightman", __tf14cLensFXObjNode);

INCLUDE_ASM("render/lightman", func_001CE058);

INCLUDE_ASM("render/lightman", __dv__C8t3Vectorf);
#ifdef SKIP_ASM
// 85%, see doc/problematic_functions.md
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

INCLUDE_ASM("render/lightman", func_001CE140__FP14tLightMatricesPC8t4VectorT1T1T1T1T1T1);

INCLUDE_ASM("render/lightman", func_001CE278__FP10tLightMats);
#ifdef SKIP_ASM
// 97%, see doc/problematic_functions.md
// Clears the light directions and sets the colours to full ambient.
void func_001CE278(tLightMats* mats)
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
