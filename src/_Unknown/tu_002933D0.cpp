#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_title.h"
#endif
#include "fe/fe3dstates_title.h"

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__15cFE3DStateTitle);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__15cFE3DStateTitle);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__15cFE3DStateTitleP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274EC0__15cFE3DStateTitleP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276420__15cFE3DStateTitle);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276418__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_00276418()
{
    Unknown34->unknownSlot4(0);
    if (*getUnknown3C(this)->Unknown140 == 0) {
        func_00262A68(&D_00337C58->Unknown734->Unknown70);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__15cFE3DStateTitlePCi);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_002759A0(const int* message)
{
    int value = 0;
    if (message) {
        value = *message == 1 ? 2 : 0;
    }
    Unknown24 = value;
    cFE3DState::func_002759A0(message);
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274F18__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::func_00274F18()
{
    Unknown54->unknownSlot39();
    Unknown58->unknownSlot39();
    Unknown3C->unknownSlot39();
    Unknown48->unknownSlot39();
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00296870);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00297178);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00297FA0);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00298368);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00275148__20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__20cFE3DStateDVDContentP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274EC0__20cFE3DStateDVDContentP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_00274EC0(cFE3DState* other)
{
    func_001F9D28(D_00337C58->Unknown728);
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_00299338);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002994C8);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002995A8);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00299688);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002758C0__20cFE3DStateDVDContentP11cFE3DWidgetT1);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__20cFE3DStateDVDContentPCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00275888__20cFE3DStateDVDContentPCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002763A0__20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002763A8__20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__20cFE3DStateModeSelect);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__20cFE3DStateModeSelect);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__20cFE3DStateModeSelectP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276428__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_00276428()
{
    func_00262BD0(&D_00337C58->Unknown734->Unknown70);
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276420__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_00276420()
{
    func_00262CD8(&D_00337C58->Unknown734->Unknown70);
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276418__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
// 81%, see doc/problematic_functions.md
void cFE3DStateModeSelect::func_00276418()
{
    int selection = *getUnknown3C(this)->Unknown140;
    if (selection == 2 || (selection == 1 && !D_00337C58->Unknown734->Unknown00Test())) {
        func_00262AD0(&D_00337C58->Unknown734->Unknown70);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_002758C0__20cFE3DStateModeSelectP11cFE3DWidgetT1);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029A7A8__20cFE3DStateModeSelectPCi);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::func_0029A7A8(const int* message)
{
    switch (*message) {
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

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__20cFE3DStateModeSelectPCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__20cFE3DStateNumPlayersP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276420__20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276418__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_00276418()
{
    func_00262AD0(&D_00337C58->Unknown734->Unknown70);
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_002758C0__20cFE3DStateNumPlayersP11cFE3DWidgetT1);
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

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__20cFE3DStateNumPlayersPCi);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::func_002759A0(const int* message)
{
    func_002749F0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029AD28__20cFE3DStateNumPlayersP9cListNode);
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

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__18cFE3DStateEventSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__18cFE3DStateEventSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__18cFE3DStateEventSelP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276428__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::func_00276428()
{
    int state = D_00337C58->Unknown734->Unknown70.Unknown80;
    if (state == 0 || state == 2) {
        func_00262C60(&D_00337C58->Unknown734->Unknown70);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276418__18cFE3DStateEventSel);
#ifdef SKIP_ASM
// 81%, see doc/problematic_functions.md
void cFE3DStateEventSel::func_00276418()
{
    int selection = *getUnknown3C(this)->Unknown140;
    if (selection == 4 || (selection == 1 && !D_00337C58->Unknown734->Unknown00Test())) {
        func_00262AD0(&D_00337C58->Unknown734->Unknown70);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_002758C0__18cFE3DStateEventSelP11cFE3DWidgetT1);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__18cFE3DStateEventSelPCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029B5D0__18cFE3DStateEventSelPCi);
#ifdef SKIP_ASM
void cFE3DStateEventSel::func_0029B5D0(const int* message)
{
    switch (*message) {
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

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__22cFE3DStateDifficultSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__22cFE3DStateDifficultSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__22cFE3DStateDifficultSelP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002758C0__22cFE3DStateDifficultSelP11cFE3DWidgetT1);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029B9F8__22cFE3DStateDifficultSelPCi);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::func_0029B9F8(const int* message)
{
    switch (*message) {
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

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__18cFE3DStateVenueSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029BAA0);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__18cFE3DStateVenueSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__18cFE3DStateVenueSelP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274EC0__18cFE3DStateVenueSelP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276428__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::func_00276428()
{
    if (D_00337C58->Unknown734->Unknown70.Unknown80 == 4) {
        func_00262C60(&D_00337C58->Unknown734->Unknown70);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274F18__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::func_00274F18()
{
    func_0029C010(getUnknown3C(this)->Unknown140);
    cFE3DState::func_00274F18();
}
#endif

INCLUDE_ASM("_Unknown/tu_002933D0", func_002758C0__18cFE3DStateVenueSelP11cFE3DWidgetT1);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029C010__18cFE3DStateVenueSelPi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__18cFE3DStateVenueSelPCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002764A0__18cFE3DStateUserName);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276460__18cFE3DStateUserName);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00274DF0__18cFE3DStateUserNameP10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00275888__18cFE3DStateUserNamePCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_002759A0__18cFE3DStateUserNamePCi);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029D688);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029D730);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029D738);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029D740);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029D758);

INCLUDE_ASM("_Unknown/tu_002933D0", func_0029D7A8);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_18cFE3DStateUserName);

INCLUDE_ASM("_Unknown/tu_002933D0", __18cFE3DStateUserName);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__18cFE3DStateUserName);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf18cFE3DStateUserName);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_18cFE3DStateVenueSel);

INCLUDE_ASM("_Unknown/tu_002933D0", __18cFE3DStateVenueSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__18cFE3DStateVenueSel);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf18cFE3DStateVenueSel);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_22cFE3DStateDifficultSel);

INCLUDE_ASM("_Unknown/tu_002933D0", __22cFE3DStateDifficultSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__22cFE3DStateDifficultSel);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf22cFE3DStateDifficultSel);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_18cFE3DStateEventSel);

INCLUDE_ASM("_Unknown/tu_002933D0", __18cFE3DStateEventSel);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__18cFE3DStateEventSel);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf18cFE3DStateEventSel);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", __20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf20cFE3DStateNumPlayers);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_20cFE3DStateModeSelect);

INCLUDE_ASM("_Unknown/tu_002933D0", __20cFE3DStateModeSelect);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__20cFE3DStateModeSelect);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf20cFE3DStateModeSelect);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", __20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", __tf20cFE3DStateDVDContent);

INCLUDE_ASM("_Unknown/tu_002933D0", _$_15cFE3DStateTitle);

INCLUDE_ASM("_Unknown/tu_002933D0", func_00276430__15cFE3DStateTitle);
