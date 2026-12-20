#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "main/loadmodules.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"

#pragma interface

// cStartScreenSingle allocates 0x3CC8 bytes. Its base destructor destroys the text and picture.
class cStartScreen : public cGameModule {
public:
    virtual void unknownSlot1();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182068();
    virtual void unknownSlot6();
    virtual void unknownSlot7() = 0;

    /* 0x0004 */ int Unknown04;
    /* 0x0008 */ cUnknown19C788 Picture;
    /* 0x0044 */ int Unknown44;
    /* 0x0048 */ cUnknown195FF0 Text;
    /* 0x0ABC */ char UnknownABC[0x3CA4 - 0x48 - sizeof(cUnknown195FF0)];
    /* 0x3CA4 */ int Unknown3CA4;
};

#endif
