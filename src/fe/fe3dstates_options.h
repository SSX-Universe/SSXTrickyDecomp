#ifndef FE_FE3DSTATES_OPTIONS_H
#define FE_FE3DSTATES_OPTIONS_H

#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dlistwidgets.h"
#include "fe/fe3dstate.h"
#include "main/gamedata.h"
#include "ui/menudrawing.h"

// The options screen (RTTI name): a menu of five pages, each with a menu of its own.

// Descriptive names, after the text of each page's title.
enum tOptionsPage {
    kOptionsPage_None = -1,
    kOptionsPage_Sound = 0,
    kOptionsPage_Controller = 1,
    kOptionsPage_Game = 2,
    kOptionsPage_MemoryCard = 3,
    kOptionsPage_Credits = 4,
    kNumOptionsPages = 5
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

// Descriptive name: a text or picture of the controller page. The flags are ePictureFlags: which part
// of it stands at the position.
struct tFE3DStateOptionsLayout {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Flags;
    /* 0xC */ int ID; // the text or the picture
};

// Descriptive names: the sizes of the three tables of labels.
enum { NUM_DEFAULT_LABELS = 7, NUM_PRO_LABELS = 9, NUM_COMMON_LABELS = 7 };

// Descriptive name: The labels of the controller page for the default controls, and where they go.
extern tFE3DStateOptionsLayout kDefaultControllerLabels[];
// Descriptive name: The labels of the controller page for the pro controls, and where they go.
extern tFE3DStateOptionsLayout kProControllerLabels[];
// Descriptive name: The labels of the controller page that both controls have, and where they go.
extern tFE3DStateOptionsLayout kCommonControllerLabels[];
// Descriptive name: The three pictures of the controller page and where they go.
extern tFE3DStateOptionsLayout kControllerPagePictures[];

// Descriptive name: The y of the controller page's picture.
extern float kControllerPageTop;
// Descriptive name: Set once the controller page's x is worked out.
extern int gControllerPagePlaced;

// Descriptive name: a page of the options.
struct tFE3DStateOptionsEntry {
    /* 0x0 */ int TitleID;
    // Descriptive name: The menu of the page.
    /* 0x4 */ cFE3DMenu* Menu;
    // Descriptive name: The group the page's widgets are in.
    /* 0x8 */ cFE3DWGroup* Group;
};

// Descriptive name: says the line of the options and starts their music.
void enterOptions(tFE3DStage* stage);
// Descriptive name: says the line of the controller options.
void sayControllerOptionsLine(tFE3DStage* stage);
// Descriptive name: says the line of the credits.
void sayCreditsLine(tFE3DStage* stage);
// Descriptive name: says the line of the game options.
void sayGameOptionsLine(tFE3DStage* stage);
void stopLine(tFE3DStage* stage);
// Descriptive name: says the line of the sound options.
void saySoundOptionsLine(tFE3DStage* stage);

// Descriptive name: The help text of each page of the options.
extern int kOptionsHelpTexts[];
// Descriptive name: The help text of each entry and choice of the sound page.
extern int kSoundHelpTexts[];
// Descriptive name: The help text of each entry and choice of the controller page.
extern int kControllerHelpTexts[];
// Descriptive name: The help text of each entry and choice of the game page.
extern int kGameHelpTexts[];
// Descriptive name: The help text of each entry and choice of the memory card page.
extern int kMemoryCardHelpTexts[];

// Descriptive name: the value of the bar that onValueChange is given.
inline float getBarValue(const int* bar)
{
    return reinterpret_cast<const cFE3DProgressBar*>(bar)->Value;
}

// Descriptive names: the settings of the page that is open, as they were before the player changed them.
struct tKeptSoundSettings {
    /* 0x00 */ float Master;
    /* 0x04 */ float MCSpeech;
    /* 0x08 */ float CharacterSpeech;
    /* 0x0C */ float Music;
    /* 0x10 */ float SFX;
    /* 0x14 */ int ArcadeSFX;
    /* 0x18 */ int Speaker;
    /* 0x1C */ int Preset;
};

struct tKeptControllerSettings {
    /* 0x00 */ int Vibration[2]; // by player
    /* 0x08 */ int Controls[2];
};

struct tKeptGameSettings {
    /* 0x00 */ float Brightness;
    /* 0x04 */ int SpeedUnits;
    /* 0x08 */ int WideScreen;
    /* 0x0C */ int AutoLoad;
    /* 0x10 */ int ReplayMode;
    /* 0x14 */ int MaxBoarders;
};

// Descriptive name: they share their place. All but the volumes and the brightness are places in a list.
struct tFE3DStateOptionsSettings {
    union {
        tKeptSoundSettings Sound;
        tKeptControllerSettings Controller;
        tKeptGameSettings Game;
    };
    /* 0x20 */ char Unknown20[4]; // nothing uses it
};

class cFE3DStateOptions : public cFE3DState {
public:
    cFE3DStateOptions();
    ~cFE3DStateOptions() {}
    virtual cFE3DState* createNextState();
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cFE3DState* other);
    virtual void formatWidgets();
    virtual void onBack(cFE3DWidget* widget);
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);
    virtual void onValueChange(const int* bar);

    // Descriptive name: keeps the settings of the sound page, to go back to them.
    void keepSoundSettings();
    // Descriptive name: goes back to the kept settings of the sound page.
    void restoreSoundSettings();
    // Descriptive name: keeps the settings of the controller page, to go back to them.
    void keepControllerSettings();
    // Descriptive name: goes back to the kept settings of the controller page.
    void restoreControllerSettings();
    // Descriptive name: keeps the settings of the game page, to go back to them.
    void keepGameSettings();
    // Descriptive name: goes back to the kept settings of the game page.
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
    // Descriptive name: sets the game page's items to the current options.
    void showGameOptions();
    // Descriptive name: takes the game page's items as the options.
    void applyGameOptions();
    // Descriptive name: makes the page with the sound options.
    void createSoundPage();
    // Descriptive name: makes the page with the controller options.
    void createControllerPage();
    // Descriptive name: makes the page with the game options.
    void createGamePage();
    // Descriptive name: makes the page with the memory card's entries.
    void createMemoryCardPage();
    // Descriptive name: makes the page with the credits.
    void createCreditsPage();
    // Descriptive name: makes the arrows that stand beside the chosen setting.
    void createArrows();
    // Descriptive name: puts a new choice of the sound page to use at once, to be heard.
    void onSoundChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: shows the labels of the chosen controls, or lets the pad vibrate.
    void onControllerChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: puts a new choice of the game page to use at once.
    void onGameChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: the memory card page has nothing to change.
    void onMemoryCardChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: shows the labels for the controls of the player whose entry is chosen.
    void showControllerLabels(cListNode* selection);
    // Descriptive name: places the labels beside the picture of the controller.
    void placeControllerLabels();

    /* 0x54 */ tFE3DStateOptionsSettings KeptSettings;
    // Descriptive name: The page that is open, -1 for none.
    /* 0x78 */ int Page;
    // Descriptive name: The five pages of the options.
    /* 0x7C */ tFE3DStateOptionsEntry Pages[kNumOptionsPages];
    // Descriptive name: The left arrow of the menus.
    /* 0xB8 */ cFE3DIcon* LeftArrow;
    // Descriptive name: The right arrow of the menus.
    /* 0xBC */ cFE3DIcon* RightArrow;
    /* 0xC0 */ cFE3DWGroup* LabelGroups[3]; // for the default controls, the pro controls, and both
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
// Descriptive name: sets the pictures and colours, or the sounds, of the item an entry opens, a bar or a list.
inline void setItemLook(cFE3DWidget* item)
{
    if (item->isProgressBar()) {
        cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
        bar->FilledPicture = kFEPicture_OptionBarFilled;
        bar->EmptyPicture = kFEPicture_OptionBarEmpty;
        bar->EmptyColour = COLOUR_WHITE;
        bar->StartColour = COLOUR_WHITE;
        bar->EndColour = COLOUR_WHITE;
    } else if (item->isList()) {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(item);
        menu->setSound(kMenuSound_Circle, kFESound_None);
        menu->setSound(kMenuSound_Square, kFESound_None);
        menu->setSound(kMenuSound_Select, kFESound_None);
    }
}
// Descriptive name: the same, and aligns a list to the left (the sound page).
inline void setLeftItemLook(cFE3DWidget* item)
{
    if (item->isProgressBar()) {
        cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
        bar->FilledPicture = kFEPicture_OptionBarFilled;
        bar->EmptyPicture = kFEPicture_OptionBarEmpty;
        bar->EmptyColour = COLOUR_WHITE;
        bar->StartColour = COLOUR_WHITE;
        bar->EndColour = COLOUR_WHITE;
    } else if (item->isList()) {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(item);
        menu->Alignment = kAlignLeft;
        menu->setSound(kMenuSound_Circle, kFESound_None);
        menu->setSound(kMenuSound_Square, kFESound_None);
        menu->setSound(kMenuSound_Select, kFESound_None);
    }
}
// Descriptive name: the widget of the entry with this id.
inline cFE3DWidget* getItem(cList* items, int id)
{
    return static_cast<cFE3DWEntry*>(items->getByID(id))->Widget;
}

#endif /* FE_FE3DSTATES_OPTIONS_H */
