#ifndef MAIN_LOADMODULES_H
#define MAIN_LOADMODULES_H

// The loading screens (RTTI classes cFlakeSpinnerLoad and the eight screens derived from it). The file they were
// written in isn't known (SSX 3 has no counterpart), so they sit in the header of their unit.

#include "common.h"
#include "_Unknown/tu_0023B520.h"
#include "bx/appman.h"
#include "fe/fe3dwidgets.h"

class cBXAudio;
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
// Size 0x3C: a picture loaded from a file.
class cUnknown19C788 {
public:
    cUnknown19C788(int flags);
    ~cUnknown19C788();
    void func_0019C8D0(); // frees the picture

    /* 0x00 */ int Unknown00[0x3C / 4];
};

// Size 0x294: an object that takes its parameters in six ints (func_001F11C0) and is stepped each frame.
class cUnknown1F10C0 {
public:
    cUnknown1F10C0();
    ~cUnknown1F10C0();
    void func_001F11C0(int a, int b, int c, int d, int e, int f);
    void func_001F12D0(); // update

    /* 0x000 */ int Unknown000[0x294 / 4];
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

// The application's object at 0x728. Only the three textures the loading screens draw from are declared.
class cLoadUnknown728 {
public:
    /* 0x0000 */ char Unknown0000[0x15E8];
    /* 0x15E8 */ int Unknown15E8;
    /* 0x15EC */ int Unknown15EC;
    /* 0x15F0 */ int Unknown15F0;
};
void func_001F7F28(void* application);
void func_001F9A80(void* application, int file, int async); // starts loading one of the texture files
int func_001F9D28(void* application); // whether the textures are loaded
void func_001F9E90(void* application, int to, int from); // copies one of its 0x1C-byte picture records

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

int func_0017CC48(const unsigned short* text); // the length of a text
void func_002459B0(int mode, char* file);  // the picture of a game mode
void func_00245A48(int track, char* file); // the picture of a track
void func_00245B68(int rider, char* file); // the picture of a rider

// A record of the array below (0xBC bytes).
class tAIUnknown3294 {
public:
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ char Unknown18[4];
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[0x28];
    /* 0x48 */ int Unknown48;
    /* 0x4C */ char Unknown4C[0x10];
    /* 0x5C */ float Unknown5C; // three times in seconds
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ char Unknown68[0x54];
};

// The object at 0x3264 of the game-data table: a record per rider of the race.
class tAIUnknown3264 {
public:
    tAIUnknown3294* getRecord(int index) { return &Unknown30[index]; }

    /* 0x00 */ char Unknown00[0x30];
    /* 0x30 */ tAIUnknown3294 Unknown30[6];
};

// One of the prizes a race gave (0xC bytes); D_003353F8 is their number.
struct tAIUnknown335400 {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ int Unknown04; // its kind (4 is a board)
    /* 0x8 */ int Unknown08; // its index
};
extern int D_003353F8;
extern tAIUnknown335400 D_00335400[];

void func_0014EED0(void* record, float x, float y, int flags, float scaleX, float scaleY); // draws a picture record
void func_001FC178(void* record, float x, float y, int flags, float width, float height);
void func_001FC728(void* record, float x, float y, int flags, float width, float height, float a, float b);
float func_00250E98(float angle); // a sine or cosine, as func_00250D60 is
extern int D_0032CA50;

// The text ids of the two-player screen (0xE81 to 0xE84, set each time).
extern int D_003463F8[4];

void ASYNCFILE_setcallback(int handle, void (*callback)(int));
int ASYNCFILE_load(const char* name, int flags);
int ASYNCFILE_getstatus(int handle);
int ASYNCFILE_cancel(int handle);
int ASYNCFILE_release(int handle, void** out, int* size);
int SHAPE_pointer(void* data, int flags);

// The path of the picture archive the loading screens open (data/textures/ps2load.big).
extern char D_003463D8[];

// The sound system object (D_00343050).
extern cBXAudio* D_00343050;

// The base of the modules that run while something loads (RTTI cLoadModule, vtable 0x386F40, size 4).
// cVideoLoadModule derives from it too. Slots 1-3, 5 and 6 are pure virtual.
class cLoadModule {
public:
    virtual ~cLoadModule();
    virtual void unknownSlot1() = 0;
    virtual void unknownSlot2() = 0;
    virtual int unknownSlot3() = 0;
    virtual void func_00182060(); // empty
    virtual void unknownSlot5() = 0;
    virtual void unknownSlot6() = 0;

    // vtable pointer at 0x0
};

// The loading screen with the flake spinner and the base of the other eight (RTTI cFlakeSpinnerLoad, vtable
// 0x3A5338). Size 0x40C.
class cFlakeSpinnerLoad : public cLoadModule {
public:
    cFlakeSpinnerLoad();
    virtual ~cFlakeSpinnerLoad();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7() = 0;
    virtual void unknownSlot8() = 0;
    virtual void unknownSlot9() = 0;
    virtual int unknownSlot10() = 0;

    void func_00244290(tLoadPicture* pictures, int count); // opens the archive to load the pictures
    void func_00244330();
    int func_00245598(); // the track that is loading
    void func_00244540(tSpinnerSlot* slots, int progress); // draws the ten pictures that show the progress
    void func_002449F8(tSpinnerSlot* slots); // draws the two bars
    void func_00244EE8(float x, float value);
    void func_00244FC8(tSpinnerSlot* slots); // draws the background

    /* 0x004 */ cLoadUnknown728* Unknown04;
    /* 0x008 */ int Unknown08;
    /* 0x00C */ cUnknown19C788 Picture0;
    /* 0x048 */ cUnknown19C788 Picture1;
    /* 0x084 */ char Unknown84[0x4];
    /* 0x088 */ float Unknown88;
    /* 0x08C */ float Unknown8C;
    /* 0x090 */ int Unknown90;
    /* 0x094 */ tFloat4 Unknown94;
    /* 0x0A4 */ tFloat4 UnknownA4;
    /* 0x0B4 */ int UnknownB4;
    /* 0x0B8 */ tSpinnerSlot Slot;
    /* 0x0D4 */ cUnknown23BB70 Unknown0D4;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ int Unknown164;
    /* 0x168 */ int Unknown168;
    /* 0x16C */ char* Unknown16C;
    /* 0x170 */ tLoadPicture* Unknown170;
    /* 0x174 */ unsigned char Unknown174; // how many pictures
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

// The loading screen of the one-player front end (RTTI c1PFELoad, vtable 0x3A51B8).
class c1PFELoad : public cFlakeSpinnerLoad {
public:
    c1PFELoad();
    virtual ~c1PFELoad();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_0024A188(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[23][0x1E];
    /* 0xC04 */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xF14 */ bool UnknownF14; // whether the textures of the pictures are there
};

// The loading screen before a one-player track (RTTI c1PTrackLoad, vtable 0x3A5278).
class c1PTrackLoad : public cFlakeSpinnerLoad {
public:
    c1PTrackLoad();
    virtual ~c1PTrackLoad();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_00246700(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[19][0x1E];
    /* 0xB14 */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xE24 */ bool UnknownE24; // whether the textures of the pictures are there
    /* 0xE28 */ tLoadPicture Pictures[3];
};

// The loading screen of the two-player front end (RTTI c2PFELoad, vtable 0x3A5158).
class c2PFELoad : public cFlakeSpinnerLoad {
public:
    c2PFELoad();
    virtual ~c2PFELoad();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_0024BBD0(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[33][0x1E];
    /* 0xE5C */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0x116C */ bool Unknown116C; // whether the textures of the pictures are there
    /* 0x1170 */ tLoadPicture Pictures[2];
};

// The loading screen before a two-player track (RTTI c2PTrackLoad, vtable 0x3A5218).
class c2PTrackLoad : public cFlakeSpinnerLoad {
public:
    c2PTrackLoad();
    virtual ~c2PTrackLoad();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_002485F8(); // writes the texts and sets their timings

    /* 0x40C */ bool Unknown40C; // whether the textures of the pictures are there
    /* 0x410 */ cUnknown1F10C0 Unknown410;
    /* 0x6A4 */ unsigned short Texts[14][0x1E];
    /* 0x9EC */ tSpinnerSlot Slots[28]; // the pictures the screen draws
    /* 0xCFC */ tLoadPicture Pictures[2];
};

// The loading screen of the front end after quitting a race (RTTI cFELoadFromQuit, vtable 0x3A50F8).
class cFELoadFromQuit : public cFlakeSpinnerLoad {
public:
    cFELoadFromQuit(int value);
    virtual ~cFELoadFromQuit();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_0024D1A0(); // writes the texts and sets their timings

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ unsigned short Texts[1][0x1E];
    /* 0x6DC */ cUnknown195FF0 Unknown6DC;
    /* ..... */ char UnknownRest[0x1470 - sizeof(cUnknown195FF0)]; // the class looks 0x1470 bytes long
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
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_0024E228(); // writes the texts and sets their timings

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
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    void func_0024F520(); // writes the texts and sets their timings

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
