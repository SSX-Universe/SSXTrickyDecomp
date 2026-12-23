#ifndef FE_FE3DSTATES_TITLE_H
#define FE_FE3DSTATES_TITLE_H

#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "main/gamedata.h"
#include "string.h"

// Inline functions have out-of-line copies in fe/fe3dstates_title (#pragma implementation in the .cpp).
#pragma interface

// The front end's first menu screens. Their bases and 27-slot vtables come from the RTTI; every virtual that a
// screen overrides takes the base slot's name (cFE3DState's), since none of the screens' own functions is named.
// The Unknown members are laid out from the constructors and the code in tu_002933D0.

inline cFE3DMenu* getUnknown3C(cFE3DState* state)
{
    return state->Unknown3C;
}

// Functions of other units that the screens call.
// Descriptive name: Sends a signal to the instance's node, if there is one.
void signalInstance(cFE3DThing* thing, int index, float value);
void func_00262920(tFE3DUnknown70* manager);
void func_002628E0(tFE3DUnknown70* manager);
void func_002623F0(tFE3DUnknown70* manager);
void func_00262438(tFE3DUnknown70* manager);
void func_00262548(tFE3DUnknown70* manager);
void func_00262588(tFE3DUnknown70* manager);
void func_002625C8(tFE3DUnknown70* manager);
void func_002623D8(tFE3DUnknown70* manager);
void func_00262508(tFE3DUnknown70* manager);
void func_00262388(tFE3DUnknown70* manager);
void func_002624B8(tFE3DUnknown70* manager);
void func_002620E0(tFE3DUnknown70* manager);
void func_00262060(tFE3DUnknown70* manager);
void func_002620A0(tFE3DUnknown70* manager);
void func_00262120(tFE3DUnknown70* manager);
void func_00262160(tFE3DUnknown70* manager);
void func_002627F0(tFE3DUnknown70* manager);
void func_00262840(tFE3DUnknown70* manager);
void func_00262890(tFE3DUnknown70* manager);
void func_001F9CA0(void* application, int a, int b);
void func_00262338(tFE3DUnknown70* manager);
extern int D_0032DE88; // the current track number
extern char D_003A8AF0[];
extern int D_0032DEA4;
int func_001F9D28(void* application);
class tAIUnknownTable;
int bxStringHash(char* name);
// Descriptive name of the helper below: the text table the application keeps at 0x50.
class cUnknownTextTable;
class cFE3DWList;
inline cUnknownTextTable* getTextTable()
{
    return static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50);
}
// Descriptive name: sets one entry of a menu's key table.
inline void setMenuKey(cFE3DMenu* menu, int index, char value)
{
    menu->Unknown110[index] = value;
}
// Descriptive name: moves a thing on the screen's plane.
inline void setPosition(cFE3DThing* thing, float x, float y)
{
    thing->setPosition(t4Vector(x, y, 0.0f, 1.0f));
}
// Descriptive name: moves a thing's running tween to its last frame.
inline void skipTween(cFE3DThing* thing)
{
    if (thing->Unknown14) {
        thing->Unknown30 = 1;
        if (thing->Unknown24 >= thing->Unknown28 - 1) {
            thing->Unknown24 = thing->Unknown28 - 2;
        }
    }
}
extern const float D_003AE520; // the scale of the menu text

// The texts of the DVD content screen's entries (12 bytes each).
struct tFE3DStateDVDText {
    /* 0x0 */ const char* Unknown0;
    /* 0x4 */ const char* Unknown4;
    /* 0x8 */ const char* Unknown8;
};
extern tFE3DStateDVDText D_003480C8[];
extern const char* D_00348098[]; // the texts of the riders' entries, or 0
// Descriptive name: The line spacing of the front end's lists.
extern float kFrontEndListSpacing; // the line spacing of the lists
extern const int D_003AE51C; // a duration in frames
extern const float D_003AE524; // the scale of the title
extern float D_003481C4;
extern float D_003481C8;
extern float D_003481CC;
extern const char* D_00348038[]; // their real names, or 0
extern const unsigned short D_00337E48[]; // a tilde: what a question starts with
extern const char* D_00348068[]; // the riders' names on the DVD content screen

// The title screen. Its allocator (slot 10) builds the mode select or the DVD content screen.
class cFE3DStateTitle : public cFE3DState {
public:
    cFE3DStateTitle();
    ~cFE3DStateTitle() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    void onLoseFocus(cFE3DState* other);
    // Descriptive name: Lays out all of the screen's widgets.
    void formatWidgets();
    // Descriptive name: Called when the opening has ended.
    void onOpened();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 0; }

    /* 0x54 */ cFE3DWSingleLineText* Unknown54;
    /* 0x58 */ cFE3DWSingleLineText* Unknown58;
};

class cFE3DStateModeSelect : public cFE3DState {
public:
    cFE3DStateModeSelect() {}
    ~cFE3DStateModeSelect() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: Called when the screen starts to close on the way back.
    void onStartClosingBack();
    // Descriptive name: Called when the opening has ended.
    void onOpened();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 1; }
};

class cFE3DStateNumPlayers : public cFE3DState {
public:
    cFE3DStateNumPlayers() {}
    ~cFE3DStateNumPlayers() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called when the opening has ended.
    void onOpened();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 3; }
};

class cFE3DStateUserName : public cFE3DState {
public:
    cFE3DStateUserName()
    {
        Unknown68 = 1;
        Unknown6C = 0;
        Unknown70 = 0;
    }
    ~cFE3DStateUserName() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called when the player goes back from a widget.
    void onBack(cFE3DWidget* widget);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    void func_0029D7A8(int value);
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 0xA; }

    /* 0x54 */ char Unknown54[0x14]; // the name being typed
    /* 0x68 */ int Unknown68; // the next key replaces the name
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ cFE3DWNameEntry* Unknown70;
    /* 0x74 */ cFE3DWSingleLineText* Unknown74; // shows the name
};

class cFE3DStateVenueSel : public cFE3DState {
public:
    cFE3DStateVenueSel() {}
    ~cFE3DStateVenueSel() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    void onLoseFocus(cFE3DState* other);
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Lays out all of the screen's widgets.
    void formatWidgets();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the screen starts to close on the way back.
    void onStartClosingBack();
    // Descriptive name: Enables the venues that are unlocked in the game mode.
    void enableUnlockedVenues();
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    void func_0029C010(cFE3DWidget* widget);
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 8; }

    /* 0x54 */ cFE3DWidget* Unknown54[10]; // the menu's entries, one per track
};

class cFE3DStateEventSel : public cFE3DState {
public:
    cFE3DStateEventSel() {}
    ~cFE3DStateEventSel() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: Called when the screen starts to close on the way back.
    void onStartClosingBack();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 2; }
};

class cFE3DStateDifficultSel : public cFE3DState {
public:
    cFE3DStateDifficultSel() {}
    ~cFE3DStateDifficultSel() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 9; }
};

class cFE3DStateDVDContent : public cFE3DState {
public:
    cFE3DStateDVDContent()
    {
        Unknown54 = 0;
        Unknown58 = 0;
        Unknown60 = 0;
        Unknown64 = 0;
        Unknown68 = 0;
        Unknown6C = 0;
        Unknown70 = 0;
        Unknown74 = 0;
        Unknown78 = 0;
        Unknown90 = 0;
        Unknown94 = 0;
        Unknown98 = 0;
        Unknown9C = 0;
    }
    ~cFE3DStateDVDContent() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Called when the player goes back from a widget.
    void onBack(cFE3DWidget* widget);
    // Descriptive name: Called every frame on the top state by the stack's update.
    void onUpdate();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    void onLoseFocus(cFE3DState* other);
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 0xB; }
    // Descriptive name: Called when the player presses key 0x61 on a menu entry.
    void onKeyA(cFE3DWidget* widget) {}
    // Descriptive name: Called when the player presses key 0x63 on a menu entry.
    void onKeyC(cFE3DWidget* widget) {}
    void func_00296870(int id);
    void func_00297178();
    void func_00297FA0();
    void func_00298368();
    void func_00299338(cFE3DWidget* widget);
    void func_002994C8(int id);
    void func_002995A8(const char* text);
    void func_00299688();

    /* 0x54 */ cFE3DWGroup* Unknown54;
    /* 0x58 */ cFE3DWEntry* Unknown58;
    /* 0x5C */ cFE3DWEntry* Unknown5C;
    /* 0x60 */ cFE3DWEntry* Unknown60;
    /* 0x64 */ cFE3DWSingleLineText* Unknown64;
    /* 0x68 */ cFE3DMenu* Unknown68;
    /* 0x6C */ cFE3DWList* Unknown6C;
    /* 0x70 */ cFE3DMenu* Unknown70;
    /* 0x74 */ cFE3DMenu* Unknown74;
    /* 0x78 */ cFE3DIcon* Unknown78;
    /* 0x7C */ cFE3DIcon* Unknown7C;
    /* 0x80 */ cFE3DWidget* Unknown80[4]; // the pulsing pictures
    /* 0x90 */ int Unknown90;
    /* 0x94 */ cFE3DWidget* Unknown94;
    /* 0x98 */ cFE3DIcon* Unknown98;
    /* 0x9C */ cFE3DIcon* Unknown9C;
    /* 0xA0 */ cFE3DWEntry* UnknownA0;
    /* 0xA4 */ cFE3DWEntry* UnknownA4;
    /* 0xA8 */ int UnknownA8;
    /* 0xAC */ int UnknownAC;
    /* 0xB0 */ int UnknownB0;
    /* 0xB4 */ int UnknownB4;
};

#endif /* FE_FE3DSTATES_TITLE_H */
