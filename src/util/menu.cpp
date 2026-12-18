#include "util/menu.h"
#include "input/padcache.h"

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

INCLUDE_ASM("util/menu", func_00189240);

INCLUDE_ASM("util/menu", func_001892E8);

INCLUDE_ASM("util/menu", func_00189390);

INCLUDE_ASM("util/menu", func_001893A0);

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
// 82%, see doc/problematic_functions.md
void cMenu::onGainFocus(cMenuSys* menuSys)
{
    MenuSys = menuSys;
    if (FocusItem >= NumItems) {
        FocusItem = NumItems - 1;
    }
    Items[FocusItem]->gainFocus(MIGF_FromOutside);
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
// 97% (needs -G0 for util/menu), see doc/problematic_functions.md
void cMenuSys::input()
{
    int key = D_00337C58->PadCache->func_0017A840(0);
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
    return D_00337C58->PadCache->GetPad(ActivePad)->Unknown2C == key;
}
#endif

INCLUDE_ASM("util/menu", func_00189760__8cMenuSysi);
#ifdef SKIP_ASM
int cMenuSys::func_00189760(int mask)
{
    return D_00337C58->PadCache->GetPad(ActivePad)->Unknown10 & mask;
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

INCLUDE_ASM("util/menu", func_00189948);

INCLUDE_ASM("util/menu", func_001899C0);

INCLUDE_ASM("util/menu", func_00189A90);

INCLUDE_ASM("util/menu", func_00189B98);

INCLUDE_ASM("util/menu", func_00189C38);

INCLUDE_ASM("util/menu", func_00189C80);

INCLUDE_ASM("util/menu", func_00189CC0);

INCLUDE_ASM("util/menu", func_00189D38);

INCLUDE_ASM("util/menu", func_00189D78);

INCLUDE_ASM("util/menu", func_0018A000);

INCLUDE_ASM("util/menu", func_0018A118);

INCLUDE_ASM("util/menu", func_0018A1D0);

INCLUDE_ASM("util/menu", func_0018A228);

INCLUDE_ASM("util/menu", func_0018A298);

INCLUDE_ASM("util/menu", func_0018A2D0);

INCLUDE_ASM("util/menu", func_0018A320);

INCLUDE_ASM("util/menu", func_0018A368);

INCLUDE_ASM("util/menu", func_0018A3D8);

INCLUDE_ASM("util/menu", func_0018A410);

INCLUDE_ASM("util/menu", func_0018A460);

INCLUDE_ASM("util/menu", func_0018A498);

INCLUDE_ASM("util/menu", func_0018A4E0);

INCLUDE_ASM("util/menu", func_0018A538);

INCLUDE_ASM("util/menu", func_0018A548);

INCLUDE_ASM("util/menu", func_0018A5D0);

INCLUDE_ASM("util/menu", func_0018A628);

INCLUDE_ASM("util/menu", func_0018A6B8);

INCLUDE_ASM("util/menu", func_0018A700);

INCLUDE_ASM("util/menu", func_0018A708);

INCLUDE_ASM("util/menu", func_0018A740);

INCLUDE_ASM("util/menu", func_0018A790);

INCLUDE_ASM("util/menu", func_0018A7D8);

INCLUDE_ASM("util/menu", func_0018A7E0);

void func_0018A818()
{
}

INCLUDE_ASM("util/menu", func_0018A820);

INCLUDE_ASM("util/menu", func_0018A878);

INCLUDE_ASM("util/menu", func_0018A900);

INCLUDE_ASM("util/menu", func_0018A940);

INCLUDE_ASM("util/menu", func_0018AAB0);

INCLUDE_ASM("util/menu", func_0018AAE8);

INCLUDE_ASM("util/menu", func_0018AB68);

INCLUDE_ASM("util/menu", func_0018ABF8);

INCLUDE_ASM("util/menu", func_0018ADA8);

INCLUDE_ASM("util/menu", func_0018ADE0);

INCLUDE_ASM("util/menu", func_0018AE80);

INCLUDE_ASM("util/menu", func_0018AF10);

INCLUDE_ASM("util/menu", func_0018B0C0);

INCLUDE_ASM("util/menu", func_0018B0F8);

INCLUDE_ASM("util/menu", func_0018B198);

INCLUDE_ASM("util/menu", func_0018B1D0);

INCLUDE_ASM("util/menu", func_0018B240);

INCLUDE_ASM("util/menu", func_0018B258);

INCLUDE_ASM("util/menu", func_0018B660);

INCLUDE_ASM("util/menu", func_0018B6B8);

INCLUDE_ASM("util/menu", func_0018B810);

INCLUDE_ASM("util/menu", func_0018B840);

INCLUDE_ASM("util/menu", func_0018B870);

INCLUDE_ASM("util/menu", func_0018B8F8);

INCLUDE_ASM("util/menu", func_0018B9A0);

INCLUDE_ASM("util/menu", func_0018B9A8);

INCLUDE_ASM("util/menu", func_0018B9B0);

INCLUDE_ASM("util/menu", func_0018B9F8);

INCLUDE_ASM("util/menu", func_0018BA68);

INCLUDE_ASM("util/menu", func_0018BB58);

INCLUDE_ASM("util/menu", func_0018BB88);

INCLUDE_ASM("util/menu", func_0018BBB8);

INCLUDE_ASM("util/menu", func_0018BD78);

INCLUDE_ASM("util/menu", func_0018BEB0);

INCLUDE_ASM("util/menu", func_0018BF28);

INCLUDE_ASM("util/menu", func_0018BF50);

INCLUDE_ASM("util/menu", func_0018BFA8);

INCLUDE_ASM("util/menu", func_0018BFB0);

INCLUDE_ASM("util/menu", func_0018C0A8);

INCLUDE_ASM("util/menu", func_0018C118);

INCLUDE_ASM("util/menu", func_0018C1C8);

INCLUDE_ASM("util/menu", func_0018C288);

INCLUDE_ASM("util/menu", func_0018C318);

INCLUDE_ASM("util/menu", func_0018C380);

INCLUDE_ASM("util/menu", func_0018C728);

INCLUDE_ASM("util/menu", func_0018C9D0);

INCLUDE_ASM("util/menu", func_0018CC78);

INCLUDE_ASM("util/menu", func_0018CEB8);

INCLUDE_ASM("util/menu", func_0018D0C8);

INCLUDE_ASM("util/menu", func_0018D280);

INCLUDE_ASM("util/menu", func_0018D360);

INCLUDE_ASM("util/menu", func_0018D6A0);

INCLUDE_ASM("util/menu", func_0018D8D8);

INCLUDE_ASM("util/menu", func_0018DCE0);

INCLUDE_ASM("util/menu", func_0018DD58);

INCLUDE_ASM("util/menu", func_0018DE50);

INCLUDE_ASM("util/menu", func_0018DE60);

INCLUDE_ASM("util/menu", func_0018DF38);

INCLUDE_ASM("util/menu", func_0018DF60);

INCLUDE_ASM("util/menu", func_0018DF70);

INCLUDE_ASM("util/menu", __tf10cErrorMenu);

INCLUDE_ASM("util/menu", func_0018DFD0);

INCLUDE_ASM("util/menu", func_0018E028);

INCLUDE_ASM("util/menu", __tf12cRGBMenuItem);

INCLUDE_ASM("util/menu", func_0018E080);

INCLUDE_ASM("util/menu", func_0018E0E8);

INCLUDE_ASM("util/menu", __tf17cRGBTitleMenuItem);

INCLUDE_ASM("util/menu", func_0018E140);

INCLUDE_ASM("util/menu", __tf15cExpandMenuItem);

INCLUDE_ASM("util/menu", func_0018E198);

INCLUDE_ASM("util/menu", __tf19cExpandMenuItemMenu);

INCLUDE_ASM("util/menu", func_0018E228);

INCLUDE_ASM("util/menu", __tf14cColorMenuItem);

INCLUDE_ASM("util/menu", func_0018E280);

INCLUDE_ASM("util/menu", __tf15cStringMenuItem);

INCLUDE_ASM("util/menu", func_0018E2D8);

INCLUDE_ASM("util/menu", func_0018E2E0);

INCLUDE_ASM("util/menu", func_0018E2F0);

INCLUDE_ASM("util/menu", func_0018E2F8);

INCLUDE_ASM("util/menu", func_0018E308);

INCLUDE_ASM("util/menu", __tf14cAngleMenuItem);

INCLUDE_ASM("util/menu", func_0018E360);

INCLUDE_ASM("util/menu", func_0018E368);

INCLUDE_ASM("util/menu", func_0018E378);

INCLUDE_ASM("util/menu", func_0018E380);

INCLUDE_ASM("util/menu", func_0018E390);

INCLUDE_ASM("util/menu", __tf14cFloatMenuItem);

INCLUDE_ASM("util/menu", func_0018E3E8);

INCLUDE_ASM("util/menu", func_0018E3F0);

INCLUDE_ASM("util/menu", func_0018E3F8);

INCLUDE_ASM("util/menu", __tf12cIntMenuItem);

INCLUDE_ASM("util/menu", func_0018E450);

INCLUDE_ASM("util/menu", __tf14cSpaceMenuItem);

INCLUDE_ASM("util/menu", func_0018E4A8);

INCLUDE_ASM("util/menu", func_0018E4B0);

INCLUDE_ASM("util/menu", func_0018E4B8);

INCLUDE_ASM("util/menu", __tf13cNullMenuItem);

INCLUDE_ASM("util/menu", func_0018E510);

INCLUDE_ASM("util/menu", func_0018E518);

INCLUDE_ASM("util/menu", func_0018E520);

INCLUDE_ASM("util/menu", __tf16cCommandMenuItem);

INCLUDE_ASM("util/menu", func_0018E578);

INCLUDE_ASM("util/menu", func_0018E580);

INCLUDE_ASM("util/menu", __tf12cPopMenuItem);

INCLUDE_ASM("util/menu", func_0018E5D8);

INCLUDE_ASM("util/menu", func_0018E5E0);

INCLUDE_ASM("util/menu", __tf12cSubMenuItem);

INCLUDE_ASM("util/menu", func_0018E638);

INCLUDE_ASM("util/menu", func_0018E640);

INCLUDE_ASM("util/menu", func_0018E648);

INCLUDE_ASM("util/menu", func_0018E650);

INCLUDE_ASM("util/menu", __tf13cEnumMenuItem);

INCLUDE_ASM("util/menu", func_0018E6B0);

INCLUDE_ASM("util/menu", func_0018E6B8);

INCLUDE_ASM("util/menu", func_0018E6C0);

INCLUDE_ASM("util/menu", __tf13cBoolMenuItem);

INCLUDE_ASM("util/menu", func_0018E718);
