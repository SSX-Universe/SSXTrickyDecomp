#include "common.h"
#ifdef SKIP_ASM
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

#pragma implementation "fe3dwidget.h"
#endif
#include "fe/fe3dstate.h"
#include "fe/fe3dscene.h"

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot5__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot5()
{
    switch (Unknown20) {
    case 3:
    case 4: {
        t4Vector size;
        unknownSlot37(&size);
        func_002AC348(Unknown20, size);
        break;
    }
    default:
        cFE3DThing::unknownSlot5();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot7__11cFE3DWidget);
#ifdef SKIP_ASM
// Starts a tween: a relative one (kinds 2 and 4) becomes the absolute one, its target worked out from the start.
void cFE3DWidget::unknownSlot7()
{
    switch (Unknown20) {
    case 2:
        Unknown20 = 1;
        Unknown50 += Unknown40;
        break;
    case 4:
        Unknown20 = 3;
        Unknown50.Vector.X *= Unknown40.Vector.X;
        Unknown50.Vector.Y *= Unknown40.Vector.Y;
        Unknown50.Vector.Z *= Unknown40.Vector.Z;
        break;
    case 0:
    case 1:
    case 3:
    case 5:
        break;
    default:
        return;
    }
    Unknown18 = 1;
    Unknown24 = 0;
    Unknown30 = 0;
    unknownSlot8();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot8__11cFE3DWidget);
#ifdef SKIP_ASM
// Descriptive names.
static inline float clamp(float x, float low, float high) { return x < low ? low : high < x ? high : x; }

static inline void clampColour(tVec4F& colour, float low, float high)
{
    colour.Y = clamp(colour.Y, low, high);
    colour.Z = clamp(colour.Z, low, high);
    colour.W = clamp(colour.W, low, high);
    colour.X = clamp(colour.X, low, high);
}

// Steps the tween: 1 moves the widget, 3 sets its size and 5 its colour.
void cFE3DWidget::unknownSlot8()
{
    if (!Unknown10 || !Unknown20) {
        return;
    }
    if (!Unknown1C) {
        unknownSlot5();
        unknownSlot7();
    } else if (!Unknown18) {
        unknownSlot7();
    }
    float t = static_cast<float>(Unknown24) / static_cast<float>(Unknown28);
    const t4Vector* from;
    const t4Vector* to;
    if (Unknown30 == 0) {
        to = &Unknown50;
        from = &Unknown40;
    } else {
        to = &Unknown40;
        from = &Unknown50;
    }
    switch (Unknown20) {
    case 1: {
        t4Vector position = (1.0f - t) * *from + t * *to;
        t4Vector offset = position - Unknown80;
        offset.Vector.W = 1.0f;
        unknownSlot13(offset);
        break;
    }
    case 3: {
        t4Vector size;
        unknownSlot37(&size);
        t4Vector next = (1.0f - t) * *from + t * *to;
        unknownSlot38(next);
        break;
    }
    case 5: {
        tVec4F colour;
        colour.X = from->Vector.X + (to->Vector.X - from->Vector.X) * t;
        colour.Y = from->Vector.Y + (to->Vector.Y - from->Vector.Y) * t;
        colour.Z = from->Vector.Z + (to->Vector.Z - from->Vector.Z) * t;
        colour.W = from->Vector.W + (to->Vector.W - from->Vector.W) * t;
        clampColour(colour, 0.0f, 1.0f);
        unknownSlot9(colour);
        break;
    }
    default:
        return;
    }
    Unknown24++;
    if (Unknown24 > Unknown28) {
        Unknown24 = 0;
        if (Unknown2C == 0) {
            unknownSlot3(0);
        } else if (Unknown2C == 2) {
            Unknown30 = !Unknown30;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", _GLOBAL_$I$unknownSlot29__11cFE3DWidgeti);

void cFE3DWidget::unknownSlot39()
{
}

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot15__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::unknownSlot15()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD7E0__11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DState* cFE3DWidget::func_002AD7E0()
{
    return Unknown0EC;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD7E8__11cFE3DWidgetffff);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot38__11cFE3DWidgetRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot38(const t4Vector& value)
{
    Unknown100 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot37__11cFE3DWidgetP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot37(t4Vector* out)
{
    *out = Unknown100;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot36__11cFE3DWidgetP8t4VectorT1);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot36(t4Vector* min, t4Vector* max)
{
    t4Vector size;
    min->x() = func_002ACBB0()->Vector.X;
    min->y() = func_002ACBB0()->Vector.Y;
    min->z() = func_002ACBB0()->Vector.Z;
    unknownSlot37(&size);
    max->x() = func_002ACBB0()->Vector.X + size.Vector.X;
    max->y() = func_002ACBB0()->Vector.Y + size.Vector.Y;
    max->z() = func_002ACBB0()->Vector.Z + size.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot35__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot35(const tVec4F& value)
{
    Unknown0DC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot34__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot34(const tVec4F& value)
{
    Unknown0CC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot33__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot33(const tVec4F& value)
{
    Unknown0BC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot32__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot32(const tVec4F& value)
{
    Unknown0AC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD988__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot31__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot30__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot29__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA38__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA38()
{
    return Unknown0A8;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA40__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA40()
{
    return Unknown0A4;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA48__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA48()
{
    return Unknown0A0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA50__11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DWidget::func_002ADA50()
{
    return Unknown0F0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA58__11cFE3DWidgetii);
#ifdef SKIP_ASM
void cFE3DWidget::func_002ADA58(int type, int value)
{
    D_00347E10.Unknown00 = type;
    D_00347E10.Index = value;
    D_00347E10.Unknown3C = 1;
    unknownSlot28(&D_00347E10);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot28__11cFE3DWidgetPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int cFE3DWidget::unknownSlot28(const tFE3DUnknown74* message)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", _$_11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget::~cFE3DWidget()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", __11cFE3DWidgetP10cFE3DStateP11cFE3DWidget);

INCLUDE_RODATA("_Unknown/tu_002AD250", _vt$11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", __tf11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADCB8);
