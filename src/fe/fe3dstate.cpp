// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstatebase.h"
#endif
#include "fe/fe3dstate.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dwidgets.h"
#include "_Unknown/tu_001F8C98.h"
#include "_Unknown/tu_00268940.h"
#include "_Unknown/tu_002B51D8.h"
#include "fe/fe3danim.h"
#include "fe/fe3dstates_options.h"
#include "realmem.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

// The menu commands a screen can show, by the ID of their entry. Size 0xC.
struct tFE3DUnknown347F20 {
    /* 0x0 */ int ID;
    /* 0x4 */ int Unknown4; // -1 or a texture's number; two commands can share one
    /* 0x8 */ int Unknown8;
};
extern tFE3DUnknown347F20 D_00347F20[17];

// An entry of the button help bar: a line of text, and for cFE3DTextIcon a button's icon beside it.
inline cFE3DWTextEntry::cFE3DWTextEntry(cFE3DState* state, cFE3DWidget* parent, int font)
    : cFE3DWEntry(state, parent, 2, 6)
{
    func_002B3300(new ("f3txtNTRY", 0) cFE3DWSingleLineText(state, parent, font));
}

inline cFE3DTextIcon::cFE3DTextIcon(cFE3DState* state, cFE3DWidget* parent, int font)
    : cFE3DWTextEntry(state, parent, font)
{
    cFE3DIcon* icon = new ("f3txtICNntr", 0) cFE3DIcon(state, parent);
    func_002B32A8(icon);
    icon->func_002AD7E8(15.0f, 15.0f, 0.0f, 0.0f);
}

extern const unsigned short D_003AE5C8[]; // an empty string
int func_0026CE08(tFE3DUnknown74* record);
int func_0026CEF8(tFE3DUnknown74* record);

INCLUDE_ASM("fe/fe3dstate", __10cFE3DState);
#ifdef SKIP_ASM
cFE3DState::cFE3DState()
    : Unknown10(2),
      Unknown14(0),
      Unknown18(1),
      Unknown1C(1),
      Unknown20(1),
      Unknown24(0),
      Unknown28(1),
      Unknown2C(0),
      Unknown2E(0),
      Unknown30(0),
      Unknown34(0),
      Unknown38(0),
      Unknown3C(0),
      Unknown40(0),
      Unknown44(0),
      Unknown48(0),
      Unknown50(0)
{
    Unknown34 = new ("f3strtgrp", 0) cFE3DGroup;
    D_00337C58->Unknown734->Scene.addToEnd(Unknown34);
    Unknown2D = -1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_10cFE3DState);
#ifdef SKIP_ASM
cFE3DState::~cFE3DState()
{
    func_002717E8();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002717E8__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002717E8()
{
    func_00275468(0);
    if (Unknown34) {
        delete Unknown34;
    }
    Unknown34 = 0;
    Unknown38 = 0;
    Unknown3C = 0;
    Unknown40 = 0;
    Unknown44 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00271848__10cFE3DStatei);
#ifdef SKIP_ASM
cListNode* cFE3DState::func_00271848(int id)
{
    return Unknown48->List.getByID(id);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00271868__10cFE3DStatec);
#ifdef SKIP_ASM
int cFE3DState::func_00271868(char bit)
{
    int mask = 1 << bit;
    return (static_cast<unsigned char>(Unknown2D) & mask) != 0;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00271888__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00271888(char bit)
{
    if (bit < 0) {
        Unknown2D = -1;
    } else {
        char mask = 1 << bit;
        Unknown2D |= mask;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002718C0__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_002718C0(char bit)
{
    char mask = ~(1 << bit);
    Unknown2D &= mask;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002718F0__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_002718F0(int mask)
{
    for (cListNode* node = Unknown48->List.getByIndex(0); node && !node->isSentinel(); node = node->Next) {
        cFE3DWidget* entry = static_cast<cFE3DWidget*>(node);
        if (entry->ID & mask) {
            entry->unknownSlot4(1);
        } else {
            entry->unknownSlot4(0);
        }
        mask &= ~entry->ID;
    }
    Unknown48->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002719C0__10cFE3DStateiP11cFE3DWidget);
#ifdef SKIP_ASM
// 93.4%, see doc/problematic_functions.md
void cFE3DState::func_002719C0(int commands, cFE3DWidget* parent)
{
    if (commands) {
        Unknown48 = new ("f3buttns", 0) cFE3DMenu(this, parent, 1, 2, 0);
        Unknown48->unknownSlot30(1);
        for (int i = 0; i < 17; i++) {
            if (D_00347F20[i].ID && (D_00347F20[i].ID & commands)) {
                cFE3DTextIcon* entry = new ("f3dBUTTON", 0) cFE3DTextIcon(this, Unknown48, D_00337C58->Unknown60);
                entry->func_002AE230(D_00347F20[i].Unknown4, D_00347F20[i].Unknown8);
                entry->ID = D_00347F20[i].ID;
                entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
                static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->Unknown114 = 1;
                Unknown48->unknownSlot40(entry);
                commands &= ~D_00347F20[i].ID;
            }
        }
        Unknown48->Unknown15C = 2.0f;
        Unknown48->unknownSlot39();
        t4Vector size;
        Unknown48->unknownSlot37(&size);
        Unknown48->func_002ACB20(t4Vector(595.0f, 37.0f, 0.0f, 1.0f));
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002720F8__10cFE3DStateiii);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void cFE3DState::func_002720F8(float y, int titleId, int commands, int duration)
{
    float barHeight = func_002759C8(9)->Height;
    float cornerHeight = func_002759C8(5)->Height;
    float sideHeight = func_002759C8(13)->Height;
    func_002759C8(5);
    cFE3DWGroup* group = new ("f3wgrp", 0) cFE3DWGroup(this, 0);
    cFE3DIcon* icon;
    {
        cFE3DWSingleLineText* title = new ("f3wtxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        title->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        title->Unknown118 = 1.0f;
        title->func_002B15E8(titleId);
        title->func_002ACB20(t4Vector(20.0f, 20.0f, 0.0f, 1.0f));
        title->Unknown70 = 5;
        group->func_002762E0(title);
        t4Vector size;
        title->unknownSlot37(&size);
        float bottom = size.Vector.Y + 20.0f + 7.0f;
        icon = new ("f3icntitle1", 0) cFE3DIcon(this, group);
        icon->Unknown110 = 0x21;
        icon->Unknown114 = 4;
        icon->func_002ACB20(t4Vector(0.0f, bottom, 0.0f, 1.0f));
        icon->func_002AD7E8(size.Vector.X + 20.0f, bottom - 0.0f, 0.0f, 0.0f);
        icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
        icon->Unknown70 = 2;
        group->func_002762E0(icon);
        icon = new ("f3icntitle2", 0) cFE3DIcon(this, group);
        icon->Unknown110 = 0x20;
        icon->Unknown114 = 4;
        icon->func_002ACB20(t4Vector(size.Vector.X + 20.0f, bottom, 0.0f, 1.0f));
        icon->func_002AD7E8(func_002759C8(0x20)->Width, bottom - 0.0f, 0.0f, 0.0f);
        icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
        icon->Unknown70 = 2;
        group->func_002762E0(icon);
    }
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, group);
    icon->Unknown110 = 0xD;
    icon->func_002ACB20(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    icon->func_002AD7E8(320.0f, sideHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->func_002762E0(icon);
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, group);
    icon->Unknown110 = 0xE;
    icon->func_002ACB20(t4Vector(320.0f, 0.0f, 0.0f, 1.0f));
    icon->func_002AD7E8(320.0f, sideHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->func_002762E0(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, group);
    icon->Unknown110 = 5;
    icon->func_002ACB20(t4Vector(0.0f, sideHeight, 0.0f, 1.0f));
    icon->func_002AD7E8(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->func_002762E0(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, group);
    icon->Unknown110 = 6;
    icon->func_002ACB20(t4Vector(320.0f, sideHeight, 0.0f, 1.0f));
    icon->func_002AD7E8(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->func_002762E0(icon);
    Unknown40 = group;
    cFE3DWGroup* panel = new ("f3wgrp", 0) cFE3DWGroup(this, 0);
    float panelHeight = sideHeight + barHeight;
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, panel);
    icon->Unknown110 = 0xB;
    icon->func_002AD7E8(320.0f, panelHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(0.0f, cornerHeight, 0.0f, 1.0f));
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->func_002762E0(icon);
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, panel);
    icon->Unknown110 = 0xC;
    icon->func_002AD7E8(320.0f, panelHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(320.0f, cornerHeight, 0.0f, 1.0f));
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->func_002762E0(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, panel);
    icon->Unknown110 = 7;
    icon->func_002ACB20(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    icon->func_002AD7E8(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->func_002762E0(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, panel);
    icon->Unknown110 = 8;
    icon->func_002ACB20(t4Vector(320.0f, 0.0f, 0.0f, 1.0f));
    icon->func_002AD7E8(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->func_002762E0(icon);
    if (commands) {
        func_002719C0(commands, panel);
        Unknown48->Unknown70 = 3;
        panel->func_002762E0(Unknown48);
    }
    Unknown44 = panel;
    Unknown4C = new ("f3hlptxt", 0) cFE3DWText(this, Unknown44, reinterpret_cast<tFE3DFont*>(D_00337C58->Unknown60));
    Unknown4C->unknownSlot9(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    static_cast<cFE3DWText*>(Unknown4C)->func_002B4EA8(1);
    Unknown4C->func_002ACB20(t4Vector(20.0f, 37.0f, 0.0f, 1.0f));
    Unknown4C->Unknown70 = 3;
    Unknown4C->func_002AD7E8(480.0f, 40.0f, 0.0f, 0.0f);
    func_002B0FB8(Unknown4C, D_003AE5C8);
    static_cast<cFE3DWText*>(Unknown4C)->func_002B4CC8(0.8f);
    static_cast<cFE3DWText*>(Unknown4C)->func_002B4CC0(reinterpret_cast<tFE3DFont*>(D_00337C58->Unknown60)->MaxCharHeight);
    static_cast<cFE3DWGroup*>(Unknown44)->func_002762E0(Unknown4C);
    Unknown40->Unknown70 = 6;
    Unknown44->Unknown70 = 6;
    func_002763F0(Unknown40);
    func_002763F0(Unknown44);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00273F18__10cFE3DStatefi);
#ifdef SKIP_ASM
void cFE3DState::func_00273F18(float y, int duration)
{
    cFE3DDialog* dialog = new ("f3dlg", 0) cFE3DDialog(this, 0);
    dialog->func_00268808(y);
    dialog->func_002AC3B0(1, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), duration, 0);
    dialog->unknownSlot3(0);
    Unknown38 = dialog;
    Unknown38->Unknown70 = 2;
    func_002763F0(Unknown38);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274000__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
// 96.0%, see doc/problematic_functions.md
void cFE3DState::func_00274000(cFE3DWidget* parent)
{
    cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, parent, 0, 0, 1);
    Unknown3C = list;
    list->unknownSlot44();
    static_cast<cFE3DMenu*>(Unknown3C)->Unknown144 = 1;
    static_cast<cFE3DMenu*>(Unknown3C)->Unknown158 = 0;
    Unknown3C->func_002ACB20(t4Vector(320.0f, 63.0f, 0.0f, 1.0f));
    Unknown3C->Unknown70 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274108__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
// 93.1%, see doc/problematic_functions.md
void cFE3DState::func_00274108(cFE3DWidget* parent)
{
    cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, parent, 0, 0, 1);
    Unknown3C = list;
    list->Unknown150 = 1;
    list->Unknown190 = 1;
    list->Unknown158 = 1;
    list->Unknown15C = 4.0f;
    list->Unknown13C = 0;
    list->Unknown154 = 0;
    list->func_002ACB20(t4Vector(320.0f, 93.0f, 0.0f, 1.0f));
    Unknown3C->Unknown70 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274208__10cFE3DStatefii);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cFE3DState::func_00274208(float y, int titleId, int mask)
{
    func_002720F8(y, titleId, mask, 30);
    func_00273F18(y, 30);
    func_00274000(Unknown38);
    static_cast<cFE3DWGroup*>(Unknown38)->func_002762E0(Unknown3C);
    func_002718F0(mask);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274278__10cFE3DStatefii);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cFE3DState::func_00274278(float y, int titleId, int mask)
{
    func_002720F8(y, titleId, mask, 30);
    func_00273F18(y, 30);
    func_00274108(Unknown38);
    static_cast<cFE3DWGroup*>(Unknown38)->func_002762E0(Unknown3C);
    func_002718F0(mask);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002742E8__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002742E8()
{
    if (Unknown3C) {
        Unknown3C->unknownSlot39();
        Unknown3C->unknownSlot13(static_cast<cFE3DMenu*>(Unknown3C)->Unknown170 * -0.5f);
        if (static_cast<cFE3DMenu*>(Unknown3C)->Unknown144 && static_cast<cFE3DMenu*>(Unknown3C)->Unknown148) {
            t4Vector size;
            static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Unknown3C)->Unknown148)->unknownSlot37(&size);
            float y = Unknown3C->Unknown80.Vector.Y
                      + (static_cast<cFE3DMenu*>(Unknown3C)->Unknown170.Vector.Y - size.Vector.Y) * 0.5f + 2.0f;
            t4Vector left(138.0f, y, 0.0f, 0.0f);
            t4Vector right(485.0f, y, 0.0f, 0.0f);
            placeThing(static_cast<cFE3DMenu*>(Unknown3C)->Unknown148, left);
            placeThing(static_cast<cFE3DMenu*>(Unknown3C)->Unknown14C, right);
        }
        if (static_cast<cFE3DMenu*>(Unknown3C)->func_0026F790()) {
            t4Vector from(1.0f, 1.0f, 1.0f, 1.0f);
            t4Vector to(1.0f, 0.953f, 0.729f, 0.106f);
            cListNode* node = static_cast<cFE3DMenu*>(Unknown3C)->List.getByIndex(0);
            while (node && !node->isSentinel()) {
                cFE3DThing* entry = static_cast<cFE3DThing*>(node);
                if (entry->Unknown20 == 0) {
                    entry->func_002AC348(5, from);
                    entry->func_002AC3B0(5, to, 30, 2);
                    entry->unknownSlot3(0);
                }
                node = node->Next;
            }
        }
        Unknown3C->unknownSlot3(1);
        func_00275468(Unknown3C);
    }
    if (Unknown38) {
        t4Vector size;
        Unknown38->unknownSlot37(&size);
        func_002763E0()->func_002ACB20(t4Vector(0.0f, -size.Vector.Y, 0.0f, 1.0f));
    }
    if (Unknown40) {
        t4Vector min;
        t4Vector max;
        Unknown40->unknownSlot36(reinterpret_cast<t3Vector*>(&min), reinterpret_cast<t3Vector*>(&max));
        func_002763D0()->func_002ACB20(t4Vector(0.0f, min.Vector.Y - max.Vector.Y, 0.0f, 1.0f));
        Unknown40->func_002AC3B0(1, t4Vector(0.0f, 0.0f, 0.0f, 1.0f), 30, 0);
        Unknown40->unknownSlot3(0);
    }
    if (Unknown44) {
        func_002755E8(func_002759C8(7)->Height + 40.0f + 35.0f);
        t4Vector min(0.0f, 480.0f, 0.0f, 1.0f);
        Unknown44->func_002ACB20(min);
        t4Vector max;
        Unknown44->unknownSlot36(reinterpret_cast<t3Vector*>(&min), reinterpret_cast<t3Vector*>(&max));
        t4Vector position(0.0f, 480.0f - (max.Vector.Y - min.Vector.Y), 0.0f, 1.0f);
        Unknown44->func_002AC3B0(1, position, 30, 0);
        Unknown44->unknownSlot3(0);
    }
    Unknown34->unknownSlot3(1);
    func_002747B0();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002747B0__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002747B0()
{
    if (Unknown38) {
        Unknown38->Unknown30 = 0;
        Unknown38->unknownSlot3(1);
    }
    if (Unknown40) {
        Unknown40->Unknown30 = 0;
        Unknown40->unknownSlot3(1);
    }
    if (Unknown44) {
        Unknown44->Unknown30 = 0;
        Unknown44->unknownSlot3(1);
    }
    Unknown10 = 0;
    if (Unknown44 || Unknown40) {
        D_00337C58->Unknown734->UnknownA4->unknownSlot26();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274878__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274878()
{
    switch (Unknown20) {
    case 1:
    {
        t3Vector colour(1.0f, 1.0f, 1.0f);
        func_001FF648(D_00337C58->Unknown72C, colour, 3, 0.5f, 0.0f, 0.5f);
        break;
    }
    case 2:
    {
        t3Vector colour(1.0f, 1.0f, 1.0f);
        func_001FF648(D_00337C58->Unknown72C, colour, 3, 0.0f, 0.0f, 1.5f);
        break;
    }
    }
    func_00276428();
    if (Unknown38) {
        Unknown38->Unknown30 = 1;
        Unknown38->unknownSlot3(1);
    }
    if (Unknown40) {
        Unknown40->Unknown30 = 1;
        Unknown40->unknownSlot3(1);
    }
    if (Unknown44) {
        Unknown44->Unknown30 = 1;
        Unknown44->unknownSlot3(1);
    }
    Unknown10 = 1;
    D_00337C58->Unknown734->UnknownA4->unknownSlot25();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002749F0__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002749F0()
{
    switch (Unknown24) {
    case 1:
    {
        t3Vector colour(0.0f, 0.0f, 0.0f);
        func_001FF648(D_00337C58->Unknown72C, colour, 3, 0.5f, 0.0f, 0.5f);
        break;
    }
    case 2:
    {
        t3Vector colour(0.0f, 0.0f, 0.0f);
        func_001FF648(D_00337C58->Unknown72C, colour, 3, 0.0f, 0.0f, 1.5f);
        break;
    }
    }
    if (Unknown38) {
        Unknown38->Unknown30 = 1;
        Unknown38->unknownSlot3(1);
    }
    if (Unknown40) {
        Unknown40->Unknown30 = 1;
        Unknown40->unknownSlot3(1);
    }
    if (Unknown44) {
        Unknown44->Unknown30 = 1;
        Unknown44->unknownSlot3(1);
    }
    Unknown10 = 3;
    D_00337C58->Unknown734->UnknownA4->unknownSlot25();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274B48__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274B48()
{
    if (Unknown10 == 1) {
        cFE3DUnknown2759F0* states = &D_00337C58->Unknown734->UnknownA8;
        states->Unknown00.last();
        states->func_00275C10();
    } else {
        Unknown14 = func_002764A0();
        if (Unknown14) {
            Unknown14->func_00276460();
        }
    }
    Unknown10 = 5;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274BE0__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274BE0()
{
    if (isUnknown10(2) || isUnknown10(5)) {
        return;
    }
    if (Unknown10 == 0) {
        func_002764A8();
        Unknown34->unknownSlot6();
    } else if (Unknown10 == 3) {
        func_00274B48();
        Unknown34->unknownSlot6();
    } else {
        func_00274B48();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274C78__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274C78()
{
    if (isUnknown10(2) || isUnknown10(5)) {
        return;
    }
    bool busy = false;
    if (Unknown38) {
        busy = Unknown38->Unknown10 != 0;
    }
    if (Unknown40 && Unknown40->Unknown10) {
        busy = true;
    }
    if (Unknown44 && Unknown44->Unknown10) {
        busy = true;
    }
    switch (Unknown10) {
    case 0:
        if (!busy) {
            func_002764A8();
            func_00276420();
        }
        break;
    case 1:
        if (!busy) {
            func_00274B48();
        }
        break;
    case 3:
        if (!busy) {
            func_00276418();
            Unknown10 = 4;
        }
        break;
    case 4:
        if (D_00337C58->Unknown734->Unknown50 && D_00337C58->Unknown734->Unknown50->unknownSlot28()) {
            func_00274B48();
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274DF0__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
// 71.3%, see doc/problematic_functions.md
void cFE3DState::func_00274DF0(cFE3DState* other)
{
    Unknown24 = 0;
    Unknown34->unknownSlot3(1);
    Unknown34->unknownSlot4(1);
    func_002747B0();
    for (int i = 0; i < 2; i++) {
        D_00337C58->Unknown734->Unknown74[i]->Unknown3C = func_00271868(i);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274EC0__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274EC0(cFE3DState* other)
{
    Unknown34->unknownSlot3(0);
    Unknown34->unknownSlot4(0);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00274F18__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274F18()
{
    cListNode* node = Unknown34->List.first();
    while (node && !node->isSentinel()) {
        if (static_cast<cFE3DThing*>(node)->unknownSlot15()) {
            static_cast<cFE3DWidget*>(node)->unknownSlot39();
        }
        node = node->Next;
    }
    if (Unknown3C) {
        t4Vector size = static_cast<cFE3DMenu*>(Unknown3C)->Unknown170;
        t4Vector position = Unknown3C->Unknown80;
        t4Vector offset;
        offset[0] = (640.0f - size.Vector.X) * 0.5f - position.Vector.X;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        Unknown3C->unknownSlot13(offset);
        if (static_cast<cFE3DMenu*>(Unknown3C)->Unknown144) {
            offset[0] = -offset[0];
            static_cast<cFE3DMenu*>(Unknown3C)->Unknown148->unknownSlot13(offset);
            static_cast<cFE3DMenu*>(Unknown3C)->Unknown14C->unknownSlot13(offset);
        }
    }
    if (Unknown40) {
        cFE3DWidget* first = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(Unknown40)->List.getByIndex(0));
        cFE3DWidget* second = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(Unknown40)->List.getByIndex(1));
        cFE3DWidget* third = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(Unknown40)->List.getByIndex(2));
        t4Vector firstSize;
        t4Vector secondSize;
        second->unknownSlot37(&secondSize);
        first->unknownSlot37(&firstSize);
        second->func_002AD7E8(firstSize.Vector.X + 20.0f, secondSize.Vector.Y, 0.0f, 0.0f);
        third->func_002ACB20(t4Vector(firstSize.Vector.X + 20.0f, third->Unknown80.Vector.Y, 0.0f, 1.0f));
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275148__10cFE3DState);
#ifdef SKIP_ASM
// 97.1%, see doc/problematic_functions.md
void cFE3DState::func_00275148()
{
    cFE3D* scene = D_00337C58->Unknown734;
    func_00274C78();
    if (scene->Unknown50 && !scene->Unknown50->unknownSlot28() && Unknown28) {
        for (int i = 0; i < 2; i++) {
            if (func_0026CE08(scene->Unknown74[i])) {
                scene->Unknown50->func_0026C430();
                scene->UnknownA4->unknownSlot17();
                t3Vector colour(0.0f, 0.0f, 0.0f);
                func_001FF648(D_00337C58->Unknown72C, colour, 3, 0.0f, 0.0f, 0.5f);
            }
        }
    }
    if (isUnknown10(2) && (scene->Unknown50 == 0 || scene->Unknown50->unknownSlot28())) {
        int handled = 0;
        for (int i = 0; i < 2; i++) {
            if (Unknown18 && func_0026CE58(reinterpret_cast<const int*>(scene->Unknown74[i]))) {
                Unknown24 = 0;
                func_002749F0();
                Unknown34->unknownSlot6();
                cFE3DState* next = new ("f3stopt", 0x10) cFE3DStateOptions;
                next->func_00276460();
                scene->UnknownA8.func_00275B10(next);
                return;
            }
            if (Unknown30 && Unknown1C && func_0026CE30(reinterpret_cast<const int*>(scene->Unknown74[i]))) {
                handled = Unknown30->unknownSlot28(reinterpret_cast<const int*>(scene->Unknown74[i]));
            }
            bool pressed = false;
            if (scene->Unknown74[i]->Unknown3C) {
                pressed = func_0026CEF8(scene->Unknown74[i]) != 0;
            }
            if (pressed && scene->Unknown74[i]->Unknown00 && handled == 0 && Unknown30) {
                scene->Unknown05 = i + 1;
                handled = Unknown30->unknownSlot28(reinterpret_cast<const int*>(scene->Unknown74[i]));
            }
        }
    } else if (isUnknown10(5)) {
        if (Unknown14) {
            scene->UnknownA8.func_00275B10(Unknown14);
            Unknown14 = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275468__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::func_00275468(cFE3DWidget* widget)
{
    if (Unknown30) {
        Unknown30->unknownSlot29(0);
    }
    Unknown30 = widget;
    if (widget) {
        widget->unknownSlot29(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002754D8__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_002754D8()
{
    if (!Unknown48) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < 17; i++) {
        if (Unknown48->List.getByID(D_00347F20[i].ID)) {
            int j;
            for (j = 0; j < i; j++) {
                if (D_00347F20[i].Unknown4 == D_00347F20[j].Unknown4) {
                    break;
                }
            }
            if (j == i) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002755E8__10cFE3DStatef);
#ifdef SKIP_ASM
// 98.4%, see doc/problematic_functions.md
void cFE3DState::func_002755E8(float y)
{
    t4Vector size;
    static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(Unknown44)->List.getByIndex(3))->unknownSlot37(&size);
    float start = 0.0f;
    float top = func_002759C8(5)->Height;
    float scale = func_002759C8(15)->Height;
    float height = y - top - start;
    if (height > start) {
        scale = height / scale;
        cFE3DTiledIcon* icon = static_cast<cFE3DTiledIcon*>(static_cast<cFE3DWGroup*>(Unknown44)->List.getByIndex(0));
        t4Vector old;
        icon->unknownSlot37(&old);
        icon->func_002AD7E8(320.0f, height, start, start);
        icon->func_002B3F40(1.0f, scale);
        icon = static_cast<cFE3DTiledIcon*>(static_cast<cFE3DWGroup*>(Unknown44)->List.getByIndex(1));
        icon->func_002AD7E8(320.0f, height, start, start);
        icon->func_002B3F40(1.0f, scale);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275760__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00275760(int id)
{
    if (Unknown40) {
        t4Vector size;
        cFE3DWSingleLineText* text = static_cast<cFE3DWSingleLineText*>(static_cast<cFE3DWGroup*>(Unknown40)->List.getByIndex(0));
        text->func_002B15E8(id);
        text->unknownSlot37(&size);
        cFE3DWidget* bar = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(Unknown40)->List.getByIndex(1));
        float width = size.Vector.X + 20.0f;
        float height = func_002759C8(0x21)->ScaleY;
        bar->func_002AD7E8(width, height, 0.0f, 0.0f);
        cFE3DWidget* end = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(Unknown40)->List.getByIndex(2));
        end->func_002ACB20(t4Vector(size.Vector.X + 20.0f, end->Unknown80.Vector.Y, 0.0f, 1.0f));
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275888__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::func_00275888(cFE3DWidget* widget)
{
    if (Unknown1C) {
        func_00274878();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002758C0__10cFE3DStateP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DState::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    if (previous && previous->Unknown0A8 && previous->Unknown10 && previous->Unknown20 == 5) {
        previous->unknownSlot7();
        previous->unknownSlot3(0);
    }
    if (next && next->Unknown0A8 && !next->Unknown10 && next->Unknown20 == 5) {
        next->unknownSlot3(1);
        next->unknownSlot7();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002759A0__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::func_002759A0(cFE3DWidget* widget)
{
    func_002749F0();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002759C8__10cFE3DStatei);
#ifdef SKIP_ASM
tOverlayRecord* cFE3DState::func_002759C8(int index)
{
    return static_cast<tOverlayRecord*>(func_001F9E50(D_00337C58->Unknown728, index));
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_18cFE3DUnknown2759F0);
#ifdef SKIP_ASM
cFE3DUnknown2759F0::~cFE3DUnknown2759F0()
{
    Unknown00.destroyList();
    Unknown24.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275A70__18cFE3DUnknown2759F0);
#ifdef SKIP_ASM
void cFE3DUnknown2759F0::func_00275A70()
{
    for (cListNode* node = Unknown00.first(); !node->isSentinel(); node = node->Next) {
        static_cast<cFE3DState*>(node)->func_00274F18();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275AC8__18cFE3DUnknown2759F0);
#ifdef SKIP_ASM
void cFE3DUnknown2759F0::func_00275AC8()
{
    cFE3DState* state = static_cast<cFE3DState*>(Unknown00.last());
    if (state) {
        state->func_00275148();
    }
    Unknown24.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275B10__18cFE3DUnknown2759F0P10cFE3DState);
#ifdef SKIP_ASM
void cFE3DUnknown2759F0::func_00275B10(cFE3DState* state)
{
    cFE3DState* previous = static_cast<cFE3DState*>(Unknown00.last());
    if (previous) {
        previous->func_00274EC0(state);
    }
    Unknown00.addToEnd(state);
    state->func_00274DF0(previous);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275B90__18cFE3DUnknown2759F0);
#ifdef SKIP_ASM
cFE3DState* cFE3DUnknown2759F0::func_00275B90()
{
    cFE3DState* state = static_cast<cFE3DState*>(Unknown00.last());
    state->removeFromList();
    cFE3DState* next = static_cast<cFE3DState*>(Unknown00.last());
    state->func_00274EC0(next);
    if (next) {
        next->func_00274DF0(state);
    }
    return state;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275C10__18cFE3DUnknown2759F0);
#ifdef SKIP_ASM
void cFE3DUnknown2759F0::func_00275C10()
{
    cFE3DState* state = func_00275B90();
    state->func_002717E8();
    Unknown24.addToEnd(state);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275C60__18cFE3DUnknown2759F0);
#ifdef SKIP_ASM
void cFE3DUnknown2759F0::func_00275C60()
{
    Unknown00.destroyList();
    Unknown24.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", _GLOBAL_$I$__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", unknownSlot22__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::unknownSlot22()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275D38__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::func_00275D38()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275DC0__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::func_00275DC0()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", unknownSlot19__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::unknownSlot19()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_13cFE3DTextIcon);
#ifdef SKIP_ASM
cFE3DTextIcon::~cFE3DTextIcon()
{
}
#endif

INCLUDE_ASM("fe/fe3dstate", __tf13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", func_00275DB8__15cFE3DWTextEntry);
#ifdef SKIP_ASM
int cFE3DWTextEntry::func_00275DB8()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00275DC0__15cFE3DWTextEntry);
#ifdef SKIP_ASM
int cFE3DWTextEntry::func_00275DC0()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_15cFE3DWTextEntry);
#ifdef SKIP_ASM
cFE3DWTextEntry::~cFE3DWTextEntry()
{
}
#endif

INCLUDE_ASM("fe/fe3dstate", __tf15cFE3DWTextEntry);

INCLUDE_ASM("fe/fe3dstate", func_00275E30);

INCLUDE_ASM("fe/fe3dstate", func_00275E38);

INCLUDE_ASM("fe/fe3dstate", func_00275E88);

INCLUDE_ASM("fe/fe3dstate", func_00275ED8);

INCLUDE_ASM("fe/fe3dstate", func_00275F28);

INCLUDE_ASM("fe/fe3dstate", func_00275F88);

INCLUDE_ASM("fe/fe3dstate", func_00275FE8);

INCLUDE_ASM("fe/fe3dstate", func_002760B0);

INCLUDE_ASM("fe/fe3dstate", func_00276188);

INCLUDE_ASM("fe/fe3dstate", func_002761C0);

INCLUDE_ASM("fe/fe3dstate", func_002761F0);

INCLUDE_ASM("fe/fe3dstate", func_00276268);

INCLUDE_ASM("fe/fe3dstate", func_002762E0__11cFE3DWGroupP9cListNode);

INCLUDE_ASM("fe/fe3dstate", func_002762E8);

INCLUDE_ASM("fe/fe3dstate", func_00276338);

INCLUDE_ASM("fe/fe3dstate", func_00276388);

INCLUDE_ASM("fe/fe3dstate", func_00276390);

INCLUDE_ASM("fe/fe3dstate", func_00276398);

INCLUDE_ASM("fe/fe3dstate", func_002763A0__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", func_002763A8__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", func_002763B0__10cFE3DStatePCi);

INCLUDE_ASM("fe/fe3dstate", func_002763B8__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", func_002763C0__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002763C8__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002763D0__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002763D8__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002763E0__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002763E8__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002763F0__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::func_002763F0(cFE3DWidget* widget)
{
    Unknown34->func_002ABC68(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763F8__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::func_002763F8(cFE3DWidget* widget)
{
    Unknown34->func_002ABC60(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276400__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276408__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276410__10cFE3DStatec);

void func_00276418()
{
}

void func_00276420()
{
}

void func_00276428()
{
}

INCLUDE_ASM("fe/fe3dstate", func_00276430__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276438__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276440__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276448__10cFE3DStatec);

INCLUDE_ASM("fe/fe3dstate", func_00276450__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276458__10cFE3DStatec);

void func_00276460()
{
}

INCLUDE_ASM("fe/fe3dstate", func_00276468__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276470__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", func_00276478__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", func_00276480__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", func_00276488__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276490__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", func_00276498__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", func_002764A0__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_002764A8__10cFE3DState);
