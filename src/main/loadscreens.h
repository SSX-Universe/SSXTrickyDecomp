#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "main/gamedata.h"
#include "ui/textblock.h"
#include "bx/appman.h"

class cMemCard;

// Descriptive names: the prompts under a text of the start screen, after their texts. They are combined as bits.
enum tStartPrompt {
    kPrompt_Continue = 1,
    kPrompt_ContinueNoSave = 2,
    kPrompt_Retry = 4, // triangle or select
    kPrompt_CancelManage = 8,
    kPrompt_Cancel = 0x10,
    kPrompt_RetryCircle = 0x20, // circle
    kPrompt_Format = 0x40
};

// cStartScreenSingle allocates 0x3CC8 bytes. Its base destructor destroys the text and picture.
class cStartScreen : public cGameModule {
public:
    virtual void Init();
    virtual int unknownSlot2();
    virtual int unknownSlot3() { return Unknown3CA4; }
    virtual void gainFocus();
    virtual int unknownSlot6();
    virtual void unknownSlot7() = 0;

    // Descriptive name: the buttons that just went down on any pad.
    int getPressed(); // the buttons pressed this frame, over all the pads
    // Draws a text box; buttons is a set of prompts (drawButtons) or 0.
    // Descriptive name: draws a text in the middle of the screen, with the names of the buttons under it if asked.
    void drawText(const unsigned short* text, int buttons, int centred);
    void func_00183660(); // the "press start" text, faded by Unknown3CA8
    // Descriptive name: how wide the row of buttons with their names is.
    float getButtonsWidth(int count, int buttons); // the width of a row of prompts
    // Descriptive name: draws a button with its name and returns their width.
    float drawButton(float x, float y, int button, const unsigned short* text); // one prompt; returns its width
    // Descriptive name: draws the row of buttons with their names.
    void drawButtons(int buttons, int centred); // the prompts of a set of buttons
    // Descriptive name: a text of the game without the quotation marks round it.
    const unsigned short* getText(int id); // the text of an id without its quotation marks
    void func_001843A0();

    // Descriptive name: The memory card.
    /* 0x0004 */ cMemCard* MemCard;
    /* 0x0008 */ cFont Picture; // the font
    /* 0x0044 */ int Unknown44;
    /* 0x0048 */ cTextBlock Text;
    /* 0x14B8 */ int Unknown14B8;
    /* 0x14BC */ int Unknown14BC;
    /* 0x14C0 */ int Unknown14C0;
    /* 0x14C4 */ int Unknown14C4;
    /* 0x14C8 */ int Unknown14C8;
    /* 0x14CC */ int Unknown14CC;
    /* 0x14D0 */ tGameOptions Options; // read from the memory card
    /* 0x3CA4 */ int Unknown3CA4;
    /* 0x3CA8 */ float Unknown3CA8;
    /* 0x3CAC */ float Unknown3CAC;
    /* 0x3CB0 */ int Unknown3CB0;
};

#endif
