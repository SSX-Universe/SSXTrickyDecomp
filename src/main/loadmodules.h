#ifndef MAIN_LOADMODULES_H
#define MAIN_LOADMODULES_H

// The loading screens (RTTI classes cFlakeSpinnerLoad and the eight screens derived from it). The file they were
// written in isn't known (SSX 3 has no counterpart), so they sit in the header of their unit.

#include "common.h"
#include "bx/asyncbigfile.h"
#include "_Unknown/tu_00196128.h"
#include "bx/appman.h"
#include "shape.h"
#include "_Unknown/tu_0017CC48.h"
#include "_Unknown/tu_001F8C98.h"

class cPS2GraphicsMan;

// Four floats stored as a plain struct (4-byte aligned: retail copies it with ldl/ldr, not lq/sq).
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

// Embedded objects the loading screens construct with out-of-line constructors (no RTTI, no other evidence of
// their names; named after the address of their constructor).
// How a record of the object below turns its count into a value (descriptive names).
// Descriptive name: How a value changes over time.
enum eValueTimelineType {
    RECORDTYPE_UP = 0,
    RECORDTYPE_DOWN = 1,
    RECORDTYPE_WAVE = 2, // a sine wave
    RECORDTYPE_LINE = 3, // from one value to the other, then stays
};

// One value that changes over time (named after the address of its constructor). Size 0x20.
// Descriptive name: One value that changes over time.
class cValueTimeline {
public:
    cValueTimeline();
    ~cValueTimeline();
    // Descriptive name: Advances the counter and tells whether it has reached its end.
    bool update(); // steps it; true once its count has reached the end
    // Descriptive name: Returns the counter's current value.
    float getValue(); // its value

    /* 0x00 */ int Id; // -1 when free
    /* 0x04 */ int Start; // the step it starts in
    /* 0x08 */ int Frames; // how often it has been stepped
    /* 0x0C */ int End; // the count it ends at; in thousandths, the second value of the wave and the line
    /* 0x10 */ float Rate; // the frames for one count when above 1, otherwise the counts for a frame are 1 / Rate
    /* 0x14 */ int Count;
    /* 0x18 */ int Base; // the first value, in thousandths for the wave and the line
    /* 0x1C */ eValueTimelineType Type;
};

// Size 0x294: an object that takes its parameters in six ints (addRecord) and is stepped each frame.
class cUnknown1F10C0 {
public:
    cUnknown1F10C0();
    ~cUnknown1F10C0();
    // Descriptive name: Adds a record.
    void addRecord(int a, int b, int c, int d, int e, int f);
    // Descriptive name: updates the records of the present step.
    void update(); // update
    // Descriptive name: Empties the records.
    void reset(); // removes every record
    // Descriptive name: goes on to the next step once every record of this one is over.
    void advanceStep(); // goes to the next step once every record of this one is over
    // Descriptive name: Returns the count of the record with this id.
    int getCount(int id); // the word at 0x14 of the record with that id, 0 if there is none
    // Descriptive name: Returns the value of the record with this id.
    float getValue(int id); // the value of the record with that id, 0 if there is none

    /* 0x000 */ int Step;
    /* 0x004 */ int NumActive; // the records of this step that are not over
    /* 0x008 */ int NumRecords;
    /* 0x00C */ int Finished;
    /* 0x010 */ int LastStep;
    /* 0x014 */ cValueTimeline Records[20];
};


// Where a spinner flake is drawn (the 0x1C bytes at 0xB8 of every loading screen and the 0x1C-byte elements of the
// array of the derived screens). Member names are descriptive guesses.
struct tSpinnerSlot {
    /* 0x00 */ int Id;
    /* 0x04 */ float ScaleX;
    /* 0x08 */ float ScaleY;
    /* 0x0C */ float X;
    /* 0x10 */ float Y;
    /* 0x14 */ float W;
    /* 0x18 */ float H;
    tSpinnerSlot()
    {
        Id = -1;
        ScaleX = 1.0f;
        ScaleY = 1.0f;
        X = 0.0f;
        Y = 0.0f;
        W = 1.0f;
        H = 1.0f;
    }
};

// A picture a loading screen takes from the picture archive.
struct tLoadPicture {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char File[0x25]; // its file in the archive
    /* 0x29 */ char Name[0x7];  // the name of its texture
    /* 0x30 */ int Texture;     // the texture's id, or -1
    void init()
    {
        Unknown00 = 0;
        File[0] = 0;
        Name[0] = 0;
        Texture = -1;
    }
};

// Descriptive name: Writes the file name of the picture for the game mode.
void getModePictureName(int mode, char* file);  // the picture of a game mode
// Descriptive name: Writes the file name of the picture for the track.
void getTrackPictureName(int track, char* file); // the picture of a track
// Descriptive name: Writes the file name of the picture for the rider.
void getRiderPictureName(int rider, char* file); // the picture of a rider

// The kinds of prize, by number (descriptive names; 4 is a board). An enum: addPrizes orders its stores to the kind
// freely against those to the ints beside it.
enum tPrizeKind {
    PRIZE_KIND_0,
    PRIZE_KIND_1,
    PRIZE_KIND_2,
    PRIZE_KIND_3,
    PRIZE_KIND_BOARD,
    PRIZE_KIND_5,
    PRIZE_KIND_6,
    PRIZE_KIND_7,
    PRIZE_KIND_8,
    PRIZE_KIND_9
};

// One of the prizes a race gave (0xC bytes); gNumPrizes is their number.
// Descriptive name: One of the prizes a race gave.
struct tPrize {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ tPrizeKind Unknown04;
    /* 0x8 */ int Unknown08; // its index
};
// Descriptive name: How many prizes the last race gave.
extern int gNumPrizes;
// Descriptive name: The prizes the last race gave.
extern tPrize gPrizes[];

// The prizes of the race: returns how many there are, and sets prizes to the first one.
// Descriptive name: getPrizes. Two functions show it in retail: setupTexts (main/loadmodules) and onShow of
// cUnlockedOverlay (ui/overlayman) both read the two symbols and end in a plain call, where the reads written in place
// give a tail call (93.7% and 98.4%). There is no stack slot for the pointer. The other two functions with both reads
// before a loop (updateOverlay in ui/overlayman, SayUnlocked in _Unknown/tu_002307F0) match either way.
inline int getPrizes(const tPrize*& prizes)
{
    prizes = gPrizes;
    return gNumPrizes;
}

float fCos(float angle); // a sine or cosine, as fSin is

// The text ids of the two-player screen (0xE81 to 0xE84, set each time).
// Descriptive name: The text ids of the two-player loading screen.
extern int gTwoPlayerLoadTexts[4];

void ASYNCFILE_setcallback(int handle, void (*callback)(int));
int ASYNCFILE_load(const char* name, int flags);
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_cancel(int handle);
int ASYNCFILE_release(int handle, void** out, int* size);

// The path of the picture archive the loading screens open (data/textures/ps2load.big).
// Descriptive name: The path "data/textures/ps2load.big".
extern char kLoadScreenArchive[];

// The loading screen with the flake spinner and the base of the other eight (RTTI cFlakeSpinnerLoad, vtable
// 0x3A5338). Size 0x40C.
class cFlakeSpinnerLoad : public cLoadModule {
public:
    cFlakeSpinnerLoad();
    virtual ~cFlakeSpinnerLoad();
    virtual void unknownSlot1();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    // Descriptive name: what the loading screen does as it is first shown: clears the screen and starts its flakes.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7() = 0;
    virtual void unknownSlot8() = 0;
    virtual void unknownSlot9() = 0;
    virtual int unknownSlot10() = 0;

    // Descriptive name: opens the archive with the loading screen's pictures and gets the buffer to load them.
    void openPictures(tLoadPicture* pictures, int count); // opens the archive to load the pictures
    // Descriptive name: gives up the picture that is loading and frees the buffer.
    void closePictures();
    // Descriptive name: Returns the track that is loaded.
    int getLoadTrack(); // the track that is loading
    // Descriptive name: Draws the icons that show the progress of the load.
    void drawProgressIcons(tSpinnerSlot* slots, int progress); // draws the ten pictures that show the progress
    // Descriptive name: Draws the border of the load screen.
    void drawBorder(tSpinnerSlot* slots); // draws the two bars
    // Descriptive name: Draws the spinning snowflake.
    void drawFlake(float x, float value);
    // Draws a picture on a white panel with a black edge and shadow, and a label. Neither slots nor size is used.
    // Descriptive name: draws a panel of the loading screen: its picture, shadow and text.
    void drawPanel(tSpinnerSlot* slots, int texture, float x, float y, const unsigned short* text, float shade,
                       float size, int context);
    // Descriptive name: Draws the backdrop of the load screen.
    void drawBackdrop(tSpinnerSlot* slots); // draws the background

    /* 0x004 */ cPictureMan* Unknown04;
    /* 0x008 */ int Unknown08;
    /* 0x00C */ cFont Font0;
    /* 0x048 */ cFont Font1;
    /* 0x084 */ char Unknown84[0x4];
    /* 0x088 */ float Unknown88;
    // Volatile: cAppMan::OnVBlankEnd (0x0017C9D8) steps and draws the screen (slots 3, 5 and 6: 0x00244490, 0x002444C0,
    // 0x00244B20) while the game loads. Retail reads the alpha again after each store, and the constructor (0x00243C78)
    // and slots 3, 5 and 6 match only with both.
    // Descriptive name: The alpha of the full-screen fade.
    /* 0x08C */ volatile float FadeAlpha; // alpha of the full-screen quad
    // Descriptive name: Set when the screen fades in instead of out.
    /* 0x090 */ volatile int FadingIn; // set by slot 3: the quad fades in instead of out
    /* 0x094 */ tFloat4 Unknown94;
    /* 0x0A4 */ tFloat4 UnknownA4;
    /* 0x0B4 */ int UnknownB4;
    /* 0x0B8 */ tSpinnerSlot Slot;
    /* 0x0D4 */ cUnknown23BB70 Unknown0D4;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ int Unknown164;
    // Descriptive name: The picture that is loading.
    /* 0x168 */ tLoadPicture* LoadingPicture; // the one that is loading
    /* 0x16C */ char* Unknown16C;
    /* 0x170 */ tLoadPicture* Unknown170;
    // Descriptive name: How many pictures there are.
    /* 0x174 */ unsigned char NumPictures; // how many pictures
    /* 0x178 */ cUnknown1F10C0 Unknown178;
};

// The first loading screen (RTTI cFirstLoad, vtable 0x3A52D8): the splash picture. Size 0x410.
class cFirstLoad : public cFlakeSpinnerLoad {
public:
    cFirstLoad();
    virtual ~cFirstLoad();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ int Unknown40C;
};

// The loading screen before a one-player track (RTTI c1PTrackLoad, vtable 0x3A5278).
class c1PTrackLoad : public cFlakeSpinnerLoad {
public:
    c1PTrackLoad();
    virtual ~c1PTrackLoad();
    virtual int unknownSlot3();
    // Descriptive name: what the loading screen does as it is first shown: a sound call, then cFlakeSpinnerLoad's.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[19][0x1E];
    /* 0xB14 */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xE24 */ bool UnknownE24; // whether the textures of the pictures are there
    /* 0xE28 */ tLoadPicture Pictures[3];
};

// The loading screen before a two-player track (RTTI c2PTrackLoad, vtable 0x3A5218).
class c2PTrackLoad : public cFlakeSpinnerLoad {
public:
    c2PTrackLoad();
    virtual ~c2PTrackLoad();
    virtual int unknownSlot3();
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: draws a line that fades out to both sides.
    void drawFadingLine(float x, float y, float w, float h); // a line that fades out to both sides
    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ bool Unknown40C; // whether the textures of the pictures are there
    /* 0x410 */ cUnknown1F10C0 Unknown410;
    /* 0x6A4 */ unsigned short Texts[14][0x1E];
    /* 0x9EC */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xCFC */ tLoadPicture Pictures[2];
};

// The loading screen of the one-player front end (RTTI c1PFELoad, vtable 0x3A51B8).
class c1PFELoad : public cFlakeSpinnerLoad {
public:
    c1PFELoad();
    virtual ~c1PFELoad();
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[23][0x1E];
    /* 0xC04 */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xF14 */ bool UnknownF14; // whether the textures of the pictures are there
};

// The loading screen of the two-player front end (RTTI c2PFELoad, vtable 0x3A5158).
class c2PFELoad : public cFlakeSpinnerLoad {
public:
    c2PFELoad();
    virtual ~c2PFELoad();
    virtual int unknownSlot3();
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[33][0x1E];
    /* 0xE5C */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0x116C */ bool Unknown116C; // whether the textures of the pictures are there
    /* 0x1170 */ tLoadPicture Pictures[2];
};

// The loading screen of the front end after quitting a race (RTTI cFELoadFromQuit, vtable 0x3A50F8).
class cFELoadFromQuit : public cFlakeSpinnerLoad {
public:
    cFELoadFromQuit(int value);
    virtual ~cFELoadFromQuit();
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[1][0x1E];
    /* 0x6DC */ cTextBlock Unknown6DC;
    /* 0x1B4C */ unsigned int Unknown1B4C; // which of the texts from 0xCFF on is shown
    /* 0x1B50 */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0x1E60 */ bool Unknown1E60; // whether the textures of the pictures are there
    /* 0x1E64 */ int Unknown1E64;
};

// The loading screen of the trick tutorial (RTTI cTrickTutorialLoad, vtable 0x3A5098).
class cTrickTutorialLoad : public cFlakeSpinnerLoad {
public:
    cTrickTutorialLoad();
    virtual ~cTrickTutorialLoad();
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[1][0x1E];
    /* 0x6DC */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0x9EC */ bool Unknown9EC; // whether the textures of the pictures are there
};

// The loading screen of the rider ranking (RTTI cRiderRankingLoad, vtable 0x3A5038).
class cRiderRankingLoad : public cFlakeSpinnerLoad {
public:
    cRiderRankingLoad();
    virtual ~cRiderRankingLoad();
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    // Descriptive name: writes the texts of the loading screen and sets their timings.
    void setupTexts(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Text0[20];
    /* 0x6C8 */ unsigned short Text1[250];
    /* 0x8BC */ unsigned short Text2[35];
    /* 0x902 */ unsigned short Text3[35];
    /* 0x948 */ unsigned short Text4[35];
    /* 0x98E */ unsigned short Text5[35];
    /* 0x9D4 */ unsigned short Text6[35];
    /* 0xA1A */ unsigned short Text7[35];
    /* 0xA60 */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xD70 */ bool UnknownD70; // whether the textures of the pictures are there
    /* 0xD74 */ tLoadPicture Pictures[1];
};

#endif /* MAIN_LOADMODULES_H */
