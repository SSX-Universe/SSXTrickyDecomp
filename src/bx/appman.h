#ifndef BX_APPMAN_H
#define BX_APPMAN_H

#include "common.h"

// The pad cache (src/input/padcache.h has the full class). Only GetInputs is needed here: padcache.h also declares
// D_00337C58 (the application, as cInputUnknown*), which would clash with the constructor's store.
class cPadCache {
public:
    int GetInputs();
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
    /* 0x08 */ char Unknown08[0x4];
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

// The application: cAppMan plus the game's systems. Size 0x7CC or more; only the members used by decompiled
// code are declared.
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
    int func_0017C328();
    int func_0017C330();
    int func_0017C338();
    int func_0017C340();
    int func_0017C348();
    void func_0017C350(int value);
    void func_0017C358(int value);
    int func_0017C3A0();
    void func_0017C118();
    void InitLocale();

    /* 0x030 */ char Unknown30[0x20];
    /* 0x050 */ void* Unknown50; // a buffer the locale file is read into
    // 0x054: its size, below
    /* 0x054 */ int Unknown54;
    /* 0x058 */ int Unknown58;
    /* 0x05C */ int Unknown5C;
    /* 0x060 */ int Unknown60;
    /* 0x064 */ int Unknown64;
    /* 0x068 */ char Unknown68[0x6B8];
    /* 0x720 */ char Unknown720[0x4];
    /* 0x724 */ int Unknown724;
    /* 0x728 */ int Unknown728;
    /* 0x72C */ int Unknown72C;
    /* 0x730 */ int Unknown730;
    /* 0x734 */ int Unknown734;
    /* 0x738 */ int Unknown738;
    /* 0x73C */ char Unknown73C[0x4];
    /* 0x740 */ int Unknown740;
    /* 0x744 */ char Unknown744[0x7C];
    /* 0x7C0 */ int Unknown7C0;
    /* 0x7C4 */ int Unknown7C4;
};

float func_0017B970();

// The application object (cAppMan's this). src/input/padcache.h still declares it under a stand-in type.
extern cAppMan* D_00337C58;

#endif /* BX_APPMAN_H */
