#ifndef MAIN_LOADSCREENS_H
#define MAIN_LOADSCREENS_H

#include "main/gamedata.h"
#include "ui/textblock.h"
#include "bx/appman.h"

class cMemCard;

// Descriptive names: the buttons that drawButtons shows, one bit each, with the text beside them. The two for a new try
// differ in the button only.
enum tStartButton {
    kStartButton_Continue = 0x1,
    kStartButton_ContinueNoSave = 0x2,
    kStartButton_Retry = 0x4, // triangle
    kStartButton_CancelManage = 0x8,
    kStartButton_Cancel = 0x10,
    kStartButton_RetryCircle = 0x20,
    kStartButton_Format = 0x40,
};

// The screen before the front end, which looks for saved settings on the memory card (RTTI name). Its derived class
// decides what to do and what to say.
class cStartScreen : public cGameModule {
public:
    virtual void Init();
    virtual int loseFocus();
    virtual int isRunning() { return HasFocus; }
    virtual void gainFocus();
    virtual int render();
    // Descriptive name: draws the message of the present state.
    virtual void renderMessage() = 0;

    // Descriptive name: the buttons that just went down on any pad.
    int getPressed();
    // Descriptive name: draws a text in the middle of the screen, and under it the buttons, a set of tStartButton or 0.
    void drawText(const unsigned short* text, int buttons, int centred);
    // Descriptive name: draws the warning not to remove the memory card, which fades in and out.
    void drawCardWarning();
    // Descriptive name: how wide the row of buttons with their names is.
    float getButtonsWidth(int count, int buttons);
    // Descriptive name: draws a button with its name and returns their width.
    float drawButton(float x, float y, int button, const unsigned short* text);
    // Descriptive name: draws the buttons with their names, in a row if centred and one below the other if not.
    void drawButtons(int buttons, int centred);
    // Descriptive name: a text of the game without the quotation marks round it.
    const unsigned short* getText(int id);
    // Descriptive name: empty; loseFocus calls it when the screen is done.
    void onLoseFocus();

    /* 0x0004 */ cMemCard* MemCard;
    /* 0x0008 */ cFont Font;
    /* 0x0044 */ int IsDone; // whether the game may go on
    /* 0x0048 */ cTextBlock Text;
    /* 0x14B8 */ int StateTimer; // how many updates the present state goes on
    /* 0x14BC */ int SpaceNeeded; // on the card, for the message
    /* 0x14C0 */ int NumReplays; // on the card, for the message
    /* 0x14C4 */ int MessageTimer; // how many updates the present message stays
    /* 0x14C8 */ int HasCardChanged;
    /* 0x14CC */ int HasSettingsFile;
    /* 0x14D0 */ tGameOptions Options; // read from the memory card
    /* 0x3CA4 */ int HasFocus; // whether the screen runs
    /* 0x3CA8 */ float WarningAlpha; // of drawCardWarning
    /* 0x3CAC */ float WarningAlphaStep; // what an update adds to it
    /* 0x3CB0 */ int HasLoadedSettings; // whether the settings came from the card
};

#endif
