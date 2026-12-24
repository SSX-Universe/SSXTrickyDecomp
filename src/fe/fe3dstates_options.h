#ifndef FE_FE3DSTATES_OPTIONS_H
#define FE_FE3DSTATES_OPTIONS_H

#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dstate.h"
#include "main/gamedata.h"

// The options menu screen (RTTI cFE3DStateOptions, derived from cFE3DState; 27 slots). Its code is in
// fe/fe3dstates_options. SSX 3's options screens are the 2D cFEStateOptions* set, so there is no counterpart: the
// members are named by offset; every virtual the screen overrides takes the base slot's name (cFE3DState's).

// An entry of the menu above: a widget that holds a menu at 0x114.
class cFE3DStateOptionsItem : public cFE3DWidget {
public:
    /* 0x110 */ cFE3DWidget* Unknown110;
    // Descriptive name: The list or slider that sets the option.
    /* 0x114 */ cFE3DWidget* Control; // a cFE3DMenu (lists) or a cFE3DProgressBar (sliders)
};

// A row of the tables that lay out the entries of the three groups (16 bytes): a position, a bit set of alignments
// (8 and 0x20: shift left by the width or half of it; 4 and 0x40: shift up by the height or half of it).
struct tFE3DStateOptionsLayout {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Flags;
    /* 0xC */ int Unknown0C;
};

// Descriptive name: The labels of the controller page's group 0 and where they go.
extern tFE3DStateOptionsLayout kControllerLabels0[];
// Descriptive name: The labels of the controller page's group 1 and where they go.
extern tFE3DStateOptionsLayout kControllerLabels1[];
// Descriptive name: The labels of the controller page's group 2 and where they go.
extern tFE3DStateOptionsLayout kControllerLabels2[];
// Descriptive name: The three pictures of the controller page and where they go.
extern tFE3DStateOptionsLayout kControllerPagePictures[]; // the three pictures of the controller page

// Where the controller page's picture stands: x is worked out once from the picture's width (gControllerPagePlaced is set then).
// Descriptive name: The x of the controller page's picture.
extern float gControllerPageLeft;
// Descriptive name: The y of the controller page's picture.
extern float kControllerPageTop;
// Descriptive name: Set once the controller page's x is worked out.
extern int gControllerPagePlaced;

// The screen's table of pages (12 bytes each): the text id of the title, the menu and the group that holds both.
struct tFE3DStateOptionsEntry {
    /* 0x0 */ int Unknown0;
    // Descriptive name: The menu of the page.
    /* 0x4 */ cFE3DMenu* Menu;
    // Descriptive name: The group the page's widgets are in.
    /* 0x8 */ cFE3DWGroup* Group;
};

void func_00262608(tFE3DUnknown70* manager);
void func_00262670(tFE3DUnknown70* manager);
void func_002626B0(tFE3DUnknown70* manager);
void func_002626F0(tFE3DUnknown70* manager);
void func_00262770(tFE3DUnknown70* manager);
void func_002627B0(tFE3DUnknown70* manager);

// Tables of text ids, one per page of the screen, indexed by the selected row.
extern const float kMenuTextScale; // the scale of the menu text
// Descriptive name: The help text of each page of the options.
extern int kOptionsHelpTexts[];
// Descriptive name: The help text of each row of the options' page 0.
extern int kOptionsPage0HelpTexts[];
// Descriptive name: The help text of each row of the options' page 1.
extern int kOptionsPage1HelpTexts[];
// Descriptive name: The help text of each row of the options' page 2.
extern int kOptionsPage2HelpTexts[];
// Descriptive name: The help text of each row of the options' page 3.
extern int kOptionsPage3HelpTexts[];
extern const char D_003B42C8[]; // the empty string

// Descriptive name: the float the front end's message record keeps at 0x160.
inline float getMessageFloat(const int* message)
{
    return reinterpret_cast<const float*>(message)[0x58];
}

// The settings the screen shows, read back from its widgets (the state keeps them at 0x54).
struct tFE3DStateOptionsSettings {
    union {
        float Levels[5];
        int Values[5];
    };
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[4];
};

class cFE3DStateOptions : public cFE3DState {
public:
    cFE3DStateOptions();
    ~cFE3DStateOptions() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    virtual cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called when the state is popped; deletes the widgets.
    virtual void onDestroyScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Lays out all of the screen's widgets.
    virtual void formatWidgets();
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);
    // Descriptive name: Called with the progress bar whose value the player changed.
    virtual void onValueChange(const int* message);

    // Descriptive name: keeps the settings of the sound page, to go back to them.
    void keepSoundSettings();
    // Descriptive name: goes back to the kept settings of the sound page.
    void restoreSoundSettings();
    // Descriptive name: keeps the settings of the controller page, to go back to them.
    void keepControllerSettings();
    // Descriptive name: goes back to the kept settings of the controller page.
    void restoreControllerSettings();
    // Descriptive name: keeps the settings of the third page, to go back to them.
    void keepGameSettings();
    // Descriptive name: goes back to the kept settings of the third page.
    void restoreGameSettings();
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: sets the items of the three pages to the current options.
    void showOptions();
    // Descriptive name: sets the sound page's items to the current options.
    void showSoundOptions();
    // Descriptive name: takes the sound page's items as the options.
    void applySoundOptions();
    // Descriptive name: sets the controller page's items to the current options.
    void showControllerOptions();
    // Descriptive name: takes the controller page's items as the options.
    void applyControllerOptions();
    // Descriptive name: sets the third page's items to the current options.
    void showGameOptions();
    // Descriptive name: takes the third page's items as the options.
    void applyGameOptions();
    // Descriptive name: makes the page with the sound options.
    void createSoundPage();
    // Descriptive name: makes the page with the controller options.
    void createControllerPage();
    // Descriptive name: makes the third page of options.
    void createGamePage();
    void func_002A7FD8();
    // Descriptive name: makes the page with the credits.
    void createCreditsPage();
    void func_002A8520();
    void func_002A9720(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9848(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A99A0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9C50(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9350(cListNode* selection);
    void func_002A9488();

    /* 0x54 */ tFE3DStateOptionsSettings Unknown54;
    // Descriptive name: The page that is open, -1 for none.
    /* 0x78 */ int Page;
    // Descriptive name: The five pages of the options.
    /* 0x7C */ tFE3DStateOptionsEntry Pages[5];
    // Descriptive name: The left arrow of the menus.
    /* 0xB8 */ cFE3DIcon* LeftArrow; // the left arrow
    // Descriptive name: The right arrow of the menus.
    /* 0xBC */ cFE3DIcon* RightArrow; // the right arrow
    /* 0xC0 */ cFE3DWGroup* UnknownC0[3]; // the three groups of the screen (the first two are shown or hidden together)
};

// Descriptive name: stores the TV display format in the options.
inline void setDisplayFormat(cGameData* table, int format)
{
    table->Options.DisplayFormat = format;
}
// Descriptive name: sets the arrows shown beside the selected item.
inline void setMenuArrows(cFE3DMenu* menu, cFE3DWidget* left, cFE3DWidget* right)
{
    menu->PreviousArrow = left;
    menu->NextArrow = right;
}
// Descriptive name: the same for a bar.
inline void setBarArrows(cFE3DProgressBar* bar, cFE3DWidget* left, cFE3DWidget* right)
{
    bar->DecreaseArrow = left;
    bar->IncreaseArrow = right;
}
// Descriptive name: sets the keys and colours of the item an entry opens, a bar or a list.
inline void setItemKeys(cFE3DWidget* item)
{
    if (item->isProgressBar()) {
        cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
        bar->Unknown174 = 0x1A;
        bar->Unknown16C = 0x19;
        bar->Unknown130 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->StartColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->EndColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (item->isList()) {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(item);
        menu->setSound(4, -1);
        menu->setSound(5, -1);
        menu->setSound(2, -1);
    }
}
// Descriptive name: the same, and lets a list move sideways only (the sound page).
inline void setSideItemKeys(cFE3DWidget* item)
{
    if (item->isProgressBar()) {
        cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
        bar->Unknown174 = 0x1A;
        bar->Unknown16C = 0x19;
        bar->Unknown130 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->StartColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->EndColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (item->isList()) {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(item);
        menu->Alignment = 2;
        menu->setSound(4, -1);
        menu->setSound(5, -1);
        menu->setSound(2, -1);
    }
}
// Descriptive name: the widget of the entry with this id.
inline cFE3DWidget* getItem(cList* items, int id)
{
    return static_cast<cFE3DStateOptionsItem*>(items->getByID(id))->Control;
}

#endif /* FE_FE3DSTATES_OPTIONS_H */
