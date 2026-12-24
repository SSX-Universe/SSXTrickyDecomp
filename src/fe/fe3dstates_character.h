#ifndef FE_FE3DSTATES_CHARACTER_H
#define FE_FE3DSTATES_CHARACTER_H

#include "ai/trickname.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstate.h"
#include "fe/fe3danim.h"
#include "fe/fe3dcharacter.h"
#include "_Unknown/tu_00169E38.h"
#include "_Unknown/tu_002B51D8.h"
#include "bx/asyncbigfile.h"
#include "main/gamedata.h"
#include "fe/fe3dwidgets.h"

// The front-end menu screens of the unit `fe/fe3dstates_character` (RTTI names; each derives from cFE3DState and
// overrides some of its 27 slots, which keep the base's names). SSX 3 has no 3D front end, so the member names
// are placeholders.

void func_00262300(tFE3DUnknown70* manager);
void func_00262228(tFE3DUnknown70* manager);
void func_00262260(tFE3DUnknown70* manager);
void func_00261EE0(tFE3DUnknown70* manager, int value);
void func_00261B38(void* scene, int a, int b, int c);
void func_00261F20(tFE3DUnknown70* manager);
void func_00261F60(tFE3DUnknown70* manager);
void func_00261FA0(tFE3DUnknown70* manager);
void func_00261FE0(tFE3DUnknown70* manager);
void func_00262020(tFE3DUnknown70* manager);
extern const char D_003AF5C8[];
// Descriptive name: The riders in the order the front end shows them.
extern int kFrontEndRiderOrder[12]; // the characters in the order of the front end
// Descriptive name: marks the tutorial's trick file as not loaded.
void unloadTrickDefs();
void func_002621A0(tFE3DUnknown70* manager);
// Descriptive name: Writes a race time as text, or the text for no time.
void formatRaceTime(int time, unsigned short* out); // writes a time as text
void func_0019E840(int index, tVec4F* colour);
// Descriptive name: loads the tutorial's trick file, data/tutorial/trickdef.dat.
void loadTrickDefs();

extern const float kMenuTextScale; // the scale of a menu entry's text
// Descriptive name: The x of the text with the board's type.
extern const float kBoardTypeLeft;
// Descriptive name: The scale of the text with the board's type.
extern const float kBoardTypeTextScale;
// Descriptive name: How many frames the trick book's tweens take.
extern int kTrickBookTweenFrames; // the frames of the trick book's tweens
extern float D_00348024;

// Descriptive name: the keys of the trick book's two menus. Retail reads the menu once for the three stores; this order
// of the calls gives retail's order of the stores (2, 6, 4).
inline void setTrickBookKeys(cFE3DMenu* menu)
{
    menu->setSound(6, 4);
    menu->setSound(4, 4);
    menu->setSound(2, 4);
}

class cFE3DWTextEntry;

class cFE3DStateCharacterSelect : public cFE3DState {
public:
    cFE3DStateCharacterSelect();
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return 4; }
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    virtual cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    virtual ~cFE3DStateCharacterSelect() {}
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Lays out all of the screen's widgets.
    virtual void formatWidgets();
    // Descriptive name: Called every frame on the top state by the stack's update.
    virtual void onUpdate();
    // Descriptive name: Called when the screen starts to close on the way back.
    virtual void onStartClosingBack();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: shows the stats of the character under the cursor.
    void showStats(cListNode* cursor);
    // Descriptive name: enables the characters that the player has unlocked.
    void updateLocks();

    /* 0x54 */ char Unknown54[0x30]; // unknown
    // Descriptive name: The rider's record for each character.
    /* 0x84 */ const tRiderRecord* RiderRecords[12]; // the rider's table entry for each character
    /* 0xB4 */ int UnknownB4[4];     // set by the constructor
    // Descriptive name: Counts down the frames until the two sets of widgets swap.
    /* 0xC4 */ int SwapCountdown; // counts down each frame; at 0 the two sets of widgets below swap
    // Descriptive name: One bar for each stat.
    /* 0xC8 */ cFE3DProgressBar* StatBars[4]; // one bar for each stat
    // Descriptive name: The stats as text.
    /* 0xD8 */ cFE3DWSingleLineText* StatTexts[4]; // the stats as text
    /* 0xE8 */ cFE3DWTextEntry* UnknownE8;
    /* 0xEC */ cFE3DWSingleLineText* UnknownEC;
    /* 0xF0 */ cFE3DIcon* UnknownF0[10];
    /* 0x118 */ cFE3DIcon* Unknown118;
    /* 0x11C */ cFE3DWSingleLineText* Unknown11C;
    /* 0x120 */ cFE3DWGroup* Unknown120;
    // Descriptive name: One menu entry for each character.
    /* 0x124 */ cFE3DWSingleLineText* CharacterItems[12]; // one per character
};

class cFE3DStateCharacterModify : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return 6; }
    cFE3DStateCharacterModify() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    virtual cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    virtual ~cFE3DStateCharacterModify() {}
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    virtual void onClosedForward();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);
};

class cFE3DStateCharacterAccept : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return 5; }
    cFE3DStateCharacterAccept() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    virtual cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    virtual ~cFE3DStateCharacterAccept() {}
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    virtual void onLoseFocus(cFE3DState* other);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cFE3DWidget* widget);
};

// Size 0x110 or more.
class cFE3DStateTrickBook : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return 7; }
    cFE3DStateTrickBook()
        : Unknown54(0), Unknown58(0), Unknown5C(0), Unknown60(-1), Unknown64(-1)
    {
        UnknownF4 = 0;
        UnknownF8 = 0;
        UnknownFC = 0;
        Unknown100 = 0;
        Unknown104 = 0;
        Unknown108 = 0;
        Unknown10C = 0;
    }
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    virtual ~cFE3DStateTrickBook() {}
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    virtual void onLoseFocus(cFE3DState* other);
    // Descriptive name: Called every frame on the top state by the stack's update.
    virtual void onUpdate();
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player presses key 0x63 on a menu entry.
    virtual void onKeyC(cFE3DWidget* widget);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    int func_0028E358() { return UnknownF4; }
    void func_0027A288(int index);
    // Descriptive name: shows how many tricks of a page are done.
    void showPageTotal(int count);

    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ cUnknown23BB70 Unknown68;
    /* 0xF4 */ int UnknownF4;
    /* 0xF8 */ cFE3DWGroup* UnknownF8; // the list of tricks and its panel
    /* 0xFC */ cFE3DIcon* UnknownFC;
    /* 0x100 */ cFE3DWidget* Unknown100; // takes the colour of the page
    /* 0x104 */ cFE3DMenu* Unknown104;
    /* 0x108 */ cFE3DWSingleLineText* Unknown108;
    /* 0x10C */ cFE3DWidget* Unknown10C;
    /* 0x110 */ cFE3DIcon* Unknown110;
};

// Size 0x4F0 or more.
class cFE3DStateRiderProfile : public cFE3DState {
public:
    cFE3DStateRiderProfile()
    {
        Unknown54 = 0;
        Unknown4EC = 0;
    }
    virtual ~cFE3DStateRiderProfile() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    virtual cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called every frame on the top state by the stack's update.
    virtual void onUpdate();
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: makes the background, the portrait and the pages of the profile.
    void createPages();
    void func_0027F600();
    // Descriptive name: makes the page with the best times and scores on each track, and the ranks.
    void createRecordsPage();
    // Descriptive name: makes the page with the rider's biography.
    void createBiographyPage();
    void func_00284F60();
    // Descriptive name: makes the page with the rider's bests and his favourite track.
    void createBestsPage();

    /* 0x54 */ int Unknown54;
    // Descriptive name: The texts of the best times, by track.
    /* 0x58 */ unsigned short BestTimeTexts[13][30]; // texts of the best times, by track
    // Descriptive name: The texts of the best scores, by track.
    /* 0x364 */ char BestScoreTexts[13][30]; // texts of the best scores, by track
    /* 0x4EC */ cFE3DIcon* Unknown4EC;
    // Descriptive name: The widgets of each page.
    /* 0x4F0 */ cFE3DWGroup* PageGroups[5]; // one for each page
    /* 0x504 */ cFE3DWList* Unknown504;
    // Descriptive name: The bar that marks the menu's row.
    /* 0x508 */ cFE3DWidget* RowMarker; // marks the row of the menu
};

class cFE3DStateHintBook : public cFE3DState {
public:
    cFE3DStateHintBook() {}
    virtual ~cFE3DStateHintBook() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);
};

// Size 0x90 or more.
class cFE3DStateCustomBoard : public cFE3DState {
public:
    cFE3DStateCustomBoard();
    virtual ~cFE3DStateCustomBoard() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called when the screen starts to close on the way back.
    virtual void onStartClosingBack();
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: puts a board on the character and shows the stats with it.
    void showBoard(cFE3DWidget* widget);

    /* 0x54 */ char Unknown54;
    /* 0x58 */ int Unknown58[4]; // the string id of each stat's name
    /* 0x68 */ cFE3DProgressBar* Unknown68[4]; // one bar for each stat
    /* 0x78 */ cFE3DWSingleLineText* Unknown78[4]; // the stats as text
    /* 0x88 */ cFE3DWSingleLineText* Unknown88;
    /* 0x8C */ cFE3DWGroup* Unknown8C;
};

class cFE3DStateCustomBody : public cFE3DState {
public:
    cFE3DStateCustomBody() { Unknown54 = 0; }
    virtual ~cFE3DStateCustomBody() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called when the screen starts to close on the way back.
    virtual void onStartClosingBack();
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: shows the text for an outfit, or how to get it.
    void showBodyText(cFE3DWidget* widget);

    /* 0x54 */ char Unknown54;
};

// Unnamed functions of other units the screens call (the parameter types are guesses that fit the calls: the
// first is the scene's object or the game data record).
void func_002622C8(void* object);
int finishPictureLoad(void* application);

// The text of createBestsPage's lines, one row each.
// Descriptive name: The numbers of the rider profile's lines as text.
extern unsigned short gProfileLineTexts[20][20];
// Descriptive name: The favourite venue of the rider profile as text.
extern char gProfileVenueText[0x100];

#endif /* FE_FE3DSTATES_CHARACTER_H */
