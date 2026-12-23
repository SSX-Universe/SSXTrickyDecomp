#include "common.h"
#ifdef SKIP_ASM
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

#pragma implementation "fe3dwidget.h"
#endif
#include "fe/fe3dstate.h"
#include "fe/fe3dscene.h"

INCLUDE_ASM("_Unknown/tu_002AD250", setActiveDefaultStartData__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::setActiveDefaultStartData()
{
    switch (Unknown20) {
    case 3:
    case 4: {
        t4Vector size;
        unknownSlot37(&size);
        setTweenStart(Unknown20, size);
        break;
    }
    default:
        cFE3DThing::setActiveDefaultStartData();
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", resetActivity__11cFE3DWidget);
#ifdef SKIP_ASM
// Starts a tween: a relative one (kinds 2 and 4) becomes the absolute one, its target worked out from the start.
void cFE3DWidget::resetActivity()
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
    updateActivity();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", updateActivity__11cFE3DWidget);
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
void cFE3DWidget::updateActivity()
{
    if (!Unknown10 || !Unknown20) {
        return;
    }
    if (!Unknown1C) {
        setActiveDefaultStartData();
        resetActivity();
    } else if (!Unknown18) {
        resetActivity();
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
            setActive(0);
        } else if (Unknown2C == 2) {
            Unknown30 = !Unknown30;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", _GLOBAL_$I$setFocus__11cFE3DWidgeti);

void cFE3DWidget::format()
{
}

INCLUDE_ASM("_Unknown/tu_002AD250", isWidget__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isWidget()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", getState__11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DState* cFE3DWidget::getState()
{
    return Unknown0EC;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", setSize__11cFE3DWidgetffff);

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

INCLUDE_ASM("_Unknown/tu_002AD250", getExtent__11cFE3DWidgetP8t4VectorT1);
#ifdef SKIP_ASM
void cFE3DWidget::getExtent(t4Vector* min, t4Vector* max)
{
    t4Vector size;
    min->x() = getPositionPtr()->Vector.X;
    min->y() = getPositionPtr()->Vector.Y;
    min->z() = getPositionPtr()->Vector.Z;
    unknownSlot37(&size);
    max->x() = getPositionPtr()->Vector.X + size.Vector.X;
    max->y() = getPositionPtr()->Vector.Y + size.Vector.Y;
    max->z() = getPositionPtr()->Vector.Z + size.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", setDisabledFocusedColour__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::setDisabledFocusedColour(const tVec4F& value)
{
    Unknown0DC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", setDisabledColour__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::setDisabledColour(const tVec4F& value)
{
    Unknown0CC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", setUnfocusedColour__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::setUnfocusedColour(const tVec4F& value)
{
    Unknown0BC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", setFocusedColour__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::setFocusedColour(const tVec4F& value)
{
    Unknown0AC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", updateColour__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", setEnabled__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", setStatic__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", setFocus__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", isEnabled__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isEnabled()
{
    return Unknown0A8;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", isStatic__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isStatic()
{
    return Unknown0A4;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", isFocused__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::isFocused()
{
    return Unknown0A0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", getParent__11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DWidget::getParent()
{
    return Unknown0F0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", sendInput__11cFE3DWidgetii);
#ifdef SKIP_ASM
void cFE3DWidget::sendInput(int type, int value)
{
    D_00347E10.Unknown00 = type;
    D_00347E10.Index = value;
    D_00347E10.Unknown3C = 1;
    onInput(&D_00347E10);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", onInput__11cFE3DWidgetPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int cFE3DWidget::onInput(const tFE3DUnknown74* message)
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
