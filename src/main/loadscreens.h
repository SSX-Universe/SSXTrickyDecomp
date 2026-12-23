#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "main/memcard.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"

#pragma interface

// cStartScreenSingle allocates 0x3CC8 bytes. Its base destructor destroys the text and picture.
class cStartScreen : public cGameModule {
public:
    cStartScreen() : Picture(0) {}
    virtual void unknownSlot1();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182068();
    virtual int unknownSlot6();
    virtual void unknownSlot7() = 0;

    int func_001834A8(); // the buttons pressed this frame, over all the pads
    // Draws a text box; buttons is a set of prompts (func_00183C20) or 0.
    void func_00183538(const unsigned short* text, int buttons, int centred);
    void func_00183660(); // the "press start" text, faded by Unknown3CA8
    float func_00183788(int count, int buttons); // the width of a row of prompts
    float func_00183AE8(float x, float y, int button, const unsigned short* text); // one prompt; returns its width
    void func_00183C20(int buttons, int centred); // the prompts of a set of buttons
    const unsigned short* func_001842A8(int id); // the text of an id without its quotation marks
    void func_001843A0();

    /* 0x0004 */ cMemCard* Unknown04;
    /* 0x0008 */ cUnknown19C788 Picture; // the font
    /* 0x0044 */ int Unknown44;
    /* 0x0048 */ cUnknown195FF0 Text;
    /* 0x14B8 */ int Unknown14B8;
    /* 0x14BC */ int Unknown14BC;
    /* 0x14C0 */ int Unknown14C0;
    /* 0x14C4 */ int Unknown14C4;
    /* 0x14C8 */ int Unknown14C8;
    /* 0x14CC */ int Unknown14CC;
    /* 0x14D0 */ tAIUnknownOptions Options; // read from the memory card
    /* 0x3CA4 */ int Unknown3CA4;
    /* 0x3CA8 */ float Unknown3CA8;
    /* 0x3CAC */ float Unknown3CAC;
    /* 0x3CB0 */ int Unknown3CB0;
};

#endif
