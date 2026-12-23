#ifndef FE_FE3DSTATEMCOVERLAY_H
#define FE_FE3DSTATEMCOVERLAY_H

#include "realmem.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "_Unknown/tu_00268940.h"
#include "main/gamedata.h"
#include "main/memcard.h"
#include "replay/replay.h"

class tFE3DUnknown74;
int func_0026CDE8(const int* message);
int func_0026CDF8(const int* message);
int func_0026CE08(tFE3DUnknown74* record);
int func_0026CE30(const int* message);
int func_0026CE68(const int* message);
int func_0026CE78(const int* message);
int func_0026CE88(const int* message);
void func_002B0F68(cFE3DWidget* widget, int id);

// The memory card overlay screen (RTTI: derived from cFE3DState and cMCOverlayManager, which holds the first 0x42C
// bytes; the constructor at 0x28F260 places the front-end state at 0x42C). Size 0x2C84.
class cFEStateMCOverlay : public cMCOverlayManager, public cFE3DState {
public:
    cFEStateMCOverlay(int fileType, int save);
    virtual ~cFEStateMCOverlay();
    virtual void func_001D0EC8();
    virtual int func_001D3B00();
    virtual void func_001D3AE0();
    virtual void func_001D3AD0();
    virtual void func_001D3A90();
    virtual void func_001D3A88();
    virtual int callbackReadUpdate(int remaining);
    virtual int callbackReadEnd();
    virtual void func_001D3A58();
    virtual void SetState(int state);
    virtual void func_00276460();
    virtual void func_002717E8();
    virtual void func_00275148();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002759A0(cFE3DWidget* widget);
    int func_00290FC8();
    void func_002923B8();
    void func_00292428(int visible);
    void func_002924D0(int visible);
    void func_00292638();
    void func_002927A8();
    void func_002927D8(int id);
    void func_00292810(const unsigned short* text);
    void func_002928C0();
    void func_00292E70();
    void func_002930A8();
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
    /* 0x488 */ int Unknown488; // set until the checksum of the first block read is checked
    /* 0x48C */ char Unknown48C[4];
    /* 0x490 */ int Unknown490; // a text id the constructor picks from the file type and direction
    /* 0x494 */ int Unknown494;
    /* 0x498 */ int Unknown498;
    /* 0x49C */ int Unknown49C;
    /* 0x4A0 */ char* Unknown4A0; // the address where the next bytes read go
    /* 0x4A4 */ tAIUnknownOptions Unknown4A4; // the settings block the screen reads
    /* 0x2C78 */ cFE3DWGroup* Unknown2C78;
    /* 0x2C7C */ cFE3DWText* Unknown2C7C;
    /* 0x2C80 */ cFE3DWText* Unknown2C80;
};

// Descriptive name: the widget with this id in the screen's group at 0x38.
inline cFE3DWidget* getWidget(cFE3DState* state, int id)
{
    return static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(state->Unknown38)->List.getByID(id));
}

extern int D_00348028;
extern int D_003AE51C;
void func_002B0FB8(cFE3DWidget* text, const unsigned short* string);

class cFE3DIconEntry : public cFE3DWEntry {
public:
    cFE3DIconEntry(cFE3DState* state, cFE3DWidget* parent);
    virtual ~cFE3DIconEntry();
    virtual int unknownSlot19();
    virtual int unknownSlot40();
};

class cFE3DIconText : public cFE3DIconEntry {
public:
    cFE3DIconText(cFE3DState* state, cFE3DWidget* parent, int font);
    virtual ~cFE3DIconText();
    virtual int unknownSlot19();
    virtual int unknownSlot22();
    virtual int unknownSlot41();
};

// Inside SKIP_ASM, because the strings of an inline function reach .rodata even when nothing calls it.
#ifdef SKIP_ASM
inline cFE3DIconEntry::cFE3DIconEntry(cFE3DState* state, cFE3DWidget* parent)
    : cFE3DWEntry(state, parent, 2, 6)
{
    func_002B3300(new ("f3icnNTRY", 0) cFE3DIcon(state, parent));
}

inline cFE3DIconText::cFE3DIconText(cFE3DState* state, cFE3DWidget* parent, int font)
    : cFE3DIconEntry(state, parent)
{
    func_002B32A8(new ("f3icnTXTntry", 0) cFE3DWSingleLineText(state, parent, font));
    Unknown110->func_002AD7E8(15.0f, 15.0f, 0.0f, 0.0f);
    func_002AD7E8(18.0f, 15.0f, 0.0f, 0.0f);
}
#endif

#endif
