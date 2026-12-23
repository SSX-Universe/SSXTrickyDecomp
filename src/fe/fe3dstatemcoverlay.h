#ifndef FE_FE3DSTATEMCOVERLAY_H
#define FE_FE3DSTATEMCOVERLAY_H

#include "fe/fe3dstate.h"
#include "main/gamedata.h"
#include "main/memcard.h"

// The memory card overlay screen (RTTI: derived from cFE3DState and cMCOverlayManager, which holds the first 0x42C
// bytes; the constructor at 0x28F260 places the front-end state at 0x42C). Size 0x2C84.
class cFEStateMCOverlay : public cMCOverlayManager, public cFE3DState {
public:
    cFEStateMCOverlay(int a, int b);
    virtual ~cFEStateMCOverlay();
    int func_00290FC8();
    virtual void func_001D11B0();
    virtual void func_001D3AD8();
    virtual void callbackReadFailed();
    virtual void func_001D3AF8();
    virtual int callbackWriteUpdate(int);
    virtual void callbackWriteEnd();
    virtual void func_001D3A70(int device);
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    void func_00291DA8(int id, int arg, int flags);
    void func_00291E00(const unsigned short* text, int arg, int flags);
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    void func_00292968();
    virtual void SetAction(int action);
    void func_00292D80();
    virtual void func_00274DF0(cFE3DState* other);
    int func_00293220();
    virtual int func_00276430();

    /* 0x480 */ int Unknown480;
    /* 0x484 */ int Unknown484;
    /* 0x488 */ int Unknown488;
    /* 0x48C */ char Unknown48C[4];
    /* 0x490 */ int Unknown490; // a text id the constructor picks from the file type and direction
    /* 0x494 */ int Unknown494;
    /* 0x498 */ int Unknown498;
    /* 0x49C */ int Unknown49C;
    /* 0x4A0 */ int Unknown4A0;
    /* 0x4A4 */ tAIUnknownOptions Unknown4A4; // the settings block the screen reads
    /* 0x2C78 */ int Unknown2C78;
    /* 0x2C7C */ int Unknown2C7C;
    /* 0x2C80 */ int Unknown2C80;
};

class cFE3DIconEntry : public cFE3DWEntry {
public:
    virtual ~cFE3DIconEntry();
    virtual int unknownSlot19();
    virtual int unknownSlot40();
};

class cFE3DIconText : public cFE3DIconEntry {
public:
    virtual ~cFE3DIconText();
    virtual int unknownSlot19();
    virtual int unknownSlot22();
    virtual int unknownSlot41();
};

#endif
