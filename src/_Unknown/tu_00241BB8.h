#ifndef UNKNOWN_TU_00241BB8_H
#define UNKNOWN_TU_00241BB8_H

// The loading screens (RTTI classes cFlakeSpinnerLoad and the eight screens derived from it). The file they were
// written in isn't known (SSX 3 has no counterpart), so they sit in the header of their unit.

#include "common.h"

class cController;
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

// Size 0x8C.
class cUnknown23BB70 {
public:
    cUnknown23BB70();
    ~cUnknown23BB70();
    void func_0023BC28(const char* path, int flags);
    void func_0023BCC0();

    /* 0x00 */ int Unknown00[0x8C / 4];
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

// What the loading screens read from the application object (D_00337C58): only these members.
class cLoadScreenApp {
public:
    /* 0x000 */ char Unknown000[0x8];
    /* 0x008 */ int Unknown08;
    /* 0x00C */ char Unknown0C[0x44];
    /* 0x050 */ void* Unknown50;
    /* 0x054 */ char Unknown54[0x6D0];
    /* 0x724 */ cPS2GraphicsMan* Graphics;
    /* 0x728 */ int Unknown728;
};

extern cLoadScreenApp* D_00337C58;

int func_002C5E20(const char* name, int flags);
int func_002C6108(int handle);
void func_002C6278(int handle);
void func_002C6160(int handle, void** out, int flags);
int func_002C266C(void* data, int flags);

// The path of the picture archive the loading screens open (data/textures/ps2load.big).
extern char D_003463D8[];

// The sound system object (D_00343050).
extern cController* D_00343050;

// Unnamed members of the sound system object.
void func_00214D78(cController* sound);
void func_00214910(cController* sound, int flag);
void func_00214878(cController* sound);
void func_00214D10(cController* sound, int flag);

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

    void func_00244290(int a, int b);
    void func_00244330();

    /* 0x004 */ int Unknown04;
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
    /* 0x170 */ int Unknown170;
    /* 0x174 */ unsigned char Unknown174;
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
    virtual ~c1PFELoad();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
    /* 0x6A0 */ int Unknown6A0[0x564 / 4];
    /* 0xC04 */ tSpinnerSlot Slots[28];
    /* 0xF14 */ int UnknownF14;
};

// The loading screen before a one-player track (RTTI c1PTrackLoad, vtable 0x3A5278).
class c1PTrackLoad : public cFlakeSpinnerLoad {
public:
    virtual ~c1PTrackLoad();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
};

// The loading screen of the two-player front end (RTTI c2PFELoad, vtable 0x3A5158).
class c2PFELoad : public cFlakeSpinnerLoad {
public:
    virtual ~c2PFELoad();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
};

// The loading screen before a two-player track (RTTI c2PTrackLoad, vtable 0x3A5218).
class c2PTrackLoad : public cFlakeSpinnerLoad {
public:
    virtual ~c2PTrackLoad();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ int Unknown40C;
    /* 0x410 */ cUnknown1F10C0 Unknown410;
};

// The loading screen of the front end after quitting a race (RTTI cFELoadFromQuit, vtable 0x3A50F8).
class cFELoadFromQuit : public cFlakeSpinnerLoad {
public:
    virtual ~cFELoadFromQuit();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
};

// The loading screen of the trick tutorial (RTTI cTrickTutorialLoad, vtable 0x3A5098).
class cTrickTutorialLoad : public cFlakeSpinnerLoad {
public:
    virtual ~cTrickTutorialLoad();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
};

// The loading screen of the rider ranking (RTTI cRiderRankingLoad, vtable 0x3A5038).
class cRiderRankingLoad : public cFlakeSpinnerLoad {
public:
    virtual ~cRiderRankingLoad();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9();
    virtual int unknownSlot10();

    /* 0x40C */ cUnknown1F10C0 Unknown40C;
};

#endif /* UNKNOWN_TU_00241BB8_H */
