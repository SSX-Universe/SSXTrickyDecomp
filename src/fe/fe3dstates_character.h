#ifndef FE_FE3DSTATES_CHARACTER_H
#define FE_FE3DSTATES_CHARACTER_H

#include "ai/trickname.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstate.h"
#include "fe/fe3danim.h"
#include "fe/fe3dcharacter.h"
#include "main/riderstats.h"
#include "fe/fe3dwlist.h"
#include "bx/asyncbigfile.h"
#include "main/gamedata.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dlistwidgets.h"

// The front end's screens about the riders (RTTI names). fe/fe3dstatebase.h says what their virtual functions do.

// Descriptive name: starts the music of the character screens.
void enterCustomBody(tFE3DStage* stage);
// Descriptive name: starts the music of the character screens.
void enterCharacterAccept(tFE3DStage* stage);
// Descriptive name: says the line of the character's menu and starts its music.
void enterCharacterModify(tFE3DStage* stage);
// Descriptive name: says the line of a character.
void sayCharacter(tFE3DStage* stage, int rider);
// Descriptive name: shows the five characters around the chosen one.
void showCharactersAround(void* scene, int a, int b, int c);
// Descriptive name: says the line of the choice of the body.
void sayCustomBodyLine(tFE3DStage* stage);
// Descriptive name: says the line of the choice of the board.
void sayCustomBoardLine(tFE3DStage* stage);
// Descriptive name: says the line of the rider's profile.
void sayRiderProfileLine(tFE3DStage* stage);
// Descriptive name: says the line of the trick book.
void sayTrickBookLine(tFE3DStage* stage);
// Descriptive name: says the line of the user's name.
void sayUserNameLine(tFE3DStage* stage);
#include "main/raceprogress.h"
// Descriptive name: says the line of the character select and starts its music.
void enterCharacterSelect(tFE3DStage* stage);
// Descriptive name: Writes a race time as text, or the text for no time.
void formatRaceTime(int time, unsigned short* out);
// Descriptive name: the colour of the scores at an index.
void getScoreColourAt(int index, tARGB* colour);

// Descriptive name: The x of the text with the board's type.
extern const float kBoardTypeLeft;
// Descriptive name: The scale of the text with the board's type.
extern const float kBoardTypeTextScale;
// Descriptive name: How many frames the trick book's tweens take.
extern int kTrickBookTweenFrames;
// Descriptive name: where the panel of the board screen ends.
extern float kBoardPanelBottom;

// Descriptive name: the sounds of the trick book's two menus. Retail reads the menu once for the three stores; this order
// of the calls gives retail's order of the stores (2, 6, 4).
inline void setTrickBookSounds(cFE3DMenu* menu)
{
    menu->setSound(kMenuSound_CircleRefused, kFESound_Move);
    menu->setSound(kMenuSound_Circle, kFESound_Move);
    menu->setSound(kMenuSound_Select, kFESound_Move);
}

class cFE3DWTextEntry;

// Descriptive name: a case of a switch over the riders: the first and last text of what a screen tells about them.
#define PICK_TEXTS_FOR_RIDER(first, last, rider, firstText, lastText) \
    case rider:                                                       \
        first = firstText;                                            \
        last = lastText;                                              \
        break

// Descriptive names: how many stats a rider has and how many ranks there are.
enum {
    kNumStats = 4,
    kNumRanks = 10
};

class cFE3DStateCharacterSelect : public cFE3DState {
public:
    cFE3DStateCharacterSelect();
    virtual int getStateType() { return kScreen_CharacterSelect; }
    virtual cFE3DState* createNextState();
    virtual void onCreateScreen();
    virtual ~cFE3DStateCharacterSelect() {}
    virtual void onGainFocus(cFE3DState* other);
    virtual void formatWidgets();
    virtual void onUpdate();
    virtual void onStartClosingBack();
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: shows the stats of the character under the cursor.
    void showStats(cListNode* cursor);
    // Descriptive name: enables the characters that the player has unlocked.
    void updateLocks();

    /* 0x54 */ char Unknown54[0x30]; // unknown
    // Descriptive name: The rider's record for each character.
    /* 0x84 */ const tRiderRecord* RiderRecords[12];
    /* 0xB4 */ int StatNames[kNumStats]; // the texts of the stats
    // Descriptive name: Counts down the frames until the two sets of widgets swap.
    /* 0xC4 */ int SwapCountdown;
    // Descriptive name: One bar for each stat.
    /* 0xC8 */ cFE3DProgressBar* StatBars[kNumStats];
    // Descriptive name: The stats as text.
    /* 0xD8 */ cFE3DWSingleLineText* StatTexts[kNumStats];
    /* 0xE8 */ cFE3DWTextEntry* RankLabel;
    /* 0xEC */ cFE3DWSingleLineText* RankName;
    /* 0xF0 */ cFE3DIcon* RankIcons[kNumRanks];
    /* 0x118 */ cFE3DIcon* RankMarker; // the line at the rider's rank
    /* 0x11C */ cFE3DWSingleLineText* BoardType;
    /* 0x120 */ cFE3DWGroup* StatGroup;
    // Descriptive name: One menu entry for each character.
    /* 0x124 */ cFE3DWSingleLineText* CharacterItems[12];
};

// Descriptive names, after EA's texts for them: the entries of a chosen rider's menu.
enum tModifyEntry {
    kModifyEntry_Continue = 0,
    kModifyEntry_Outfit = 1,
    kModifyEntry_Board = 2,
    kModifyEntry_RiderProfile = 3,
    kModifyEntry_TrickBook = 4,
    kModifyEntry_UserName = 5,
};

class cFE3DStateCharacterModify : public cFE3DState {
public:
    virtual int getStateType() { return kScreen_CharacterModify; }
    cFE3DStateCharacterModify() {}
    virtual cFE3DState* createNextState();
    virtual void onCreateScreen();
    virtual ~cFE3DStateCharacterModify() {}
    virtual void onGainFocus(cFE3DState* other);
    virtual void onClosedForward();
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);
};

class cFE3DStateCharacterAccept : public cFE3DState {
public:
    virtual int getStateType() { return kScreen_CharacterAccept; }
    cFE3DStateCharacterAccept() {}
    virtual cFE3DState* createNextState();
    virtual void onCreateScreen();
    virtual ~cFE3DStateCharacterAccept() {}
    virtual void onGainFocus(cFE3DState* other);
    virtual void onLoseFocus(cFE3DState* other);
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cFE3DWidget* widget);
};

// Descriptive names: what the trick book waits for (cFE3DStateTrickBook::Loading).
enum tTrickBookLoad {
    kTrickBookLoad_None = 0,
    kTrickBookLoad_Page = 1, // the pictures of a page's tricks
    kTrickBookLoad_Portrait = 2 // the rider's portrait
};

// Descriptive names: the trick book's entries. The pages have the numbers from 0 on, the tricks of a page those from 7 on.
enum {
    kNumTrickPages = 6,
    kTricksPerPage = 5,
    kFirstTrickEntry = 7
};

class cFE3DStateTrickBook : public cFE3DState {
public:
    virtual int getStateType() { return kScreen_TrickBook; }
    cFE3DStateTrickBook()
        : Loading(0), NumTricks(0), FirstTrickFile(0), Page(-1), Stream(-1)
    {
        Left = 0;
        TrickPanel = 0;
        TrickPicture = 0;
        TrickNameBack = 0;
        TrickList = 0;
        TotalText = 0;
        TrickName = 0;
    }
    virtual void onCreateScreen();
    virtual ~cFE3DStateTrickBook() {}
    virtual void onGainFocus(cFE3DState* other);
    virtual void onLoseFocus(cFE3DState* other);
    virtual void onUpdate();
    virtual void onBack(cFE3DWidget* widget);
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onCircle(cFE3DWidget* widget);
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: whether the player has gone back from the book, rather than to the tutorial.
    int isLeft() { return Left; }
    // Descriptive name: loads the pictures of a page and shows its tricks.
    void showPage(int index);
    // Descriptive name: shows how many tricks of a page are done.
    void showPageTotal(int page);

    /* 0x54 */ int Loading; // a tTrickBookLoad
    /* 0x58 */ int NumTricks; // on the page
    // Descriptive name: the picture file (tPictureFile) of the page's first trick. Nothing reads it.
    /* 0x5C */ int FirstTrickFile;
    /* 0x60 */ int Page; // -1 for none yet
    /* 0x64 */ int Stream; // the movie of the trick that plays, -1 for none
    /* 0x68 */ cBigFile Movies;
    /* 0xF4 */ int Left; // the player has gone back
    /* 0xF8 */ cFE3DWGroup* TrickPanel; // the list of tricks and its panel
    /* 0xFC */ cFE3DIcon* TrickPicture;
    /* 0x100 */ cFE3DWidget* TrickNameBack; // takes the colour of the page
    /* 0x104 */ cFE3DMenu* TrickList;
    /* 0x108 */ cFE3DWSingleLineText* TotalText; // how many of the page's tricks are done
    /* 0x10C */ cFE3DWidget* TrickName;
    /* 0x110 */ cFE3DIcon* Portrait;
};

// Descriptive names, after EA's texts for them: the pages of a rider's profile.
enum tProfilePage {
    kProfilePage_Biography = 0,
    kProfilePage_Backstory = 1,
    kProfilePage_Status = 2, // the medals and the rank
    kProfilePage_Bests = 3,
    kProfilePage_Interview = 4,
    kNumProfilePages = 5
};

class cFE3DStateRiderProfile : public cFE3DState {
public:
    cFE3DStateRiderProfile()
    {
        PicturesLoaded = 0;
        Portrait = 0;
    }
    virtual ~cFE3DStateRiderProfile() {}
    virtual cFE3DState* createNextState();
    virtual void onCreateScreen();
    virtual void onGainFocus(cFE3DState* other);
    virtual void onUpdate();
    virtual void onBack(cFE3DWidget* widget);
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: makes the background, the portrait and the pages of the profile.
    void createPages();
    // Descriptive name: makes the page with the rider's name, age and the like: fifteen labels, each with their own text.
    void createBiographyPage();
    // Descriptive name: makes the page with the best times and scores on each track, and the ranks.
    void createRecordsPage();
    // Descriptive name: makes the page with the rider's interview.
    void createInterviewPage();
    // Descriptive name: makes the page with the rider's story.
    void createBackstoryPage();
    // Descriptive name: makes the page with the rider's bests and his favourite track.
    void createBestsPage();

    /* 0x54 */ int PicturesLoaded;
    // Descriptive name: The texts of the best times, by track.
    /* 0x58 */ unsigned short BestTimeTexts[kNumCourses][30];
    // Descriptive name: The texts of the best scores, by track.
    /* 0x364 */ char BestScoreTexts[kNumCourses][30];
    /* 0x4EC */ cFE3DIcon* Portrait;
    // Descriptive name: The widgets of each page.
    /* 0x4F0 */ cFE3DWGroup* PageGroups[kNumProfilePages];
    /* 0x504 */ cFE3DWList* RankList;
    // Descriptive name: The bar that marks the menu's row.
    /* 0x508 */ cFE3DWidget* RowMarker;
};

class cFE3DStateHintBook : public cFE3DState {
public:
    cFE3DStateHintBook() {}
    virtual ~cFE3DStateHintBook() {}
    virtual void onCreateScreen();
    virtual void onSelect(cFE3DWidget* widget);
};

class cFE3DStateCustomBoard : public cFE3DState {
public:
    cFE3DStateCustomBoard();
    virtual ~cFE3DStateCustomBoard() {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cFE3DState* other);
    virtual void onStartClosingBack();
    virtual void onBack(cFE3DWidget* widget);
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: puts a board on the character and shows the stats with it.
    void showBoard(cFE3DWidget* widget);

    /* 0x54 */ char PreviousBoard; // for the player who goes back
    /* 0x58 */ int StatNames[kNumStats]; // the string id of each stat's name
    /* 0x68 */ cFE3DProgressBar* StatBars[kNumStats]; // one bar for each stat
    /* 0x78 */ cFE3DWSingleLineText* StatTexts[kNumStats]; // the stats as text
    /* 0x88 */ cFE3DWSingleLineText* BoardType;
    /* 0x8C */ cFE3DWGroup* StatGroup;
};

class cFE3DStateCustomBody : public cFE3DState {
public:
    cFE3DStateCustomBody() { PreviousOutfit = 0; }
    virtual ~cFE3DStateCustomBody() {}
    virtual void onCreateScreen();
    virtual void onGainFocus(cFE3DState* other);
    virtual void onStartClosingBack();
    virtual void onBack(cFE3DWidget* widget);
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: shows the text for an outfit, or how to get it.
    void showBodyText(cFE3DWidget* widget);

    /* 0x54 */ char PreviousOutfit; // for the player who goes back
};

// Descriptive name: starts the music of the character screens.
void enterCustomBoard(void* object);


#endif /* FE_FE3DSTATES_CHARACTER_H */
