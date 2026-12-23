#ifndef MAIN_STARTSCREENSINGLE_H
#define MAIN_STARTSCREENSINGLE_H

#include "main/loadscreens.h"

#pragma interface

// The start screen the game makes (RTTI name; func_00184318). Size 0x3CC8.
class cStartScreenSingle : public cStartScreen {
public:
    cStartScreenSingle() { Unknown3CA4 = 0; }
    virtual ~cStartScreenSingle();
    virtual void func_00182068();
    virtual void unknownSlot5();
    virtual int unknownSlot6();
    virtual void unknownSlot7();
    void func_001850E8(int state); // changes the state

    /* 0x3CB4 */ int Unknown3CB4;
    /* 0x3CB8 */ int Unknown3CB8;
    /* 0x3CBC */ int Unknown3CBC;
    /* 0x3CC0 */ int Unknown3CC0;
    /* 0x3CC4 */ int Unknown3CC4; // the state, 0 to 27
};

cStartScreenSingle* func_00184318();

#endif
