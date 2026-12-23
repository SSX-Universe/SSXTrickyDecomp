#ifndef FE_FE3DSTATEMCOVERLAY_H
#define FE_FE3DSTATEMCOVERLAY_H

#include "fe/fe3dstate.h"
#include "main/memcard.h"

// The constructor at 0x28F260 places the front-end state at 0x42C.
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
