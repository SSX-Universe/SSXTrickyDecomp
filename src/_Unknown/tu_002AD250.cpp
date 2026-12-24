#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidget.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#endif
#ifdef SKIP_ASM
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif
#include "fe/fe3dstate.h"

INCLUDE_RODATA("_Unknown/tu_002AD250", D_003B5DB0);

INCLUDE_ASM("_Unknown/tu_002AD250", setActiveDefaultStartData__11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWidget::setActiveDefaultStartData()
{
    switch (TweenKind) {
    case 3:
    case 4: {
        t4Vector size;
        unknownSlot37(&size);
        setTweenStart(TweenKind, size);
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
    switch (TweenKind) {
    case 2:
        TweenKind = 1;
        Unknown50 += Unknown40;
        break;
    case 4:
        TweenKind = 3;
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
    TweenTime = 0;
    TweenReversed = 0;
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
    if (!Active || !TweenKind) {
        return;
    }
    if (!Unknown1C) {
        setActiveDefaultStartData();
        resetActivity();
    } else if (!Unknown18) {
        resetActivity();
    }
    float t = static_cast<float>(TweenTime) / static_cast<float>(TweenDuration);
    const t4Vector* from;
    const t4Vector* to;
    if (TweenReversed == 0) {
        to = &Unknown50;
        from = &Unknown40;
    } else {
        to = &Unknown40;
        from = &Unknown50;
    }
    switch (TweenKind) {
    case 1: {
        t4Vector position = (1.0f - t) * *from + t * *to;
        t4Vector offset = position - Position;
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
    TweenTime++;
    if (TweenTime > TweenDuration) {
        TweenTime = 0;
        if (Unknown2C == 0) {
            setActive(0);
        } else if (Unknown2C == 2) {
            TweenReversed = !TweenReversed;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", _GLOBAL_$I$setActiveDefaultStartData__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", format__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", isWidget__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", getState__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", setSize__11cFE3DWidgetffff);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot38__11cFE3DWidgetRC8t4Vector);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot37__11cFE3DWidgetP8t4Vector);

INCLUDE_ASM("_Unknown/tu_002AD250", getExtent__11cFE3DWidgetP8t4VectorT1);

INCLUDE_ASM("_Unknown/tu_002AD250", setDisabledFocusedColour__11cFE3DWidgetRC6tVec4F);

INCLUDE_ASM("_Unknown/tu_002AD250", setDisabledColour__11cFE3DWidgetRC6tVec4F);

INCLUDE_ASM("_Unknown/tu_002AD250", setUnfocusedColour__11cFE3DWidgetRC6tVec4F);

INCLUDE_ASM("_Unknown/tu_002AD250", setFocusedColour__11cFE3DWidgetRC6tVec4F);

INCLUDE_ASM("_Unknown/tu_002AD250", updateColour__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", setEnabled__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", setStatic__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", setFocus__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", isEnabled__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", isStatic__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", isFocused__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", getParent__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", sendInput__11cFE3DWidgetii);

INCLUDE_ASM("_Unknown/tu_002AD250", onInput__11cFE3DWidgetPC14tFE3DUnknown74);

INCLUDE_ASM("_Unknown/tu_002AD250", _$_11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", __11cFE3DWidgetP10cFE3DStateP11cFE3DWidget);

INCLUDE_RODATA("_Unknown/tu_002AD250", _vt$11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", __tf11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADCB8);
