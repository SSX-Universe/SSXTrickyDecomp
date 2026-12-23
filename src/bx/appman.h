#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"
#include "input/padcache.h"
#include "_Unknown/tu_0023B520.h"

class cPS2GraphicsMan;
class cAIUnknown72C;
class cAIUnknown730;
class cFE3D;
class cGameModule;
class cUnknown19C788;

// One model in the application's list. Size 0x84.
struct tAIUnknown64Entry {
    /* 0x00 */ char Path[0x40]; // "data/models/%s.big"
    /* 0x40 */ char Name[0x40];
    /* 0x80 */ int Unknown80;
};

// What the application keeps at 0x64 (unnamed): the list of the models' names. Size 0x634.
class cAIUnknown64 {
public:
    cAIUnknown64();
    ~cAIUnknown64();
    int func_00186268();
    char* func_00186368(int index);
    int func_001863F8(int value);
    int func_00186440(int index);

    /* 0x000 */ int Unknown000; // how many entries are filled in
    /* 0x004 */ tAIUnknown64Entry Unknown004[12];
};
const char* func_00186350(cAIUnknown64* list, int index);

// What the application keeps at 0x728 (unnamed). Size 0x1614.
struct tAIUnknown728Entry {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
};
class cAIUnknown728 {
public:
    ~cAIUnknown728() {}

    /* 0x0000 */ char Unknown0000[0x4];
    /* 0x0004 */ int Unknown0004;
    /* 0x0008 */ tAIUnknown728Entry Unknown0008[200];
    /* 0x15E8 */ char Unknown15E8[0x28];
    /* 0x1610 */ int Unknown1610;
};

// What the application keeps at 0x30 (unnamed; allocated as "EffectsLoader"). Size 0x98.
class cUnknown1CAEF8 {
public:
    cUnknown1CAEF8();
    ~cUnknown1CAEF8() {}

    /* 0x00 */ char Unknown00[0x78];
    /* 0x78 */ int Unknown78; // three values the texture manager gets
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ char Unknown84[0x14];
};

// The base of the execution managers (the object that runs the game's timer and load threads). Its vtable
// pointer is at 0 and it has no data. Slots 1-4 are pure virtual.
class cExecutionMan {
public:
    virtual ~cExecutionMan();
    virtual void init() = 0;
    virtual void purge() = 0;
    virtual void wait() = 0; // SSX 3 name for slot 3 (cAppMan::mainLoop waits on it)
    virtual void wakeup() = 0;
};

class cAppModule {
public:
    virtual ~cAppModule();
    virtual void Unknown1();
    virtual int Unknown2();
    virtual int Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
};

// Runs the game's modules (SSX 3 name). Tricky's has its vtable pointer at 0x2C, after its members. Only what
// decompiled code uses is declared.
class cAppMan {
public:
    cAppMan(cExecutionMan* executionMan);
    void OnVBlankEnd();
    virtual ~cAppMan();
    virtual void Init(int argc, char** argv) = 0;
    virtual void Purge() = 0;
    virtual cGameModule* CreateModule() = 0;
    int Run(int argc, char** argv);
    void RunModule();
    void func_0017C6B8(cAppModule* module);
    void func_0017C998();
    void func_0017C908();
    void func_0017CB40();

    /* 0x00 */ cGameModule* ActiveModule; // SSX 3 name: the module that is running
    /* 0x04 */ cAppModule* Module; // the loading screen
    /* 0x08 */ int Unknown08; // the loading screens test it against 8 and 9
    /* 0x0C */ volatile int LoadState; // SSX 3 name: set by the load thread (kLoadFinished = 2, kLoadEnd = 3)
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ int Unknown20; // set to leave Run
    /* 0x24 */ cPadCache* Pads;
    /* 0x28 */ cExecutionMan* ExecutionMan;
    // vtable pointer at 0x2C
};

// The application (the object D_00337C58 points to): cAppMan plus the game's systems. Size 0x7CC; only the
// members used by decompiled code are declared. Its data members start after cAppMan's vtable pointer.
class cApplication : public cAppMan {
public:
    cApplication(cExecutionMan* executionMan);
    virtual void Init(int argc, char** argv);
    virtual void Purge();
    virtual cGameModule* CreateModule();
    void InitOnce();
    void AlsoInitLocale_(int language);
    void func_0017B848(int index);
    void func_0017B8A8();
    void func_0017B938();
    void func_0017C2E0();
    int func_0017C360(int index);
    int func_0017C380(int value);
    const char* func_0017C3A8(int index);
    char* func_0017C2A0();
    int func_0017C2A8();
    void func_0017C2B0();
    int func_0017C2C0();
    void func_0017C2C8();
    int func_0017C2D8();
    int func_0017C2E8();
    int func_0017C2F0();
    int func_0017C2F8();
    void* func_0017C300();
    bool func_0017C308();
    bool func_0017C318();
    cAIUnknown72C* func_0017C328();
    void* func_0017C330();
    cPS2GraphicsMan* func_0017C338();
    cFE3D* func_0017C340();
    cAIUnknown730* func_0017C348();
    void func_0017C350(cAIUnknown730* value);
    void func_0017C358(cFE3D* value);
    int func_0017C3A0();
    void func_0017C118();
    float func_0017B970();
    void func_0017B980(float value);
    void InitLocale();

    /* 0x030 */ cUnknown1CAEF8* Unknown30;
    /* 0x034 */ int Unknown34; // the open archives: data/char/anm.big
    /* 0x038 */ int Unknown38; // data/char/mdlps2.big
    /* 0x03C */ int Unknown3C; // data/char/brdps2.big
    /* 0x040 */ int Unknown40; // data/char/texps2.big
    /* 0x044 */ int Unknown44; // data/audio/audio.big
    /* 0x048 */ int Unknown48; // data/audio/music.big
    /* 0x04C */ int Unknown4C; // data/audio/speech.big
    /* 0x050 */ void* Unknown50; // a buffer the locale file is read into (the text table, a cUnknownTextTable)
    // 0x054: its size, below
    /* 0x054 */ int Unknown54;
    /* 0x058 */ int Unknown58;
    /* 0x05C */ int Unknown5C;
    /* 0x060 */ int Unknown60;
    /* 0x064 */ cAIUnknown64 Unknown64;
    /* 0x698 */ cUnknown23BB70 Unknown698;
    /* 0x724 */ cPS2GraphicsMan* Unknown724;
    /* 0x728 */ cAIUnknown728* Unknown728;
    /* 0x72C */ cAIUnknown72C* Unknown72C;
    /* 0x730 */ cAIUnknown730* Unknown730; // the running game
    /* 0x734 */ cFE3D* Unknown734; // the front end's 3D module
    /* 0x738 */ int Unknown738;
    /* 0x73C */ int Unknown73C; // which module CreateModule makes next
    /* 0x740 */ char Unknown740[0x80]; // the build's date and time
    /* 0x7C0 */ int Unknown7C0;
    /* 0x7C4 */ int Unknown7C4;
    /* 0x7C8 */ int Unknown7C8;
};

// The application object: the one running (cAppMan's constructor stores its this).
extern cApplication* D_00337C58;

// Record `index` (0x1C bytes each, from base + 8) of the application's member at 0x728 (unnamed); a
// negative index gives a fixed default record.
void* func_001F9E50(void* base, int index);

#endif /* BX_APPMAN_H */
