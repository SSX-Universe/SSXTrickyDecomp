#ifdef SKIP_ASM
#pragma implementation "menu.h"
#endif

#include "util/menu.h"
#include "input/padcache.h"
#include "bx/appman.h"
#include "stdio.h"

INCLUDE_ASM("util/menu", __9cMenuItemi);

INCLUDE_ASM("util/menu", _$_9cMenuItem);
#ifdef SKIP_ASM
cMenuItem::~cMenuItem()
{
}
#endif

INCLUDE_ASM("util/menu", input__9cMenuItem);
#ifdef SKIP_ASM
tMIR cMenuItem::input()
{
    switch (getKey()) {
    case 8:
        return MIR_PopMenu;
    case 0x1B:
        return MIR_ExitMenu;
    case 0x4800:
        return MIR_PrevItem;
    case 0x5000:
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
    return Flags & 1;
}
#endif

INCLUDE_ASM("util/menu", activate__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::activate(int active)
{
    if (active) {
        Flags |= 1;
    } else {
        Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("util/menu", isLocked__9cMenuItem);
#ifdef SKIP_ASM
int cMenuItem::isLocked()
{
    return Flags & 8;
}
#endif

INCLUDE_ASM("util/menu", lock__9cMenuItemi);
#ifdef SKIP_ASM
void cMenuItem::lock(int locked)
{
    if (locked) {
        Flags |= 8;
    } else {
        Flags &= ~8;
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

INCLUDE_ASM("util/menu", func_00188B68__9cMenuItemi);
#ifdef SKIP_ASM
bool cMenuItem::func_00188B68(int key)
{
    return Menu->MenuSys->func_00189720(key);
}
#endif

INCLUDE_ASM("util/menu", func_00188B88__9cMenuItemi);
#ifdef SKIP_ASM
int cMenuItem::func_00188B88(int mask)
{
    return Menu->MenuSys->func_00189760(mask);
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
// 86%, see doc/problematic_functions.md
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
// 88%, see doc/problematic_functions.md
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

INCLUDE_ASM("util/menu", addItem__5cMenuP9cMenuItemi);
#ifdef SKIP_ASM
// 47%, see doc/problematic_functions.md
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
// 45%, see doc/problematic_functions.md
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
    Key = 0;
    Unknown38 = 0;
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
// 97%, see doc/problematic_functions.md
void cMenuSys::input()
{
    int key = D_00337C58->Pads->func_0017A840(0);
    Key = key;
    if (D_00337C58->Unknown58 == 4) {
        if (key == 13 || key == 100) {
            Key = 8;
        }
        if (Key == 99) {
            Key = 13;
        }
    } else {
        if (key == 100) {
            Key = 13;
        }
        if (Key == 98) {
            Key = 8;
        }
    }
    if (MenuDepth != 0) {
        switch (MenuStack[MenuDepth - 1]->input()) {
        case 1:
            popMenu();
            break;
        case 2:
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

INCLUDE_ASM("util/menu", func_00189720__8cMenuSysi);
#ifdef SKIP_ASM
bool cMenuSys::func_00189720(int key)
{
    return D_00337C58->Pads->GetPad(ActivePad)->Unknown2C == key;
}
#endif

INCLUDE_ASM("util/menu", func_00189760__8cMenuSysi);
#ifdef SKIP_ASM
int cMenuSys::func_00189760(int mask)
{
    return D_00337C58->Pads->GetPad(ActivePad)->Unknown10 & mask;
}
#endif

INCLUDE_ASM("util/menu", setActivePad__8cMenuSysi);
#ifdef SKIP_ASM
void cMenuSys::setActivePad(int pad)
{
    ActivePad = pad;
}
#endif

INCLUDE_ASM("util/menu", func_001897A8__8cMenuSys);
#ifdef SKIP_ASM
int cMenuSys::func_001897A8()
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
// 78%, see doc/problematic_functions.md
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

    if ((OnText && OffText && (getKey() == 0x4B00 || getKey() == 0x4D00)) || getKey() == 0xD) {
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

    if (getKey() == 0xD) {
        ret = Menu->onCommand(this, 0);
    } else {
        int i = 0;
        while (true) {
            if (i == NumTags) {
                if (getKey() == 0x4B00 || getKey() == 0x4800) {
                    *Enum = Tags[0].Value;
                    Menu->onChange(this);
                } else if (getKey() == 0x4D00 || getKey() == 0x5000) {
                    *Enum = Tags[NumTags - 1].Value;
                    Menu->onChange(this);
                }
                break;
            } else if (*Enum == Tags[i].Value) {
                if (getKey() == 0x4B00 || getKey() == 0x4800) {
                    *Enum = Tags[(i + NumTags - 1) % NumTags].Value;
                    Menu->onChange(this);
                } else if (getKey() == 0x4D00 || getKey() == 0x5000) {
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
// 98%, see doc/problematic_functions.md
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
// 54%, see doc/problematic_functions.md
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

    if (!isLocked() && result == MIR_Null && getKey() == 0xD) {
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

    if (!isLocked() && ret == MIR_Null && getKey() == 0xD) {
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

    if (!isLocked() && ret == MIR_Null && getKey() == 0xD) {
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
// 86%, see doc/problematic_functions.md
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
// 93%, see doc/problematic_functions.md
// Left/right on the d-pad changes the value; holding it accelerates. The fractional part is kept between
// frames in Fraction.
tMIR cIntMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    int dir;
    if (func_00188B88(8)) {
        dir = -1;
    } else {
        dir = func_00188B88(4) != 0;
    }

    if (dir == AccelDir) {
        AccelCount++;
    } else {
        AccelCount = 0;
        Fraction = 1.0f;
        AccelDir = dir;
    }

    if (dir != 0) {
        float f = Fraction + (float)(AccelCount * AccelCount / 288) * 0.1f;
        int step = (int)f;
        *Value += dir * step;
        Fraction = f - (float)step;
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
// 91%, see doc/problematic_functions.md
// Left/right on the d-pad changes the value by a fraction of the Min..Max range, accelerating while held.
tMIR cFloatMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float dir = func_00188B88(8) ? -1.0f : func_00188B88(4) ? 1.0f : 0.0f;

    if (dir == AccelDir) {
        AccelCount = AccelCount + 1.0f;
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
// 91%, see doc/problematic_functions.md
// Left/right on the d-pad changes the value by a fraction of the Min..Max range, accelerating while held.
tMIR cAngleMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    float dir = func_00188B88(8) ? -1.0f : func_00188B88(4) ? 1.0f : 0.0f;

    if (dir == AccelDir) {
        AccelCount = AccelCount + 1.0f;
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

    sprintf(text, "%3.2f", *Value * (180.0f / 3.14159265f));
    textRender(rect, Caption, 0, text);
}
#endif

INCLUDE_ASM("util/menu", __15cStringMenuItem);

INCLUDE_ASM("util/menu", __15cStringMenuItemiPCcPci);

INCLUDE_ASM("util/menu", init__15cStringMenuItemPCcPci);

INCLUDE_ASM("util/menu", input__15cStringMenuItem);

INCLUDE_ASM("util/menu", __14cColorMenuItemP5tARGBi);
#ifdef SKIP_ASM
cColorMenuItem::cColorMenuItem(tARGB* color, int adjust) : cMenuItem(-1)
{
    Color = color;
    Adjust = adjust;
}
#endif

INCLUDE_ASM("util/menu", input__14cColorMenuItem);

INCLUDE_ASM("util/menu", onCommand__19cExpandMenuItemMenuP9cMenuItemi);

INCLUDE_ASM("util/menu", onChange__19cExpandMenuItemMenuP9cMenuItem);

INCLUDE_ASM("util/menu", __15cExpandMenuItem);

INCLUDE_ASM("util/menu", __15cExpandMenuItemiP9cMenuItem);

INCLUDE_ASM("util/menu", addItem__15cExpandMenuItemP9cMenuItemi);

INCLUDE_ASM("util/menu", remItem__15cExpandMenuItemi);

INCLUDE_ASM("util/menu", remAllItems__15cExpandMenuItem);

INCLUDE_ASM("util/menu", setTitle__15cExpandMenuItemP9cMenuItem);

INCLUDE_ASM("util/menu", input__15cExpandMenuItem);

INCLUDE_ASM("util/menu", onCommand__15cExpandMenuItemP9cMenuItemi);

INCLUDE_ASM("util/menu", onChange__15cExpandMenuItemP9cMenuItem);

INCLUDE_ASM("util/menu", preRender__15cExpandMenuItem);

INCLUDE_ASM("util/menu", render__15cExpandMenuItemG5tRect);

INCLUDE_ASM("util/menu", gainFocus__15cExpandMenuItem12tMIGainFocus);

INCLUDE_ASM("util/menu", loseFocus__15cExpandMenuItem);

INCLUDE_ASM("util/menu", __17cRGBTitleMenuItemPCcP5tARGB);
#ifdef SKIP_ASM
cRGBTitleMenuItem::cRGBTitleMenuItem(const char* cap, tARGB* c) : cMenuItem(-1)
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

INCLUDE_ASM("util/menu", __12cRGBMenuItemiPCcP5tARGB);

INCLUDE_ASM("util/menu", input__12cRGBMenuItem);

INCLUDE_ASM("util/menu", __10cErrorMenu);

INCLUDE_ASM("util/menu", __10cErrorMenuPCcT1);

INCLUDE_ASM("util/menu", func_0018C288);

INCLUDE_ASM("util/menu", func_0018C318);

INCLUDE_ASM("util/menu", func_0018C380);

INCLUDE_ASM("util/menu", func_0018C728);

INCLUDE_ASM("util/menu", func_0018C9D0);

INCLUDE_ASM("util/menu", textPreRender__9cMenuItemPCcT1T1);

INCLUDE_ASM("util/menu", func_0018CEB8);

INCLUDE_ASM("util/menu", textRender__9cMenuItemG5tRectPCcT2T2);

INCLUDE_ASM("util/menu", func_0018D280);

INCLUDE_ASM("util/menu", func_0018D360);

INCLUDE_ASM("util/menu", preRender__14cColorMenuItem);

INCLUDE_ASM("util/menu", render__14cColorMenuItemG5tRect);

INCLUDE_ASM("util/menu", preRender__17cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", render__17cRGBTitleMenuItemG5tRect);

INCLUDE_ASM("util/menu", func_0018DE50);

INCLUDE_ASM("util/menu", func_0018DE60);

INCLUDE_ASM("util/menu", func_0018DF38);

INCLUDE_ASM("util/menu", func_0018DF60);

INCLUDE_ASM("util/menu", func_0018DF70);

INCLUDE_ASM("util/menu", __tf10cErrorMenu);

INCLUDE_ASM("util/menu", func_0018DFD0);

INCLUDE_ASM("util/menu", setCaption__12cRGBMenuItemPCc);

INCLUDE_ASM("util/menu", __tf12cRGBMenuItem);

INCLUDE_ASM("util/menu", func_0018E080);

INCLUDE_ASM("util/menu", setCaption__17cRGBTitleMenuItemPCc);

INCLUDE_ASM("util/menu", __tf17cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", _$_17cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", __tf15cExpandMenuItem);

INCLUDE_ASM("util/menu", func_0018E198);

INCLUDE_ASM("util/menu", __tf19cExpandMenuItemMenu);

INCLUDE_ASM("util/menu", func_0018E228);

INCLUDE_ASM("util/menu", __tf14cColorMenuItem);

INCLUDE_ASM("util/menu", _$_14cColorMenuItem);

INCLUDE_ASM("util/menu", __tf15cStringMenuItem);

INCLUDE_ASM("util/menu", func_0018E2D8);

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
