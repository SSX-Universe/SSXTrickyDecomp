#ifndef FE_FE3DSTATES_OPTIONS_H
#define FE_FE3DSTATES_OPTIONS_H

#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dstate.h"
#include "main/memcard.h"
#include "main/gamedata.h"

// The options menu screen (RTTI cFE3DStateOptions, derived from cFE3DState; 27 slots). Its code is in
// fe/fe3dstates_options. SSX 3's options screens are the 2D cFEStateOptions* set, so there is no counterpart: the
// members are named by offset; every virtual the screen overrides takes the base slot's name (cFE3DState's).

// An entry of the menu above: a widget that holds a menu at 0x114.
class cFE3DStateOptionsItem : public cFE3DWidget {
public:
    /* 0x110 */ cFE3DWidget* Unknown110;
    /* 0x114 */ cFE3DWidget* Unknown114; // a cFE3DMenu (lists) or a cFE3DProgressBar (sliders)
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
    /* 0x0 */ cFE3DMenu* Unknown0;
    /* 0x4 */ cFE3DWGroup* Unknown4;
    /* 0x8 */ cFE3DWidget* Unknown8; // the last entry holds the left arrow of the selected item
};

void func_00262608(tFE3DUnknown70* manager);
void func_00262670(tFE3DUnknown70* manager);
void func_002626B0(tFE3DUnknown70* manager);
void func_002626F0(tFE3DUnknown70* manager);
void func_00262770(tFE3DUnknown70* manager);
void func_002627B0(tFE3DUnknown70* manager);
void func_002B0F68(cFE3DWidget* widget, int id);
void func_002B0FB8(cFE3DWidget* text, const unsigned short* string);

// Tables of text ids, one per page of the screen, indexed by the selected row.
extern int D_003481D0[];
extern int D_003481E8[];
extern int D_00348238[];
extern int D_003483F8[];
extern int D_00348450[];
extern const unsigned short D_003B42C8[]; // the empty string

// The float the front end's message record keeps at 0x160.
inline float getMessageFloat(const int* message)
{
    return reinterpret_cast<const float*>(message)[0x58];
}

// The settings the screen shows, read back from its widgets (the state keeps them at 0x54).
struct tFE3DStateOptionsSettings {
    union {
        float Levels[5];
        int Values[5];
    };
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[4];
};

class cFE3DStateOptions : public cFE3DState {
public:
    cFE3DStateOptions()
        : Unknown78(-1)
    {
        Unknown18 = 0;
        for (int i = 0; i < 5; i++) {
            Unknown80[i].Unknown0 = 0;
            Unknown80[i].Unknown4 = 0;
        }
    }
    ~cFE3DStateOptions() {}
    virtual cFE3DState* func_002764A0();
    virtual void func_002717E8();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274F18();
    virtual void func_00275888(cFE3DWidget* widget);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(cFE3DWidget* widget);
    virtual void func_002763B0(const int* message);

    void func_0029E988();
    void func_0029EA90();
    void func_0029EBC0();
    void func_0029EC70();
    void func_0029ED50();
    void func_0029EE30();
    void func_002AA998(cListNode* widget);
    void func_0029FB40();
    void func_0029EF50();
    void func_0029F178();
    void func_0029F430();
    void func_0029F508();
    void func_0029F5F0();
    void func_0029F720();
    void func_002A8380();
    void func_002A9720(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9848(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A99A0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9C50(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9350(cListNode* selection);
    void func_002A9488();

    /* 0x54 */ tFE3DStateOptionsSettings Unknown54;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ tFE3DStateOptionsEntry Unknown80[5];
    /* 0xBC */ cFE3DWidget* UnknownBC; // the right arrow
    /* 0xC0 */ cFE3DWGroup* UnknownC0[3]; // the three groups of the screen (the first two are shown or hidden together)
};

// The front end's option values of the table.
inline tAIUnknownOptions* getOptions(tAIUnknownTable* table)
{
    return &table->Options;
}
inline void setDisplayFormat(tAIUnknownTable* table, int format)
{
    table->Options.Unknown167C = format;
}
// The arrows shown beside the selected item.
inline void setMenuArrows(cFE3DMenu* menu, cFE3DWidget* left, cFE3DWidget* right)
{
    menu->Unknown148 = left;
    menu->Unknown14C = right;
}
inline void setBarArrows(cFE3DProgressBar* bar, cFE3DWidget* left, cFE3DWidget* right)
{
    bar->Unknown188 = left;
    bar->Unknown18C = right;
}
// The widget of the entry with this id.
inline cFE3DWidget* getItem(cList* items, int id)
{
    return static_cast<cFE3DStateOptionsItem*>(items->getByID(id))->Unknown114;
}

#endif /* FE_FE3DSTATES_OPTIONS_H */
