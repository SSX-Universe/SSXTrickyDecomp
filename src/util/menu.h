#ifndef UTIL_MENU_H
#define UTIL_MENU_H

#include "common.h"

class cMenuItem;
class cMenuSys;

// A menu: a list of items with one focused. Only what decompiled code uses is declared.
class cMenu {
public:
    // Virtual slots in the order of the retail vtable (doc/evidence/vtables_ntsc.tsv); the layout follows the
    // SSX 3 decomp's cMenu, whose first seven virtuals are the same.
    virtual ~cMenu();
    virtual int input();
    virtual int onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);
    virtual void render();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    /* 0x000 */ char Unknown000[0x114];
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
