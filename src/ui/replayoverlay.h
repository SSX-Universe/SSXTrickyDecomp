#ifndef UI_REPLAYOVERLAY_H
#define UI_REPLAYOVERLAY_H

#include "ui/saveoverlay.h"

// RTTI at 0x1F0780 identifies the save overlay base. The backdrop is a virtual base.
class cReplayOverlay : public cSaveOverlay {
public:
    virtual ~cReplayOverlay();
    void func_001EC6E8();
    void func_001EF990(int value);
    void func_001EFDB0(int pad);
    void func_001EDED0(int value);
    void func_001EC7D8();
    void func_001EE660();
    void func_001EE6E8();
    virtual void func_001D3AE0();
    virtual void callbackWriteEnd();
    virtual int func_001D3B00();
    void func_001EF990(int value);
    void func_001F0578();
    void func_001F0580();
    void func_001F0588();
    void func_001F0590(int value);
    cReplayOverlay* func_001F0598();
    void func_001F07D8();
    void func_001F07E0();
    void func_001F07E8();
    void func_001F07F8();

    /* 0x438 */ char Unknown438[8];
    /* 0x440 */ int Unknown440;
    /* 0x444 */ char Unknown444[0x478 - 0x444];
    /* 0x478 */ float Unknown478;
    /* 0x47C */ int Unknown47C;
    /* 0x480 */ int Unknown480;
    /* 0x484 */ char Unknown484[4];
    /* 0x488 */ int Unknown488;
    /* 0x48C */ char Unknown48C[0xC];
    /* 0x498 */ int Unknown498;
    /* 0x49C */ int Unknown49C;
    /* 0x4A0 */ int Unknown4A0;
    /* 0x4A4 */ char Unknown4A4[4];
    /* 0x4A8 */ int Unknown4A8;
};

#endif
