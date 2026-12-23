// Descriptive file name (the real one isn't known).
#include "common.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dwidgets.h"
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

INCLUDE_ASM("fe/fe3dstate", __10cFE3DState);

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
// 92.5%, see doc/problematic_functions.md
int cFE3DState::func_00271868(char bit)
{
    int mask = 1 << bit;
    return (Unknown2D & mask) != 0;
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

INCLUDE_ASM("fe/fe3dstate", func_002719C0);

INCLUDE_ASM("fe/fe3dstate", func_002720F8);

INCLUDE_ASM("fe/fe3dstate", func_00273F18);

INCLUDE_ASM("fe/fe3dstate", func_00274000);

INCLUDE_ASM("fe/fe3dstate", func_00274108);

INCLUDE_ASM("fe/fe3dstate", func_00274208);

INCLUDE_ASM("fe/fe3dstate", func_00274278);

INCLUDE_ASM("fe/fe3dstate", func_002742E8);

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
        cFE3DUnknown2759F0* states = reinterpret_cast<cFE3DUnknown2759F0*>(&D_00337C58->Unknown734->UnknownA8);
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
// 80%, see doc/problematic_functions.md
void cFE3DState::func_00274DF0(cFE3DState* other)
{
    Unknown24 = 0;
    Unknown34->unknownSlot3(1);
    Unknown34->unknownSlot4(1);
    func_002747B0();
    for (int i = 0; i < 2; i++) {
        tFE3DUnknown74** record = &D_00337C58->Unknown734->Unknown74[i];
        (*record)->Unknown3C = func_00271868(i);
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

INCLUDE_ASM("fe/fe3dstate", func_00275148__10cFE3DState);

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

INCLUDE_ASM("fe/fe3dstate", func_002755E8);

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
        float height = static_cast<tFE3DTextureRecord*>(func_002759C8(0x21))->Height;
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
void* cFE3DState::func_002759C8(int index)
{
    return func_001F9E50(D_00337C58->Unknown728, index);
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

INCLUDE_ASM("fe/fe3dstate", _GLOBAL_$I$_$_10cFE3DState);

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

INCLUDE_ASM("fe/fe3dstate", func_002762E0);

INCLUDE_ASM("fe/fe3dstate", func_002762E8);

INCLUDE_ASM("fe/fe3dstate", func_00276338);

INCLUDE_ASM("fe/fe3dstate", func_00276388);

INCLUDE_ASM("fe/fe3dstate", func_00276390);

INCLUDE_ASM("fe/fe3dstate", func_00276398);

void func_002763A0()
{
}

void func_002763A8()
{
}

void func_002763B0()
{
}

INCLUDE_ASM("fe/fe3dstate", func_002763B8__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_002763B8(int value)
{
    Unknown50 = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763C0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763C0()
{
    return Unknown4C;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763C8__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763C8()
{
    return Unknown44;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763D0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763D0()
{
    return Unknown40;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763D8__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763D8()
{
    return Unknown3C;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763E0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763E0()
{
    return Unknown38;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763E8__10cFE3DState);
#ifdef SKIP_ASM
cFE3DGroup* cFE3DState::func_002763E8()
{
    return Unknown34;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002763F0);

INCLUDE_ASM("fe/fe3dstate", func_002763F8);

INCLUDE_ASM("fe/fe3dstate", func_00276400__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_00276400()
{
    return Unknown30;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276408__10cFE3DState);
#ifdef SKIP_ASM
char cFE3DState::func_00276408()
{
    return Unknown2E;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276410__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00276410(char value)
{
    Unknown2E = value;
}
#endif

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
#ifdef SKIP_ASM
int cFE3DState::func_00276430()
{
    return 0xF;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276438__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00276438()
{
    Unknown2D = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276440__10cFE3DState);
#ifdef SKIP_ASM
char cFE3DState::func_00276440()
{
    return Unknown2D;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276448__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00276448(char value)
{
    Unknown2D = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276450__10cFE3DState);
#ifdef SKIP_ASM
char cFE3DState::func_00276450()
{
    return Unknown2C;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276458__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00276458(char value)
{
    Unknown2C = value;
}
#endif

void func_00276460()
{
}

INCLUDE_ASM("fe/fe3dstate", func_00276468__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_00276468()
{
    return Unknown28;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276470__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276470(int value)
{
    Unknown28 = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276478__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276478(int value)
{
    Unknown24 = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276480__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276480(int value)
{
    Unknown20 = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276488__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_00276488()
{
    return Unknown1C;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276490__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276490(int value)
{
    Unknown1C = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_00276498__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276498(int value)
{
    Unknown18 = value;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002764A0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DState* cFE3DState::func_002764A0()
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstate", func_002764A8__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002764A8()
{
    Unknown10 = 2;
}
#endif
