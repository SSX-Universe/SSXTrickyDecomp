#ifndef UTIL_DEBUGMENU_H
#define UTIL_DEBUGMENU_H

#include "util/menu.h"

// The debug menu's part at 0x1968, which func_00187F58 fills when a course's sound is loaded (unnamed).
struct tDebugMenuUnknown1968 {
    /* 0x000 */ char Unknown000[0x414];
};

// The game's debug menu (RTTI name). Size 0x1D7C.
class cDebugMenu : public cMenu {
public:
    cDebugMenu();
    virtual ~cDebugMenu();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
    void func_00187AD0(); // empty

    /* 0x0118 */ char Unknown118[0x1968 - 0x118]; // its items and the menus they open
    /* 0x1968 */ tDebugMenuUnknown1968 Unknown1968;
};

void func_00187F58(tDebugMenuUnknown1968* menu);

#endif /* UTIL_DEBUGMENU_H */
