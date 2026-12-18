#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"
#include "input/padcache.h"

class cPS2GraphicsMan;
class cAIUnknown72C;
class cAIUnknown730;
class cFE3D;

// What the application keeps at 0x64 (unnamed): a table of 0x84-byte records, the name of each at 0x44. It ends
// where the graphics manager pointer starts.
class cAIUnknown64 {
public:
    /* 0x000 */ int Unknown000;
    /* 0x004 */ char Unknown004[0x6BC];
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
    virtual void Unknown2();
    virtual void Unknown3();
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
    virtual void Init() = 0;
    virtual void Purge() = 0;
    virtual void CreateModule() = 0;
    void func_0017C6B8(cAppModule* module);
    void func_0017C998();
    void func_0017C908();
    void func_0017CB40();

    /* 0x00 */ char Unknown00[0x4];
    /* 0x04 */ cAppModule* Module;
    /* 0x08 */ int Unknown08; // the loading screens test it against 8 and 9
    /* 0x0C */ volatile int LoadState; // SSX 3 name: set by the load thread (kLoadFinished = 2, kLoadEnd = 3)
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[0x4];
    /* 0x24 */ cPadCache* Pads;
    /* 0x28 */ cExecutionMan* ExecutionMan;
    // vtable pointer at 0x2C
};

// The application (the object D_00337C58 points to): cAppMan plus the game's systems. Size 0x7CC or more; only the
// members used by decompiled code are declared. Its data members start after cAppMan's vtable pointer.
class cApplication : public cAppMan {
public:
    cApplication(cExecutionMan* executionMan);
    virtual ~cApplication();
    virtual void Init();
    virtual void Purge();
    virtual void CreateModule();
    int* func_0017C2A0();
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

    /* 0x030 */ char Unknown30[0x20];
    /* 0x050 */ void* Unknown50; // a buffer the locale file is read into (the text table, a cUnknownTextTable)
    // 0x054: its size, below
    /* 0x054 */ int Unknown54;
    /* 0x058 */ int Unknown58;
    /* 0x05C */ int Unknown5C;
    /* 0x060 */ int Unknown60;
    /* 0x064 */ cAIUnknown64 Unknown64;
    /* 0x724 */ cPS2GraphicsMan* Unknown724;
    /* 0x728 */ void* Unknown728;
    /* 0x72C */ cAIUnknown72C* Unknown72C;
    /* 0x730 */ cAIUnknown730* Unknown730; // the running game
    /* 0x734 */ cFE3D* Unknown734; // the front end's 3D module
    /* 0x738 */ int Unknown738;
    /* 0x73C */ char Unknown73C[0x4];
    /* 0x740 */ int Unknown740;
    /* 0x744 */ char Unknown744[0x7C];
    /* 0x7C0 */ int Unknown7C0;
    /* 0x7C4 */ int Unknown7C4;
};

// The application object: the one running (cAppMan's constructor stores its this).
extern cApplication* D_00337C58;

// Record `index` (0x1C bytes each, from base + 8) of the application's member at 0x728 (unnamed); a
// negative index gives a fixed default record.
void* func_001F9E50(void* base, int index);

#endif /* BX_APPMAN_H */
