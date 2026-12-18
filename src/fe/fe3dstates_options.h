#ifndef FE_FE3DSTATES_OPTIONS_H
#define FE_FE3DSTATES_OPTIONS_H

#include "fe/fe3dscene.h"
#include "fe/fe3dstate.h"
#include "main/memcard.h"

// The options menu screen (RTTI cFE3DStateOptions, derived from cFE3DState; 27 slots). Its code is in
// fe/fe3dstates_options. SSX 3's options screens are the 2D cFEStateOptions* set, so there is no counterpart: the
// members are named by offset; every virtual the screen overrides takes the base slot's name (cFE3DState's).

// The memory card overlay screen the options screen opens (RTTI: derived from cFE3DState and cMCOverlayManager, which
// holds the first 0x42C bytes). Its code is in _Unknown/tu_0028F260. Size 0x2C84.
class cFEStateMCOverlay : public cMCOverlayManager, public cFE3DState {
public:
    cFEStateMCOverlay(int unknown1, int unknown2);

    /* 0x480 */ char Unknown480[0x2804];
};

// The menu widget the screen keeps in its entries: a cList of entries at 0x118 and a pointer to the selection at 0x140.
class cFE3DStateOptionsMenu : public cFE3DWidget {
public:
    /* 0x110 */ char Unknown110[8];
    /* 0x118 */ cList List;
    /* 0x13C */ int Unknown13C;
    /* 0x140 */ int* Unknown140;
};

// An entry of the menu above: a widget that holds a menu at 0x114.
class cFE3DStateOptionsItem : public cFE3DWidget {
public:
    /* 0x110 */ char Unknown110[4];
    /* 0x114 */ cFE3DStateOptionsMenu* Unknown114;
};

// A row of the tables that lay out the entries of the three groups (16 bytes): a position, a bit set of alignments
// (8 and 0x20: shift left by the width or half of it; 4 and 0x40: shift up by the height or half of it).
struct tFE3DStateOptionsLayout {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Flags;
    /* 0xC */ int Unknown0C;
};

extern tFE3DStateOptionsLayout D_003482C8[];
extern tFE3DStateOptionsLayout D_00348338[];
extern tFE3DStateOptionsLayout D_00348258[];

// The screen's table of entries (12 bytes each); the first two words are widgets (the second one a group) or zero.
struct tFE3DStateOptionsEntry {
    /* 0x0 */ cFE3DStateOptionsMenu* Unknown0;
    /* 0x4 */ cFE3DWGroup* Unknown4;
    /* 0x8 */ int Unknown8;
};

void func_00262608(tFE3DUnknown70* manager);

// The float the front end's message record keeps at 0x160.
inline float getMessageFloat(const int* message)
{
    return reinterpret_cast<const float*>(message)[0x58];
}

class cFE3DStateOptions : public cFE3DState {
public:
    ~cFE3DStateOptions() {}
    virtual cFE3DState* func_002764A0();
    virtual void func_002717E8();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274F18();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002763B0(const int* message);

    void func_0029FB40();
    void func_0029EF50();
    void func_0029F430();
    void func_0029F5F0();
    void func_002A9350(int* selection);
    void func_002A9488();

    /* 0x54 */ char Unknown54[0x24];
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ tFE3DStateOptionsEntry Unknown80[5];
    /* 0xBC */ int UnknownBC;
    /* 0xC0 */ cFE3DWGroup* UnknownC0[3]; // the three groups of the screen (the first two are shown or hidden together)
};

#endif /* FE_FE3DSTATES_OPTIONS_H */
