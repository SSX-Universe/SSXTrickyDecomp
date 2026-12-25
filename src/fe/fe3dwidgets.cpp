// Descriptive file name (the real one isn't known).
#include "common.h"
#include "util/bxustr.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "render/2drender.h"
#include "ui/overlayrecord.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3dlistwidgets.h"
#endif
#include "fe/fe3dstate.h"
#include "fe/fe3dinput.h"
#include "bx/appman.h"
#include "ui/overlayman_callees.h"
#include "main/loadmodules.h"
#include "main/textids.h"
#include "render/bxps2tex.h"
#include "render/graphicsman.h"
#include <string.h>
#include "render/ps2screentint.h"
#include "ui/menudrawing.h"

#ifdef SKIP_ASM
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

// Descriptive name: The colour an icon's tween starts from.
static tARGB kIconTweenStart(1.0f, 0.8f, 0.1f, 0.1f);
// Descriptive name: The colour an icon's tween ends at, white.
static tARGB kIconTweenEnd(1.0f, 1.0f, 1.0f, 1.0f);
#endif
// Descriptive name: The height of a row of the front end's name entry.
extern float kNameEntryRowHeight;
// Descriptive name: The scale of the text in the front end name entry's last cell.
extern float kNameEntryLastCellScale;


#ifdef SKIP_ASM
// Descriptive name: The characters a name can hold; 'd' stands for deleting one and 'e' for the end.
static const char kNameEntryCharacters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de";
enum { kNumNameEntryCharacters = sizeof(kNameEntryCharacters) - 1 };
#endif

INCLUDE_RODATA("fe/fe3dwidgets", D_003B6780);

INCLUDE_ASM("fe/fe3dwidgets", renderText__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    gShapeRenderer.setColour(Colour);
    drawPictureSized(getOverlayPicture(this, Texture), Position.Vector.X, Position.Vector.Y, Size.Vector.X,
                  Size.Vector.Y, PictureFlags);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setIcon__9cFE3DIconffi);
#ifdef SKIP_ASM
void cFE3DIcon::setIcon(float width, float height, int picture)
{
    setStatic(1);
    setSize(t4Vector(width, height, 0.0f, 0.0f));
    Texture = picture;
    PictureFlags = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", showPulsing__9cFE3DIconiiff);
#ifdef SKIP_ASM
void cFE3DIcon::showPulsing(int icon, int duration, float x, float y)
{
    setSize(t4Vector(x, y, 0, 0));
    Texture = icon;
    setColour(kIconTweenEnd);
    setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(kIconTweenStart));
    setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(kIconTweenEnd), duration, kTweenRepeat_Once);
    setActive(0);
    PictureFlags = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", showPreviousArrow__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::showPreviousArrow()
{
    showPulsing(kFEPicture_PreviousArrow, 15, 18.0f, 18.0f);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", showNextArrow__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::showNextArrow()
{
    showPulsing(kFEPicture_NextArrow, 15, 18.0f, 18.0f);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", showUpArrow__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::showUpArrow()
{
    showPulsing(kFEPicture_PreviousArrow, 15, 18.0f, 18.0f);
    PictureFlags = PICTURE_MIRRORED | PICTURE_ON_SIDE;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", showDownArrow__9cFE3DIcon);
#ifdef SKIP_ASM
void cFE3DIcon::showDownArrow()
{
    showPulsing(kFEPicture_PreviousArrow, 15, 18.0f, 18.0f);
    PictureFlags = PICTURE_ON_SIDE;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__14cFE3DTiledIcon);
#ifdef SKIP_ASM
void cFE3DTiledIcon::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    gShapeRenderer.setColour(Colour);
    drawPictureTiled(getOverlayPicture(this, Texture), Position.Vector.X, Position.Vector.Y, Size.Vector.X,
                  Size.Vector.Y, PictureFlags, TileU, TileV);
    graphics->SetDrawLayer(saved);
}
#endif

// Descriptive name: the most that an icon beside a text may measure.
#define MAX_LINE_ICON_SIZE 17.0f

INCLUDE_ASM("fe/fe3dwidgets", setLeftIcon__11cFE3DWEntryii);
#ifdef SKIP_ASM
void cFE3DWEntry::setLeftIcon(int icon, int text)
{
    cFE3DIcon* iconWidget = static_cast<cFE3DIcon*>(Entry);
    float width = static_cast<tOverlayPicture*>(getOverlayPicture(this, icon))->Width;
    float height = static_cast<tOverlayPicture*>(getOverlayPicture(this, icon))->Height;
    if (width > MAX_LINE_ICON_SIZE) {
        width = MAX_LINE_ICON_SIZE;
    }
    if (height > MAX_LINE_ICON_SIZE) {
        height = MAX_LINE_ICON_SIZE;
    }
    iconWidget->setIcon(width, height, icon);
    iconWidget->setColour(COLOUR_WHITE);
    cFE3DWSingleLineText* line = static_cast<cFE3DWSingleLineText*>(Widget);
    Spacing = 5.0f;
    line->setUnicodeStringByID(text);
    line->TextScale = 0.7f;
    line->Shadow = 0;
    line->setColour(tARGB(1.0f, 0, 0, 0));
    EntryBox = t4Vector(0, height, 0, 1.0f);
    EntryAlignment = kAlignRight;
    WidgetBox = t4Vector(0, height, 0, 1.0f);
    WidgetAlignment = kAlignLeft;
    Spacing = 4.0f;
    format();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setRightIcon__11cFE3DWEntryii);
#ifdef SKIP_ASM
void cFE3DWEntry::setRightIcon(int icon, int text)
{
    cFE3DIcon* iconWidget = static_cast<cFE3DIcon*>(Widget);
    float width = static_cast<tOverlayPicture*>(getOverlayPicture(this, icon))->Width;
    float height = static_cast<tOverlayPicture*>(getOverlayPicture(this, icon))->Height;
    if (width > MAX_LINE_ICON_SIZE) {
        width = MAX_LINE_ICON_SIZE;
    }
    if (height > MAX_LINE_ICON_SIZE) {
        height = MAX_LINE_ICON_SIZE;
    }
    iconWidget->setIcon(width, height, icon);
    iconWidget->setColour(COLOUR_WHITE);
    cFE3DWSingleLineText* line = static_cast<cFE3DWSingleLineText*>(Entry);
    line->setUnicodeStringByID(text);
    line->TextScale = 0.7f;
    line->Shadow = 0;
    line->setColour(tARGB(1.0f, 0, 0, 0));
    EntryBox = t4Vector(0, height + 1.0f, 0, 1.0f);
    EntryAlignment = kAlignRight;
    WidgetBox = t4Vector(0, height + 1.0f, 0, 1.0f);
    WidgetAlignment = kAlignLeft;
    Spacing = 4.0f;
    format();
}
#endif

#ifdef SKIP_ASM
// Descriptive name: moves a widget to a place, together with all that belongs to it.
inline void moveWidget(cFE3DWidget* widget, const t4Vector& place)
{
    t4Vector offset = place - widget->Position;
    offset.w() = 1.0f;
    widget->moveBy(offset);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", placeArrows__16cFE3DProgressBar);
#ifdef SKIP_ASM
// Puts the two arrows at the ends of the bar and shows each while the value can still go that way.
void cFE3DProgressBar::placeArrows()
{
    if (!DecreaseArrow && !IncreaseArrow) {
        return;
    }
    float x = Position.Vector.X + Size.Vector.X * 0.5f;
    float y = Position.Vector.Y + Size.Vector.Y * 0.5f;
    if (DecreaseArrow) {
        if (Value <= Minimum) {
            DecreaseArrow->setVisible(false);
        } else {
            DecreaseArrow->setVisible(true);
            t4Vector size;
            DecreaseArrow->getSize(&size);
            t4Vector place = Position;
            if (Direction == kBar_Left) {
                place.Vector.X += Size.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Direction == kBar_Right) {
                place.Vector.X -= size.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Direction == kBar_Up) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y += Size.Vector.Y + 5.0f;
            } else if (Direction == kBar_Down) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y -= size.Vector.Y + 5.0f;
            }
            moveWidget(DecreaseArrow, place);
        }
    }
    if (IncreaseArrow) {
        if (Value >= Maximum) {
            IncreaseArrow->setVisible(false);
        } else {
            IncreaseArrow->setVisible(true);
            t4Vector size;
            IncreaseArrow->getSize(&size);
            t4Vector place = Position;
            if (Direction == kBar_Left) {
                place.Vector.X -= size.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Direction == kBar_Right) {
                place.Vector.X += Size.Vector.X + 5.0f;
                place.Vector.Y = y - size.Vector.Y * 0.5f;
            } else if (Direction == kBar_Up) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y -= size.Vector.Y + 5.0f;
            } else if (Direction == kBar_Down) {
                place.Vector.X = x - size.Vector.X * 0.5f;
                place.Vector.Y += Size.Vector.Y + 5.0f;
            }
            moveWidget(IncreaseArrow, place);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", increase__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::increase()
{
    Value += Step;
    if (UpperLimit < Value && UpperLimit != NO_BAR_LIMIT) {
        Value = UpperLimit;
    } else if (Value > Maximum) {
        Value = Maximum;
    }
    placeArrows();
    return Value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", decrease__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::decrease()
{
    Value -= Step;
    if (Value < LowerLimit && LowerLimit != NO_BAR_LIMIT) {
        Value = LowerLimit;
    } else if (Value < Minimum) {
        Value = Minimum;
    }
    placeArrows();
    return Value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__16cFE3DProgressBar);
#ifdef SKIP_ASM
// Draws the empty bar, its end, the part up to the upper limit if the value is below that, the filled part and the arrows.
void cFE3DProgressBar::renderText()
{
    if (!Visible) {
        return;
    }
    int pictureFlags = 0;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    // The colour goes from that of the empty end to that of the value.
    tARGB corner0;
    tARGB corner1;
    tARGB corner2;
    tARGB corner3;
    float range = Maximum - Minimum;
    float filled = Value - Minimum;
    tARGB colour = StartColour;
    colour.R += (EndColour.R - StartColour.R) * filled / range;
    colour.G += (EndColour.G - StartColour.G) * filled / range;
    colour.B += (EndColour.B - StartColour.B) * filled / range;
    float x;
    float y;
    float width;
    float height;
    switch (Direction) {
    case kBar_Right:
    case kBar_Left:
        corner0 = corner2 = StartColour;
        corner1 = corner3 = colour;
        height = Size.Vector.Y;
        x = Position.Vector.X;
        y = Position.Vector.Y;
        width = filled * Size.Vector.X / range;
        if (Direction == kBar_Left) {
            x += Size.Vector.X;
            pictureFlags = PICTURE_MIRRORED;
            width = -width;
        }
        break;
    case kBar_Up:
    case kBar_Down:
        corner2 = corner3 = StartColour;
        corner0 = corner1 = colour;
        width = Size.Vector.X;
        x = Position.Vector.X;
        y = Position.Vector.Y;
        height = filled * Size.Vector.Y / range;
        if (Direction == kBar_Up) {
            y += Size.Vector.Y;
            pictureFlags = PICTURE_UPSIDE_DOWN;
            height = -height;
        }
        break;
    default:
        return;
    }
    gShapeRenderer.setColour(EmptyColour);
    drawPictureTiled(getOverlayPicture(this, EmptyPicture), Position.Vector.X, Position.Vector.Y, Size.Vector.X,
                  Size.Vector.Y, pictureFlags, EmptyTileU, EmptyTileV);
    // The end of the bar, behind its full side.
    if (EndPicture >= 0) {
        if (Direction == kBar_Right) {
            drawPictureSized(getOverlayPicture(this, EndPicture), Position.Vector.X + Size.Vector.X, Position.Vector.Y,
                          6.0f, Size.Vector.Y, 0);
        } else if (Direction == kBar_Left) {
            drawPictureSized(getOverlayPicture(this, EndPicture), Position.Vector.X, Position.Vector.Y, 6.0f,
                          Size.Vector.Y, PICTURE_FROM_RIGHT);
        } else if (Direction == kBar_Up) {
            drawPictureSized(getOverlayPicture(this, EndPicture), Position.Vector.X, Position.Vector.Y, Size.Vector.X,
                          6.0f, PICTURE_FROM_BOTTOM);
        } else if (Direction == kBar_Down) {
            drawPictureSized(getOverlayPicture(this, EndPicture), Position.Vector.X, Position.Vector.Y + Size.Vector.Y,
                          Size.Vector.X, 6.0f, 0);
        }
    }
    graphics->SetDrawLayer(saved + DrawLayer + 1);
    // The part between the value and the upper limit (-9999: none), in a colour of its own.
    if (Value < UpperLimit && UpperLimit != NO_BAR_LIMIT) {
        float part = (UpperLimit - Minimum) / range;
        gShapeRenderer.setColour(LimitColour);
        switch (Direction) {
        case kBar_Right:
            drawPictureTiled(getOverlayPicture(this, FilledPicture), x, y, part * Size.Vector.X, height, 0,
                          part * FilledTileU, FilledTileV);
            break;
        case kBar_Left:
            drawPictureTiled(getOverlayPicture(this, FilledPicture), x, y, -part * Size.Vector.X, height, 0,
                          part * FilledTileU, FilledTileV);
            break;
        case kBar_Up:
            drawPictureTiled(getOverlayPicture(this, FilledPicture), x, y, width, -part * Size.Vector.Y, 0, FilledTileU,
                          part * FilledTileV);
            break;
        case kBar_Down:
            drawPictureTiled(getOverlayPicture(this, FilledPicture), x, y, width, part * Size.Vector.Y, 0, FilledTileU,
                          part * FilledTileV);
            break;
        }
        graphics->SetDrawLayer(saved + DrawLayer + 2);
    }
    if (Direction == kBar_Right || Direction == kBar_Left) {
        drawPictureTiled(getOverlayPicture(this, FilledPicture), x, y, width, height, 0, corner0, corner1, corner2, corner3,
                      filled / range * FilledTileU, FilledTileV);
    } else {
        drawPictureTiled(getOverlayPicture(this, FilledPicture), x, y, width, height, 0, corner0, corner1, corner2, corner3,
                      FilledTileU, filled / range * FilledTileV);
    }
    if (Focused) {
        if (DecreaseArrow) {
            DecreaseArrow->renderText();
        }
        if (IncreaseArrow) {
            IncreaseArrow->renderText();
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", onInput__16cFE3DProgressBarPC10cFE3DInput);
#ifdef SKIP_ASM
// Changes the value when a key along the bar is pressed, lights up the arrow at that end and tells the screen.
int cFE3DProgressBar::onInput(const cFE3DInput* message)
{
    if (Static || !message->Key) {
        return 0;
    }
    if ((Direction == kBar_Right && isRightKey(&message->Key))
        || (Direction == kBar_Left && isLeftKey(&message->Key))
        || (Direction == kBar_Up && isUpKey(&message->Key))
        || (Direction == kBar_Down && isDownKey(&message->Key))) {
        increase();
        if (IncreaseArrow) {
            IncreaseArrow->setActive(1);
        }
        if (State) {
            State->onValueChange(reinterpret_cast<const int*>(this));
        }
        return 1;
    }
    if ((Direction == kBar_Right && isLeftKey(&message->Key))
        || (Direction == kBar_Left && isRightKey(&message->Key))
        || (Direction == kBar_Up && isDownKey(&message->Key))
        || (Direction == kBar_Down && isUpKey(&message->Key))) {
        decrease();
        if (DecreaseArrow) {
            DecreaseArrow->setActive(1);
        }
        if (State) {
            State->onValueChange(reinterpret_cast<const int*>(this));
        }
        return 1;
    }
    return isSelectKey(message) != 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setColour__11cFE3DWEntryRC5tARGB);
#ifdef SKIP_ASM
void cFE3DWEntry::setColour(const tARGB& value)
{
    Colour = value;
    Entry->setColour(value);
    if (Widget) {
        Widget->setColour(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setFocusedColour__11cFE3DWEntryRC5tARGB);
#ifdef SKIP_ASM
void cFE3DWEntry::setFocusedColour(const tARGB& value)
{
    FocusedColour = value;
    Entry->setFocusedColour(value);
    if (Widget) {
        Widget->setFocusedColour(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnfocusedColour__11cFE3DWEntryRC5tARGB);
#ifdef SKIP_ASM
void cFE3DWEntry::setUnfocusedColour(const tARGB& value)
{
    UnfocusedColour = value;
    Entry->setUnfocusedColour(value);
    if (Widget) {
        Widget->setUnfocusedColour(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setDisabledColour__11cFE3DWEntryRC5tARGB);
#ifdef SKIP_ASM
void cFE3DWEntry::setDisabledColour(const tARGB& value)
{
    DisabledColour = value;
    Entry->setDisabledColour(value);
    if (Widget) {
        Widget->setDisabledColour(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setDisabledFocusedColour__11cFE3DWEntryRC5tARGB);
#ifdef SKIP_ASM
void cFE3DWEntry::setDisabledFocusedColour(const tARGB& value)
{
    DisabledFocusedColour = value;
    Entry->setDisabledFocusedColour(value);
    if (Widget) {
        Widget->setDisabledFocusedColour(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setVisible__11cFE3DWEntryb);
#ifdef SKIP_ASM
void cFE3DWEntry::setVisible(bool value)
{
    Visible = value;
    Entry->setVisible(value);
    if (Widget) {
        Widget->setVisible(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setFocus__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::setFocus(int value)
{
    cFE3DWidget::setFocus(value);
    Entry->setFocus(value);
    if (Widget) {
        Widget->setFocus(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setActive__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::setActive(int value)
{
    Active = value;
    Entry->setActive(value);
    if (Widget) {
        Widget->setActive(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setEnabled__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::setEnabled(int value)
{
    cFE3DWidget::setEnabled(value);
    Entry->setEnabled(value);
    if (Widget) {
        Widget->setEnabled(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", onInput__11cFE3DWEntryPC10cFE3DInput);
#ifdef SKIP_ASM
int cFE3DWEntry::onInput(const cFE3DInput* message)
{
    if (Widget) {
        return Widget->onInput(message);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__11cFE3DWEntry);
#ifdef SKIP_ASM
void cFE3DWEntry::destroyListNode()
{
    if (Entry) {
        delete Entry;
    }
    if (Widget) {
        delete Widget;
    }
    Entry = 0;
    Widget = 0;
    cFE3DWidget::destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getExtent__11cFE3DWEntryP8t4VectorT1);
#ifdef SKIP_ASM
// The corners of the entry: its box and both widgets.
void cFE3DWEntry::getExtent(t4Vector* min, t4Vector* max)
{
    *min = Position;
    *max = *min + EntryBox;
    t4Vector low = *max;
    t4Vector high;
    Entry->getExtent(&low, &high);
    min->x() = low.x() < min->x() ? low.x() : min->x();
    min->y() = low.y() < min->y() ? low.y() : min->y();
    min->z() = low.z() < min->z() ? low.z() : min->z();
    max->x() = max->x() < high.x() ? high.x() : max->x();
    max->y() = max->y() < high.y() ? high.y() : max->y();
    max->z() = max->z() < high.z() ? high.z() : max->z();
    if (Widget) {
        if (WidgetBox.Vector.X != 0) {
            float right = WidgetBox.Vector.X;
            if (EntryBox.Vector.X == 0) {
                right += max->Vector.X;
            } else {
                right += Position.Vector.X + EntryBox.Vector.X;
            }
            right += Spacing;
            max->x() = max->x() < right ? right : max->x();
        }
        if (WidgetBox.Vector.Y != 0) {
            float bottom = Position.Vector.Y + WidgetBox.Vector.Y;
            max->y() = max->y() < bottom ? bottom : max->y();
        }
        Widget->getExtent(&low, &high);
        min->x() = low.x() < min->x() ? low.x() : min->x();
        min->y() = low.y() < min->y() ? low.y() : min->y();
        min->z() = low.z() < min->z() ? low.z() : min->z();
        max->x() = max->x() < high.x() ? high.x() : max->x();
        max->y() = max->y() < high.y() ? high.y() : max->y();
        max->z() = max->z() < high.z() ? high.z() : max->z();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSize__11cFE3DWEntryP8t4Vector);
#ifdef SKIP_ASM
// The size of the entry: its first widget (or the size given for it), the gap and the second widget.
void cFE3DWEntry::getSize(t4Vector* out)
{
    t4Vector size;
    out->x() = out->y() = out->z() = 0;
    Entry->getSize(&size);
    if (EntryBox.Vector.X > size.Vector.X) {
        size.Vector.X = EntryBox.Vector.X;
    }
    if (EntryBox.Vector.Y > size.Vector.Y) {
        size.Vector.Y = EntryBox.Vector.Y;
    }
    if (EntryBox.Vector.X == 0) {
        if (isEntryAlignedLeft()) {
            out->x() = size.Vector.X;
        } else if (isEntryCentredHorizontally()) {
            out->x() = size.Vector.X * 0.5f;
        }
    } else {
        out->x() = EntryBox.Vector.X;
    }
    if (EntryBox.Vector.Y == 0) {
        if (isEntryAlignedTop()) {
            out->y() = size.Vector.Y;
        } else if (isEntryCentredVertically()) {
            out->y() = size.Vector.Y * 0.5f;
        }
    } else {
        out->y() = EntryBox.Vector.Y;
    }
    out->x() += Spacing;
    if (Widget) {
        t4Vector other;
        Widget->getSize(&other);
        if (WidgetBox.Vector.X == 0) {
            if (isWidgetAlignedLeft()) {
                out->x() += other.Vector.X;
            } else if (isWidgetCentredHorizontally()) {
                out->x() += other.Vector.X * 0.5f;
            }
        } else {
            out->x() += WidgetBox.Vector.X;
        }
        if (WidgetBox.Vector.Y == 0) {
            if (isWidgetAlignedTop()) {
                out->y() = other.Vector.Y < out->y() ? out->y() : other.Vector.Y;
            } else if (isWidgetCentredVertically()) {
                float half = other.Vector.Y * 0.5f;
                out->y() = half < out->y() ? out->y() : half;
            }
        } else {
            out->y() = WidgetBox.Vector.Y < out->y() ? out->y() : WidgetBox.Vector.Y;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", format__11cFE3DWEntry);
#ifdef SKIP_ASM
// Lays out the two widgets: each goes to the left, right or middle and the top, bottom or middle of its box.
void cFE3DWEntry::format()
{
    t4Vector position = Position;
    t4Vector size;
    t4Vector target;
    Entry->format();
    Entry->getSize(&size);
    if (isEntryAlignedLeft()) {
        target.x() = position.Vector.X;
    } else if (isEntryAlignedRight()) {
        target.x() = position.Vector.X + EntryBox.Vector.X - size.Vector.X;
    } else {
        target.x() = position.Vector.X + (EntryBox.Vector.X - size.Vector.X) * 0.5f;
    }
    if (isEntryAlignedTop()) {
        target.y() = position.Vector.Y;
    } else if (isEntryAlignedBottom()) {
        target.y() = position.Vector.Y + EntryBox.Vector.Y - size.Vector.Y;
    } else {
        target.y() = position.Vector.Y + (EntryBox.Vector.Y - size.Vector.Y) * 0.5f;
    }
    target.z() = position.Vector.Z;
    moveWidget(Entry, target);
    // The second widget starts after the first one and the gap.
    if (Widget) {
        Widget->format();
        if (EntryBox.Vector.X == 0) {
            if (isEntryAlignedLeft()) {
                position.x() += size.Vector.X;
            } else if (isEntryCentredHorizontally()) {
                position.x() += size.Vector.X * 0.5f;
            }
        } else {
            position.x() += EntryBox.Vector.X;
        }
        position.x() += Spacing;
        t4Vector other;
        Widget->getSize(&other);
        if (isWidgetAlignedLeft()) {
            target.x() = position.Vector.X;
        } else if (isWidgetAlignedRight()) {
            target.x() = position.Vector.X + WidgetBox.Vector.X - other.Vector.X;
        } else {
            target.x() = position.Vector.X + (WidgetBox.Vector.X - other.Vector.X) * 0.5f;
        }
        if (isWidgetAlignedTop()) {
            target.y() = position.Vector.Y;
        } else if (isWidgetAlignedBottom()) {
            target.y() = position.Vector.Y + WidgetBox.Vector.Y - other.Vector.Y;
        } else {
            target.y() = position.Vector.Y + (WidgetBox.Vector.Y - other.Vector.Y) * 0.5f;
        }
        target.z() = position.Vector.Z;
        moveWidget(Widget, target);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", moveBy__11cFE3DWEntryRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWEntry::moveBy(const t4Vector& value)
{
    t4Vector offset = value;
    offset.Vector.W = 0;
    Position += offset;
    Entry->moveBy(value);
    if (Widget) {
        Widget->moveBy(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__11cFE3DWEntry);
#ifdef SKIP_ASM
void cFE3DWEntry::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    Entry->renderText();
    if (Widget) {
        Widget->renderText();
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", addEntry__13cFE3DWListBoxP9cListNode);
#ifdef SKIP_ASM
void cFE3DWListBox::addEntry(cListNode* node)
{
    List.addToEnd(node);
    Selected = static_cast<cFE3DWidget*>(List.first());
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSelectedIndex__13cFE3DWListBox);
#ifdef SKIP_ASM
int cFE3DWListBox::getSelectedIndex()
{
    if (Selected) {
        return Selected->getIndex();
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", onInput__13cFE3DWListBoxPC10cFE3DInput);
#ifdef SKIP_ASM
// Moves the selection through the list, wrapping round at the ends.
int cFE3DWListBox::onInput(const cFE3DInput* message)
{
    if (Selected) {
        if (isLeftKey(&message->Key)) {
            Selected->setFocus(0);
            Selected = static_cast<cFE3DWidget*>(Selected->Prev);
            if (Selected->isSentinel()) {
                Selected = static_cast<cFE3DWidget*>(List.last());
            }
            Selected->setFocus(1);
            if (State) {
                State->onValueChange(reinterpret_cast<const int*>(this));
            }
            return 1;
        }
        if (isRightKey(&message->Key)) {
            Selected->setFocus(0);
            Selected = static_cast<cFE3DWidget*>(Selected->Next);
            if (Selected->isSentinel()) {
                Selected = static_cast<cFE3DWidget*>(List.first());
            }
            Selected->setFocus(1);
            if (State) {
                State->onValueChange(reinterpret_cast<const int*>(this));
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
    List.destroyList();
    Selected = 0;
    cFE3DWidget::destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__13cFE3DWListBox);
#ifdef SKIP_ASM
// Moves the selected widget to the box's place and draws it.
void cFE3DWListBox::renderText()
{
    if (Visible && Selected) {
        t4Vector offset = Position - Selected->Position;
        offset.Vector.W = 1.0f;
        Selected->moveBy(offset);
        Selected->setColour(Colour);
        Selected->renderText();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSize__13cFE3DWListBoxP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWListBox::getSize(t4Vector* out)
{
    if (Selected) {
        Selected->getSize(out);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __15cFE3DWNameEntry);
#ifdef SKIP_ASM
cFE3DWNameEntry::cFE3DWNameEntry()
{
    for (int i = 0; i < 3; i++) {
        Sounds[i] = kFESound_None;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSelectedChar__15cFE3DWNameEntry);
#ifdef SKIP_ASM
char cFE3DWNameEntry::getSelectedChar()
{
    return kNameEntryCharacters[CurrentCell];
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", selectChar__15cFE3DWNameEntryc);
#ifdef SKIP_ASM
void cFE3DWNameEntry::selectChar(char character)
{
    for (int i = 0; i < kNumNameEntryCharacters; i++) {
        if (kNameEntryCharacters[i] == character) {
            CurrentCell = i;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSize__15cFE3DWNameEntryP8t4Vector);
#ifdef SKIP_ASM
// The size of the grid of 42 characters.
void cFE3DWNameEntry::getSize(t4Vector* out)
{
    int columns = NumColumns;
    int rows = (columns + kNumNameEntryCharacters - 1) / columns;
    out->x() = columns * kNameEntryCellSize * TextScale - kNameEntryCellSize * 0.5f * TextScale;
    out->y() = rows * kNameEntryRowHeight * TextScale;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__15cFE3DWNameEntry);
#ifdef SKIP_ASM
void cFE3DWNameEntry::destroyListNode()
{
    if (Cursor) {
        delete Cursor;
        Cursor = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__15cFE3DWNameEntry);
#ifdef SKIP_ASM
// Draws the grid of 42 characters, with the cursor widget at the selected one. An 'e' stands for the word "End" and a
// 'd' for the picture of the delete key.
void cFE3DWNameEntry::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    t4Vector position = Position;
    for (int i = 0; i < kNumNameEntryCharacters; i++) {
        float x = (i % NumColumns) * kNameEntryCellSize * TextScale + position.Vector.X;
        float y = (i / NumColumns) * kNameEntryRowHeight * TextScale + position.Vector.Y;
        char text[2];
        text[0] = kNameEntryCharacters[i];
        text[1] = 0;
        if (i == CurrentCell && Focused) {
            if (Cursor) {
                cFont* font = cAppMan::TheAppMan->MenuFont;
                float cursorY = y + font->MaxCharHeight * TextScale * 0.5f + 2.0f;
                Cursor->setPosition(x + 1.0f, cursorY, 0.0f, 1.0f);
                Cursor->renderText();
            }
            gShapeRenderer.setColour(FocusedColour);
        } else {
            gShapeRenderer.setColour(UnfocusedColour);
        }
        if (text[0] == 'e') {
            cFont* font = cAppMan::TheAppMan->MenuFont;
            float scale = TextScale * kNameEntryLastCellScale;
            float textY = y + font->MaxCharHeight * (TextScale - kNameEntryLastCellScale) * 0.5f;
            font->textCentred(scale, x, textY,
                          LOCALE_getstr(cAppMan::TheAppMan->TextTable, kHSButtonEnd));
        } else if (text[0] == 'd') {
            cFont* font = cAppMan::TheAppMan->MenuFont;
            float height = font->MaxCharHeight * TextScale;
            float iconY = y + height - static_cast<tOverlayPicture*>(getOverlayPicture(this, kFEPicture_DeleteKey))->Height;
            drawPictureScaled(getOverlayPicture(this, kFEPicture_DeleteKey), x, iconY, PICTURE_CENTRED_X, 1.0f, 1.0f);
        } else {
            cAppMan::TheAppMan->MenuFont->textCentred(TextScale, x, y, text);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", onInput__15cFE3DWNameEntryPC10cFE3DInput);
#ifdef SKIP_ASM
// Moves the selection through the grid, wrapping round, or tells the screen of the other two buttons.
int cFE3DWNameEntry::onInput(const cFE3DInput* message)
{
    if (message->Index != cAppMan::TheAppMan->FE3D->ActivePad - 1) {
        return 0;
    }
    if (!message->Key) {
        return 0;
    }
    if (isLeftKey(&message->Key)) {
        if (NumColumns > 1) {
            if (CurrentCell % NumColumns == 0) {
                CurrentCell += NumColumns - 1;
                if (CurrentCell > kNumNameEntryCharacters - 1) {
                    CurrentCell = kNumNameEntryCharacters - 1;
                }
            } else {
                CurrentCell--;
            }
        }
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kNameEntrySound_Move]);
        }
        return 1;
    }
    if (isRightKey(&message->Key)) {
        if (NumColumns > 1) {
            int column = CurrentCell % NumColumns;
            if (column == NumColumns - 1) {
                CurrentCell += 1 - NumColumns;
                if (CurrentCell < 0) {
                    CurrentCell = 0;
                }
            } else if (CurrentCell == kNumNameEntryCharacters - 1) {
                CurrentCell -= column;
            } else {
                CurrentCell++;
            }
        }
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kNameEntrySound_Move]);
        }
        return 1;
    }
    if (isUpKey(&message->Key)) {
        int count = kNumNameEntryCharacters;
        if ((count + NumColumns - 1) / NumColumns > 1) {
            if (CurrentCell / NumColumns == 0) {
                int column = CurrentCell % NumColumns;
                int width = (count - 1) % NumColumns;
                if (column < width) {
                    width++;
                    CurrentCell = count - width + column;
                } else {
                    CurrentCell = count - 1;
                }
            } else {
                CurrentCell -= NumColumns;
            }
        }
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kNameEntrySound_Move]);
        }
        return 1;
    }
    if (isDownKey(&message->Key)) {
        int rows = (NumColumns + kNumNameEntryCharacters - 1) / NumColumns;
        if (rows > 1) {
            if (CurrentCell / NumColumns < rows - 1) {
                CurrentCell += NumColumns;
                if (CurrentCell > kNumNameEntryCharacters - 1) {
                    CurrentCell = kNumNameEntryCharacters - 1;
                }
            } else {
                CurrentCell %= NumColumns;
            }
        }
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kNameEntrySound_Move]);
        }
        return 1;
    }
    if (isSelectKey(message)) {
        State->onSelect(this);
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kNameEntrySound_Select]);
        }
        return 1;
    }
    if (isBackKey(message)) {
        State->onBack(this);
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kNameEntrySound_Back]);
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
      Font(font),
      Shadow(1),
      IsUnicode(0),
      TextID(-1)
{
    TextLayout.setFont(Font);
    cFE3DWText::setSize(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    setAlign(1);
    RemeasureWord = false;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__10cFE3DWText);
#ifdef SKIP_ASM
void cFE3DWText::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    TextLayout.draw(-1, 0);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", update__10cFE3DWText);
#ifdef SKIP_ASM
void cFE3DWText::update()
{
    updateActivity();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSize__10cFE3DWTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWText::getSize(t4Vector* out)
{
    *out = t4Vector(TextLayout.getWidth(), TextLayout.getHeight(), 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeString__10cFE3DWTextPCUs);
#ifdef SKIP_ASM
void cFE3DWText::setUnicodeString(const unsigned short* text)
{
    TextLayout.clearText();
    setUnicodeStringPrivate(text);
    IsUnicode = 1;
    TextID = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setTextByID__FP11cFE3DWidgeti);
#ifdef SKIP_ASM
void setTextByID(cFE3DWidget* widget, int id)
{
    cFE3DWText* text = static_cast<cFE3DWText*>(widget);
    text->TextLayout.clearText();
    text->setUnicodeStringByID(id);
    text->TextID = id;
    text->IsUnicode = 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setText__FP11cFE3DWidgetPCc);
#ifdef SKIP_ASM
void setText(cFE3DWidget* widget, const char* string)
{
    cFE3DWText* text = static_cast<cFE3DWText*>(widget);
    text->TextLayout.clearText();
    text->setAsciiString(string);
    text->IsUnicode = 0;
    text->TextID = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringPrivate__10cFE3DWTextPCUs);
#ifdef SKIP_ASM
void cFE3DWText::setUnicodeStringPrivate(const unsigned short* text)
{
    TextLayout.setFont(Font);
    TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
    TextLayout.addText(text);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringByID__10cFE3DWTexti);
#ifdef SKIP_ASM
void cFE3DWText::setUnicodeStringByID(int id)
{
    setUnicodeStringPrivate(LOCALE_getstr(cAppMan::TheAppMan->TextTable, id));
    TextID = id;
    IsUnicode = 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setAsciiString__10cFE3DWTextPCc);
#ifdef SKIP_ASM
void cFE3DWText::setAsciiString(const char* text)
{
    TextLayout.setFont(Font);
    TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
    IsUnicode = 0;
    TextID = -1;
    TextLayout.addText(text);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __20cFE3DWSingleLineTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DWSingleLineText::cFE3DWSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWidget(state, parent),
      Font(font),
      Shadow(1),
      TextScale(1.0f),
      IsWideText(0),
      TextID(-1),
      Text(0)
{
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_20cFE3DWSingleLineText);
#ifdef SKIP_ASM
cFE3DWSingleLineText::~cFE3DWSingleLineText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", format__20cFE3DWSingleLineText);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::format()
{
    if (IsWideText && TextID >= 0) {
        setUnicodeStringByID(TextID);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__20cFE3DWSingleLineText);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    gShapeRenderer.setColour(Colour);
    if (IsWideText) {
        if (Shadow) {
            Font->textShadowed(TextScale, Position.Vector.X, Position.Vector.Y,
                          static_cast<const unsigned short*>(Text));
        } else {
            Font->text(Position.Vector.X, Position.Vector.Y, static_cast<const unsigned short*>(Text), TextScale);
        }
    } else {
        if (Shadow) {
            Font->textShadowed(TextScale, Position.Vector.X, Position.Vector.Y,
                                      static_cast<const char*>(Text));
        } else {
            Font->text(Position.Vector.X, Position.Vector.Y, static_cast<const char*>(Text), TextScale);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", update__20cFE3DWSingleLineText);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::update()
{
    updateActivity();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSize__20cFE3DWSingleLineTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::getSize(t4Vector* out)
{
    *out = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    if (isEmpty()) {
        return;
    }
    if (IsWideText) {
        out->x() = Font->textExtent(static_cast<const unsigned short*>(getText()), 0, TextScale);
    } else {
        out->x() = Font->textExtent(static_cast<const char*>(getText()), 0, TextScale);
    }
    out->y() = Font->MaxCharHeight * TextScale;
    if (Shadow) { // drawn 2 pixels off
        out->x() += 2.0f;
        out->y() += 2.0f;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeString__20cFE3DWSingleLineTextPCUs);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::setUnicodeString(const unsigned short* text)
{
    Text = text;
    IsWideText = 1;
    TextID = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringByID__20cFE3DWSingleLineTexti);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::setUnicodeStringByID(int id)
{
    Text = LOCALE_getstr(cAppMan::TheAppMan->TextTable, id);
    TextID = id;
    IsWideText = 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setAsciiString__20cFE3DWSingleLineTextPCc);
#ifdef SKIP_ASM
void cFE3DWSingleLineText::setAsciiString(const char* text)
{
    Text = text;
    TextID = -1;
    IsWideText = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeString__28cFE3DWBufferedSingleLineTextPCUs);
#ifdef SKIP_ASM
void cFE3DWBufferedSingleLineText::setUnicodeString(const unsigned short* text)
{
    copyText(Buffer, text);
    cFE3DWSingleLineText::setUnicodeString(Buffer);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setUnicodeStringByID__28cFE3DWBufferedSingleLineTexti);
#ifdef SKIP_ASM
void cFE3DWBufferedSingleLineText::setUnicodeStringByID(int id)
{
    Buffer[0] = 0;
    cFE3DWSingleLineText::setUnicodeStringByID(id);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setAsciiString__28cFE3DWBufferedSingleLineTextPCc);
#ifdef SKIP_ASM
void cFE3DWBufferedSingleLineText::setAsciiString(const char* text)
{
    libc__strcpy_newlib_(reinterpret_cast<char*>(Buffer), text);
    cFE3DWSingleLineText::setAsciiString(reinterpret_cast<char*>(Buffer));
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DWColouredTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DWColouredText::cFE3DWColouredText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWSingleLineText(state, parent, font)
    , FirstWordColour(1.0f, 0.953f, 0.729f, 0.106f)
{
    FirstWordLength = 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_18cFE3DWColouredText);
#ifdef SKIP_ASM
cFE3DWColouredText::~cFE3DWColouredText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__18cFE3DWColouredText);
#ifdef SKIP_ASM
// Draws the first word in its own colour and the rest in the widget's.
void cFE3DWColouredText::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    float x = Position.Vector.X;
    graphics->SetDrawLayer(saved + DrawLayer);
    if (FirstWordLength > 0) {
        gShapeRenderer.setColour(FirstWordColour);
        if (IsWideText) {
            unsigned short buffer[256];
            copyTextPart(buffer, static_cast<const unsigned short*>(Text), FirstWordLength);
            buffer[FirstWordLength] = 0;
            if (Shadow) {
                Font->textShadowed(TextScale, x, Position.Vector.Y, buffer);
            } else {
                Font->text(x, Position.Vector.Y, buffer, TextScale);
            }
            x += Font->textExtent(buffer, 0, TextScale);
        } else {
            char buffer[256];
            strncpy(buffer, static_cast<const char*>(Text), FirstWordLength);
            buffer[FirstWordLength] = 0;
            if (Shadow) {
                Font->textShadowed(TextScale, x, Position.Vector.Y, buffer);
            } else {
                Font->text(x, Position.Vector.Y, buffer, TextScale);
            }
            x += Font->textExtent(buffer, 0, TextScale);
        }
        gShapeRenderer.setColour(Colour);
    } else {
        gShapeRenderer.setColour(FirstWordColour);
    }
    if (IsWideText) {
        const unsigned short* text = static_cast<const unsigned short*>(Text) + FirstWordLength + 1;
        if (Shadow) {
            Font->textShadowed(TextScale, x, Position.Vector.Y, text);
        } else {
            Font->text(x, Position.Vector.Y, text, TextScale);
        }
    } else {
        const char* text = static_cast<const char*>(Text) + FirstWordLength + 1;
        if (Shadow) {
            Font->textShadowed(TextScale, x, Position.Vector.Y, text);
        } else {
            Font->text(x, Position.Vector.Y, text, TextScale);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", update__18cFE3DWColouredText);
#ifdef SKIP_ASM
void cFE3DWColouredText::update()
{
    cFE3DWSingleLineText::update();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", getSize__18cFE3DWColouredTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWColouredText::getSize(t4Vector* out)
{
    cFE3DWSingleLineText::getSize(out);
    if (FirstWordLength > 0) {
        int width = Font->textExtent(" ", 0, TextScale);
        out->Vector.X -= width;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", findFirstSpace__18cFE3DWColouredText);
#ifdef SKIP_ASM
// Stores how long the first word is, or -1 if there is no space.
void cFE3DWColouredText::findFirstSpace()
{
    FirstWordLength = -1;
    if (isEmpty()) {
        return;
    }
    if (IsWideText) {
        for (const unsigned short* p = static_cast<const unsigned short*>(Text); *p != 0; p++) {
            FirstWordLength++;
            if (*p == ' ') {
                return;
            }
        }
    } else {
        for (const char* p = static_cast<const char*>(Text); *p != 0; p++) {
            FirstWordLength++;
            if (*p == ' ') {
                return;
            }
        }
    }
    FirstWordLength = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DScrollingTextP10cFE3DStateP11cFE3DWidgetP5cFont);
#ifdef SKIP_ASM
cFE3DScrollingText::cFE3DScrollingText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWidget(state, parent),
      Font(font),
      TextScale(1.0f),
      Alignment(2),
      NextString(0),
      FirstString(0),
      LastString(0),
      Direction(kScroll_Up),
      Offset(0.0f),
      Speed(0.3f),
      LineSpacing(3.0f),
      NumLines(10),
      TextShadow(0),
      HeadingShadow(1)
{
    MEM_fill(Lines, 0xFFFFFFFF, sizeof(Lines));
    clearLines();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", format__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::format()
{
    NumLines = Size.Vector.Y / (Font->MaxCharHeight * TextScale + LineSpacing);
    NextString = FirstString;
    clearLines();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", addLine__18cFE3DScrollingTexti);
#ifdef SKIP_ASM
// Puts the text into the last line. A bug of the game: if that is taken, this looks behind the end instead of before it.
void cFE3DScrollingText::addLine(int textId)
{
    for (int i = NumLines - 1; i >= 0; i++) {
        if (Lines[i] == -1) {
            Lines[i] = textId;
            return;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", scrollUp__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::scrollUp()
{
    for (int i = 1; i < NumLines; i++) {
        Lines[i - 1] = Lines[i];
    }
    Lines[NumLines - 1] = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", scrollDown__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::scrollDown()
{
    for (int i = NumLines - 1; i > 0; i--) {
        Lines[i] = Lines[i - 1];
    }
    Lines[0] = -1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", countLines__18cFE3DScrollingText);
#ifdef SKIP_ASM
int cFE3DScrollingText::countLines()
{
    int count = 0;
    for (int i = 0; i < NumLines; i++) {
        if (Lines[i] != -1) {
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
    if (countLines() < NumLines && NextString >= FirstString && NextString <= LastString) {
        int textId = NextString;
        if (Direction == kScroll_Up) {
            NextString = textId + 1;
            addLine(textId);
        } else {
            NextString = textId - 1;
            addLine(textId);
        }
    }
    if (countLines() == 0) {
        NextString = Direction == kScroll_Up ? FirstString : LastString;
        clearLines();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", clearLines__18cFE3DScrollingText);
#ifdef SKIP_ASM
void cFE3DScrollingText::clearLines()
{
    for (int i = 0; i < NumLines; i++) {
        Lines[i] = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setSpeed__18cFE3DScrollingTextf);
#ifdef SKIP_ASM
void cFE3DScrollingText::setSpeed(float speed)
{
    float limit = Font->MaxCharHeight * 0.35f;
    if (speed < 0.1f) {
        speed = 0.1f;
    } else if (limit < speed) {
        speed = limit;
    }
    Speed = speed;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", setSize__18cFE3DScrollingTextRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DScrollingText::setSize(const t4Vector& value)
{
    NumLines = value.Vector.Y / (Font->MaxCharHeight * TextScale + LineSpacing);
    Size = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", renderText__18cFE3DScrollingText);
#ifdef SKIP_ASM
// Draws the lines, fading the first and the last with the scroll position.
void cFE3DScrollingText::renderText()
{
    if (!Visible) {
        return;
    }
    cFont* font = Font;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float y = Position.Vector.Y - Offset;
    float step = font->MaxCharHeight * TextScale + LineSpacing;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    for (int i = 0; i < NumLines; i++) {
        if (Lines[i] != -1 &&
            *LOCALE_getstr(cAppMan::TheAppMan->TextTable,
                Lines[i]) != kBlankLineMark[0]) {
            float alpha = 1.0f;
            if (i == 0) {
                alpha = 1.0f - EA::Math::fAbs(Offset) / step;
            } else if (i + 1 == NumLines) {
                alpha = EA::Math::fAbs(Offset) / font->MaxCharHeight;
            }
            if (alpha < 0.0f) {
                alpha = 0.0f;
            } else if (alpha >= 1.0f) {
                alpha = 1.0f;
            }
            if (Direction == kScroll_Down) {
                alpha = 1.0f - alpha;
            }
            // A line that starts with the mark is a heading; the mark itself is not drawn.
            int heading =
                *LOCALE_getstr(cAppMan::TheAppMan->TextTable,
                    Lines[i]) == kHeadingMark[0];
            const unsigned short* text =
                LOCALE_getstr(cAppMan::TheAppMan->TextTable, Lines[i]);
            if (heading) {
                font = Font;
                text++;
            }
            float x = Position.Vector.X;
            if (Alignment == 2) { // in the middle
                x += (Size.Vector.X - font->textExtent(text, 0, TextScale)) * 0.5f;
            } else if (Alignment == 1) { // on the right
                x += Size.Vector.X - font->textExtent(text, 0, TextScale);
            }
            if (heading) {
                tARGB colour = FocusedColour;
                colour.A = alpha;
                gShapeRenderer.setColour(colour);
                if (HeadingShadow) {
                    font->textShadowed(TextScale, x, y, text);
                } else {
                    font->text(x, y, text, TextScale);
                }
            } else {
                tARGB colour = UnfocusedColour;
                colour.A = alpha;
                gShapeRenderer.setColour(colour);
                if (TextShadow) {
                    font->textShadowed(TextScale, x, y, text);
                } else {
                    font->text(x, y, text, TextScale);
                }
            }
        }
        y += step;
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", update__18cFE3DScrollingText);
#ifdef SKIP_ASM
// Moves the lines; once they have moved by a whole line, the next one comes in.
void cFE3DScrollingText::update()
{
    if (Visible) {
        if (Direction == kScroll_Up) {
            Offset += Speed;
        } else {
            Offset -= Speed;
        }
        float step = Font->MaxCharHeight * TextScale + LineSpacing;
        if (step < EA::Math::fAbs(Offset)) {
            if (Direction == kScroll_Up) {
                scrollUp();
            } else {
                scrollDown();
            }
            if (Offset > 0.0f) {
                Offset -= step;
            } else {
                Offset += step;
            }
            addNextLine();
        }
    }
    updateActivity();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", onInput__18cFE3DScrollingTextPC10cFE3DInput);
#ifdef SKIP_ASM
// Up and down speed the text up if it scrolls that way, else they slow it down.
int cFE3DScrollingText::onInput(const cFE3DInput* message)
{
    if (isUpKey(&message->Key)) {
        if (Direction == kScroll_Up) {
            setSpeed(Speed + 0.1f);
        } else {
            setSpeed(Speed - 0.1f);
        }
        return 1;
    }
    if (isDownKey(&message->Key)) {
        if (Direction == kScroll_Down) {
            setSpeed(Speed + 0.1f);
        } else {
            setSpeed(Speed - 0.1f);
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _GLOBAL_$I$renderText__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", setHeadingShadow__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", setTextShadow__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", getTextShadow__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", getSize__18cFE3DScrollingTextP8t4Vector);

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

INCLUDE_ASM("fe/fe3dwidgets", setAlign__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", getAlign__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__18cFE3DScrollingTextf);

INCLUDE_ASM("fe/fe3dwidgets", getTextScale__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", getFont__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", _$_18cFE3DScrollingText);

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

INCLUDE_ASM("fe/fe3dwidgets", setSound__15cFE3DWNameEntryic);

INCLUDE_ASM("fe/fe3dwidgets", getSound__15cFE3DWNameEntryi);

INCLUDE_ASM("fe/fe3dwidgets", isNameEntry__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", update__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", setCursor__15cFE3DWNameEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__15cFE3DWNameEntryf);

INCLUDE_ASM("fe/fe3dwidgets", getTextScale__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", setNumColumns__15cFE3DWNameEntryi);

INCLUDE_ASM("fe/fe3dwidgets", getNumColumns__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", _$_15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", __15cFE3DWNameEntryP10cFE3DStateP11cFE3DWidgeti);

INCLUDE_ASM("fe/fe3dwidgets", __tf15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", getSelected__13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", _$_13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", __13cFE3DWListBoxP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", __tf13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", isEntry__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", update__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetCentredVertically__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedBottom__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedTop__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetCentred__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetCentredHorizontally__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedLeft__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isWidgetAlignedRight__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setWidgetAlignment__11cFE3DWEntryi);

INCLUDE_ASM("fe/fe3dwidgets", getWidgetAlignment__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setWidgetBox__11cFE3DWEntryRC8t4Vector);

INCLUDE_ASM("fe/fe3dwidgets", getWidgetBox__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryCentredVertically__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedBottom__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedTop__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryCentred__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryCentredHorizontally__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedLeft__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isEntryAlignedRight__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setEntryAlignment__11cFE3DWEntryi);

INCLUDE_ASM("fe/fe3dwidgets", getEntryAlignment__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setEntryBox__11cFE3DWEntryRC8t4Vector);

INCLUDE_ASM("fe/fe3dwidgets", getEntryBox__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setSpacing__11cFE3DWEntryf);

INCLUDE_ASM("fe/fe3dwidgets", getSpacing__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setWidget__11cFE3DWEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", getWidget__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", setEntry__11cFE3DWEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", getEntry__11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", _$_11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", __11cFE3DWEntryP10cFE3DStateP11cFE3DWidgetii);

INCLUDE_ASM("fe/fe3dwidgets", __11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", __tf11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", isProgressBar__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", format__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", setFilledTileUV__16cFE3DProgressBarff);

INCLUDE_ASM("fe/fe3dwidgets", setEmptyTileUV__16cFE3DProgressBarff);

INCLUDE_ASM("fe/fe3dwidgets", setFilledPicture__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", setEndPicture__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", setEmptyPicture__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", setHeight__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setWidth__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setDirection__16cFE3DProgressBari);

INCLUDE_ASM("fe/fe3dwidgets", setLimitColour__16cFE3DProgressBarRC5tARGB);

INCLUDE_ASM("fe/fe3dwidgets", setEmptyColour__16cFE3DProgressBarRC5tARGB);

INCLUDE_ASM("fe/fe3dwidgets", setEndColour__16cFE3DProgressBarRC5tARGB);

INCLUDE_ASM("fe/fe3dwidgets", setStartColour__16cFE3DProgressBarRC5tARGB);

INCLUDE_ASM("fe/fe3dwidgets", setStep__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setValue__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setLowerLimit__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setUpperLimit__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setMinimum__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", setMaximum__16cFE3DProgressBarf);

INCLUDE_ASM("fe/fe3dwidgets", getFilledPicture__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getEndPicture__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getEmptyPicture__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getHeight__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getWidth__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getDirection__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getStep__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", getValue__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", _$_16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", __16cFE3DProgressBarP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", setIncreaseArrow__16cFE3DProgressBarP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", getIncreaseArrow__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", setDecreaseArrow__16cFE3DProgressBarP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", getDecreaseArrow__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", __tf16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", isTiledIcon__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", setTileUV__14cFE3DTiledIconff);

INCLUDE_ASM("fe/fe3dwidgets", getTileV__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", getTileU__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", _$_14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", __14cFE3DTiledIconP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", __tf14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", isIcon__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", setPictureFlags__9cFE3DIconi);

INCLUDE_ASM("fe/fe3dwidgets", setTexture__9cFE3DIconi);

INCLUDE_ASM("fe/fe3dwidgets", getTexture__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", _$_9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", __9cFE3DIconP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", __9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", __tf9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", isColouredText__18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", format__18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", setFirstWordColour__18cFE3DWColouredTextG5tARGB);

INCLUDE_ASM("fe/fe3dwidgets", getFirstWordColour__18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", __18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", __tf18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", isBufferedText__28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", _$_28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __28cFE3DWBufferedSingleLineTextP10cFE3DStateP11cFE3DWidgetP5cFont);

INCLUDE_ASM("fe/fe3dwidgets", __28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __tf28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", isSingleLineText__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", getText__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", getRawText__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", getStringID__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", isUnicode__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", isEmpty__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__20cFE3DWSingleLineTextf);

INCLUDE_ASM("fe/fe3dwidgets", getTextScale__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", setShadow__20cFE3DWSingleLineTextb);

INCLUDE_ASM("fe/fe3dwidgets", hasShadow__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", setFont__20cFE3DWSingleLineTextP5cFont);

INCLUDE_ASM("fe/fe3dwidgets", getFont__20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", __tf20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", isText__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setLineHeight__10cFE3DWTextf);

INCLUDE_ASM("fe/fe3dwidgets", setTextScale__10cFE3DWTextf);

INCLUDE_ASM("fe/fe3dwidgets", isEmpty__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", moveBy__10cFE3DWTextRC8t4Vector);

INCLUDE_ASM("fe/fe3dwidgets", setSize__10cFE3DWTextRC8t4Vector);

INCLUDE_ASM("fe/fe3dwidgets", format__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setRemeasureWord__10cFE3DWTextb);

INCLUDE_ASM("fe/fe3dwidgets", getRemeasureWord__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setColour__10cFE3DWTextRC5tARGB);

INCLUDE_ASM("fe/fe3dwidgets", setAlign__10cFE3DWTexti);

INCLUDE_ASM("fe/fe3dwidgets", getAlign__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setShadow__10cFE3DWTextb);

INCLUDE_ASM("fe/fe3dwidgets", hasShadow__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", setFont__10cFE3DWTextP5cFont);

INCLUDE_ASM("fe/fe3dwidgets", getFont__10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", _$_10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", __10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", __tf10cFE3DWText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5130);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5150);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5168);

INCLUDE_ASM("fe/fe3dwidgets", func_002B5180);

INCLUDE_ASM("fe/fe3dwidgets", func_002B51C0);

INCLUDE_RODATA("fe/fe3dwidgets", D_003B7F58);

float kNameEntryRowHeight = 25.0f;
float kNameEntryLastCellScale = 0.8f;
