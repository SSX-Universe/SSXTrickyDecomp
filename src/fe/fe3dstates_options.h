#ifndef FE_FE3DSTATES_OPTIONS_H
#define FE_FE3DSTATES_OPTIONS_H

#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dlistwidgets.h"
#include "fe/fe3dstate.h"
#include "main/gamedata.h"

// The options menu screen (RTTI cFE3DStateOptions, derived from cFE3DState; 27 slots). Its code is in
// fe/fe3dstates_options. SSX 3's options screens are the 2D cFEStateOptions* set, so there is no counterpart: the
// members are named by offset; every virtual the screen overrides takes the base slot's name (cFE3DState's).

// Descriptive names, after the text of each page's title.
enum tOptionsPage {
    kOptionsPage_None = -1,
    kOptionsPage_Sound = 0,
    kOptionsPage_Controller = 1,
    kOptionsPage_Game = 2,
    kOptionsPage_MemoryCard = 3,
    kOptionsPage_Credits = 4,
};

// Descriptive names, after the text of each entry: the entries of the sound page, then the choices in their lists.
enum tSoundOption {
    kSoundOption_Speaker = 0,
    kSoundOption_Preset = 1,
    kSoundOption_Master = 2,
    kSoundOption_MCSpeech = 3,
    kSoundOption_CharacterSpeech = 4,
    kSoundOption_Music = 5,
    kSoundOption_SFX = 6,
    kSoundOption_ArcadeSFX = 7,
    kSoundOption_Mono = 8,
    kSoundOption_Stereo = 9,
    kSoundOption_Surround = 10,
    kSoundOption_DTS = 11,
    kSoundOption_TastyMix = 12,
    kSoundOption_NoSpeech = 13,
    kSoundOption_NoMusic = 14,
    kSoundOption_SfxOnly = 15,
    kSoundOption_MusicOnly = 16,
    kSoundOption_NoSound = 17,
    kSoundOption_ArcadeSFXOn = 18,
    kSoundOption_ArcadeSFXOff = 19,
};

// Descriptive names, likewise: the entries and choices of the controller page.
enum tControllerOption {
    kControllerOption_Vibration1P = 0,
    kControllerOption_Vibration2P = 1,
    kControllerOption_Controller1P = 2,
    kControllerOption_Controller2P = 3,
    kControllerOption_VibrationOff = 4,
    kControllerOption_VibrationOn = 5,
    kControllerOption_Default = 6,
    kControllerOption_Pro = 7,
};

// Descriptive names, likewise: the entries and choices of the game page. 6 has the help text of a language entry, which
// the page doesn't have.
enum tGameOption {
    kGameOption_SpeedUnits = 0,
    kGameOption_WideScreen = 1,
    kGameOption_AutoLoad = 2,
    kGameOption_ReplayMode = 3,
    kGameOption_MaxBoarders = 4,
    kGameOption_Brightness = 5,
    kGameOption_KmPerHour = 7,
    kGameOption_MilesPerHour = 8,
    kGameOption_WideScreenOff = 9,
    kGameOption_WideScreen169 = 10,
    kGameOption_WideScreenAnamorphic = 11,
    kGameOption_AutoLoadOn = 12,
    kGameOption_AutoLoadOff = 13,
    kGameOption_ReplayNormal = 14,
    kGameOption_ReplayAdvanced = 15,
    kGameOption_Boarders2 = 16,
    kGameOption_Boarders3 = 17,
    kGameOption_Boarders4 = 18,
    kGameOption_Boarders5 = 19,
    kGameOption_Boarders6 = 20,
};

// Descriptive names, likewise: the entries of the memory card page.
enum tMemoryOption {
    kMemoryOption_SaveGameOptions = 0,
    kMemoryOption_LoadGameOptions = 1,
    kMemoryOption_LoadReplay = 2,
};

// Descriptive name: the ID of the entry that leaves a page.
const unsigned int kOptionDone = 0xABCD1234;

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

// Descriptive name: says the line of the options and starts their music.
void enterOptions(tFE3DUnknown70* manager);
// Descriptive name: says the line of the controller options.
void sayControllerOptionsLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the credits.
void sayCreditsLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the game options.
void sayGameOptionsLine(tFE3DUnknown70* manager);
void func_00262770(tFE3DUnknown70* manager);
// Descriptive name: says the line of the sound options.
void saySoundOptionsLine(tFE3DUnknown70* manager);

// Tables of text ids, one per page of the screen, indexed by the selected row.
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
    table->Options.Settings.DisplayFormat = format;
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
        menu->Alignment = kAlignLeft;
        menu->setSound(4, -1);
        menu->setSound(5, -1);
        menu->setSound(2, -1);
    }
}
// Descriptive name: the widget of the entry with this id.
inline cFE3DWidget* getItem(cList* items, int id)
{
    return static_cast<cFE3DWEntry*>(items->getByID(id))->Widget;
}

#endif /* FE_FE3DSTATES_OPTIONS_H */
