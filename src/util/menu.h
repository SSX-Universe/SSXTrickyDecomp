#ifndef UTIL_MENU_H
#define UTIL_MENU_H

#include "common.h"

class cMenu;
class cMenuItem;
class cMenuSys;

// Result of cMenuItem::input and cMenu::input.
enum tMIR {
    MIR_Null = 0,
    MIR_PopMenu = 1,
    MIR_ExitMenu = 2,
    MIR_NextItem = 3,
    MIR_PrevItem = 4,
};

// Where the focus came from when an item gains it.
enum tMIGainFocus {
    MIGF_FromAbove = 0,
    MIGF_FromBelow = 1,
    MIGF_FromOutside = 2,
};

struct tRect {
    float X;
    float Y;
    float W;
    float H;
};

// One line of a menu. The vtable pointer sits after the members (GCC 2.x layout). Only what decompiled code
// uses is declared; the virtual order follows the retail calls (canHaveFocus +0x18, gainFocus +0x30, loseFocus
// +0x38) and the SSX 3 decomp's cMenuItem.
class cMenuItem {
public:
    virtual ~cMenuItem();
    virtual tMIR input();
    virtual int canHaveFocus();
    virtual tRect preRender() = 0;
    virtual void render(const tRect& rect) = 0;
    virtual void gainFocus(tMIGainFocus whence);
    virtual void loseFocus();

    // Flags bit 0: active, bit 3: locked (input is ignored).
    int isActive();
    void activate(int active);
    int isLocked();
    void lock(int locked);
    int getKey();
    bool func_00188B68(int key);
    int func_00188B88(int mask);

    /* 0x00 */ int ID;
    /* 0x04 */ cMenu* Menu;
    /* 0x08 */ int Flags;
    /* 0x0C */ // vtable pointer
};

// A menu: a list of items with one focused. Only what decompiled code uses is declared.
class cMenu {
public:
    cMenu();
    // Virtual slots in the order of the retail vtable (doc/evidence/vtables_ntsc.tsv); the layout follows the
    // SSX 3 decomp's cMenu, whose first seven virtuals are the same.
    virtual ~cMenu();
    virtual tMIR input();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);
    virtual void render();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    void checkFocus();
    int getFocus();
    cMenuItem* getFocusItem();
    void nextFocus();
    void prevFocus();

    /* 0x000 */ int Unknown000;
    /* 0x004 */ cMenuSys* MenuSys;
    /* 0x008 */ int NumItems;
    /* 0x00C */ int FocusItem;
    /* 0x010 */ int TopItem;
    /* 0x014 */ cMenuItem* Items[64];
    /* 0x114 */ // vtable pointer
};

// The menu system: a stack of menus, the top one getting input and drawn.
class cMenuSys {
public:
    cMenuSys();
    ~cMenuSys();

    void init();
    bool isActive();
    void activate(int active);
    int getKey();
    void setActivePad(int pad);
    void render();
    void input();
    bool func_00189720(int key);
    int func_00189760(int mask);
    int func_001897A8();
    void pushMenu(cMenu* menu);
    void popMenu();

    /* 0x00 */ int MenuDepth;
    /* 0x04 */ cMenu* MenuStack[10];
    /* 0x2C */ int ActivePad;
    /* 0x30 */ int Key;
    /* 0x34 */ int Active;
    /* 0x38 */ int Unknown38;
};

#endif /* UTIL_MENU_H */
