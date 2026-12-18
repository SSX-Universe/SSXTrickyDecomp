// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_title.h"
#endif
#include "fe/fe3dstates_title.h"
#include "fe/fe3dmenu.h"
#include "main/gamedata.h"
#include "realmem.h"

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__15cFE3DStateTitleP10cFE3DState);
#ifdef SKIP_ASM
// 92.4%, see doc/problematic_functions.md
void cFE3DStateTitle::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->UnknownF8 = 0;
    tFE3DUnknown74** record = D_00337C58->Unknown734->Unknown74;
    int n = 1;
    do {
        (*record)->Unknown38 = 1;
        n--;
        record++;
    } while (n >= 0);
    func_00262438(&D_00337C58->Unknown734->Unknown70);
    Unknown3C->unknownSlot4(1);
    Unknown54->unknownSlot4(1);
    Unknown58->unknownSlot4(1);
    cFE3DState::func_00274DF0(other);
    if (D_00337C58->Unknown734->func_00265AF8()) {
        static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(0);
        func_00274B48();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00274EC0__15cFE3DStateTitleP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_00274EC0(cFE3DState* other)
{
    cFE3DGroup* group = Unknown34;
    tFE3DUnknown74** record = D_00337C58->Unknown734->Unknown74;
    int n = 1;
    do {
        (*record)->Unknown38 = 0;
        n--;
        record++;
    } while (n >= 0);
    group->unknownSlot4(0);
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276420__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_00276420()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276418__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_00276418()
{
    Unknown34->unknownSlot4(0);
    if (getUnknown3C(this)->Unknown140->ID == 0) {
        D_00337C58->Unknown734->Unknown70.func_00262A68();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__15cFE3DStateTitleP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_002759A0(cFE3DWidget* widget)
{
    int value = 0;
    if (widget) {
        value = widget->ID == 1 ? 2 : 0;
    }
    Unknown24 = value;
    cFE3DState::func_002759A0(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00274F18__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_00274F18()
{
    Unknown54->unknownSlot39();
    Unknown58->unknownSlot39();
    Unknown3C->unknownSlot39();
    Unknown48->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", func_00296870);

INCLUDE_ASM("fe/fe3dstates_title", func_00297178);

INCLUDE_ASM("fe/fe3dstates_title", func_00297FA0);

INCLUDE_ASM("fe/fe3dstates_title", func_00298368);

INCLUDE_ASM("fe/fe3dstates_title", func_00275148__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__20cFE3DStateDVDContentP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_00274DF0(cFE3DState* other)
{
    if (other->func_00276430() != 0xC) {
        func_00262508(&D_00337C58->Unknown734->Unknown70);
        func_001F9CA0(D_00337C58->Unknown728, 2, 1);
    }
    cFE3DState::func_00274DF0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00274EC0__20cFE3DStateDVDContentP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_00274EC0(cFE3DState* other)
{
    func_001F9D28(D_00337C58->Unknown728);
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00299338);

INCLUDE_ASM("fe/fe3dstates_title", func_002994C8);

INCLUDE_ASM("fe/fe3dstates_title", func_002995A8);

INCLUDE_ASM("fe/fe3dstates_title", func_00299688__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_00299688()
{
    Unknown58->unknownSlot3(1);
    Unknown58->Unknown30 = 1;
    Unknown5C->unknownSlot3(1);
    Unknown5C->Unknown30 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002758C0__20cFE3DStateDVDContentP11cFE3DWidgetT1);

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__20cFE3DStateDVDContentP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_title", func_00275888__20cFE3DStateDVDContentP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_title", func_002763A0__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", func_002763A8__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__20cFE3DStateModeSelectP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_00274DF0(cFE3DState* other)
{
    func_002623D8(&D_00337C58->Unknown734->Unknown70);
    cFE3DState::func_00274DF0(other);
    if (D_00337C58->Unknown734->func_00265AF8()) {
        switch (D_0032DE8C) {
        case 1:
        case 6:
            static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(0);
            break;
        case 2:
        case 3:
        case 7:
            static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(1);
            break;
        case 4:
        case 5:
            static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(2);
            break;
        }
        func_00274B48();
    }
    cFE3DWidget* selected = static_cast<cFE3DMenu*>(Unknown3C)->Unknown140;
    func_002758C0(selected, selected);
    func_0029A7A8(selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276428__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_00276428()
{
    D_00337C58->Unknown734->Unknown70.func_00262BD0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276420__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_00276420()
{
    D_00337C58->Unknown734->Unknown70.func_00262CD8();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276418__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
// 81%, see doc/problematic_functions.md
void cFE3DStateModeSelect::func_00276418()
{
    int selection = getUnknown3C(this)->Unknown140->ID;
    if (selection == 2 || (selection == 1 && !D_00337C58->Unknown734->func_00265C28())) {
        D_00337C58->Unknown734->Unknown70.func_00262AD0();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002758C0__20cFE3DStateModeSelectP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3D* scene = D_00337C58->Unknown734;
    if (previous) {
        cFE3DCameraCombined* camera = scene->Unknown50;
        switch (next->ID) {
        case 2:
            scene->UnknownF0 = 2;
            camera->func_0026BE38(3);
            func_00262890(&scene->Unknown70);
            break;
        case 1:
            scene->UnknownF0 = 0;
            camera->func_0026BE38(5);
            func_00262840(&scene->Unknown70);
            break;
        case 0:
            scene->UnknownF0 = 1;
            camera->func_0026BE38(4);
            func_002627F0(&scene->Unknown70);
            break;
        }
    } else {
        func_00262840(&scene->Unknown70);
        scene->UnknownF0 = 0;
    }
    func_0029A7A8(next);
    cFE3DState::func_002758C0(previous, next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_0029A7A8__20cFE3DStateModeSelectP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_0029A7A8(cListNode* widget)
{
    switch (widget->ID) {
    case 2:
        func_002B0F68(Unknown4C, 0xCA2);
        break;
    case 1:
        func_002B0F68(Unknown4C, 0xCA1);
        break;
    case 0:
        func_002B0F68(Unknown4C, 0xCA3);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__20cFE3DStateModeSelectP11cFE3DWidget);
#ifdef SKIP_ASM
// 69.6%, see doc/problematic_functions.md
void cFE3DStateModeSelect::func_002759A0(cFE3DWidget* widget)
{
    int id = widget->ID;
    switch (id) {
    case 1:
        Unknown24 = D_00337C58->Unknown734->func_00265870() < 2 ? id : 0;
        Unknown28 = D_00337C58->Unknown734->func_00265870() < 2 ? id : 0;
        break;
    case 0:
        Unknown24 = 0;
        break;
    case 2:
        Unknown24 = 1;
        Unknown28 = 1;
        break;
    }
    cFE3DState::func_002759A0(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateNumPlayers::func_002764A0()
{
    int count = getUnknown3C(this)->Unknown140->ID + 1;
    D_00337C58->Unknown734->func_00263670(count);
    return D_00337C58->Unknown734->func_00265970(this);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__20cFE3DStateNumPlayersP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->Unknown50->func_0026BE38(2);
    cFE3DState::func_00274DF0(other);
    Unknown24 = 1;
    if (D_00337C58->Unknown734->func_00265AF8()) {
        if (D_0032B390.func_00164288() == 1) {
            static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(0);
        } else {
            static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(1);
        }
        cFE3DState::func_002758C0(static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Unknown3C)->List.getByIndex(0)),
                                  static_cast<cFE3DMenu*>(Unknown3C)->Unknown140);
        func_00274B48();
    }
    func_0029AD28(static_cast<cFE3DMenu*>(Unknown3C)->Unknown140);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276420__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_00276420()
{
    func_002623F0(&D_00337C58->Unknown734->Unknown70);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276418__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_00276418()
{
    D_00337C58->Unknown734->Unknown70.func_00262AD0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002758C0__20cFE3DStateNumPlayersP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous) {
        if (next->ID == 0) {
            func_002628E0(&D_00337C58->Unknown734->Unknown70);
        } else {
            func_00262920(&D_00337C58->Unknown734->Unknown70);
        }
    }
    func_0029AD28(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__20cFE3DStateNumPlayersP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_002759A0(cFE3DWidget* widget)
{
    func_002749F0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_0029AD28__20cFE3DStateNumPlayersP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_0029AD28(cListNode* widget)
{
    if (widget->ID == 0) {
        func_002B0F68(Unknown4C, 0xCA6);
    } else {
        func_002B0F68(Unknown4C, 0xCA7);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__18cFE3DStateEventSelP10cFE3DState);
#ifdef SKIP_ASM
// 85.9%, see doc/problematic_functions.md
void cFE3DStateEventSel::func_00274DF0(cFE3DState* other)
{
    int selection = getUnknown3C(this)->Unknown140->ID;
    if (selection == 4 || (selection == 1 && !D_00337C58->Unknown734->func_00265C28())) {
        D_00337C58->Unknown734->Unknown50->func_0026BE38(2);
    }
    if (other && other->func_00276430() == 1) {
        Unknown20 = 0;
    }
    func_00262388(&D_00337C58->Unknown734->Unknown70);
    cFE3DState::func_00274DF0(other);
    func_0029B5D0(getUnknown3C(this)->Unknown140);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276428__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::func_00276428()
{
    int state = D_00337C58->Unknown734->UnknownF0;
    if (state == 0 || state == 2) {
        D_00337C58->Unknown734->Unknown70.func_00262C60();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276418__18cFE3DStateEventSel);
#ifdef SKIP_ASM
// 81%, see doc/problematic_functions.md
void cFE3DStateEventSel::func_00276418()
{
    int selection = getUnknown3C(this)->Unknown140->ID;
    if (selection == 4 || (selection == 1 && !D_00337C58->Unknown734->func_00265C28())) {
        D_00337C58->Unknown734->Unknown70.func_00262AD0();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002758C0__18cFE3DStateEventSelP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateEventSel::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous) {
        switch (next->ID) {
        case 1:
            func_002620E0(&D_00337C58->Unknown734->Unknown70);
            break;
        case 2:
            func_00262060(&D_00337C58->Unknown734->Unknown70);
            break;
        case 3:
            func_002620A0(&D_00337C58->Unknown734->Unknown70);
            break;
        case 4:
            func_00262120(&D_00337C58->Unknown734->Unknown70);
            break;
        case 0:
            func_00262160(&D_00337C58->Unknown734->Unknown70);
            break;
        }
    }
    func_0029B5D0(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__18cFE3DStateEventSelP11cFE3DWidget);
#ifdef SKIP_ASM
// 76.8%, see doc/problematic_functions.md
void cFE3DStateEventSel::func_002759A0(cFE3DWidget* widget)
{
    int id = widget->ID;
    Unknown24 = 0;
    switch (id) {
    case 1:
        if (D_00337C58->Unknown734->func_00265C28()) {
            Unknown24 = id;
        }
        break;
    case 4:
        Unknown24 = 1;
        break;
    }
    cFE3DState::func_002759A0(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_0029B5D0__18cFE3DStateEventSelP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateEventSel::func_0029B5D0(cListNode* widget)
{
    switch (widget->ID) {
    case 0:
        func_002B0F68(Unknown4C, 0xCA4);
        break;
    case 1:
        func_002B0F68(Unknown4C, 0xCC7);
        break;
    case 2:
        func_002B0F68(Unknown4C, 0xCCB);
        break;
    case 3:
        func_002B0F68(Unknown4C, 0xCA5);
        break;
    case 4:
        func_002B0F68(Unknown4C, 0xCCC);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__22cFE3DStateDifficultSel);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateDifficultSel::func_002764A0()
{
    return new ("f3stdiffsel", 0) cFE3DStateVenueSel;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__22cFE3DStateDifficultSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::func_00274DF0(cFE3DState* other)
{
    func_00262338(&D_00337C58->Unknown734->Unknown70);
    cFE3DState::func_00274DF0(other);
    func_0029B9F8(getUnknown3C(this)->Unknown140);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002758C0__22cFE3DStateDifficultSelP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous) {
        int id = next->ID;
        switch (id) {
        case 0:
            D_00337C58->Unknown734->Unknown70.func_002631B0();
            D_0032DEA4 = 0;
            break;
        case 1:
            D_00337C58->Unknown734->Unknown70.func_002631F0();
            D_0032DEA4 = id;
            break;
        case 2:
            D_00337C58->Unknown734->Unknown70.func_00263230();
            D_0032DEA4 = id;
            break;
        }
    }
    func_0029B9F8(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_0029B9F8__22cFE3DStateDifficultSelP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::func_0029B9F8(cListNode* widget)
{
    switch (widget->ID) {
    case 0:
        func_002B0F68(Unknown4C, 0xCC8);
        break;
    case 1:
        func_002B0F68(Unknown4C, 0xCC9);
        break;
    case 2:
        func_002B0F68(Unknown4C, 0xCCA);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateVenueSel::func_002764A0()
{
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032DE88 = D_003A8AF0[getUnknown3C(this)->Unknown140->ID];
    scene->func_002657A8();
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_0029BAA0__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
// 89.6%, see doc/problematic_functions.md
void cFE3DStateVenueSel::func_0029BAA0()
{
    int i = 0;
    do {
        int unlocked = D_0032B390.func_00163BB8(D_0032B390.Roster.Unknown320, D_003A8AF0[i]);
        Unknown54[i]->unknownSlot31(unlocked);
        func_00269BE8(D_00337C58->Unknown734->UnknownFC[i], 2, unlocked ? 1.0f : 0.0f);
        i++;
    } while (i < 10);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__18cFE3DStateVenueSelP10cFE3DState);
#ifdef SKIP_ASM
// 86%, see doc/problematic_functions.md
void cFE3DStateVenueSel::func_00274DF0(cFE3DState* other)
{
    func_0029BAA0();
    D_00337C58->Unknown734->Unknown70.func_00262D80(1);
    if (other && other->func_00276430() == 6) {
        Unknown20 = 1;
    } else {
        Unknown20 = 0;
    }
    cFE3DState::func_00274DF0(other);
    func_0029C010(static_cast<cFE3DMenu*>(Unknown3C)->Unknown140);
    cFE3DWidget* selected = static_cast<cFE3DMenu*>(Unknown3C)->Unknown140;
    if (selected) {
        D_00337C58->Unknown734->Unknown70.func_00263000(selected->ID, selected->Unknown0A8);
    }
    func_002624B8(&D_00337C58->Unknown734->Unknown70);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00274EC0__18cFE3DStateVenueSelP10cFE3DState);
#ifdef SKIP_ASM
// 81.7%, see doc/problematic_functions.md
void cFE3DStateVenueSel::func_00274EC0(cFE3DState* other)
{
    D_00337C58->Unknown734->Unknown70.func_00262D80(0);
    int n = 9;
    do {
        D_00337C58->Unknown734->Unknown70.func_00263000(-1, 0);
        n--;
    } while (n >= 0);
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00276428__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::func_00276428()
{
    if (D_00337C58->Unknown734->UnknownF0 == 4) {
        D_00337C58->Unknown734->Unknown70.func_00262C60();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00274F18__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::func_00274F18()
{
    func_0029C010(getUnknown3C(this)->Unknown140);
    cFE3DState::func_00274F18();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002758C0__18cFE3DStateVenueSelP11cFE3DWidgetT1);
#ifdef SKIP_ASM
// 83.3%, see doc/problematic_functions.md
void cFE3DStateVenueSel::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous) {
        char from = previous->ID;
        char to = next->ID;
        int id = next->ID;
        cFE3DCameraCombined* camera = D_00337C58->Unknown734->Unknown50;
        if ((from < to && from == to - 1) || (to == 0 && from == 9)) {
            camera->func_0026C1A8(id);
        } else {
            camera->func_0026C090(id);
        }
    }
    D_00337C58->Unknown734->Unknown70.func_00263000(next->ID, next->Unknown0A8);
    func_0029C010(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_0029C010__18cFE3DStateVenueSelP9cListNode);

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__18cFE3DStateVenueSelP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_title", func_002764A0__18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", func_00276460__18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", func_00274DF0__18cFE3DStateUserNameP10cFE3DState);

INCLUDE_ASM("fe/fe3dstates_title", func_00275888__18cFE3DStateUserNameP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_title", func_002759A0__18cFE3DStateUserNameP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D688);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D730);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D738);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D740);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D758);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D7A8);

INCLUDE_ASM("fe/fe3dstates_title", _$_18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", __18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", __tf18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", _$_18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", __18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", __tf18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", _$_22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", __22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", __tf22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", _$_18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", __18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", __tf18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", _$_20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", __20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", __tf20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", _$_20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", __20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", __tf20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", _$_20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", __20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", __tf20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", _$_15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", func_00276430__15cFE3DStateTitle);
