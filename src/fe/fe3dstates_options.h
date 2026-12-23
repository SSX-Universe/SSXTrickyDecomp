#ifndef FE_FE3DSTATES_OPTIONS_H
#define FE_FE3DSTATES_OPTIONS_H

#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dstatemcoverlay.h"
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
extern tFE3DStateOptionsLayout D_003483C8[]; // the three pictures of the controller page

// Where the controller page's picture stands: x is worked out once from the picture's width (D_00348460 is set then).
extern float D_003D35A8;
extern float D_0034845C;
extern int D_00348460;

// The screen's table of pages (12 bytes each): the text id of the title, the menu and the group that holds both.
struct tFE3DStateOptionsEntry {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ cFE3DMenu* Unknown4;
    /* 0x8 */ cFE3DWGroup* Unknown8;
};

void func_00262608(tFE3DUnknown70* manager);
void func_00262670(tFE3DUnknown70* manager);
void func_002626B0(tFE3DUnknown70* manager);
void func_002626F0(tFE3DUnknown70* manager);
void func_00262770(tFE3DUnknown70* manager);
void func_002627B0(tFE3DUnknown70* manager);
void func_002B0F68(cFE3DWidget* widget, int id);
void func_002B0FB8(cFE3DWidget* text, const char* string);

// Tables of text ids, one per page of the screen, indexed by the selected row.
extern const float D_003AE520; // the scale of the menu text
extern int D_003481D0[];
extern int D_003481E8[];
extern int D_00348238[];
extern int D_003483F8[];
extern int D_00348450[];
extern const char D_003B42C8[]; // the empty string

// Descriptive name: the float the front end's message record keeps at 0x160.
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
    cFE3DStateOptions();
    ~cFE3DStateOptions() {}
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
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
    void func_0029FB70();
    void func_002A36E8();
    void func_002A53D0();
    void func_002A7FD8();
    void func_002A8380();
    void func_002A8520();
    void func_002A9720(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9848(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A99A0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9C50(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002A9350(cListNode* selection);
    void func_002A9488();

    /* 0x54 */ tFE3DStateOptionsSettings Unknown54;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ tFE3DStateOptionsEntry Unknown7C[5];
    /* 0xB8 */ cFE3DIcon* UnknownB8; // the left arrow
    /* 0xBC */ cFE3DIcon* UnknownBC; // the right arrow
    /* 0xC0 */ cFE3DWGroup* UnknownC0[3]; // the three groups of the screen (the first two are shown or hidden together)
};

// Descriptive name: stores the TV display format in the options.
inline void setDisplayFormat(tAIUnknownTable* table, int format)
{
    table->Options.Unknown167C = format;
}
// Descriptive name: sets the arrows shown beside the selected item.
inline void setMenuArrows(cFE3DMenu* menu, cFE3DWidget* left, cFE3DWidget* right)
{
    menu->Unknown148 = left;
    menu->Unknown14C = right;
}
// Descriptive name: the same for a bar.
inline void setBarArrows(cFE3DProgressBar* bar, cFE3DWidget* left, cFE3DWidget* right)
{
    bar->Unknown188 = left;
    bar->Unknown18C = right;
}
// Descriptive name: sets the keys and colours of the item an entry opens, a bar or a list.
inline void setItemKeys(cFE3DWidget* item)
{
    if (item->unknownSlot23()) {
        cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
        bar->Unknown174 = 0x1A;
        bar->Unknown16C = 0x19;
        bar->Unknown130 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->Unknown110 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->Unknown120 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (item->unknownSlot17()) {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(item);
        menu->func_0026F9B0(4, -1);
        menu->func_0026F9B0(5, -1);
        menu->func_0026F9B0(2, -1);
    }
}
// Descriptive name: the same, and lets a list move sideways only (the sound page).
inline void setSideItemKeys(cFE3DWidget* item)
{
    if (item->unknownSlot23()) {
        cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
        bar->Unknown174 = 0x1A;
        bar->Unknown16C = 0x19;
        bar->Unknown130 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->Unknown110 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        bar->Unknown120 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (item->unknownSlot17()) {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(item);
        menu->Unknown154 = 2;
        menu->func_0026F9B0(4, -1);
        menu->func_0026F9B0(5, -1);
        menu->func_0026F9B0(2, -1);
    }
}
// Descriptive name: the widget of the entry with this id.
inline cFE3DWidget* getItem(cList* items, int id)
{
    return static_cast<cFE3DStateOptionsItem*>(items->getByID(id))->Unknown114;
}

// Descriptive name: sets an entry's bar. func_0029EE30 and func_0029F5F0 end with this call, and retail
// returns after it instead of jumping to the setter, so the original returned a value here; which one isn't known.
inline float setLevel(cFE3DWidget* bar, float value)
{
    static_cast<cFE3DProgressBar*>(bar)->func_002B3950(value);
    return value;
}

#endif /* FE_FE3DSTATES_OPTIONS_H */
