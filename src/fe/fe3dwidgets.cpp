// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "fe3dwidgets.h"
#pragma implementation "fe3dwentry.h"
#endif
#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "_Unknown/tu_0026CDC8.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "main/lessonman.h"
#include "ui/overlayman_callees.h"
#include "main/memcard.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"
#include "ui/overlayrecord.h"
#include <string.h>

void* getOverlay(void* object, int index);         // the overlay record of an icon
void func_001FC728(void* record, float a, float b, float c, float d, int arg, float tileWidth, float tileHeight);
// The same with a colour for each corner.
void drawPictureTiled(void* record, float x, float y, float width, float height, int flags, float tileWidth,
                   float tileHeight, const tVec4F& corner0, const tVec4F& corner1, const tVec4F& corner2,
                   const tVec4F& corner3);
unsigned short* copyTextPart(unsigned short* out, const unsigned short* text, int count);

#ifdef SKIP_ASM
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

static tVec4F D_003D3700(1.0f, 0.8f, 0.1f, 0.1f);
static tVec4F D_003D36F0(1.0f, 1.0f, 1.0f, 1.0f); // white
#endif
extern float D_00348464; // the width and the height of a cell of the name entry
extern float D_00348468;
// Descriptive name: The scale of the text in the front end name entry's last cell.
extern float kNameEntryLastCellScale; // the scale of its last cell's text
extern unsigned short D_00337E48; // '~': starts a heading of the scrolling text
extern unsigned short D_00337E50; // '-': starts a line that the scrolling text leaves empty

// Width of a string in a font at a scale (the 8-bit and the 16-bit version); the vector, when given, receives the extent.

// The characters a name can hold, in the order the name entry cycles through them.
extern const char D_003B7F58[];

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown60));
    func_001FC178(getOverlay(this, Unknown110), Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X,
                  Unknown100.Vector.Y, Unknown114);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setIcon__9cFE3DIconffi);
#ifdef SKIP_ASM
void cFE3DIcon::setIcon(float x, float y, int value)
{
    unknownSlot30(1);
    unknownSlot38(t4Vector(x, y, 0.0f, 0.0f));
    Unknown110 = value;
    Unknown114 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002ADE40__9cFE3DIconiiff);
#ifdef SKIP_ASM
// Shows an icon at a size and starts its colour pulsing.
void cFE3DIcon::func_002ADE40(int icon, int duration, float x, float y)
{
    unknownSlot38(t4Vector(x, y, 0, 0));
    Unknown110 = icon;
    unknownSlot9(D_003D36F0);
    setTweenStart(5, reinterpret_cast<const t4Vector&>(D_003D3700));
    setTween(5, reinterpret_cast<const t4Vector&>(D_003D36F0), duration, 0);
    unknownSlot3(0);
    Unknown114 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF18__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::func_002ADF18()
{
    func_002ADE40(3, 0xF, 18.0f, 18.0f);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF30__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::func_002ADF30()
{
    func_002ADE40(4, 0xF, 18.0f, 18.0f);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF48__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::func_002ADF48()
{
    func_002ADE40(3, 0xF, 18.0f, 18.0f);
    Unknown114 = 0x11;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF88__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::func_002ADF88()
{
    func_002ADE40(3, 0xF, 18.0f, 18.0f);
    Unknown114 = 0x10;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__14cFE3DTiledIcon);
#ifdef SKIP_ASM
void cFE3DTiledIcon::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown60));
    func_001FC728(getOverlay(this, Unknown110), Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X,
                  Unknown100.Vector.Y, Unknown114, Unknown120, Unknown124);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002AE098__11cFE3DWEntryii);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002AE098(int icon, int text)
{
    cFE3DIcon* iconWidget = static_cast<cFE3DIcon*>(Unknown110);
    float width = static_cast<tOverlayRecord*>(getOverlay(this, icon))->ScaleX;
    float height = static_cast<tOverlayRecord*>(getOverlay(this, icon))->ScaleY;
    if (width > 17.0f) {
        width = 17.0f;
    }
    if (height > 17.0f) {
        height = 17.0f;
    }
    iconWidget->setIcon(width, height, icon);
    iconWidget->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    cFE3DWSingleLineText* line = static_cast<cFE3DWSingleLineText*>(Unknown114);
    Unknown118 = 5.0f;
    line->setUnicodeStringByID(text);
    line->Unknown118 = 0.7f;
    line->Unknown114 = 0;
    line->unknownSlot9(tVec4F(1.0f, 0, 0, 0));
    Unknown120 = t4Vector(0, height, 0, 1.0f);
    Unknown11C = 1;
    Unknown140 = t4Vector(0, height, 0, 1.0f);
    Unknown130 = 2;
    Unknown118 = 4.0f;
    unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002AE230__11cFE3DWEntryii);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002AE230(int icon, int text)
{
    cFE3DIcon* iconWidget = static_cast<cFE3DIcon*>(Unknown114);
    float width = static_cast<tOverlayRecord*>(getOverlay(this, icon))->ScaleX;
    float height = static_cast<tOverlayRecord*>(getOverlay(this, icon))->ScaleY;
    if (width > 17.0f) {
        width = 17.0f;
    }
    if (height > 17.0f) {
        height = 17.0f;
    }
    iconWidget->setIcon(width, height, icon);
    iconWidget->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    cFE3DWSingleLineText* line = static_cast<cFE3DWSingleLineText*>(Unknown110);
    line->setUnicodeStringByID(text);
    line->Unknown118 = 0.7f;
    line->Unknown114 = 0;
    line->unknownSlot9(tVec4F(1.0f, 0, 0, 0));
    Unknown120 = t4Vector(0, height + 1.0f, 0, 1.0f);
    Unknown11C = 1;
    Unknown140 = t4Vector(0, height + 1.0f, 0, 1.0f);
    Unknown130 = 2;
    Unknown118 = 4.0f;
    unknownSlot39();
}
#endif

#ifdef SKIP_ASM
// Descriptive name: moves a widget to a place, through its slot 13. Retail has it in line here and in cFE3DWEntry's slot 39;
// cFE3DThing::setPosition does the same but is called.
inline void moveWidget(cFE3DWidget* widget, const t4Vector& place)
{
    t4Vector offset = place - widget->Unknown80;
    offset.w() = 1.0f;
    widget->unknownSlot13(offset);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", placeArrows__16cFE3DProgressBar);
#ifdef SKIP_ASM
// Shows the two arrow widgets at the ends of the bar, each only while the value can still move that way.
void cFE3DProgressBar::placeArrows()
{
    if (!Unknown188 && !Unknown18C) {
        return;
    }
    float x = Unknown80.Vector.X + Unknown100.Vector.X * 0.5f;
    float y = Unknown80.Vector.Y + Unknown100.Vector.Y * 0.5f;
    if (Unknown188) {
        if (Unknown160 <= Unknown154) {
            Unknown188->unknownSlot4(0);
        } else {
            Unknown188->unknownSlot4(1);
            t4Vector size;
            Unknown188->unknownSlot37(&size);
            t4Vector place = Unknown80;
            if (Unknown168 == 1) {
                place.Vector.X += Unknown100.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Unknown168 == 0) {
                place.Vector.X -= size.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Unknown168 == 2) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y += Unknown100.Vector.Y + 5.0f;
            } else if (Unknown168 == 3) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y -= size.Vector.Y + 5.0f;
            }
            moveWidget(Unknown188, place);
        }
    }
    if (Unknown18C) {
        if (Unknown160 >= Unknown150) {
            Unknown18C->unknownSlot4(0);
        } else {
            Unknown18C->unknownSlot4(1);
            t4Vector size;
            Unknown18C->unknownSlot37(&size);
            t4Vector place = Unknown80;
            if (Unknown168 == 1) {
                place.Vector.X -= size.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Unknown168 == 0) {
                place.Vector.X += Unknown100.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Unknown168 == 2) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y -= size.Vector.Y + 5.0f;
            } else if (Unknown168 == 3) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y += Unknown100.Vector.Y + 5.0f;
            }
            moveWidget(Unknown18C, place);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", increase__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::increase()
{
    Unknown160 = Unknown160 + Unknown164;
    if (Unknown158 < Unknown160 && Unknown158 != -9999.0f) {
        Unknown160 = Unknown158;
    } else if (Unknown160 > Unknown150) {
        Unknown160 = Unknown150;
    }
    placeArrows();
    return Unknown160;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", decrease__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::decrease()
{
    Unknown160 = Unknown160 - Unknown164;
    if (Unknown160 < Unknown15C && Unknown15C != -9999.0f) {
        Unknown160 = Unknown15C;
    } else if (Unknown160 < Unknown154) {
        Unknown160 = Unknown154;
    }
    placeArrows();
    return Unknown160;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__16cFE3DProgressBar);
#ifdef SKIP_ASM
// Draws the bar: the empty part, the end mark, the part up to Unknown158 when that is above the value, the filled part in
// a colour between the two of the ends, and the arrows when the widget is active.
void cFE3DProgressBar::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    int flags = 0;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    tVec4F corner0;
    tVec4F corner1;
    tVec4F corner2;
    tVec4F corner3;
    float range = Unknown150 - Unknown154;
    float value = Unknown160 - Unknown154;
    tVec4F colour = Unknown110;
    colour.Y += (Unknown120.Y - Unknown110.Y) * value / range;
    colour.Z += (Unknown120.Z - Unknown110.Z) * value / range;
    colour.W += (Unknown120.W - Unknown110.W) * value / range;
    float x;
    float y;
    float width;
    float height;
    switch (Unknown168) {
    case 0:
    case 1:
        corner0 = corner2 = Unknown110;
        corner1 = corner3 = colour;
        height = Unknown100.Vector.Y;
        x = Unknown80.Vector.X;
        y = Unknown80.Vector.Y;
        width = value * Unknown100.Vector.X / range;
        if (Unknown168 == 1) {
            x += Unknown100.Vector.X;
            flags = 1;
            width = -width;
        }
        break;
    case 2:
    case 3:
        corner2 = corner3 = Unknown110;
        corner0 = corner1 = colour;
        width = Unknown100.Vector.X;
        x = Unknown80.Vector.X;
        y = Unknown80.Vector.Y;
        height = value * Unknown100.Vector.Y / range;
        if (Unknown168 == 2) {
            y += Unknown100.Vector.Y;
            flags = 2;
            height = -height;
        }
        break;
    default:
        return;
    }
    D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown130));
    func_001FC728(getOverlay(this, Unknown16C), Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X,
                  Unknown100.Vector.Y, flags, Unknown178, Unknown17C);
    if (Unknown170 >= 0) {
        if (Unknown168 == 0) {
            func_001FC178(getOverlay(this, Unknown170), Unknown80.Vector.X + Unknown100.Vector.X, Unknown80.Vector.Y,
                          6.0f, Unknown100.Vector.Y, 0);
        } else if (Unknown168 == 1) {
            func_001FC178(getOverlay(this, Unknown170), Unknown80.Vector.X, Unknown80.Vector.Y, 6.0f,
                          Unknown100.Vector.Y, 8);
        } else if (Unknown168 == 2) {
            func_001FC178(getOverlay(this, Unknown170), Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X,
                          6.0f, 4);
        } else if (Unknown168 == 3) {
            func_001FC178(getOverlay(this, Unknown170), Unknown80.Vector.X, Unknown80.Vector.Y + Unknown100.Vector.Y,
                          Unknown100.Vector.X, 6.0f, 0);
        }
    }
    graphics->SetDrawLayer(saved + Unknown70 + 1);
    if (Unknown160 < Unknown158 && Unknown158 != -9999.0f) {
        float part = (Unknown158 - Unknown154) / range;
        D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown140));
        switch (Unknown168) {
        case 0:
            func_001FC728(getOverlay(this, Unknown174), x, y, part * Unknown100.Vector.X, height, 0,
                          part * Unknown180, Unknown184);
            break;
        case 1:
            func_001FC728(getOverlay(this, Unknown174), x, y, -part * Unknown100.Vector.X, height, 0,
                          part * Unknown180, Unknown184);
            break;
        case 2:
            func_001FC728(getOverlay(this, Unknown174), x, y, width, -part * Unknown100.Vector.Y, 0, Unknown180,
                          part * Unknown184);
            break;
        case 3:
            func_001FC728(getOverlay(this, Unknown174), x, y, width, part * Unknown100.Vector.Y, 0, Unknown180,
                          part * Unknown184);
            break;
        }
        graphics->SetDrawLayer(saved + Unknown70 + 2);
    }
    if (Unknown168 == 0 || Unknown168 == 1) {
        drawPictureTiled(getOverlay(this, Unknown174), x, y, width, height, 0, value / range * Unknown180, Unknown184,
                      corner0, corner1, corner2, corner3);
    } else {
        drawPictureTiled(getOverlay(this, Unknown174), x, y, width, height, 0, Unknown180, value / range * Unknown184,
                      corner0, corner1, corner2, corner3);
    }
    if (Unknown0A0) {
        if (Unknown188) {
            Unknown188->unknownSlot11();
        }
        if (Unknown18C) {
            Unknown18C->unknownSlot11();
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot28__16cFE3DProgressBarPC14tFE3DUnknown74);
#ifdef SKIP_ASM
// Moves the bar when the message is the direction it grows or shrinks in, and tells the widget at that end and the state.
int cFE3DProgressBar::unknownSlot28(const tFE3DUnknown74* message)
{
    if (Unknown0A4 || !message->Unknown00) {
        return 0;
    }
    if ((Unknown168 == 0 && isRightKey(&message->Unknown00)) || (Unknown168 == 1 && isLeftKey(&message->Unknown00)) ||
        (Unknown168 == 2 && isUpKey(&message->Unknown00)) || (Unknown168 == 3 && isDownKey(&message->Unknown00))) {
        increase();
        if (Unknown18C) {
            Unknown18C->unknownSlot3(1);
        }
        if (Unknown0EC) {
            Unknown0EC->onValueChange(reinterpret_cast<const int*>(this));
        }
        return 1;
    }
    if ((Unknown168 == 0 && isLeftKey(&message->Unknown00)) || (Unknown168 == 1 && isRightKey(&message->Unknown00)) ||
        (Unknown168 == 2 && isDownKey(&message->Unknown00)) || (Unknown168 == 3 && isUpKey(&message->Unknown00))) {
        decrease();
        if (Unknown188) {
            Unknown188->unknownSlot3(1);
        }
        if (Unknown0EC) {
            Unknown0EC->onValueChange(reinterpret_cast<const int*>(this));
        }
        return 1;
    }
    return isSelectKey(message) != 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot9__11cFE3DWEntryRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot9(const tVec4F& value)
{
    Unknown60 = value;
    Unknown110->unknownSlot9(value);
    if (Unknown114) {
        Unknown114->unknownSlot9(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot32__11cFE3DWEntryRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot32(const tVec4F& value)
{
    Unknown0AC = value;
    Unknown110->unknownSlot32(value);
    if (Unknown114) {
        Unknown114->unknownSlot32(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot33__11cFE3DWEntryRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot33(const tVec4F& value)
{
    Unknown0BC = value;
    Unknown110->unknownSlot33(value);
    if (Unknown114) {
        Unknown114->unknownSlot33(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot34__11cFE3DWEntryRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot34(const tVec4F& value)
{
    Unknown0CC = value;
    Unknown110->unknownSlot34(value);
    if (Unknown114) {
        Unknown114->unknownSlot34(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot35__11cFE3DWEntryRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot35(const tVec4F& value)
{
    Unknown0DC = value;
    Unknown110->unknownSlot35(value);
    if (Unknown114) {
        Unknown114->unknownSlot35(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot4__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot4(int value)
{
    Unknown14 = value;
    Unknown110->unknownSlot4(value);
    if (Unknown114) {
        Unknown114->unknownSlot4(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot29__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot29(int value)
{
    cFE3DWidget::unknownSlot29(value);
    Unknown110->unknownSlot29(value);
    if (Unknown114) {
        Unknown114->unknownSlot29(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot3__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot3(int value)
{
    Unknown10 = value;
    Unknown110->unknownSlot3(value);
    if (Unknown114) {
        Unknown114->unknownSlot3(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot31__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot31(int value)
{
    cFE3DWidget::unknownSlot31(value);
    Unknown110->unknownSlot31(value);
    if (Unknown114) {
        Unknown114->unknownSlot31(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot28__11cFE3DWEntryPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int cFE3DWEntry::unknownSlot28(const tFE3DUnknown74* message)
{
    if (Unknown114) {
        return Unknown114->unknownSlot28(message);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__11cFE3DWEntry);
#ifdef SKIP_ASM
void cFE3DWEntry::destroyListNode()
{
    if (Unknown110) {
        delete Unknown110;
    }
    if (Unknown114) {
        delete Unknown114;
    }
    Unknown110 = 0;
    Unknown114 = 0;
    cFE3DWidget::destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot36__11cFE3DWEntryP8t4VectorT1);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
// Descriptive names: they move one coordinate of a box's corner so that the box takes in a value.
inline void lower(float& corner, const float& value) { corner = value < corner ? value : corner; }
inline void raise(float& corner, const float& value) { corner = corner < value ? value : corner; }

// The corners of the entry: its box and both widgets.
void cFE3DWEntry::unknownSlot36(t4Vector* min, t4Vector* max)
{
    *min = Unknown80;
    *max = *min + Unknown120;
    t4Vector low = *max;
    t4Vector high;
    float edge; // the right or the lower edge of the second widget
    Unknown110->unknownSlot36(&low, &high);
    lower(min->Vector.X, low.Vector.X);
    lower(min->Vector.Y, low.Vector.Y);
    lower(min->Vector.Z, low.Vector.Z);
    raise(max->Vector.X, high.Vector.X);
    raise(max->Vector.Y, high.Vector.Y);
    raise(max->Vector.Z, high.Vector.Z);
    if (Unknown114) {
        if (Unknown140.Vector.X != 0) {
            edge = Unknown140.Vector.X;
            if (Unknown120.Vector.X == 0) {
                edge += max->Vector.X;
            } else {
                edge += Unknown80.Vector.X + Unknown120.Vector.X;
            }
            edge += Unknown118;
            raise(max->Vector.X, edge);
        }
        if (Unknown140.Vector.Y != 0) {
            edge = Unknown80.Vector.Y + Unknown140.Vector.Y;
            raise(max->Vector.Y, edge);
        }
        Unknown114->unknownSlot36(&low, &high);
        lower(min->Vector.X, low.Vector.X);
        lower(min->Vector.Y, low.Vector.Y);
        lower(min->Vector.Z, low.Vector.Z);
        raise(max->Vector.X, high.Vector.X);
        raise(max->Vector.Y, high.Vector.Y);
        raise(max->Vector.Z, high.Vector.Z);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__11cFE3DWEntryP8t4Vector);
#ifdef SKIP_ASM
// The size of the entry: its first widget (or the size given for it), the gap and the second widget.
void cFE3DWEntry::unknownSlot37(t4Vector* out)
{
    t4Vector size;
    out->x() = out->y() = out->z() = 0;
    Unknown110->unknownSlot37(&size);
    if (Unknown120.Vector.X > size.Vector.X) {
        size.Vector.X = Unknown120.Vector.X;
    }
    if (Unknown120.Vector.Y > size.Vector.Y) {
        size.Vector.Y = Unknown120.Vector.Y;
    }
    if (Unknown120.Vector.X == 0) {
        if ((Unknown11C >> 1) & 1) {
            out->x() = size.Vector.X;
        } else if (!(Unknown11C & 3)) {
            out->x() = size.Vector.X * 0.5f;
        }
    } else {
        out->x() = Unknown120.Vector.X;
    }
    if (Unknown120.Vector.Y == 0) {
        if ((Unknown11C >> 2) & 1) {
            out->y() = size.Vector.Y;
        } else if (!(Unknown11C & 0xC)) {
            out->y() = size.Vector.Y * 0.5f;
        }
    } else {
        out->y() = Unknown120.Vector.Y;
    }
    out->x() += Unknown118;
    if (Unknown114) {
        t4Vector other;
        Unknown114->unknownSlot37(&other);
        if (Unknown140.Vector.X == 0) {
            if ((Unknown130 >> 1) & 1) {
                out->x() += other.Vector.X;
            } else if (!(Unknown130 & 3)) {
                out->x() += other.Vector.X * 0.5f;
            }
        } else {
            out->x() += Unknown140.Vector.X;
        }
        if (Unknown140.Vector.Y == 0) {
            if ((Unknown130 >> 2) & 1) {
                out->y() = other.Vector.Y < out->y() ? out->y() : other.Vector.Y;
            } else if (!(Unknown130 & 0xC)) {
                float half = other.Vector.Y * 0.5f;
                out->y() = half < out->y() ? out->y() : half;
            }
        } else {
            out->y() = Unknown140.Vector.Y < out->y() ? out->y() : Unknown140.Vector.Y;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__11cFE3DWEntry);
#ifdef SKIP_ASM
// Lays out the two widgets: each goes to the left, right or middle and the top, bottom or middle of its box.
void cFE3DWEntry::unknownSlot39()
{
    t4Vector position = Unknown80;
    t4Vector size;
    t4Vector target;
    Unknown110->unknownSlot39();
    Unknown110->unknownSlot37(&size);
    if ((Unknown11C >> 1) & 1) {
        target.x() = position.Vector.X;
    } else if (Unknown11C & 1) {
        target.x() = position.Vector.X + Unknown120.Vector.X - size.Vector.X;
    } else {
        target.x() = position.Vector.X + (Unknown120.Vector.X - size.Vector.X) * 0.5f;
    }
    if ((Unknown11C >> 2) & 1) {
        target.y() = position.Vector.Y;
    } else if ((Unknown11C >> 3) & 1) {
        target.y() = position.Vector.Y + Unknown120.Vector.Y - size.Vector.Y;
    } else {
        target.y() = position.Vector.Y + (Unknown120.Vector.Y - size.Vector.Y) * 0.5f;
    }
    target.z() = position.Vector.Z;
    moveWidget(Unknown110, target);
    if (Unknown114) {
        Unknown114->unknownSlot39();
        if (Unknown120.Vector.X == 0) {
            if ((Unknown11C >> 1) & 1) {
                position.x() += size.Vector.X;
            } else if ((Unknown11C & 3) == 0) {
                position.x() += size.Vector.X * 0.5f;
            }
        } else {
            position.x() += Unknown120.Vector.X;
        }
        position.x() += Unknown118;
        t4Vector other;
        Unknown114->unknownSlot37(&other);
        if ((Unknown130 >> 1) & 1) {
            target.x() = position.Vector.X;
        } else if (Unknown130 & 1) {
            target.x() = position.Vector.X + Unknown140.Vector.X - other.Vector.X;
        } else {
            target.x() = position.Vector.X + (Unknown140.Vector.X - other.Vector.X) * 0.5f;
        }
        if ((Unknown130 >> 2) & 1) {
            target.y() = position.Vector.Y;
        } else if ((Unknown130 >> 3) & 1) {
            target.y() = position.Vector.Y + Unknown140.Vector.Y - other.Vector.Y;
        } else {
            target.y() = position.Vector.Y + (Unknown140.Vector.Y - other.Vector.Y) * 0.5f;
        }
        target.z() = position.Vector.Z;
        moveWidget(Unknown114, target);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot13__11cFE3DWEntryRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot13(const t4Vector& value)
{
    t4Vector offset = value;
    offset.Vector.W = 0;
    Unknown80 += offset;
    Unknown110->unknownSlot13(value);
    if (Unknown114) {
        Unknown114->unknownSlot13(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__11cFE3DWEntry);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    Unknown110->unknownSlot11();
    if (Unknown114) {
        Unknown114->unknownSlot11();
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", addEntry__13cFE3DWListBoxP9cListNode);
#ifdef SKIP_ASM
void cFE3DWListBox::addEntry(cListNode* node)
{
    Unknown114.addToEnd(node);
    Unknown110 = static_cast<cFE3DWidget*>(Unknown114.first());
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSelectedIndex__13cFE3DWListBox);
#ifdef SKIP_ASM
int cFE3DWListBox::getSelectedIndex()
{
    if (Unknown110) {
        return Unknown110->getIndex();
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot28__13cFE3DWListBoxPC14tFE3DUnknown74);
#ifdef SKIP_ASM
// Moves the selection through the list, wrapping round at the ends.
int cFE3DWListBox::unknownSlot28(const tFE3DUnknown74* message)
{
    if (Unknown110) {
        if (isLeftKey(&message->Unknown00)) {
            Unknown110->unknownSlot29(0);
            Unknown110 = static_cast<cFE3DWidget*>(Unknown110->Prev);
            if (Unknown110->isSentinel()) {
                Unknown110 = static_cast<cFE3DWidget*>(Unknown114.last());
            }
            Unknown110->unknownSlot29(1);
            if (Unknown0EC) {
                Unknown0EC->onValueChange(reinterpret_cast<const int*>(this));
            }
            return 1;
        }
        if (isRightKey(&message->Unknown00)) {
            Unknown110->unknownSlot29(0);
            Unknown110 = static_cast<cFE3DWidget*>(Unknown110->Next);
            if (Unknown110->isSentinel()) {
                Unknown110 = static_cast<cFE3DWidget*>(Unknown114.first());
            }
            Unknown110->unknownSlot29(1);
            if (Unknown0EC) {
                Unknown0EC->onValueChange(reinterpret_cast<const int*>(this));
            }
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__13cFE3DWListBox);
#ifdef SKIP_ASM
void cFE3DWListBox::destroyListNode()
{
    Unknown114.destroyList();
    Unknown110 = 0;
    cFE3DWidget::destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__13cFE3DWListBox);
#ifdef SKIP_ASM
// Moves the selected widget to the box's place and draws it.
void cFE3DWListBox::unknownSlot11()
{
    if (Unknown14 && Unknown110) {
        t4Vector offset = Unknown80 - Unknown110->Unknown80;
        offset.Vector.W = 1.0f;
        Unknown110->unknownSlot13(offset);
        Unknown110->unknownSlot9(Unknown60);
        Unknown110->unknownSlot11();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__13cFE3DWListBoxP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWListBox::unknownSlot37(t4Vector* out)
{
    if (Unknown110) {
        Unknown110->unknownSlot37(out);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __15cFE3DWNameEntry);
#ifdef SKIP_ASM
cFE3DWNameEntry::cFE3DWNameEntry()
{
    for (int i = 0; i < 3; i++) {
        Unknown120[i] = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSelectedChar__15cFE3DWNameEntry);
#ifdef SKIP_ASM
char cFE3DWNameEntry::getSelectedChar()
{
    return D_003B7F58[Unknown110];
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", selectChar__15cFE3DWNameEntryc);
#ifdef SKIP_ASM
void cFE3DWNameEntry::selectChar(char value)
{
    for (int i = 0; i < 0x2A; i++) {
        if (D_003B7F58[i] == value) {
            Unknown110 = i;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__15cFE3DWNameEntryP8t4Vector);
#ifdef SKIP_ASM
// The size of the grid of 42 characters.
void cFE3DWNameEntry::unknownSlot37(t4Vector* out)
{
    int columns = Unknown114;
    int rows = (columns + 41) / columns;
    out->x() = columns * D_00348464 * Unknown118 - D_00348464 * 0.5f * Unknown118;
    out->y() = rows * D_00348468 * Unknown118;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__15cFE3DWNameEntry);
#ifdef SKIP_ASM
void cFE3DWNameEntry::destroyListNode()
{
    if (Unknown11C) {
        delete Unknown11C;
        Unknown11C = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__15cFE3DWNameEntry);
#ifdef SKIP_ASM
// Draws the grid of 42 characters, with the cursor widget at the selected one. An 'e' stands for the text of string 0x112
// and a 'd' for an icon.
void cFE3DWNameEntry::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    t4Vector position = Unknown80;
    for (int i = 0; i < 42; i++) {
        float x = (i % Unknown114) * D_00348464 * Unknown118 + position.Vector.X;
        float y = (i / Unknown114) * D_00348468 * Unknown118 + position.Vector.Y;
        char text[2];
        text[0] = D_003B7F58[i];
        text[1] = 0;
        if (i == Unknown110 && Unknown0A0) {
            if (Unknown11C) {
                cFont* font = cAppMan::TheAppMan->Unknown60;
                float cursorY = y + font->MaxCharHeight * Unknown118 * 0.5f + 2.0f;
                Unknown11C->setPosition(t4Vector(x + 1.0f, cursorY, 0.0f, 1.0f));
                Unknown11C->unknownSlot11();
            }
            D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown0AC));
        } else {
            D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown0BC));
        }
        if (text[0] == 'e') {
            cFont* font = cAppMan::TheAppMan->Unknown60;
            float scale = Unknown118 * kNameEntryLastCellScale;
            float textY = y + font->MaxCharHeight * (Unknown118 - kNameEntryLastCellScale) * 0.5f;
            font->textCentred(scale, x, textY,
                          LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x112));
        } else if (text[0] == 'd') {
            cFont* font = cAppMan::TheAppMan->Unknown60;
            float height = font->MaxCharHeight * Unknown118;
            float iconY = y + height - static_cast<tOverlayRecord*>(getOverlay(this, 0x3B))->ScaleY;
            func_0014EED0(getOverlay(this, 0x3B), x, iconY, 0x20, 1.0f, 1.0f);
        } else {
            cAppMan::TheAppMan->Unknown60->textCentred(Unknown118, x, y, text);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot28__15cFE3DWNameEntryPC14tFE3DUnknown74);
#ifdef SKIP_ASM
// Moves the selection through the grid, wrapping round, or tells the screen of the other two buttons. Each has its own
// sound number in Unknown120.
int cFE3DWNameEntry::unknownSlot28(const tFE3DUnknown74* message)
{
    if (message->Index != cAppMan::TheAppMan->Unknown734->Unknown05 - 1) {
        return 0;
    }
    if (!message->Unknown00) {
        return 0;
    }
    if (isLeftKey(&message->Unknown00)) {
        if (Unknown114 > 1) {
            if (Unknown110 % Unknown114 == 0) {
                Unknown110 += Unknown114 - 1;
                if (Unknown110 > 41) {
                    Unknown110 = 41;
                }
            } else {
                Unknown110--;
            }
        }
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown120[0]);
        }
        return 1;
    }
    if (isRightKey(&message->Unknown00)) {
        if (Unknown114 > 1) {
            int column = Unknown110 % Unknown114;
            if (column == Unknown114 - 1) {
                Unknown110 += 1 - Unknown114;
                if (Unknown110 < 0) {
                    Unknown110 = 0;
                }
            } else if (Unknown110 == 41) {
                Unknown110 = Unknown110 - column;
            } else {
                Unknown110++;
            }
        }
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown120[0]);
        }
        return 1;
    }
    if (isUpKey(&message->Unknown00)) {
        int count = 42;
        if ((count + Unknown114 - 1) / Unknown114 > 1) {
            if (Unknown110 / Unknown114 == 0) {
                int column = Unknown110 % Unknown114;
                int width = (count - 1) % Unknown114;
                if (column < width) {
                    width++;
                    Unknown110 = count - width + column;
                } else {
                    Unknown110 = count - 1;
                }
            } else {
                Unknown110 -= Unknown114;
            }
        }
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown120[0]);
        }
        return 1;
    }
    if (isDownKey(&message->Unknown00)) {
        int rows = (Unknown114 + 41) / Unknown114;
        if (rows > 1) {
            if (Unknown110 / Unknown114 < rows - 1) {
                Unknown110 += Unknown114;
                if (Unknown110 > 41) {
                    Unknown110 = 41;
                }
            } else {
                Unknown110 %= Unknown114;
            }
        }
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown120[0]);
        }
        return 1;
    }
    if (isSelectKey(message)) {
        Unknown0EC->onSelect(this);
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown120[1]);
        }
        return 1;
    }
    if (isBackKey(message)) {
        Unknown0EC->onBack(this);
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown120[2]);
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __10cFE3DWTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DWText::cFE3DWText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWidget(state, parent),
      Unknown110(font),
      Unknown114(1),
      Unknown120(0),
      Unknown124(-1)
{
    Unknown12C.setFont(Unknown110);
    cFE3DWText::unknownSlot38(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    func_002B4E60(1);
    Unknown11C = false;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__10cFE3DWText);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    Unknown12C.draw(-1, 0);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__10cFE3DWText);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot12()
{
    unknownSlot8();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__10cFE3DWTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot37(t4Vector* out)
{
    *out = t4Vector(Unknown12C.getWidth(), Unknown12C.getHeight(), 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeString__10cFE3DWTextPCUs);
#ifdef SKIP_ASM
void cFE3DWText::setUnicodeString(const unsigned short* text)
{
    Unknown12C.clearText();
    setUnicodeStringPrivate(text);
    Unknown120 = 1;
    Unknown124 = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setTextByID__FP11cFE3DWidgeti);
#ifdef SKIP_ASM
// Sets a text widget's text from a string id.
void setTextByID(cFE3DWidget* widget, int id)
{
    cFE3DWText* text = static_cast<cFE3DWText*>(widget);
    text->Unknown12C.clearText();
    text->setUnicodeStringByID(id);
    text->Unknown124 = id;
    text->Unknown120 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setText__FP11cFE3DWidgetPCc);
#ifdef SKIP_ASM
// Sets a text widget's text from a string.
void setText(cFE3DWidget* widget, const char* string)
{
    cFE3DWText* text = static_cast<cFE3DWText*>(widget);
    text->Unknown12C.clearText();
    text->setAsciiString(string);
    text->Unknown120 = 0;
    text->Unknown124 = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringPrivate__10cFE3DWTextPCUs);
#ifdef SKIP_ASM
void cFE3DWText::setUnicodeStringPrivate(const unsigned short* text)
{
    Unknown12C.setFont(Unknown110);
    Unknown12C.setRect(Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X, Unknown100.Vector.Y);
    Unknown12C.addText(text);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringByID__10cFE3DWTexti);
#ifdef SKIP_ASM
void cFE3DWText::setUnicodeStringByID(int id)
{
    setUnicodeStringPrivate(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), id));
    Unknown124 = id;
    Unknown120 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setAsciiString__10cFE3DWTextPCc);
#ifdef SKIP_ASM
void cFE3DWText::setAsciiString(const char* text)
{
    Unknown12C.setFont(Unknown110);
    Unknown12C.setRect(Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X, Unknown100.Vector.Y);
    Unknown120 = 0;
    Unknown124 = -1;
    Unknown12C.addText(text);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __20cFE3DWSingleLineTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DWSingleLineText::cFE3DWSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWidget(state, parent),
      Unknown110(font),
      Unknown114(1),
      Unknown118(1.0f),
      Unknown11C(0),
      Unknown120(-1),
      Unknown124(0)
{
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_20cFE3DWSingleLineText);
#ifdef SKIP_ASM
cFE3DWSingleLineText::~cFE3DWSingleLineText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__20cFE3DWSingleLineText);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::unknownSlot39()
{
    if (Unknown11C != 0 && Unknown120 >= 0) {
        setUnicodeStringByID(Unknown120);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__20cFE3DWSingleLineText);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown60));
    if (Unknown11C) {
        if (Unknown114) {
            Unknown110->textShadowed(Unknown118, Unknown80.Vector.X, Unknown80.Vector.Y,
                          static_cast<const unsigned short*>(Unknown124));
        } else {
            Unknown110->text(Unknown80.Vector.X, Unknown80.Vector.Y, static_cast<const unsigned short*>(Unknown124), Unknown118);
        }
    } else {
        if (Unknown114) {
            Unknown110->textShadowed(Unknown118, Unknown80.Vector.X, Unknown80.Vector.Y,
                                      static_cast<const char*>(Unknown124));
        } else {
            Unknown110->text(Unknown80.Vector.X, Unknown80.Vector.Y, static_cast<const char*>(Unknown124), Unknown118);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__20cFE3DWSingleLineText);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::unknownSlot12()
{
    unknownSlot8();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__20cFE3DWSingleLineTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::unknownSlot37(t4Vector* out)
{
    *out = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    if (isEmpty()) {
        return;
    }
    if (Unknown11C) {
        out->x() = Unknown110->textExtent(static_cast<const unsigned short*>(func_002B4A30()), 0, Unknown118);
    } else {
        out->x() = Unknown110->textExtent(static_cast<const char*>(func_002B4A30()), 0, Unknown118);
    }
    out->y() = Unknown110->MaxCharHeight * Unknown118;
    if (Unknown114) {
        out->x() += 2.0f;
        out->y() += 2.0f;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeString__20cFE3DWSingleLineTextPCUs);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::setUnicodeString(const unsigned short* text)
{
    Unknown124 = text;
    Unknown11C = 1;
    Unknown120 = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringByID__20cFE3DWSingleLineTexti);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::setUnicodeStringByID(int id)
{
    Unknown124 = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), id);
    Unknown120 = id;
    Unknown11C = 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setAsciiString__20cFE3DWSingleLineTextPCc);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::setAsciiString(const char* text)
{
    Unknown124 = text;
    Unknown120 = -1;
    Unknown11C = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeString__28cFE3DWBufferedSingleLineTextPCUs);
#ifdef SKIP_ASM
void cFE3DWBufferedSingleLineText::setUnicodeString(const unsigned short* text)
{
    copyText(Unknown130, text);
    cFE3DWSingleLineText::setUnicodeString(Unknown130);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringByID__28cFE3DWBufferedSingleLineTexti);
#ifdef SKIP_ASM
void cFE3DWBufferedSingleLineText::setUnicodeStringByID(int id)
{
    Unknown130[0] = 0;
    cFE3DWSingleLineText::setUnicodeStringByID(id);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setAsciiString__28cFE3DWBufferedSingleLineTextPCc);
#ifdef SKIP_ASM
void cFE3DWBufferedSingleLineText::setAsciiString(const char* text)
{
    libc__strcpy_newlib_(reinterpret_cast<char*>(Unknown130), text);
    cFE3DWSingleLineText::setAsciiString(reinterpret_cast<char*>(Unknown130));
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DWColouredTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DWColouredText::cFE3DWColouredText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWSingleLineText(state, parent, font)
    , Unknown130(1.0f, 0.953f, 0.729f, 0.106f)
{
    Unknown140 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_18cFE3DWColouredText);
#ifdef SKIP_ASM
cFE3DWColouredText::~cFE3DWColouredText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__18cFE3DWColouredText);
#ifdef SKIP_ASM
// Draws the first Unknown140 characters in the text's own colour and the ones after the next in the widget's.
void cFE3DWColouredText::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    float x = Unknown80.Vector.X;
    graphics->SetDrawLayer(saved + Unknown70);
    if (Unknown140 > 0) {
        D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown130));
        if (Unknown11C) {
            unsigned short buffer[256];
            copyTextPart(buffer, static_cast<const unsigned short*>(Unknown124), Unknown140);
            buffer[Unknown140] = 0;
            if (Unknown114) {
                Unknown110->textShadowed(Unknown118, x, Unknown80.Vector.Y, buffer);
            } else {
                Unknown110->text(x, Unknown80.Vector.Y, buffer, Unknown118);
            }
            x += Unknown110->textExtent(buffer, 0, Unknown118);
        } else {
            char buffer[256];
            strncpy(buffer, static_cast<const char*>(Unknown124), Unknown140);
            buffer[Unknown140] = 0;
            if (Unknown114) {
                Unknown110->textShadowed(Unknown118, x, Unknown80.Vector.Y, buffer);
            } else {
                Unknown110->text(x, Unknown80.Vector.Y, buffer, Unknown118);
            }
            x += Unknown110->textExtent(buffer, 0, Unknown118);
        }
        D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown60));
    } else {
        D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown130));
    }
    if (Unknown11C) {
        const unsigned short* text = static_cast<const unsigned short*>(Unknown124) + Unknown140 + 1;
        if (Unknown114) {
            Unknown110->textShadowed(Unknown118, x, Unknown80.Vector.Y, text);
        } else {
            Unknown110->text(x, Unknown80.Vector.Y, text, Unknown118);
        }
    } else {
        const char* text = static_cast<const char*>(Unknown124) + Unknown140 + 1;
        if (Unknown114) {
            Unknown110->textShadowed(Unknown118, x, Unknown80.Vector.Y, text);
        } else {
            Unknown110->text(x, Unknown80.Vector.Y, text, Unknown118);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__18cFE3DWColouredText);
#ifdef SKIP_ASM
void cFE3DWColouredText::unknownSlot12()
{
    cFE3DWSingleLineText::unknownSlot12();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__18cFE3DWColouredTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWColouredText::unknownSlot37(t4Vector* out)
{
    cFE3DWSingleLineText::unknownSlot37(out);
    if (Unknown140 > 0) {
        int width = Unknown110->textExtent(" ", 0, Unknown118);
        out->Vector.X -= width;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B1A68__18cFE3DWColouredText);
#ifdef SKIP_ASM
// Sets Unknown140 to the index of the first space in the text, or -1.
void cFE3DWColouredText::func_002B1A68()
{
    Unknown140 = -1;
    if (isEmpty()) {
        return;
    }
    if (Unknown11C) {
        for (const unsigned short* p = static_cast<const unsigned short*>(Unknown124); *p != 0; p++) {
            Unknown140++;
            if (*p == ' ') {
                return;
            }
        }
    } else {
        for (const char* p = static_cast<const char*>(Unknown124); *p != 0; p++) {
            Unknown140++;
            if (*p == ' ') {
                return;
            }
        }
    }
    Unknown140 = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DScrollingTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DScrollingText::cFE3DScrollingText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWidget(state, parent),
      Unknown188(font),
      Unknown18C(1.0f),
      Unknown190(2),
      Unknown194(0),
      Unknown198(0),
      Unknown19C(0),
      Unknown1A0(0),
      Unknown1A4(0.0f),
      Unknown1A8(0.3f),
      Unknown1AC(3.0f),
      Unknown1B0(10),
      Unknown1B4(0),
      Unknown1B8(1)
{
    MEM_fill(Unknown110, 0xFFFFFFFF, sizeof(Unknown110));
    clearLines();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::unknownSlot39()
{
    Unknown1B0 = Unknown100.Vector.Y / (Unknown188->MaxCharHeight * Unknown18C + Unknown1AC);
    Unknown194 = Unknown198;
    clearLines();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B1DA0__18cFE3DScrollingTexti);
#ifdef SKIP_ASM
void cFE3DScrollingText::func_002B1DA0(int value)
{
    for (int i = Unknown1B0 - 1; i >= 0; i++) {
        if (Unknown110[i] == -1) {
            Unknown110[i] = value;
            return;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", scrollUp__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::scrollUp()
{
    for (int i = 1; i < Unknown1B0; i++) {
        Unknown110[i - 1] = Unknown110[i];
    }
    Unknown110[Unknown1B0 - 1] = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", scrollDown__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::scrollDown()
{
    for (int i = Unknown1B0 - 1; i > 0; i--) {
        Unknown110[i] = Unknown110[i - 1];
    }
    Unknown110[0] = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", countLines__18cFE3DScrollingText);
#ifdef SKIP_ASM
int cFE3DScrollingText::countLines()
{
    int count = 0;
    for (int i = 0; i < Unknown1B0; i++) {
        if (Unknown110[i] != -1) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", addNextLine__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::addNextLine()
{
    if (countLines() < Unknown1B0 && Unknown194 >= Unknown198 && Unknown194 <= Unknown19C) {
        int index = Unknown194;
        if (Unknown1A0 == 0) {
            Unknown194 = index + 1;
            func_002B1DA0(index);
        } else {
            Unknown194 = index - 1;
            func_002B1DA0(index);
        }
    }
    if (countLines() == 0) {
        Unknown194 = Unknown1A0 == 0 ? Unknown198 : Unknown19C;
        clearLines();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", clearLines__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::clearLines()
{
    int i = 0;
    if (Unknown1B0 > 0) {
        do {
            Unknown110[i] = -1;
            i++;
        } while (i < Unknown1B0);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setSpeed__18cFE3DScrollingTextf);
#ifdef SKIP_ASM
void cFE3DScrollingText::setSpeed(float value)
{
    float limit = Unknown188->MaxCharHeight * 0.35f;
    if (value < 0.1f) {
        value = 0.1f;
    } else if (limit < value) {
        value = limit;
    }
    Unknown1A8 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot38__18cFE3DScrollingTextRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DScrollingText::unknownSlot38(const t4Vector& value)
{
    Unknown1B0 = value.Vector.Y / (Unknown188->MaxCharHeight * Unknown18C + Unknown1AC);
    Unknown100 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot11__18cFE3DScrollingText);
#ifdef SKIP_ASM
// Draws the lines, fading the first and the last with the scroll position.
void cFE3DScrollingText::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cFont* font = Unknown188;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    float y = Unknown80.Vector.Y - Unknown1A4;
    float step = font->MaxCharHeight * Unknown18C + Unknown1AC;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + Unknown70);
    for (int i = 0; i < Unknown1B0; i++) {
        if (Unknown110[i] != -1 &&
            *LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), Unknown110[i]) != D_00337E50) {
            float alpha = 1.0f;
            if (i == 0) {
                alpha = 1.0f - EA::Math::fAbs(Unknown1A4) / step;
            } else if (i + 1 == Unknown1B0) {
                alpha = EA::Math::fAbs(Unknown1A4) / font->MaxCharHeight;
            }
            if (alpha < 0.0f) {
                alpha = 0.0f;
            } else if (alpha >= 1.0f) {
                alpha = 1.0f;
            }
            if (Unknown1A0 == 1) {
                alpha = 1.0f - alpha;
            }
            int heading = *LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), Unknown110[i]) == D_00337E48;
            const unsigned short* text = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), Unknown110[i]);
            if (heading) {
                font = Unknown188;
                text++;
            }
            float x = Unknown80.Vector.X;
            if (Unknown190 == 2) {
                x += (Unknown100.Vector.X - font->textExtent(text, 0, Unknown18C)) * 0.5f;
            } else if (Unknown190 == 1) {
                x += Unknown100.Vector.X - font->textExtent(text, 0, Unknown18C);
            }
            if (heading) {
                tVec4F colour = Unknown0AC;
                colour.X = alpha;
                D_00337FE8.setColour(reinterpret_cast<const tARGB&>(colour));
                if (Unknown1B8) {
                    font->textShadowed(Unknown18C, x, y, text);
                } else {
                    font->text(x, y, text, Unknown18C);
                }
            } else {
                tVec4F colour = Unknown0BC;
                colour.X = alpha;
                D_00337FE8.setColour(reinterpret_cast<const tARGB&>(colour));
                if (Unknown1B4) {
                    font->textShadowed(Unknown18C, x, y, text);
                } else {
                    font->text(x, y, text, Unknown18C);
                }
            }
        }
        y += step;
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::unknownSlot12()
{
    if (Unknown14) {
        if (Unknown1A0 == 0) {
            Unknown1A4 = Unknown1A4 + Unknown1A8;
        } else {
            Unknown1A4 = Unknown1A4 - Unknown1A8;
        }
        float step = Unknown188->MaxCharHeight * Unknown18C + Unknown1AC;
        if (step < EA::Math::fAbs(Unknown1A4)) {
            if (Unknown1A0 == 0) {
                scrollUp();
            } else {
                scrollDown();
            }
            if (Unknown1A4 > 0.0f) {
                Unknown1A4 = Unknown1A4 - step;
            } else {
                Unknown1A4 = Unknown1A4 + step;
            }
            addNextLine();
        }
    }
    unknownSlot8();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot28__18cFE3DScrollingTextPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int cFE3DScrollingText::unknownSlot28(const tFE3DUnknown74* message)
{
    if (isUpKey(&message->Unknown00)) {
        if (Unknown1A0 == 0) {
            setSpeed(Unknown1A8 + 0.1f);
        } else {
            setSpeed(Unknown1A8 - 0.1f);
        }
        return 1;
    }
    if (isDownKey(&message->Unknown00)) {
        if (Unknown1A0 == 1) {
            setSpeed(Unknown1A8 + 0.1f);
        } else {
            setSpeed(Unknown1A8 - 0.1f);
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _GLOBAL_$I$setValue__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26B0__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26B8__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26C0__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__18cFE3DScrollingTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DScrollingText::unknownSlot37(t4Vector* out)
{
    *out = Unknown100;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setLineSpacing__18cFE3DScrollingTextf);

INCLUDE_ASM("fe/fe3dwidgets", getLineSpacing__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", getSpeed__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", setDirection__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", getDirection__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", setLastString__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", getLastString__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", setFirstString__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", getFirstString__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", getNextString__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2728__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2730__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__18cFE3DScrollingTextf);

INCLUDE_ASM("fe/fe3dwidgets", getTextScale__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", getFont__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", _$_18cFE3DScrollingText);
#ifdef SKIP_ASM
cFE3DScrollingText::~cFE3DScrollingText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DScrollingText);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$18cFE3DScrollingText);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$15cFE3DWNameEntry);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$13cFE3DWListBox);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$11cFE3DWEntry);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$16cFE3DProgressBar);

INCLUDE_RODATA("fe/fe3dwidgets", D_003B6E30);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$14cFE3DTiledIcon);

INCLUDE_RODATA("fe/fe3dwidgets", D_003B6F78);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$9cFE3DIcon);

INCLUDE_RODATA("fe/fe3dwidgets", D_003B70C0);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$18cFE3DWColouredText);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$28cFE3DWBufferedSingleLineText);

INCLUDE_RODATA("fe/fe3dwidgets", D_003B7390);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$20cFE3DWSingleLineText);

INCLUDE_RODATA("fe/fe3dwidgets", _vt$10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", __tf18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2970__15cFE3DWNameEntryic);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2980__15cFE3DWNameEntryi);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot26__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__15cFE3DWNameEntry);
#ifdef SKIP_ASM
void cFE3DWNameEntry::unknownSlot12()
{
    if (Unknown10) {
        unknownSlot8();
    }
    if (Unknown0A0) {
        if (Unknown11C) {
            Unknown11C->unknownSlot12();
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A08__15cFE3DWNameEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__15cFE3DWNameEntryf);

INCLUDE_ASM("fe/fe3dwidgets", getTextScale__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", setNumColumns__15cFE3DWNameEntryi);

INCLUDE_ASM("fe/fe3dwidgets", getNumColumns__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", _$_15cFE3DWNameEntry);
#ifdef SKIP_ASM
cFE3DWNameEntry::~cFE3DWNameEntry()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __15cFE3DWNameEntryP10cFE3DStateP11cFE3DWidgeti);

INCLUDE_ASM("fe/fe3dwidgets", __tf15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", getSelected__13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", _$_13cFE3DWListBox);
#ifdef SKIP_ASM
cFE3DWListBox::~cFE3DWListBox()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __13cFE3DWListBoxP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", __tf13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot22__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::unknownSlot22()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__11cFE3DWEntry);
#ifdef SKIP_ASM
void cFE3DWEntry::unknownSlot12()
{
    if (Unknown10) {
        unknownSlot8();
    }
    if (Unknown110) {
        Unknown110->unknownSlot12();
    }
    if (Unknown114) {
        Unknown114->unknownSlot12();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetCentredVertically__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetCentredVertically()
{
    return (Unknown130 & 0xC) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedBottom__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetAlignedBottom()
{
    return (Unknown130 >> 3) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedTop__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetAlignedTop()
{
    return (Unknown130 >> 2) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetCentred__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetCentred()
{
    return Unknown130 == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetCentredHorizontally__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetCentredHorizontally()
{
    return (Unknown130 & 3) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedLeft__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetAlignedLeft()
{
    return (Unknown130 >> 1) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedRight__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isWidgetAlignedRight()
{
    return Unknown130 & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setWidgetAlignment__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::setWidgetAlignment(int value)
{
    Unknown130 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getWidgetAlignment__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::getWidgetAlignment()
{
    return Unknown130;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setWidgetBox__11cFE3DWEntryRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWEntry::setWidgetBox(const t4Vector& value)
{
    Unknown140 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getWidgetBox__11cFE3DWEntry);
#ifdef SKIP_ASM
t4Vector cFE3DWEntry::getWidgetBox()
{
    return Unknown140;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryCentredVertically__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryCentredVertically()
{
    return (Unknown11C & 0xC) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedBottom__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryAlignedBottom()
{
    return (Unknown11C >> 3) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedTop__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryAlignedTop()
{
    return (Unknown11C >> 2) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryCentred__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryCentred()
{
    return Unknown11C == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryCentredHorizontally__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryCentredHorizontally()
{
    return (Unknown11C & 3) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedLeft__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryAlignedLeft()
{
    return (Unknown11C >> 1) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedRight__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::isEntryAlignedRight()
{
    return Unknown11C & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setEntryAlignment__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::setEntryAlignment(int value)
{
    Unknown11C = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getEntryAlignment__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::getEntryAlignment()
{
    return Unknown11C;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setEntryBox__11cFE3DWEntryRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWEntry::setEntryBox(const t4Vector& value)
{
    Unknown120 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getEntryBox__11cFE3DWEntry);
#ifdef SKIP_ASM
t4Vector cFE3DWEntry::getEntryBox()
{
    return Unknown120;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setSpacing__11cFE3DWEntryf);
#ifdef SKIP_ASM
void cFE3DWEntry::setSpacing(float value)
{
    Unknown118 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSpacing__11cFE3DWEntry);
#ifdef SKIP_ASM
float cFE3DWEntry::getSpacing()
{
    return Unknown118;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setWidget__11cFE3DWEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", getWidget__11cFE3DWEntry);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DWEntry::getWidget()
{
    return Unknown114;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setEntry__11cFE3DWEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", getEntry__11cFE3DWEntry);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DWEntry::getEntry()
{
    return Unknown110;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_11cFE3DWEntry);
#ifdef SKIP_ASM
cFE3DWEntry::~cFE3DWEntry()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __11cFE3DWEntryP10cFE3DStateP11cFE3DWidgetii);

INCLUDE_ASM("fe/fe3dwidgets", __11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", __tf11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot23__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::unknownSlot23()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__16cFE3DProgressBar);
#ifdef SKIP_ASM
void cFE3DProgressBar::unknownSlot39()
{
    placeArrows();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B37E8__16cFE3DProgressBarff);

INCLUDE_ASM("fe/fe3dwidgets", func_002B37F8__16cFE3DProgressBarff);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3808__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3810__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3818__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", setHeight__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setWidth__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setDirection__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", func_002B38A8__16cFE3DProgressBarRC6tVec4F);

INCLUDE_ASM("fe/fe3dwidgets", func_002B38D0__16cFE3DProgressBarRC6tVec4F);

INCLUDE_ASM("fe/fe3dwidgets", setEndColour__16cFE3DProgressBarRC6tVec4F);

INCLUDE_ASM("fe/fe3dwidgets", setStartColour__16cFE3DProgressBarRC6tVec4F);

INCLUDE_ASM("fe/fe3dwidgets", setStep__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setValue__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setLowerLimit__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setUpperLimit__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setMinimum__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setMaximum__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3978__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3980__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3988__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getHeight__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getWidth__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getDirection__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getStep__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getValue__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__16cFE3DProgressBar);
#ifdef SKIP_ASM
void cFE3DProgressBar::destroyListNode()
{
    if (Unknown188) {
        delete Unknown188;
    }
    if (Unknown18C) {
        delete Unknown18C;
    }
    Unknown188 = 0;
    Unknown18C = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_16cFE3DProgressBar);
#ifdef SKIP_ASM
cFE3DProgressBar::~cFE3DProgressBar()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __16cFE3DProgressBarP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", setIncreaseArrow__16cFE3DProgressBarP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DProgressBar::setIncreaseArrow(cFE3DWidget* value)
{
    Unknown18C = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getIncreaseArrow__16cFE3DProgressBar);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DProgressBar::getIncreaseArrow()
{
    return Unknown18C;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setDecreaseArrow__16cFE3DProgressBarP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DProgressBar::setDecreaseArrow(cFE3DWidget* value)
{
    Unknown188 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getDecreaseArrow__16cFE3DProgressBar);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DProgressBar::getDecreaseArrow()
{
    return Unknown188;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __tf16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot20__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", setTileUV__14cFE3DTiledIconff);

INCLUDE_ASM("fe/fe3dwidgets", getTileV__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", getTileU__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", _$_14cFE3DTiledIcon);
#ifdef SKIP_ASM
cFE3DTiledIcon::~cFE3DTiledIcon() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __14cFE3DTiledIconP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", __tf14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot19__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", func_002B43F0__9cFE3DIconi);

INCLUDE_ASM("fe/fe3dwidgets", setTexture__9cFE3DIconi);

INCLUDE_ASM("fe/fe3dwidgets", getTexture__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", _$_9cFE3DIcon);
#ifdef SKIP_ASM
cFE3DIcon::~cFE3DIcon() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __9cFE3DIconP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", __tf9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot25__18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4858__18cFE3DWColouredTextG6tVec4F);

INCLUDE_ASM("fe/fe3dwidgets", func_002B48A8__18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", __tf18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4940__28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", _$_28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __28cFE3DWBufferedSingleLineTextP10cFE3DStateP11cFE3DWidgetP5cFont);

INCLUDE_ASM("fe/fe3dwidgets", __28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __tf28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A28__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A30__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A38__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", getStringID__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", isUnicode__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", isEmpty__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__20cFE3DWSingleLineTextf);

INCLUDE_ASM("fe/fe3dwidgets", getTextScale__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", setShadow__20cFE3DWSingleLineTexti);

INCLUDE_ASM("fe/fe3dwidgets", hasShadow__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", setFont__20cFE3DWSingleLineTextP5cFont);

INCLUDE_ASM("fe/fe3dwidgets", getFont__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __tf20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot24__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CC0__10cFE3DWTextf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CC8__10cFE3DWTextf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CD8__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot13__10cFE3DWTextRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot13(const t4Vector& value)
{
    t4Vector offset = value;
    offset.Vector.W = 0;
    Unknown80 += offset;
    Unknown12C.setRect(Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X, Unknown100.Vector.Y);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot38__10cFE3DWTextRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot38(const t4Vector& value)
{
    Unknown100 = value;
    Unknown12C.setRect(Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X, Unknown100.Vector.Y);
    Unknown12C.wrapText(Unknown11C);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__10cFE3DWText);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot39()
{
    Unknown12C.setRect(Unknown80.Vector.X, Unknown80.Vector.Y, Unknown100.Vector.X, Unknown100.Vector.Y);
    Unknown12C.wrapText(Unknown11C);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B4DE0__10cFE3DWTextb);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4DE8__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot9__10cFE3DWTextRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWText::unknownSlot9(const tVec4F& value)
{
    Unknown60 = value;
    Unknown12C.Unknown3C = tVec4F(Unknown60);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B4E60__10cFE3DWTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4EA0__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setShadow__10cFE3DWTextb);

INCLUDE_ASM("fe/fe3dwidgets", hasShadow__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setFont__10cFE3DWTextP5cFont);

INCLUDE_ASM("fe/fe3dwidgets", getFont__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", _$_10cFE3DWText);
#ifdef SKIP_ASM
cFE3DWText::~cFE3DWText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", __tf10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5130);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5150);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5168);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5180);

INCLUDE_ASM("fe/fe3dwidgets", func_002B51C0);

// The characters of the on-screen keyboard.
extern const char D_003B7F58[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de";

INCLUDE_RODATA("fe/fe3dwidgets", D_003B7F88);

