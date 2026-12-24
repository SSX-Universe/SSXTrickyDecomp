#ifndef MAIN_LOADMODULES_H
#define MAIN_LOADMODULES_H

// The loading screens: cFlakeSpinnerLoad and the eight screens derived from it. Descriptive file name (SSX 3 has no
// counterpart); the names of the classes are EA's (RTTI).

#include "asyncfile.h"
#include "common.h"
#include "bx/asyncbigfile.h"
#include "ui/textblock.h"
#include "bx/appman.h"
#include "shape.h"
#include "util/bxustr.h"
#include "render/pictureman.h"
#include "render/valuetimeline.h"

class cGraphicsMan;

// Four floats as a plain struct, aligned to 4 bytes, for the match.
struct tFloat4 {
    float X;
    float Y;
    float Z;
    float W;
    tFloat4() {}
    tFloat4(float x, float y, float z, float w)
    {
        X = x;
        Y = y;
        Z = z;
        W = w;
    }
};

// Descriptive name: a picture of a loading screen: a part of a texture and the size it is drawn at.
struct tSpinnerSlot {
    /* 0x00 */ int Id; // the texture, or -1
    /* 0x04 */ float Width; // the size it is drawn at, in pixels
    /* 0x08 */ float Height;
    // Descriptive names: the edges in the texture, from 0 to 1, as in tOverlayPicture.
    /* 0x0C */ float TexTop;
    /* 0x10 */ float TexLeft;
    /* 0x14 */ float TexRight;
    /* 0x18 */ float TexBottom;
    tSpinnerSlot()
    {
        Id = -1;
        Width = 1.0f;
        Height = 1.0f;
        TexTop = 0.0f;
        TexLeft = 0.0f;
        TexRight = 1.0f;
        TexBottom = 1.0f;
    }
};

// A picture a loading screen takes from the picture archive.
struct tLoadPicture {
    /* 0x00 */ int IsLoaded; // 1 once its texture is there
    /* 0x04 */ char File[0x25]; // its file in the archive
    /* 0x29 */ char Name[0x7];  // the name of its texture
    /* 0x30 */ int Texture;     // the texture's id, or -1
    void init()
    {
        IsLoaded = 0;
        File[0] = 0;
        Name[0] = 0;
        Texture = -1;
    }
};

// Descriptive name: Writes the file name of the picture for the game mode.
void getModePictureName(int mode, char* file);
// Descriptive name: Writes the file name of the picture for the track.
void getTrackPictureName(int track, char* file);
// Descriptive name: Writes the file name of the picture for the rider.
void getRiderPictureName(int rider, char* file);

// The kinds of prize, named after EA's text ids for them (kUnlockSSXCourse..; MEDAL is ours).
// An enum: addPrizes orders its stores to the kind freely against those to the ints beside it.
enum tPrizeKind {
    PRIZE_KIND_SHOWOFF_COURSE,
    PRIZE_KIND_SSX_COURSE,
    PRIZE_KIND_COURSE,
    PRIZE_KIND_CHARACTER,
    PRIZE_KIND_BOARD,
    PRIZE_KIND_OUTFIT,
    PRIZE_KIND_STATUS_LEVEL,
    PRIZE_KIND_MEDAL,
    PRIZE_KIND_TRICK_BOOK_COMPLETED,
    PRIZE_KIND_TRICK_BOOK
};

// Descriptive name: One of the prizes a race gave.
struct tPrize {
    /* 0x0 */ int Player;
    /* 0x4 */ tPrizeKind Kind;
    /* 0x8 */ int Index; // which course, rider, board, outfit, rank or medal; for a trick book prize how many tricks
};
// Descriptive name: How many prizes the last race gave.
extern int gNumPrizes;
// Descriptive name: The prizes the last race gave.
extern tPrize gPrizes[];

// The prizes of the race: returns how many there are, and sets prizes to the first one.
// Descriptive name. Written in place, setupTexts (main/loadmodules) and onShow of cUnlockedOverlay don't match.
inline int getPrizes(const tPrize*& prizes)
{
    prizes = gPrizes;
    return gNumPrizes;
}

// Descriptive name: the text ids of the four stats on the two-player loading screen, set each time.
extern int gTwoPlayerLoadTexts[4];

// Descriptive name: the picture archive that the loading screens open.
extern char kLoadScreenArchive[];

// Descriptive names: what cFlakeSpinnerLoad::continueLoad waits for.
enum tFlakeLoadStage {
    kFlakeLoad_Flake = 0,     // the texture of the flake
    kFlakeLoad_TitleFont = 1,
    kFlakeLoad_MenuFont = 2,
    kFlakeLoad_Pictures = 3,  // the pictures from the archive
    kFlakeLoad_Finish = 4,    // whatever the screen's own finishLoad waits for
};

// Descriptive names: the pictures of tSpinnerSlot arrays the screens draw. The others of the 28 aren't known.
enum tSpinnerSlotId {
    kSlot_Circuit = 0,       // beside the title "World Circuit"
    kSlot_Map = 1,           // the mountain with the courses
    kSlot_MapMarker = 2,     // where the course is on it
    kSlot_Border = 3,        // the strip along the top and the bottom
    kSlot_ProgressIcons = 6, // ten, one for each step of the load
    kSlot_FrontEnd = 16,     // the picture on the way to the front end
    kSlot_BarFilled = 17,    // the bars of the riders' stats
    kSlot_BarEmpty = 18,
    kSlot_BarEnd = 19,
    kSlot_Tutorial = 20,     // the pad of the trick tutorial
    kSlot_StickUpDown = 21,  // the left stick on that pad, inferred from the texts beside them
    kSlot_StickLeftRight = 22,
    kSlot_BackdropLast = 23, // the piece that ends the backdrop on the right
    kSlot_BackdropStep = 24, // the piece at each of its two steps
    kSlot_MirroredBarFilled = 25, // the same for a bar that grows to the left
    kSlot_MirroredBarEmpty = 26,
    kSlot_MirroredBarEnd = 27,
    kNumSpinnerSlots = 28,
    kNumProgressIcons = 10
};

// Descriptive name: the step of the next module's load at which the loading screens end their sound.
enum { kSoundStopStep = 8 };

// The base of the loading screens. Its own load runs first, a step each frame, while the screen is black; then it is
// shown while the next module loads. Size 0x40C.
class cFlakeSpinnerLoad : public cLoadModule {
public:
    cFlakeSpinnerLoad();
    virtual ~cFlakeSpinnerLoad();
    virtual void load();
    virtual int continueLoad();
    virtual int loseFocus();
    virtual void onShow();
    virtual void update();
    virtual void render();
    // Descriptive name: draws the pictures of this screen.
    virtual void renderPictures() = 0;
    // Descriptive name: draws the texts of this screen.
    virtual void renderTexts() = 0;
    // Descriptive name: starts to load what only this screen needs.
    virtual void startLoad() = 0;
    // Descriptive name: whether that is loaded; takes the pictures over when it is.
    virtual int finishLoad() = 0;

    // Descriptive name: opens the archive with the loading screen's pictures and gets the buffer to load them.
    void openPictures(tLoadPicture* pictures, int count);
    // Descriptive name: gives up the picture that is loading and frees the buffer.
    void closePictures();
    // Descriptive name: Returns the track that is loaded.
    int getLoadTrack();
    // Descriptive name: Draws the icons that show the progress of the load.
    void drawProgressIcons(tSpinnerSlot* slots, int progress);
    // Descriptive name: Draws the border of the load screen.
    void drawBorder(tSpinnerSlot* slots);
    // Descriptive name: Draws the spinning snowflake.
    void drawFlake(float x, float angle);
    // Descriptive name: draws a picture with a black shadow and a text on it, or none. Neither slots nor size is used.
    void drawPanel(tSpinnerSlot* slots, int texture, float x, float y, const unsigned short* text, float alpha,
                   float size, int layer);
    // Descriptive name: Draws the backdrop of the load screen.
    void drawBackdrop(tSpinnerSlot* slots);

    /* 0x004 */ cPictureMan* PictureMan;
    /* 0x008 */ int LoadHandle; // the file that is loading
    /* 0x00C */ cFont MenuFont; // data/fonts/menu.sfn
    /* 0x048 */ cFont TitleFont; // data/fonts/title.sfn
    /* 0x084 */ char Unknown84[0x4];
    /* 0x088 */ float Seconds; // how long the screen has been up
    // Volatile: cAppMan::OnVBlankEnd steps and draws the screen while the game loads.
    // Descriptive names: a quad over the whole screen fades out as the screen appears, and in again (FadingIn) to cover
    // the screen at its end.
    /* 0x08C */ volatile float FadeAlpha;
    /* 0x090 */ volatile int FadingIn;
    /* 0x094 */ tFloat4 FadeOutColour; // alpha (not used), red, green, blue
    /* 0x0A4 */ tFloat4 FadeInColour;
    /* 0x0B4 */ int LoadStage; // a tFlakeLoadStage
    /* 0x0B8 */ tSpinnerSlot Flake;
    /* 0x0D4 */ cBigFile PictureArchive; // data/textures/ps2load.big
    /* 0x160 */ int ArePicturesLoaded; // whether all of PictureList are
    /* 0x164 */ int PictureHandle; // the file of LoadingPicture, or 0
    /* 0x168 */ tLoadPicture* LoadingPicture; // the picture that is loading, or 0
    /* 0x16C */ char* PictureBuffer; // where a packed picture is unpacked
    /* 0x170 */ tLoadPicture* PictureList; // the pictures the screen takes from the archive
    /* 0x174 */ unsigned char NumPictures;
    /* 0x178 */ cValueSequence LinePositions; // of the three lines that move over the backdrop
};

// The first loading screen (RTTI cFirstLoad, vtable 0x3A52D8): the splash picture. Size 0x410.
class cFirstLoad : public cFlakeSpinnerLoad {
public:
    cFirstLoad();
    virtual ~cFirstLoad();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    /* 0x40C */ int SplashTexture; // or -1
};

// The loading screen before a one-player track (RTTI c1PTrackLoad, vtable 0x3A5278).
class c1PTrackLoad : public cFlakeSpinnerLoad {
public:
    // Descriptive names: the texts of the screen. A label stands to the left of its value.
    enum tText {
        kText_Title, kText_Mode, kText_Track, kText_DifficultyLabel, kText_LocationLabel, kText_VerticalDropLabel,
        kText_LengthLabel, kText_RiderLabel, kText_RankLabel, kText_ChapterLabel, kText_MedalLabel, kText_Difficulty,
        kText_Location, kText_VerticalDrop, kText_Length, kText_Rider, kText_Rank, kText_Chapter, kText_Medal,
        kNumTexts,
    };
    // Descriptive names: the records of Timeline, one for each part that appears.
    enum tTiming {
        kTiming_Title = 1, kTiming_CircuitPicture = 2, kTiming_ModePanel = 4, kTiming_Track = 5, kTiming_Map = 6,
        kTiming_MapMarker = 7, kTiming_TrackPanel = 8, kTiming_Difficulty = 9, kTiming_Location = 10,
        kTiming_VerticalDrop = 11, kTiming_Length = 12, kTiming_RiderPanel = 13, kTiming_Rider = 14,
        kTiming_Rank = 15, kTiming_Chapter = 16, kTiming_Medal = 17,
    };

    c1PTrackLoad();
    virtual ~c1PTrackLoad();
    virtual int loseFocus();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ cValueSequence Timeline; // when each text is written
    /* 0x6A0 */ unsigned short Texts[kNumTexts][0x1E];
    /* 0xB14 */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0xE24 */ bool HasTextures; // whether the textures of Slots are there
    /* 0xE28 */ tLoadPicture Pictures[3];
};

// The loading screen before a two-player track (RTTI c2PTrackLoad, vtable 0x3A5218).
class c2PTrackLoad : public cFlakeSpinnerLoad {
public:
    // Descriptive names: the texts of the screen. 0 and 1 are the two players.
    enum tText {
        kText_Title, kText_Mode, kText_RankLabel, kText_EdgingLabel, kText_SpeedLabel, kText_StabilityLabel,
        kText_TricksLabel, kText_ChapterLabel, kText_Rider0, kText_Rider1, kText_Rank0, kText_Rank1, kText_Chapter0,
        kText_Chapter1, kNumTexts,
    };

    c2PTrackLoad();
    virtual ~c2PTrackLoad();
    virtual int loseFocus();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: draws a line that fades out to both sides.
    void drawFadingLine(float x, float y, float w, float h);
    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ bool HasTextures; // whether the textures of Slots are there
    /* 0x410 */ cValueSequence Timeline; // when each text is written
    /* 0x6A4 */ unsigned short Texts[kNumTexts][0x1E];
    /* 0x9EC */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0xCFC */ tLoadPicture Pictures[2];
};

// The loading screen of the one-player front end (RTTI c1PFELoad, vtable 0x3A51B8).
class c1PFELoad : public cFlakeSpinnerLoad {
public:
    // Descriptive names: the texts of the screen. A label stands to the left of its value.
    enum tText {
        kText_Title, kText_Mode, kText_Track, kText_RiderLabel, kText_RankLabel, kText_ChapterLabel,
        kText_KnockdownsLabel, kText_WipeoutsLabel, kText_TricksLabel, kText_UberTricksLabel, kText_LongestAirLabel,
        kText_LongestGrabLabel, kText_LongestRailLabel, kText_Rider, kText_Rank, kText_Chapter, kText_Knockdowns,
        kText_Wipeouts, kText_Tricks, kText_UberTricks, kText_LongestAir, kText_LongestGrab, kText_LongestRail,
        kNumTexts,
    };
    // Descriptive names: the records of Timeline, one for each text that is written.
    enum tTiming {
        kTiming_Title = 1, kTiming_Mode = 2, kTiming_Track = 3, kTiming_Rider = 5, kTiming_Chapter = 6,
        kTiming_Rank = 7, kTiming_Knockdowns = 8, kTiming_Wipeouts = 9, kTiming_Tricks = 10, kTiming_UberTricks = 11,
        kTiming_LongestAir = 12, kTiming_LongestGrab = 13, kTiming_LongestRail = 14,
    };

    c1PFELoad();
    virtual ~c1PFELoad();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ cValueSequence Timeline; // when each text is written
    /* 0x6A0 */ unsigned short Texts[kNumTexts][0x1E];
    /* 0xC04 */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0xF14 */ bool HasTextures; // whether the textures of Slots are there
};

// The loading screen of the two-player front end (RTTI c2PFELoad, vtable 0x3A5158).
class c2PFELoad : public cFlakeSpinnerLoad {
public:
    // Descriptive names: the texts of the screen. The second player's values follow those of the first in the same order.
    enum tText {
        kText_Title, kText_Mode, kText_Track, kText_RiderLabel, kText_RankLabel, kText_ChapterLabel, kText_KnockdownsLabel,
        kText_WipeoutsLabel, kText_TricksLabel, kText_UberTricksLabel, kText_LongestAirLabel, kText_LongestGrabLabel,
        kText_LongestRailLabel,
        kText_Rider, kText_Rank, kText_Chapter, kText_Knockdowns, kText_Wipeouts, kText_Tricks, kText_UberTricks,
        kText_LongestAir, kText_LongestGrab, kText_LongestRail,
        kNumPlayerTexts = 10,
        kNumTexts = kText_Rider + 2 * kNumPlayerTexts
    };

    c2PFELoad();
    virtual ~c2PFELoad();
    virtual int loseFocus();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ cValueSequence Timeline; // when each text is written
    /* 0x6A0 */ unsigned short Texts[kNumTexts][0x1E];
    /* 0xE5C */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0x116C */ bool HasTextures; // whether the textures of Slots are there
    /* 0x1170 */ tLoadPicture Pictures[2];
};

// The loading screen of the front end after quitting a race (RTTI cFELoadFromQuit, vtable 0x3A50F8).
class cFELoadFromQuit : public cFlakeSpinnerLoad {
public:
    cFELoadFromQuit(int anyHint);
    virtual ~cFELoadFromQuit();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ cValueSequence Timeline; // when each text is written
    /* 0x6A0 */ unsigned short Texts[1][0x1E];
    /* 0x6DC */ cTextBlock HintBox;
    /* 0x1B4C */ unsigned int Hint; // which hint is shown, from 0 (kHint00_title)
    /* 0x1B50 */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0x1E60 */ bool HasTextures; // whether the textures of Slots are there
    /* 0x1E64 */ int AnyHint; // 0: a rider of the two lowest ranks gets one of four hints
};

// The loading screen of the trick tutorial (RTTI cTrickTutorialLoad, vtable 0x3A5098).
class cTrickTutorialLoad : public cFlakeSpinnerLoad {
public:
    cTrickTutorialLoad();
    virtual ~cTrickTutorialLoad();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ cValueSequence Timeline; // when each text is written
    /* 0x6A0 */ unsigned short Texts[1][0x1E];
    /* 0x6DC */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0x9EC */ bool HasTextures; // whether the textures of Slots are there
};

// The loading screen of the rider ranking (RTTI cRiderRankingLoad, vtable 0x3A5038).
class cRiderRankingLoad : public cFlakeSpinnerLoad {
public:
    // Descriptive names: the records of Timeline, one for each text that is written.
    enum tTiming {
        kTiming_Heading = 1, kTiming_Message = 2, kTiming_RankName = 3, kTiming_BoardName = 4, kTiming_BoardKindName = 5
    };

    cRiderRankingLoad();
    virtual ~cRiderRankingLoad();
    virtual void onShow();
    virtual void update();
    virtual void renderPictures();
    virtual void renderTexts();
    virtual void startLoad();
    virtual int finishLoad();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts();

    /* 0x40C */ cValueSequence Timeline; // when each text is written
    /* 0x6A0 */ unsigned short Heading[20];
    /* 0x6C8 */ unsigned short Message[250];
    /* 0x8BC */ unsigned short RankLabel[35];
    /* 0x902 */ unsigned short RankName[35];
    /* 0x948 */ unsigned short BoardLabel[35];
    /* 0x98E */ unsigned short BoardName[35];
    /* 0x9D4 */ unsigned short BoardKindLabel[35];
    /* 0xA1A */ unsigned short BoardKindName[35];
    /* 0xA60 */ tSpinnerSlot Slots[kNumSpinnerSlots]; // the pictures the screen draws, filled by setSpinnerSlots
    /* 0xD70 */ bool HasTextures; // whether the textures of Slots are there
    /* 0xD74 */ tLoadPicture Pictures[1];
};

#endif /* MAIN_LOADMODULES_H */
