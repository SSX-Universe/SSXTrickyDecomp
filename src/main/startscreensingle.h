#ifndef MAIN_STARTSCREENSINGLE_H
#define MAIN_STARTSCREENSINGLE_H

#include "main/loadscreens.h"

// Descriptive names: the states of the start screen, after the message each one shows or the call it makes. Nothing
// sets the states 4 and 10, which only show that the card is being checked.
enum tStartScreenState {
    kStart_Begin = 0,
    kStart_CheckCard = 1,
    kStart_CardChecked = 2,
    kStart_FindSettings = 3,
    kStart_OpenSettings = 5,
    kStart_LoadSettings = 6,
    kStart_CloseSettings = 7,
    kStart_SettingsLoaded = 8,
    kStart_FindReplays = 9,
    kStart_RecheckCard = 11,
    kStart_CardRechecked = 12,
    kStart_NotFormatted = 13,
    kStart_Formatting = 14,
    kStart_FormatComplete = 15,
    kStart_FormatFailed = 16,
    kStart_WrongEncoding = 17,
    kStart_SettingsCorrupt = 18,
    kStart_NoSettingsSpace = 19,
    kStart_ReplayCorrupt = 20,
    kStart_NoReplaySpace = 21,
    kStart_CheckFreeEntries = 22,
    kStart_NoCard = 23,
    kStart_InvalidCard = 24,
    kStart_DamagedCard = 25,
    kStart_CardError = 26,
    kStart_Done = 27,
};

// The start screen the game makes (RTTI name; createStartScreen). Size 0x3CC8.
class cStartScreenSingle : public cStartScreen {
public:
    virtual void gainFocus();
    virtual void unknownSlot5();
    virtual int unknownSlot6();
    virtual void renderMessage();
    // Descriptive name: goes to a state of the start screen and sets the message it shows.
    void setState(int state);

    /* 0x3CB4 */ int NumSettingsFiles; // on the card
    /* 0x3CB8 */ int NumReplayFiles;
    /* 0x3CBC */ int SettingsSpace; // what the settings need on the card
    /* 0x3CC0 */ int ReplaySpace; // what a replay needs
    /* 0x3CC4 */ int State; // a tStartScreenState
};

// Descriptive name: makes the start screen.
cStartScreenSingle* createStartScreen();

#endif
