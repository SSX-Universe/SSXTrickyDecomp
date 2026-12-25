#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "util/menu.h"
#include "math/eamath.h"
#include "input/padcache.h"
#include "bx/appman.h"
#include "render/font.h"
#include "stdio.h"
#include "ui/textblock.h"
#include "render/2drender.h"
#include "realmem.h"
#include "string.h"

// Descriptive name: fills a box and draws its edges. Nothing uses the last argument.
void drawBox(tRect rect, tRGB colour, int);

#ifdef SKIP_ASM
// Descriptive name: the names of a colour's channels.
static const char* const kChannelNames[3] = { "Red", "Green", "Blue" };
#endif

// Descriptive names: the size of the screen, and the space above and below a menu that scrolls.
enum { kScreenWidth = 640, kScreenHeight = 480, kMenuMargin = 30 };
// Descriptive name: the draw layer of the menus; their boxes are one below it.
enum { kMenuDrawLayer = 12 };

#define MAX(a, b) ((a) > (b) ? (a) : (b))
// Descriptive name: the width of a text in the menu system's font.
#define TEXT_WIDTH(text) Menu->MenuSys->Font->textExtent(text, 0, 1.0f)

// The width of a text, 0 without one (SSX 3's helper).
inline int textWidthOrZero(cMenuItem* item, const char* text)
{
    int width;
    if (text) {
        width = item->Menu->MenuSys->Font->textExtent(text, 0, 1.0f);
    } else {
        width = 0;
    }
    return width;
}

INCLUDE_ASM("util/menu", __9cMenuItemi);

INCLUDE_ASM("util/menu", _$_9cMenuItem);
#ifdef SKIP_ASM
cMenuItem::cMenuItem(int id) : ID(id), Flags(kMenuItemActive)
{
}

cMenuItem::~cMenuItem()
{
}
#endif

INCLUDE_ASM("util/menu", input__9cMenuItem);
#ifdef SKIP_ASM
tMIR cMenuItem::input()
{
    switch (getKey()) {
    case kMenuKeyBack:
        return MIR_PopMenu;
    case kMenuKeyCancel:
        return MIR_ExitMenu;
    case kMenuKeyUp:
        return MIR_PrevItem;
    case kMenuKeyDown:
        return MIR_NextItem;
    }
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::canHaveFocus()
{
    return isActive() && !isLocked();
}
#endif

void cMenuItem::gainFocus(tMIGainFocus whence)
{
}

void cMenuItem::loseFocus()
{
}

INCLUDE_ASM("util/menu", isActive__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isActive()
{
    return Flags & kMenuItemActive;
}
#endif

INCLUDE_ASM("util/menu", activate__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::activate(int active)
{
    if (active) {
        Flags |= kMenuItemActive;
    } else {
        Flags &= ~kMenuItemActive;
    }
}
#endif

INCLUDE_ASM("util/menu", isLocked__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isLocked()
{
    return Flags & kMenuItemLocked;
}
#endif

INCLUDE_ASM("util/menu", lock__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::lock(int locked)
{
    if (locked) {
        Flags |= kMenuItemLocked;
    } else {
        Flags &= ~kMenuItemLocked;
    }
}
#endif

INCLUDE_ASM("util/menu", getKey__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::getKey()
{
    return Menu->MenuSys->getKey();
}
#endif

INCLUDE_ASM("util/menu", isKey__9cMenuItemi);
#ifdef SKIP_ASM
bool cMenuItem::isKey(int key)
{
    return Menu->MenuSys->isKey(key);
}
#endif

INCLUDE_ASM("util/menu", getButtons__9cMenuItemi);
#ifdef SKIP_ASM
int cMenuItem::getButtons(int mask)
{
    return Menu->MenuSys->getButtons(mask);
}
#endif

INCLUDE_ASM("util/menu", __5cMenu);
#ifdef SKIP_ASM
cMenu::cMenu()
{
    MenuSys = 0;
    NumItems = 0;
    FocusItem = 0;
    TopItem = 0;
}
#endif

INCLUDE_ASM("util/menu", _$_5cMenu);
#ifdef SKIP_ASM
cMenu::~cMenu()
{
}
#endif

INCLUDE_ASM("util/menu", checkFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::checkFocus()
{
    if (!Items[FocusItem]->canHaveFocus()) {
        nextFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", nextFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::nextFocus()
{
    int old = FocusItem;
    for (;;) {
        FocusItem = (FocusItem + 1) % NumItems;
        if (FocusItem == old) {
            return;
        }
        if (Items[FocusItem]->canHaveFocus()) {
            break;
        }
    }
    Items[old]->loseFocus();
    Items[FocusItem]->gainFocus(MIGF_FromAbove);
}
#endif

INCLUDE_ASM("util/menu", prevFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::prevFocus()
{
    int old = FocusItem;
    do {
        FocusItem = (FocusItem + NumItems - 1) % NumItems;
        if (FocusItem == old) {
            return;
        }
    } while (!Items[FocusItem]->canHaveFocus());
    Items[old]->loseFocus();
    Items[FocusItem]->gainFocus(MIGF_FromBelow);
}
#endif

INCLUDE_ASM("util/menu", input__5cMenu);
#ifdef SKIP_ASM
tMIR cMenu::input()
{
    checkFocus();
    tMIR result = Items[FocusItem]->input();
    switch (result) {
    case MIR_NextItem:
        nextFocus();
        return MIR_Null;
    case MIR_PrevItem:
        prevFocus();
        return MIR_Null;
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", onCommand__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cMenu::onCommand(cMenuItem* item, int command)
{
    return MIR_Null;
}
#endif

INCLUDE_ASM("util/menu", onChange__5cMenuP9cMenuItem);
#ifdef SKIP_ASM
void cMenu::onChange(cMenuItem* item)
{
}
#endif

INCLUDE_ASM("util/menu", render__5cMenu);
#ifdef SKIP_ASM
// Draws the items centred on the screen. A list that doesn't fit scrolls so that the focused item stays
// visible, with an arrow at each end that has more items.
void cMenu::render()
{
    tRect area;
    tRect rects[kMaxItems];

    area.X = area.Y = area.W = area.H = 0;
    int item;
    for (item = 0; item < NumItems; item++) {
        if (Items[item]->isActive()) {
            rects[item] = Items[item]->preRender();
            area.H += rects[item].H;
            if (area.W < rects[item].W) {
                area.W = rects[item].W;
            }
        } else {
            rects[item].W = rects[item].H = 0;
        }
    }

    area.X = (kScreenWidth - area.W) / 2;
    if (area.H > kScreenHeight - 2 * kMenuMargin) {
        if (FocusItem < TopItem) {
            TopItem = FocusItem;
        }
        int visible = 0;
        for (int i = TopItem; i <= FocusItem; i++) {
            visible += rects[i].H;
        }
        for (int i = TopItem; i < FocusItem && visible > kScreenHeight - 2 * kMenuMargin; i++) {
            visible -= rects[i].H;
            TopItem = i + 1;
        }
        area.Y = kMenuMargin;
    } else {
        TopItem = 0;
        area.Y = (kScreenHeight - area.H) / 2;
    }

    preRender();
    for (item = TopItem; item < NumItems; item++) {
        if (Items[item]->isActive()) {
            if (item != FocusItem && area.Y + rects[item].H > kScreenHeight - kMenuMargin) {
                break;
            }
            rects[item].X = area.X;
            rects[item].Y = area.Y;
            rects[item].W = area.W;
            area.Y += rects[item].H;
            Items[item]->render(rects[item]);
        }
    }

    if (TopItem != 0) {
        renderUpArrow(tRect(309, 8, 22, 15));
    }
    if (item != NumItems) {
        renderDownArrow(tRect(309, 457, 22, 15));
    }
    postRender();
}
#endif

INCLUDE_ASM("util/menu", addItem__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
void cMenu::addItem(cMenuItem* p, int pos)
{
    p->Menu = this;
    if (pos < 0) {
        pos = NumItems;
    }
    for (int i = NumItems; i > pos; i--) {
        Items[i] = Items[i - 1];
    }
    Items[pos] = p;
    if (MenuSys && FocusItem >= pos && NumItems) {
        FocusItem++;
    }
    NumItems++;
}
#endif

INCLUDE_ASM("util/menu", remItem__5cMenui);
#ifdef SKIP_ASM
void cMenu::remItem(int index)
{
    for (int i = index; i < NumItems - 1; i++) {
        Items[i] = Items[i + 1];
    }
    NumItems--;

    if (index < FocusItem) {
        FocusItem--;
    }
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }
    if (index == FocusItem) {
        checkFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", remAllItems__5cMenu);
#ifdef SKIP_ASM
void cMenu::remAllItems()
{
    FocusItem = 0;
    NumItems = 0;
}
#endif

INCLUDE_ASM("util/menu", setFocus__5cMenui);
#ifdef SKIP_ASM
void cMenu::setFocus(int item)
{
    if (item < 0) {
        item += NumItems;
    }
    if (item != FocusItem) {
        Items[FocusItem]->loseFocus();
        FocusItem = item;
        Items[item]->gainFocus(MIGF_FromOutside);
        checkFocus();
    }
}
#endif

INCLUDE_ASM("util/menu", getFocus__5cMenu);
#ifdef SKIP_ASM
int cMenu::getFocus()
{
    checkFocus();
    return FocusItem;
}
#endif

INCLUDE_ASM("util/menu", getFocusItem__5cMenu);
#ifdef SKIP_ASM
cMenuItem* cMenu::getFocusItem()
{
    return Items[getFocus()];
}
#endif

INCLUDE_ASM("util/menu", onGainFocus__5cMenuP8cMenuSys);
#ifdef SKIP_ASM
void cMenu::onGainFocus(cMenuSys* menuSys)
{
    MenuSys = menuSys;
    int focus = FocusItem;
    if (focus >= NumItems) {
        FocusItem = NumItems - 1;
        focus = FocusItem;
    }
    Items[focus]->gainFocus(MIGF_FromOutside);
    checkFocus();
}
#endif

INCLUDE_ASM("util/menu", onLoseFocus__5cMenu);
#ifdef SKIP_ASM
void cMenu::onLoseFocus()
{
    Items[FocusItem]->loseFocus();
    MenuSys = 0;
}
#endif

INCLUDE_ASM("util/menu", __8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::cMenuSys()
{
    MenuDepth = 0;
    init();
}
#endif

INCLUDE_ASM("util/menu", _$_8cMenuSys);
#ifdef SKIP_ASM
cMenuSys::~cMenuSys()
{
}
#endif

INCLUDE_ASM("util/menu", init__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::init()
{
    Key = kMenuKeyNull;
    Font = 0;
    Active = 0;
    MenuDepth = 0;
}
#endif

INCLUDE_ASM("util/menu", isActive__8cMenuSys);
#ifdef SKIP_ASM
bool cMenuSys::isActive()
{
    return (MenuDepth != 0) & (Active != 0);
}
#endif

INCLUDE_ASM("util/menu", activate__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::activate(int active)
{
    Active = active;
}
#endif

INCLUDE_ASM("util/menu", input__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::input()
{
    // The pad's buttons give letters: 'b' is triangle, 'c' circle and 'd' X.
    int key = cAppMan::TheAppMan->Pads->findKey(0);
    Key = static_cast<tMenuKeys>(key);
    if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
        if (key == kMenuKeySelect || key == 'd') {
            Key = kMenuKeyBack;
        }
        if (Key == 'c') {
            Key = kMenuKeySelect;
        }
    } else {
        if (key == 'd') {
            Key = kMenuKeySelect;
        }
        if (Key == 'b') {
            Key = kMenuKeyBack;
        }
    }
    if (MenuDepth != 0) {
        switch (MenuStack[MenuDepth - 1]->input()) {
        case MIR_PopMenu:
            popMenu();
            break;
        case MIR_ExitMenu:
            while (MenuDepth != 0) {
                popMenu();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("util/menu", getKey__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getKey()
{
    return Key;
}
#endif

INCLUDE_ASM("util/menu", isKey__8cMenuSysi);
#ifdef SKIP_ASM
bool cMenuSys::isKey(int key)
{
    return cAppMan::TheAppMan->Pads->GetPad(ActivePad)->Key == key;
}
#endif

INCLUDE_ASM("util/menu", getButtons__8cMenuSysi);
#ifdef SKIP_ASM
int cMenuSys::getButtons(int mask)
{
    return cAppMan::TheAppMan->Pads->GetPad(ActivePad)->Buttons & mask;
}
#endif

INCLUDE_ASM("util/menu", setActivePad__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::setActivePad(int pad)
{
    ActivePad = pad;
}
#endif

INCLUDE_ASM("util/menu", getActivePad__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::getActivePad()
{
    return ActivePad;
}
#endif

INCLUDE_ASM("util/menu", render__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::render()
{
    MenuStack[MenuDepth - 1]->render();
}
#endif

INCLUDE_ASM("util/menu", pushMenu__8cMenuSysP5cMenu);
#ifdef SKIP_ASM
void cMenuSys::pushMenu(cMenu* menu)
{
    if (MenuDepth != 0) {
        MenuStack[MenuDepth - 1]->onLoseFocus();
    }
    MenuStack[MenuDepth++] = menu;
    menu->onGainFocus(this);
    activate(1);
}
#endif

INCLUDE_ASM("util/menu", popMenu__8cMenuSys);
#ifdef SKIP_ASM
void cMenuSys::popMenu()
{
    MenuDepth--;
    MenuStack[MenuDepth]->onLoseFocus();
    if (MenuDepth != 0) {
        MenuStack[MenuDepth - 1]->onGainFocus(this);
    }
    if (MenuDepth == 0) {
        activate(0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cBoolMenuItemiPbPCcT3T3);
#ifdef SKIP_ASM
cBoolMenuItem::cBoolMenuItem(int id, bool* flag, const char* cap, const char* on, const char* off) : cMenuItem(id)
{
    Caption = cap;
    OnText = on;
    OffText = off;
    Flag = flag;
}
#endif

INCLUDE_ASM("util/menu", input__13cBoolMenuItem);
#ifdef SKIP_ASM
// Left/right (when there are on/off texts) or enter toggles the flag.
tMIR cBoolMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (isLocked() || ret != MIR_Null) {
        return ret;
    }

    if ((OnText && OffText && (getKey() == kMenuKeyLeft || getKey() == kMenuKeyRight)) || getKey() == kMenuKeySelect) {
        *Flag = !*Flag;
        Menu->onChange(this);
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cBoolMenuItem);
#ifdef SKIP_ASM
// With on/off texts the item is as wide as the wider of the two; otherwise it is just the caption.
tRect cBoolMenuItem::preRender()
{
    if (OnText && OffText) {
        tRect on;
        tRect off;
        on = textPreRender(Caption, 0, OnText);
        off = textPreRender(Caption, 0, OffText);
        return on.W > off.W ? on : off;
    }
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__13cBoolMenuItemG5tRect);
#ifdef SKIP_ASM
void cBoolMenuItem::render(tRect rect)
{
    if (OnText && OffText) {
        textRender(rect, Caption, 0, *Flag ? OnText : OffText);
    } else {
        textRender(rect, 0, Caption, 0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItem);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem() : cMenuItem(-1)
{
    Caption = 0;
    Enum = 0;
    NumTags = 0;
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItemi);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Enum = 0;
    NumTags = 0;
}
#endif

INCLUDE_ASM("util/menu", __13cEnumMenuItemiPiPCciPC11tCFMEnumTag);
#ifdef SKIP_ASM
cEnumMenuItem::cEnumMenuItem(int id, int* value, const char* caption, int numTags, const tCFMEnumTag* tags)
    : cMenuItem(id)
{
    Caption = caption;
    Enum = value;
    NumTags = numTags;
    Tags = tags;
}
#endif

INCLUDE_ASM("util/menu", setEnumTagsNullTerm__13cEnumMenuItemPC11tCFMEnumTag);
#ifdef SKIP_ASM
// Uses a tag list that ends with a null Text, counting the entries.
void cEnumMenuItem::setEnumTagsNullTerm(const tCFMEnumTag* tags)
{
    Tags = tags;
    NumTags = 0;
    while (tags[NumTags].Text) {
        NumTags++;
    }
}
#endif

INCLUDE_ASM("util/menu", input__13cEnumMenuItem);
#ifdef SKIP_ASM
// Enter runs the menu command; left/up and right/down cycle through the tags. A value that is not in the list
// jumps to the first or last tag.
tMIR cEnumMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (isLocked() || ret != MIR_Null) {
        return ret;
    }

    if (getKey() == kMenuKeySelect) {
        ret = Menu->onCommand(this, 0);
    } else {
        int i = 0;
        while (true) {
            if (i == NumTags) {
                if (getKey() == kMenuKeyLeft || getKey() == kMenuKeyUp) {
                    *Enum = Tags[0].Value;
                    Menu->onChange(this);
                } else if (getKey() == kMenuKeyRight || getKey() == kMenuKeyDown) {
                    *Enum = Tags[NumTags - 1].Value;
                    Menu->onChange(this);
                }
                break;
            } else if (*Enum == Tags[i].Value) {
                if (getKey() == kMenuKeyLeft || getKey() == kMenuKeyUp) {
                    *Enum = Tags[(i + NumTags - 1) % NumTags].Value;
                    Menu->onChange(this);
                } else if (getKey() == kMenuKeyRight || getKey() == kMenuKeyDown) {
                    *Enum = Tags[(i + 1) % NumTags].Value;
                    Menu->onChange(this);
                }
                break;
            }
            i++;
        }
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cEnumMenuItem);
#ifdef SKIP_ASM
// As wide as the widest tag text (or the invalid-value text).
tRect cEnumMenuItem::preRender()
{
    tRect widest;
    widest = textPreRender(Caption, 0, "-- Invalid --");

    for (int i = 0; i < NumTags; i++) {
        tRect rect = textPreRender(Caption, 0, Tags[i].Text);
        if (rect.W > widest.W) {
            widest = rect;
        }
    }
    return widest;
}
#endif

INCLUDE_ASM("util/menu", render__13cEnumMenuItemG5tRect);
#ifdef SKIP_ASM
// Shows the caption and the text of the tag matching the current value.
void cEnumMenuItem::render(tRect rect)
{
    int i = 0;
    for (;;) {
        if (i == NumTags) {
            textRender(rect, Caption, 0, "-- Invalid --");
            break;
        }
        if (*Enum == Tags[i].Value) {
            textRender(rect, Caption, 0, Tags[i].Text);
            return;
        }
        i++;
    }
}
#endif

INCLUDE_ASM("util/menu", __12cSubMenuItemP5cMenuPCc);
#ifdef SKIP_ASM
cSubMenuItem::cSubMenuItem(cMenu* sub, const char* caption) : cMenuItem(-1)
{
    Caption = caption;
    Sub = sub;
}
#endif

INCLUDE_ASM("util/menu", input__12cSubMenuItem);
#ifdef SKIP_ASM
tMIR cSubMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (!isLocked() && result == MIR_Null && getKey() == kMenuKeySelect) {
        Menu->MenuSys->pushMenu(Sub);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cSubMenuItem);
#ifdef SKIP_ASM
tRect cSubMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__12cSubMenuItemG5tRect);
#ifdef SKIP_ASM
void cSubMenuItem::render(tRect rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __12cPopMenuItemPCc);
#ifdef SKIP_ASM
cPopMenuItem::cPopMenuItem(const char* cap) : cMenuItem(-1)
{
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", input__12cPopMenuItem);
#ifdef SKIP_ASM
tMIR cPopMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (!isLocked() && ret == MIR_Null && getKey() == kMenuKeySelect) {
        Menu->MenuSys->popMenu();
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__12cPopMenuItem);
#ifdef SKIP_ASM
tRect cPopMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__12cPopMenuItemG5tRect);
#ifdef SKIP_ASM
void cPopMenuItem::render(tRect rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItem);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem() : cMenuItem(-1)
{
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItemi);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Arg = 0;
    Data = 0;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", __16cCommandMenuItemiPCci);
#ifdef SKIP_ASM
cCommandMenuItem::cCommandMenuItem(int id, const char* cap, int arg) : cMenuItem(id)
{
    Caption = cap;
    Arg = arg;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", init__16cCommandMenuItemPCci);
#ifdef SKIP_ASM
void cCommandMenuItem::init(const char* caption, int arg)
{
    Caption = caption;
    Arg = arg;
    State = 0;
}
#endif

INCLUDE_ASM("util/menu", input__16cCommandMenuItem);
#ifdef SKIP_ASM
tMIR cCommandMenuItem::input()
{
    tMIR ret = cMenuItem::input();

    if (!isLocked() && ret == MIR_Null && getKey() == kMenuKeySelect) {
        ret = Menu->onCommand(this, Arg);
    }
    return ret;
}
#endif

INCLUDE_ASM("util/menu", preRender__16cCommandMenuItem);
#ifdef SKIP_ASM
tRect cCommandMenuItem::preRender()
{
    if (State) {
        return textPreRender(Caption, 0, State);
    }
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__16cCommandMenuItemG5tRect);
#ifdef SKIP_ASM
void cCommandMenuItem::render(tRect rect)
{
    if (State) {
        textRender(rect, Caption, 0, State);
    } else {
        textRender(rect, 0, Caption, 0);
    }
}
#endif

INCLUDE_ASM("util/menu", __13cNullMenuItemPCc);
#ifdef SKIP_ASM
cNullMenuItem::cNullMenuItem(const char* cap) : cMenuItem(-1)
{
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__13cNullMenuItem);
#ifdef SKIP_ASM
int cNullMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__13cNullMenuItem);
#ifdef SKIP_ASM
tRect cNullMenuItem::preRender()
{
    return textPreRender(0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", render__13cNullMenuItemG5tRect);
#ifdef SKIP_ASM
void cNullMenuItem::render(tRect rect)
{
    textRender(rect, 0, Caption, 0);
}
#endif

INCLUDE_ASM("util/menu", __14cSpaceMenuItemi);
#ifdef SKIP_ASM
cSpaceMenuItem::cSpaceMenuItem(int space) : cMenuItem(-1)
{
    Space = space;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__14cSpaceMenuItem);
#ifdef SKIP_ASM
int cSpaceMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cSpaceMenuItem);
#ifdef SKIP_ASM
tRect cSpaceMenuItem::preRender()
{
    tRect t;
    t.X = t.Y = t.W = 0;
    t.H = Space;
    return t;
}
#endif

INCLUDE_ASM("util/menu", render__14cSpaceMenuItemG5tRect);
#ifdef SKIP_ASM
void cSpaceMenuItem::render(tRect rect)
{
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItemi);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem(int id) : cMenuItem(id)
{
    Caption = 0;
    Value = 0;
    Min = 0;
    Max = 0;
    AccelDir = 0;
    AccelCount = 0;
    Mirror = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", __12cIntMenuItemiPiiiPCc);
#ifdef SKIP_ASM
cIntMenuItem::cIntMenuItem(int id, int* value, int mini, int maxi, const char* cap) : cMenuItem(id)
{
    Caption = cap;
    Value = value;
    Min = mini;
    Max = maxi;
    AccelDir = 0;
    AccelCount = 0;
    Mirror = 0;
    Fraction = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", setMinMax__12cIntMenuItemii);
#ifdef SKIP_ASM
// Changes the range and clamps the current value into it.
void cIntMenuItem::setMinMax(int min, int max)
{
    Min = min;
    Max = max;

    if (Value) {
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
    }
}
#endif

INCLUDE_ASM("util/menu", input__12cIntMenuItem);
#ifdef SKIP_ASM
// Left/right on the d-pad changes the value; holding it accelerates. The fractional part is kept between
// frames in Fraction.
tMIR cIntMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    int dir;
    if (getButtons(PAD_DPAD_LEFT)) {
        dir = -1;
    } else {
        dir = getButtons(PAD_DPAD_RIGHT) != 0;
    }

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        Fraction = 1.0f;
        AccelDir = dir;
    }

    if (dir != 0) {
        float delta = 0.1f;
        delta *= AccelCount * AccelCount / 288; // as cFloatMenuItem has it: 200 at 50 frames a second
        float f = Fraction + delta;
        int step = static_cast<int>(f);
        *Value += dir * step;
        Fraction = f - static_cast<float>(step);
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        if (Mirror) {
            *Mirror = *Value;
        }
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_RODATA("util/menu", D_00389978);

INCLUDE_ASM("util/menu", preRender__12cIntMenuItem);
#ifdef SKIP_ASM
tRect cIntMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-99999999");
}
#endif

INCLUDE_ASM("util/menu", render__12cIntMenuItemG5tRect);
#ifdef SKIP_ASM
void cIntMenuItem::render(tRect rect)
{
    char text[100];

    sprintf(text, "%d", *Value);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __14cFloatMenuItemiPfffPCc);
#ifdef SKIP_ASM
cFloatMenuItem::cFloatMenuItem(int id, float* value, float minf, float maxf, const char* cap) : cMenuItem(id)
{
    Caption = cap;
    Value = value;
    Min = minf;
    Max = maxf;
    ValueScale = 1.0f;
    AccelDir = 0.0f;
    AccelCount = 0.0f;
    Mirror = 0;
    ValueOffset = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", input__14cFloatMenuItem);
#ifdef SKIP_ASM
// Left/right on the d-pad changes the value by a fraction of the Min..Max range, accelerating while held.
tMIR cFloatMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float dir = getButtons(PAD_DPAD_LEFT) ? -1.0f : getButtons(PAD_DPAD_RIGHT) ? 1.0f : 0.0f;

    if (dir == AccelDir) {
        AccelCount += 1.0f;
    } else {
        AccelCount = 0.0f;
        AccelDir = dir;
    }

    if (dir != 0.0f) {
        float accel = AccelCount * AccelCount * 50.0f / 60.0f * 50.0f / 60.0f / 200.0f;
        float step = 0.00005f;
        if (!(accel < 1.0f)) {
            step = accel * step;
        }
        *Value += dir * (Max - Min) * step;
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        if (Mirror) {
            *Mirror = *Value;
        }
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cFloatMenuItem);
#ifdef SKIP_ASM
tRect cFloatMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-9999999999.999");
}
#endif

INCLUDE_RODATA("util/menu", D_00389998);

INCLUDE_RODATA("util/menu", D_003899A0);

INCLUDE_ASM("util/menu", render__14cFloatMenuItemG5tRect);
#ifdef SKIP_ASM
void cFloatMenuItem::render(tRect rect)
{
    char text[100];

    sprintf(text, "%.4f", *Value * ValueScale + ValueOffset);
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __14cAngleMenuItemiPfffPCc);
#ifdef SKIP_ASM
cAngleMenuItem::cAngleMenuItem(int id, float* value, float min, float max, const char* caption) : cMenuItem(id)
{
    Caption = caption;
    Value = value;
    Min = min;
    Max = max;
    ValueScale = 1.0f;
    AccelDir = 0.0f;
    AccelCount = 0.0f;
    Mirror = 0;
    ValueOffset = 0.0f;
}
#endif

INCLUDE_ASM("util/menu", input__14cAngleMenuItem);
#ifdef SKIP_ASM
// Left/right on the d-pad changes the value by a fraction of the Min..Max range, accelerating while held.
tMIR cAngleMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float dir = getButtons(PAD_DPAD_LEFT) ? -1.0f : getButtons(PAD_DPAD_RIGHT) ? 1.0f : 0.0f;

    if (dir == AccelDir) {
        AccelCount += 1.0f;
    } else {
        AccelCount = 0.0f;
        AccelDir = dir;
    }

    if (dir != 0.0f) {
        float accel = AccelCount * AccelCount * 50.0f / 60.0f * 50.0f / 60.0f / 200.0f;
        float step = 0.00005f;
        if (!(accel < 1.0f)) {
            step = accel * step;
        }
        *Value += dir * (Max - Min) * step;
        if (*Value < Min) {
            *Value = Min;
        }
        if (*Value > Max) {
            *Value = Max;
        }
        if (Mirror) {
            *Mirror = *Value;
        }
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", preRender__14cAngleMenuItem);
#ifdef SKIP_ASM
tRect cAngleMenuItem::preRender()
{
    return textPreRender(Caption, 0, "-9999999999.999");
}
#endif

INCLUDE_ASM("util/menu", render__14cAngleMenuItemG5tRect);
#ifdef SKIP_ASM
// Shows the angle in degrees.
void cAngleMenuItem::render(tRect rect)
{
    char text[100];

    sprintf(text, "%3.2f", *Value * (180.0f / EA::Math::kPi));
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __15cStringMenuItemi);
#ifdef SKIP_ASM
cStringMenuItem::cStringMenuItem(int id) : cMenuItem(id)
{
}
#endif

INCLUDE_ASM("util/menu", __15cStringMenuItemiPCcPci);
#ifdef SKIP_ASM
cStringMenuItem::cStringMenuItem(int id, const char* caption, char* text, int size) : cMenuItem(id)
{
    init(caption, text, size);
}
#endif

INCLUDE_ASM("util/menu", init__15cStringMenuItemPCcPci);
#ifdef SKIP_ASM
void cStringMenuItem::init(const char* caption, char* text, int size)
{
    Caption = caption;
    Text = text;
    Size = size;
    Cursor = 0;
}
#endif

INCLUDE_ASM("util/menu", input__15cStringMenuItem);
#ifdef SKIP_ASM
// Whether the item accepts the character.
inline bool isValidChar(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// Descriptive name: the next valid character in the direction step.
inline char stepChar(char c, int step)
{
    do {
        c += step;
    } while (!isValidChar(c));
    return c;
}

// Left and right move the cursor; right also adds a character at the end. Circle and X step the character under it, square
// puts one in and square with a shoulder button takes it out.
tMIR cStringMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    switch (getKey()) {
    case kMenuKeyLeft:
        if (Cursor != 0) {
            Cursor--;
        }
        break;
    case kMenuKeyRight: {
        int length = libc__strlen(Text);
        if (Cursor < length - 1) {
            Cursor++;
        } else if (length < Size - 1) {
            Cursor = length;
            Text[length] = stepChar(0, 1);
            Text[length + 1] = 0;
            Menu->onChange(this);
        }
        break;
    }
    case 'c': // circle
        Text[Cursor] = stepChar(Text[Cursor], 1);
        Menu->onChange(this);
        break;
    case kMenuKeySelect: // X
        Text[Cursor] = stepChar(Text[Cursor], -1);
        Menu->onChange(this);
        break;
    case 'a': { // square
        int length = libc__strlen(Text);
        if (length < Size - 1) {
            Text[length + 1] = 0;
            while (Cursor < length--) {
                Text[length + 1] = Text[length];
            }
            Text[Cursor] = stepChar(0, 1);
            Menu->onChange(this);
        }
        break;
    }
    case 'A': { // square with a shoulder button
        int i = Cursor;
        while ((Text[i] = Text[i + 1]) != 0) {
            i++;
        }
        if (Cursor >= i) {
            Cursor = i - 1;
        }
        Menu->onChange(this);
        break;
    }
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", __14cColorMenuItemP4tRGBi);
#ifdef SKIP_ASM
cColorMenuItem::cColorMenuItem(tRGB* color, int adjust) : cMenuItem(-1)
{
    Color = color;
    Adjust = adjust;
}
#endif

INCLUDE_ASM("util/menu", input__14cColorMenuItem);
#ifdef SKIP_ASM
// Left/right on the pad changes the selected channel (clamped to 0..1), accelerating while held.
tMIR cColorMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    int dir;
    if (getButtons(PAD_DPAD_LEFT)) {
        dir = -1;
    } else {
        dir = getButtons(PAD_DPAD_RIGHT) != 0;
    }

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        AccelDir = dir;
    }

    if (dir != 0) {
        int accel = AccelCount * AccelCount / 288;
        float step = 0.1f / 256.0f;
        step *= (accel > 0 ? accel : 1);
        float value = (*Color)[Adjust];
        value += static_cast<float>(dir) * step;
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (value > 1.0f) {
            value = 1.0f;
        }
        (*Color)[Adjust] = value;
        Menu->onChange(this);
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", onCommand__19cExpandMenuItemMenuP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cExpandMenuItemMenu::onCommand(cMenuItem* item, int command)
{
    return Item->onCommand(item, command);
}
#endif

INCLUDE_ASM("util/menu", onChange__19cExpandMenuItemMenuP9cMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItemMenu::onChange(cMenuItem* item)
{
    Item->onChange(item);
}
#endif

INCLUDE_ASM("util/menu", __15cExpandMenuItem);
#ifdef SKIP_ASM
cExpandMenuItem::cExpandMenuItem() : cMenuItem(-1), Title(0)
{
    ExpandMenu.Item = this;
}
#endif

INCLUDE_ASM("util/menu", __15cExpandMenuItemiP9cMenuItem);
#ifdef SKIP_ASM
cExpandMenuItem::cExpandMenuItem(int id, cMenuItem* title) : cMenuItem(id), Title(title)
{
    ExpandMenu.Item = this;
    if (Title) {
        addItem(Title, -1);
    }
}
#endif

INCLUDE_ASM("util/menu", addItem__15cExpandMenuItemP9cMenuItemi);
#ifdef SKIP_ASM
void cExpandMenuItem::addItem(cMenuItem* p, int pos)
{
    ExpandMenu.addItem(p, pos);
}
#endif

INCLUDE_ASM("util/menu", remItem__15cExpandMenuItemi);
#ifdef SKIP_ASM
void cExpandMenuItem::remItem(int index)
{
    ExpandMenu.remItem(index);
}
#endif

INCLUDE_ASM("util/menu", remAllItems__15cExpandMenuItem);
#ifdef SKIP_ASM
// Removes the children, keeping the title line.
void cExpandMenuItem::remAllItems()
{
    ExpandMenu.remAllItems();
    if (Title) {
        addItem(Title, -1);
    }
}
#endif

INCLUDE_ASM("util/menu", setTitle__15cExpandMenuItemP9cMenuItem);
#ifdef SKIP_ASM
// Replaces the title line.
void cExpandMenuItem::setTitle(cMenuItem* title)
{
    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i] == Title) {
            ExpandMenu.remItem(i);
            break;
        }
    }
    Title = title;
    addItem(title, 0);
}
#endif

INCLUDE_ASM("util/menu", input__15cExpandMenuItem);
#ifdef SKIP_ASM
// Passes input to the focused item of the expanded list. Moving past either end of the list hands the
// move back to the parent menu (the focus inside the list stays where it was).
tMIR cExpandMenuItem::input()
{
    ExpandMenu.checkFocus();
    int oldFocus = ExpandMenu.FocusItem;
    tMIR mir = ExpandMenu.Items[oldFocus]->input();

    if (isLocked()) {
        return mir;
    }

    switch (mir) {
    case MIR_NextItem:
        ExpandMenu.nextFocus();
        if (oldFocus < ExpandMenu.FocusItem) {
            return MIR_Null;
        }
        ExpandMenu.setFocus(oldFocus);
        return MIR_NextItem;

    case MIR_PrevItem:
        ExpandMenu.prevFocus();
        if (ExpandMenu.FocusItem < oldFocus) {
            return MIR_Null;
        }
        ExpandMenu.setFocus(oldFocus);
        return MIR_PrevItem;
    }
    return mir;
}
#endif

INCLUDE_ASM("util/menu", onCommand__15cExpandMenuItemP9cMenuItemi);
#ifdef SKIP_ASM
tMIR cExpandMenuItem::onCommand(cMenuItem* item, int command)
{
    return Menu->onCommand(item, command);
}
#endif

INCLUDE_ASM("util/menu", onChange__15cExpandMenuItemP9cMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::onChange(cMenuItem* item)
{
    Menu->onChange(item);
}
#endif

INCLUDE_ASM("util/menu", preRender__15cExpandMenuItem);
#ifdef SKIP_ASM
// Measures the child items: the height adds up all of them while this item has the focus and only the title
// otherwise; the width is the widest, with the other children indented by 20.
tRect cExpandMenuItem::preRender()
{
    tRect total;
    total.X = total.Y = total.W = total.H = 0;
    ExpandMenu.MenuSys = Menu->MenuSys;

    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i]->isActive()) {
            ItemRect[i] = ExpandMenu.Items[i]->preRender();
            if (this == Menu->getFocusItem() || ExpandMenu.Items[i] == Title) {
                total.H += ItemRect[i].H;
            }
            int width = ItemRect[i].W + 20;
            if (ExpandMenu.Items[i] == Title) {
                width = ItemRect[i].W;
            }
            if (total.W < width) {
                total.W = width;
            }
        } else {
            tRect none;
            none.X = 0;
            none.Y = 0;
            none.W = 0;
            none.H = 0;
            ItemRect[i] = none;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("util/menu", render__15cExpandMenuItemG5tRect);
#ifdef SKIP_ASM
// Stacks the lines of the list: the title always, and all of them (indented) while the item has the focus.
void cExpandMenuItem::render(tRect rect)
{
    for (int i = 0; i < ExpandMenu.NumItems; i++) {
        if (ExpandMenu.Items[i]->isActive()) {
            if (this == Menu->getFocusItem() || ExpandMenu.Items[i] == Title) {
                int indent = ExpandMenu.Items[i] == Title ? 0 : 20;
                ItemRect[i].X = rect.X + indent;
                ItemRect[i].Y = rect.Y;
                ItemRect[i].W = rect.W - indent;
                ExpandMenu.Items[i]->render(ItemRect[i]);
                rect.Y += ItemRect[i].H;
            }
        }
    }
}
#endif

INCLUDE_ASM("util/menu", gainFocus__15cExpandMenuItem12tMIGainFocus);
#ifdef SKIP_ASM
// Entering from above focuses the first item of the list, from below the last.
void cExpandMenuItem::gainFocus(tMIGainFocus whence)
{
    cMenuItem::gainFocus(whence);

    switch (whence) {
    case MIGF_FromAbove:
        ExpandMenu.setFocus(0);
        break;
    case MIGF_FromBelow:
        ExpandMenu.setFocus(-1);
        break;
    }
    ExpandMenu.onGainFocus(Menu->MenuSys);
}
#endif

INCLUDE_ASM("util/menu", loseFocus__15cExpandMenuItem);
#ifdef SKIP_ASM
void cExpandMenuItem::loseFocus()
{
    cMenuItem::loseFocus();
    ExpandMenu.onLoseFocus();
}
#endif

INCLUDE_ASM("util/menu", __17cRGBTitleMenuItemPCcP4tRGB);
#ifdef SKIP_ASM
cRGBTitleMenuItem::cRGBTitleMenuItem(const char* cap, tRGB* c) : cMenuItem(-1)
{
    Color = c;
    Caption = cap;
}
#endif

INCLUDE_ASM("util/menu", canHaveFocus__17cRGBTitleMenuItem);
#ifdef SKIP_ASM
int cRGBTitleMenuItem::canHaveFocus()
{
    return 0;
}
#endif

INCLUDE_ASM("util/menu", __12cRGBMenuItemiPCcP4tRGB);
#ifdef SKIP_ASM
cRGBMenuItem::cRGBMenuItem(int id, const char* caption, tRGB* color)
    : cExpandMenuItem(id, &Title), Color(color), Red(color, 0), Green(color, 1), Blue(color, 2),
      Title(caption, color)
{
    Mirror = 0;
    addItem(&Red, -1);
    addItem(&Green, -1);
    addItem(&Blue, -1);
}
#endif

INCLUDE_ASM("util/menu", input__12cRGBMenuItem);
#ifdef SKIP_ASM
tMIR cRGBMenuItem::input()
{
    tMIR result = cExpandMenuItem::input();

    if (isLocked()) {
        return result;
    }
    if (Mirror) {
        *Mirror = *Color;
    }
    return result;
}
#endif

INCLUDE_ASM("util/menu", __10cErrorMenu);
#ifdef SKIP_ASM
cErrorMenu::cErrorMenu() : Error(0), Space(10), Ok(0)
{
    addItem(&Error, -1);
    addItem(&Space, -1);
    addItem(&Ok, -1);
}
#endif

INCLUDE_ASM("util/menu", __10cErrorMenuPCcT1);
#ifdef SKIP_ASM
cErrorMenu::cErrorMenu(const char* error, const char* ok) : Error(error), Space(30), Ok(ok)
{
    addItem(&Error, -1);
    addItem(&Space, -1);
    addItem(&Ok, -1);
}
#endif

INCLUDE_ASM("util/menu", preRender__5cMenu);
#ifdef SKIP_ASM
void cMenu::preRender()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;

    SavedDrawLayer = graphics->GetDrawLayer();
    graphics->SetDrawLayer(kMenuDrawLayer);
    graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_GREATER, 0.08f);
}
#endif

INCLUDE_ASM("util/menu", postRender__5cMenu);
#ifdef SKIP_ASM
void cMenu::postRender()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;

    graphics->SetDrawLayer(SavedDrawLayer);
    graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
}
#endif

INCLUDE_ASM("util/menu", drawBox__FG5tRectG4tRGBi);
#ifdef SKIP_ASM
// The edges are lighter at the top and left and darker at the bottom and right.
void drawBox(tRect rect, tRGB colour, int)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;

    graphics->SetDrawLayer(kMenuDrawLayer - 1);
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(0.8f, colour);
    gShapeRenderer.drawRect(rect);
    tRGB light(bracket(0.0f, colour.R * 1.4f, 1.0f), bracket(0.0f, colour.G * 1.4f, 1.0f),
               bracket(0.0f, colour.B * 1.4f, 1.0f));
    gShapeRenderer.setColour(0.8f, light);
    gShapeRenderer.drawLine(rect.X + 0.5f, rect.Y + 0.5f, rect.X + rect.W - 0.5f, rect.Y + 0.5f);
    gShapeRenderer.drawLine(rect.X + 0.5f, rect.Y + 0.5f, rect.X + 0.5f, rect.Y + rect.H - 0.5f);
    tRGB dark(colour.R * 0.7f, colour.G * 0.7f, colour.B * 0.7f);
    gShapeRenderer.setColour(0.8f, dark);
    gShapeRenderer.drawLine(rect.X + 0.5f, rect.Y + rect.H - 0.5f, rect.X + rect.W - 0.5f, rect.Y + rect.H - 0.5f);
    gShapeRenderer.drawLine(rect.X + rect.W - 0.5f, rect.Y + 0.5f, rect.X + rect.W - 0.5f, rect.Y + rect.H - 0.5f);
    graphics->SetDrawLayer(kMenuDrawLayer);
}
#endif

#ifdef SKIP_ASM
cMenuSys gMenuSystem;
// Descriptive names: the colours of the items' boxes and texts.
static const tRGB kItemBoxColour = tRGB(0.0f, 0.0f, 0.459f);
static const tRGB kFocusItemBoxColour = tRGB(1.0f, 1.0f, 0.0f);
static const tRGB kLockedItemBoxColour = tRGB(0.6273f, 0.6258f, 1.0f);
static const tRGB kItemTextColour = tRGB(1.0f, 1.0f, 0.0f);
static const tRGB kFocusItemTextColour = tRGB(0.0f, 0.0f, 1.0f);
static const tRGB kLockedItemTextColour = tRGB(0.0f, 0.0f, 0.0199f);
#endif

INCLUDE_ASM("util/menu", renderUpArrow__5cMenuRC5tRect);
#ifdef SKIP_ASM
void cMenu::renderUpArrow(const tRect& rect)
{
    drawBox(rect, kFocusItemBoxColour, 1);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    gShapeRenderer.setColour(kItemTextColour);
    gShapeRenderer.drawLine(rect.X + 4.0f, rect.Y + rect.H - 4.0f, rect.X + rect.W * 0.5f, rect.Y + 4.0f);
    gShapeRenderer.drawLine(rect.X + rect.W * 0.5f, rect.Y + 4.0f, rect.X + rect.W - 4.0f, rect.Y + rect.H - 4.0f);
    gShapeRenderer.drawLine(rect.X + 4.0f, rect.Y + rect.H - 5.0f, rect.X + rect.W * 0.5f, rect.Y + 3.0f);
    gShapeRenderer.drawLine(rect.X + rect.W * 0.5f, rect.Y + 3.0f, rect.X + rect.W - 4.0f, rect.Y + rect.H - 5.0f);
}
#endif

INCLUDE_ASM("util/menu", renderDownArrow__5cMenuRC5tRect);
#ifdef SKIP_ASM
void cMenu::renderDownArrow(const tRect& rect)
{
    drawBox(rect, kFocusItemBoxColour, 1);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    gShapeRenderer.setColour(kItemTextColour);
    gShapeRenderer.drawLine(rect.X + 4.0f, rect.Y + 4.0f, rect.X + rect.W * 0.5f, rect.Y + rect.H - 4.0f);
    gShapeRenderer.drawLine(rect.X + rect.W * 0.5f, rect.Y + rect.H - 4.0f, rect.X + rect.W - 4.0f, rect.Y + 4.0f);
    gShapeRenderer.drawLine(rect.X + 4.0f, rect.Y + 5.0f, rect.X + rect.W * 0.5f, rect.Y + rect.H - 3.0f);
    gShapeRenderer.drawLine(rect.X + rect.W * 0.5f, rect.Y + rect.H - 3.0f, rect.X + rect.W - 4.0f, rect.Y + 5.0f);
}
#endif

INCLUDE_ASM("util/menu", textPreRender__9cMenuItemPCcT1T1);
#ifdef SKIP_ASM
// The size of a line with these texts. With all three, the middle one stands in the middle of the line.
tRect cMenuItem::textPreRender(const char* left, const char* center, const char* right)
{
    tRect rect;

    rect.X = rect.Y = 0;
    if (left && center && right) {
        rect.W = TEXT_WIDTH(center) + MAX(TEXT_WIDTH(left), TEXT_WIDTH(right)) * 2 + 40;
        rect.H = Menu->MenuSys->Font->MaxCharHeight;
    } else {
        int width = textWidthOrZero(this, left);
        if (center) {
            width += TEXT_WIDTH(center);
        }
        if (right) {
            width += TEXT_WIDTH(right);
        }
        rect.W = width;
        rect.H = Menu->MenuSys->Font->MaxCharHeight;
        if ((left && (center || right)) || (center && right)) {
            rect.W += 20;
        }
    }
    rect.H += 4;
    rect.W = (rect.W >? 200) + 20;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", textRender__9cMenuItemG5tRectPCcT2T2G4tRGBT5);
#ifdef SKIP_ASM
void cMenuItem::textRender(tRect rect, const char* left, const char* center, const char* right, tRGB boxColour,
                           tRGB textColour)
{
    drawBox(rect, boxColour, 1);
    gShapeRenderer.setColour(textColour);
    if (left) {
        Menu->MenuSys->Font->text(rect.X + 10, rect.Y + 1, left, 1.0f);
    }
    if (center) {
        int width = TEXT_WIDTH(center);
        Menu->MenuSys->Font->text(rect.X + (rect.W - width) / 2, rect.Y + 1, center, 1.0f);
    }
    if (right) {
        int width = TEXT_WIDTH(right);
        Menu->MenuSys->Font->text(rect.X + (rect.W - width) - 10, rect.Y + 1, right, 1.0f);
    }
}
#endif

INCLUDE_ASM("util/menu", textRender__9cMenuItemG5tRectPCcT2T2);
#ifdef SKIP_ASM
void cMenuItem::textRender(tRect rect, const char* left, const char* center, const char* right)
{
    bool focused = this == Menu->getFocusItem();

    if (isLocked()) {
        textRender(rect, left, center, right, kLockedItemBoxColour, kLockedItemTextColour);
    } else {
        textRender(rect, left, center, right, focused ? kFocusItemBoxColour : kItemBoxColour,
                   focused ? kFocusItemTextColour : kItemTextColour);
    }
}
#endif

INCLUDE_ASM("util/menu", preRender__15cStringMenuItem);
#ifdef SKIP_ASM
tRect cStringMenuItem::preRender()
{
    tRect rect;

    rect.X = rect.Y = 0;
    rect.W = TEXT_WIDTH(Caption) + 20;
    rect.W += TEXT_WIDTH("BoogldyDoBoogldyDi");
    rect.H = Menu->MenuSys->Font->MaxCharHeight;
    rect.H += 4;
    rect.W = (rect.W >? 200) + 20;
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__15cStringMenuItemG5tRect);
#ifdef SKIP_ASM
// The caption, the text at the right edge and, in the focused item, a cursor under the current character.
void cStringMenuItem::render(tRect rect)
{
    bool focused = this == Menu->getFocusItem();

    drawBox(rect, focused ? kFocusItemBoxColour : kItemBoxColour, 1);
    tRGB textColour = focused ? kFocusItemTextColour : kItemTextColour;
    gShapeRenderer.setColour(textColour);
    Menu->MenuSys->Font->text(rect.X + 10, rect.Y + 1, Caption, 1.0f);
    int width = TEXT_WIDTH(Text);
    Menu->MenuSys->Font->text(rect.X + (rect.W - width) - 10, rect.Y + 1, Text, 1.0f);

    char saved = Text[Cursor];
    Text[Cursor] = 0;
    int left = TEXT_WIDTH(Text);
    Text[Cursor] = saved;
    saved = Text[Cursor + 1];
    Text[Cursor + 1] = 0;
    int right = left + 2 >? TEXT_WIDTH(Text);
    Text[Cursor + 1] = saved;
    if (focused) {
        gShapeRenderer.drawLine(static_cast<float>(rect.X) + (rect.W - width + left) - 10.0f, rect.Y + 5.0f,
                                 static_cast<float>(rect.X) + (rect.W - width + right) - 10.0f, rect.Y + 5.0f);
        gShapeRenderer.drawLine(static_cast<float>(rect.X) + (rect.W - width + left) - 10.0f, rect.Y + 6.0f,
                                 static_cast<float>(rect.X) + (rect.W - width + right) - 10.0f, rect.Y + 6.0f);
    }
}
#endif

INCLUDE_ASM("util/menu", preRender__14cColorMenuItem);
#ifdef SKIP_ASM
tRect cColorMenuItem::preRender()
{
    tRect rect;

    rect.X = rect.Y = 0;
    rect.H = Menu->MenuSys->Font->MaxCharHeight + 4;
    rect.W = MAX(MAX(TEXT_WIDTH(kChannelNames[0]), TEXT_WIDTH(kChannelNames[1])), TEXT_WIDTH(kChannelNames[2]));
    rect.W = rect.W + TEXT_WIDTH("999") + 242; // the bar takes 182
    return rect;
}
#endif

INCLUDE_ASM("util/menu", render__14cColorMenuItemG5tRect);
#ifdef SKIP_ASM
// The channel's name and value, then a bar that runs through the channel's range with a marker at the value.
void cColorMenuItem::render(tRect rect)
{
    drawBox(rect, this == Menu->getFocusItem() ? kFocusItemBoxColour : kItemBoxColour, 1);
    int barX = rect.X + rect.W - 192;
    int valueX = barX - 20;
    tRGB textColour = this == Menu->getFocusItem() ? kFocusItemTextColour : kItemTextColour;
    gShapeRenderer.setColour(textColour);
    Menu->MenuSys->Font->text(rect.X + 10, rect.Y + 1, kChannelNames[Adjust], 1.0f);
    char text[16];
    sprintf(text, "%d", static_cast<int>((*Color)[Adjust] * 255.99f));
    cFont* font = Menu->MenuSys->Font;
    font->text(valueX - font->textExtent(text, 0, 1.0f), rect.Y + 1, text, 1.0f);

    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    tRect bar(barX, rect.Y + rect.H - 13, 182, 11);
    tRGB from = *Color;
    tRGB to = *Color;
    from[Adjust] = 0.0f;
    to[Adjust] = 1.0f;
    tARGB left(1.0f, from.R, from.G, from.B);
    tARGB right(1.0f, to.R, to.G, to.B);
    gShapeRenderer.drawRect(bar.X, bar.Y, bar.W, bar.H, left, right, right, left);
    float marker = static_cast<int>(bar.X + bar.W * (*Color)[Adjust]);
    gShapeRenderer.drawLine(marker, bar.Y - 2.0f, marker - 5.0f, bar.Y - 7.0f);
    gShapeRenderer.drawLine(marker, bar.Y - 2.0f, marker + 5.0f, bar.Y - 7.0f);
}
#endif

INCLUDE_ASM("util/menu", preRender__17cRGBTitleMenuItem);
#ifdef SKIP_ASM
// The caption plus room for the colour swatch: 53 wider and at least 27 high.
tRect cRGBTitleMenuItem::preRender()
{
    tRect r = textPreRender(Caption, 0, 0);
    r.W += 53;
    r.H = r.H >? 27;
    return r;
}
#endif

INCLUDE_ASM("util/menu", render__17cRGBTitleMenuItemG5tRect);
#ifdef SKIP_ASM
// The caption and a swatch of the colour at the right edge.
void cRGBTitleMenuItem::render(tRect rect)
{
    textRender(rect, Caption, 0, 0);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    gShapeRenderer.setColour(*Color);
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    gShapeRenderer.drawRect(tRect(rect.X + rect.W - 33, rect.Y + 4, 23, 23));
}
#endif

INCLUDE_ASM("util/menu", _GLOBAL_$D$__9cMenuItemi);

INCLUDE_ASM("util/menu", _GLOBAL_$I$__9cMenuItemi);

INCLUDE_ASM("util/menu", drawRect__9c2DRenderRC5tRect);

INCLUDE_ASM("util/menu", setColour__9c2DRenderfG4tRGB);

INCLUDE_ASM("util/menu", func_0018DF70);

INCLUDE_RODATA("util/menu", _vt$10cErrorMenu);

INCLUDE_RODATA("util/menu", _vt$12cRGBMenuItem);

INCLUDE_RODATA("util/menu", _vt$17cRGBTitleMenuItem);

INCLUDE_RODATA("util/menu", _vt$15cExpandMenuItem);

INCLUDE_RODATA("util/menu", _vt$19cExpandMenuItemMenu);

INCLUDE_RODATA("util/menu", _vt$14cColorMenuItem);

INCLUDE_RODATA("util/menu", _vt$15cStringMenuItem);

INCLUDE_RODATA("util/menu", _vt$14cAngleMenuItem);

INCLUDE_RODATA("util/menu", _vt$14cFloatMenuItem);

INCLUDE_RODATA("util/menu", _vt$12cIntMenuItem);

INCLUDE_RODATA("util/menu", _vt$14cSpaceMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cNullMenuItem);

INCLUDE_RODATA("util/menu", _vt$16cCommandMenuItem);

INCLUDE_RODATA("util/menu", _vt$12cPopMenuItem);

INCLUDE_RODATA("util/menu", _vt$12cSubMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cEnumMenuItem);

INCLUDE_RODATA("util/menu", _vt$13cBoolMenuItem);

INCLUDE_RODATA("util/menu", _vt$5cMenu);

INCLUDE_RODATA("util/menu", _vt$9cMenuItem);

INCLUDE_ASM("util/menu", __tf10cErrorMenu);

INCLUDE_ASM("util/menu", _$_10cErrorMenu);

INCLUDE_ASM("util/menu", setCaption__12cRGBMenuItemPCc);

INCLUDE_ASM("util/menu", __tf12cRGBMenuItem);

INCLUDE_ASM("util/menu", _$_12cRGBMenuItem);

INCLUDE_ASM("util/menu", setCaption__17cRGBTitleMenuItemPCc);

INCLUDE_ASM("util/menu", __tf17cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", _$_17cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", __tf15cExpandMenuItem);

INCLUDE_ASM("util/menu", _$_15cExpandMenuItem);

INCLUDE_ASM("util/menu", __tf19cExpandMenuItemMenu);

INCLUDE_ASM("util/menu", _$_19cExpandMenuItemMenu);

INCLUDE_ASM("util/menu", __tf14cColorMenuItem);

INCLUDE_ASM("util/menu", _$_14cColorMenuItem);

INCLUDE_ASM("util/menu", __tf15cStringMenuItem);

INCLUDE_ASM("util/menu", _$_15cStringMenuItem);

INCLUDE_ASM("util/menu", setValueScale__14cAngleMenuItemff);

INCLUDE_ASM("util/menu", setCaption__14cAngleMenuItemPCc);

INCLUDE_ASM("util/menu", setMinMax__14cAngleMenuItemff);

INCLUDE_ASM("util/menu", setValue__14cAngleMenuItemPf);

INCLUDE_ASM("util/menu", __tf14cAngleMenuItem);

INCLUDE_ASM("util/menu", _$_14cAngleMenuItem);

INCLUDE_ASM("util/menu", setValueScale__14cFloatMenuItemff);

INCLUDE_ASM("util/menu", setCaption__14cFloatMenuItemPCc);

INCLUDE_ASM("util/menu", setMinMax__14cFloatMenuItemff);

INCLUDE_ASM("util/menu", setValue__14cFloatMenuItemPf);

INCLUDE_ASM("util/menu", __tf14cFloatMenuItem);

INCLUDE_ASM("util/menu", _$_14cFloatMenuItem);

INCLUDE_ASM("util/menu", setCaption__12cIntMenuItemPCc);

INCLUDE_ASM("util/menu", setValue__12cIntMenuItemPi);

INCLUDE_ASM("util/menu", __tf12cIntMenuItem);

INCLUDE_ASM("util/menu", _$_12cIntMenuItem);

INCLUDE_ASM("util/menu", __tf14cSpaceMenuItem);

INCLUDE_ASM("util/menu", _$_14cSpaceMenuItem);

INCLUDE_ASM("util/menu", setStateText__13cNullMenuItemPCc);

INCLUDE_ASM("util/menu", setCaption__13cNullMenuItemPCc);

INCLUDE_ASM("util/menu", __tf13cNullMenuItem);

INCLUDE_ASM("util/menu", _$_13cNullMenuItem);

INCLUDE_ASM("util/menu", setCaption__16cCommandMenuItemPCc);

INCLUDE_ASM("util/menu", setStateText__16cCommandMenuItemPCc);

INCLUDE_ASM("util/menu", __tf16cCommandMenuItem);

INCLUDE_ASM("util/menu", _$_16cCommandMenuItem);

INCLUDE_ASM("util/menu", setCaption__12cPopMenuItemPCc);

INCLUDE_ASM("util/menu", __tf12cPopMenuItem);

INCLUDE_ASM("util/menu", _$_12cPopMenuItem);

INCLUDE_ASM("util/menu", setMenu__12cSubMenuItemP5cMenu);

INCLUDE_ASM("util/menu", __tf12cSubMenuItem);

INCLUDE_ASM("util/menu", _$_12cSubMenuItem);

INCLUDE_ASM("util/menu", setCaption__13cEnumMenuItemPCc);

INCLUDE_ASM("util/menu", setEnum__13cEnumMenuItemPi);

INCLUDE_ASM("util/menu", setEnumTags__13cEnumMenuItemiPC11tCFMEnumTag);

INCLUDE_ASM("util/menu", __tf13cEnumMenuItem);

INCLUDE_ASM("util/menu", _$_13cEnumMenuItem);

INCLUDE_ASM("util/menu", setCaption__13cBoolMenuItemPCc);

INCLUDE_ASM("util/menu", setValue__13cBoolMenuItemPb);

INCLUDE_ASM("util/menu", __tf13cBoolMenuItem);

INCLUDE_ASM("util/menu", _$_13cBoolMenuItem);

INCLUDE_ASM("util/menu", getFont__9cMenuItem);

INCLUDE_ASM("util/menu", getFont__5cMenu);

INCLUDE_ASM("util/menu", getMenuSys__5cMenu);

INCLUDE_ASM("util/menu", __tf5cMenu);

INCLUDE_ASM("util/menu", getID__9cMenuItem);

INCLUDE_ASM("util/menu", setID__9cMenuItemi);

INCLUDE_ASM("util/menu", __tf9cMenuItem);

INCLUDE_ASM("util/menu", func_0018E7D8__FPv);

INCLUDE_ASM("util/menu", func_0018E818__9c2DRenderffff);

INCLUDE_ASM("util/menu", func_0018E830__9c2DRenderfff);

INCLUDE_RODATA("util/menu", D_0038A070);

INCLUDE_RODATA("util/menu", D_0038A078);

INCLUDE_RODATA("util/menu", D_0038A080);

INCLUDE_RODATA("util/menu", D_0038A088);

INCLUDE_RODATA("util/menu", D_0038A098);

