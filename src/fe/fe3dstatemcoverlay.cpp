// Descriptive file name (the real one isn't known).
#include "common.h"
#include "string.h"
#include <stdio.h>
#ifdef SKIP_ASM
#include "fe/fe3dstatemcoverlay.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "render/ps2graphicsman.h"
#include "main/gamedata.h"
#include "bx/appman.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __17cFEStateMCOverlayii);
#ifdef SKIP_ASM
cFEStateMCOverlay::cFEStateMCOverlay(int fileType, int save)
{
    Unknown484 = 0;
    Unknown480 = 0;
    Unknown488 = 0;
    Unknown4A0 = 0;
    Unknown2C78 = 0;
    Unknown2C7C = 0;
    Unknown494 = 0;
    Unknown498 = 0;
    Unknown49C = 0;
    ManagerGainState();
    func_00276498(0);
    if (save) {
        switch (fileType) {
        case 0:
            break;
        case 1:
            writeSetSize(sizeof(tAIUnknownOptions));
            Unknown490 = 0x1C4;
            break;
        }
        writeSetFileType(fileType);
    } else {
        switch (fileType) {
        case 1:
            readSetSize(sizeof(tAIUnknownOptions));
            Unknown490 = 0x177;
            break;
        case 0:
            readSetSize(0x80000);
            Unknown490 = 0x176;
            break;
        }
        readSetFileType(fileType);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_17cFEStateMCOverlay);
#ifdef SKIP_ASM
cFEStateMCOverlay::~cFEStateMCOverlay()
{
    ManagerLoseState();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00276460__17cFEStateMCOverlay);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
void cFEStateMCOverlay::func_00276460()
{
    char text[0x30];
    t4Vector position;
    int i;
    cFE3DWidget* widget;
    func_00273F18(450.0f, D_003AE51C);
    if (mSave == 1) {
        func_002720F8(0xDD5, 0x1F40, D_003AE51C);
    } else {
        if (mFileType == 0) {
            func_002720F8(0xDD7, 0x1F40, D_003AE51C);
        } else {
            func_002720F8(0xDD6, 0x1F40, D_003AE51C);
        }
        static_cast<cFE3DWidget*>(func_00271848(0x800))->unknownSlot4(0);
    }
    func_002718F0(0);

    cFE3DMenu* devices = new ("cFE3DMenu", 0x10) cFE3DMenu(this, 0, 1, 2, 0);
    devices->Unknown158 = mWrapItems;
    devices->ID = 0;
    static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(devices);
    int id = 1;
    for (i = 0; i < mpMemCard->GetMaxDevices(); i++) {
        widget = new ("cFE3DWBufferedSingleLineText", 0x10)
            cFE3DWBufferedSingleLineText(this, 0, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(widget)->func_002B1638(" ");
        widget->ID = id++;
        widget->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        widget->unknownSlot35(tVec4F(0.7f, 0.953f, 0.729f, 0.106f));
        devices->unknownSlot40(widget);
    }
    devices->Unknown170 = t4Vector(640.0f, 0.0f, 0.0f, 0.0f);
    devices->Unknown160 = 0;
    devices->func_002ACB70(0.0f, 140.0f, 0.0f, 1.0f);
    devices->Unknown154 = 4;
    devices->unknownSlot39();
    devices->Unknown70 = 1;
    devices->unknownSlot4(1);

    cFE3DMenu* files = new ("cFE3DMenu", 0x10) cFE3DMenu(this, 0, 1, mWrapItems, 0);
    files->Unknown158 = mWrapItems;
    files->ID = 11;
    static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(files);
    for (i = 0; i < 4; i++) {
        cFE3DWEntry* entry = new ("cFE3DWEntry", 0x10) cFE3DWEntry(this, 0, 6, 6);
        entry->Unknown11C = 4;
        entry->Unknown130 = 6;
        entry->Unknown120 = t4Vector(30.0f, 0.0f, 0.0f, 0.0f);
        widget = new ("cFE3DWBufferedSingleLineText", 0x10)
            cFE3DWBufferedSingleLineText(this, 0, D_00337C58->Unknown60);
        sprintf(text, "%d", i + 1);
        static_cast<cFE3DWSingleLineText*>(widget)->func_002B1638(text);
        widget->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->func_002B3300(widget);
        widget = new ("cFE3DWBufferedSingleLineText", 0x10)
            cFE3DWBufferedSingleLineText(this, 0, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(widget)->func_002B1638(" ");
        widget->ID = i + 12;
        widget->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->func_002B32A8(widget);
        files->unknownSlot40(entry);
        if (mFileType != 0) {
            break;
        }
    }
    files->Unknown170 = t4Vector(640.0f, 0.0f, 0.0f, 0.0f);
    files->Unknown160 = 0;
    files->func_002ACB70(185.0f, 190.0f, 0.0f, 1.0f);
    files->Unknown154 = 6;
    files->unknownSlot39();
    files->Unknown70 = 1;
    files->unknownSlot4(0);

    widget = new ("cFE3DWBufferedSingleLineText", 0x10)
        cFE3DWBufferedSingleLineText(this, 0, D_00337C58->Unknown5C);
    strcpy(text, "  ");
    static_cast<cFE3DWSingleLineText*>(widget)->func_002B1638(text);
    widget->ID = 21;
    static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(widget);
    widget = new ("cFE3DWText", 0x10)
        cFE3DWText(this, 0, D_00337C58->Unknown60);
    strcpy(text, "  ");
    func_002B0FB8(widget, text);
    widget->ID = 22;
    static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(widget);

    cFE3DDialog* dialog = new ("cFE3DDialog", 0x10) cFE3DDialog(this, 0);
    Unknown2C78 = dialog;
    func_002763F0(Unknown2C78);
    widget = new ("cFE3DWText", 0x10)
        cFE3DWText(this, Unknown2C78, D_00337C58->Unknown60);
    widget->ID = 16;
    widget->Unknown70 = 1;
    {
        t4Vector target(0.0f, 50.0f, 0.0f, 0.0f);
        t4Vector offset(target - widget->Unknown80);
        offset.Vector.W = 1.0f;
        widget->unknownSlot13(offset);
    }
    widget->unknownSlot38(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    func_002B0FB8(widget, "  ");
    Unknown2C78->func_002762E0(widget);
    Unknown2C78->Unknown70 = 6;
    Unknown2C78->unknownSlot4(0);
    static_cast<cFE3DDialog*>(Unknown2C78)->func_002686C0(225.0f);
    position = Unknown2C78->Unknown80;

    cFE3DIconText* icon = new ("cFE3DIconText", 0x10) cFE3DIconText(this, Unknown2C78, D_00337C58->Unknown60);
    icon->func_002ACB70(270.0f, position.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(icon->Unknown114)->func_002B1638("ic1");
    icon->ID = 19;
    icon->Unknown70 = 1;
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown2C78->func_002762E0(icon);
    icon = new ("cFE3DIconText", 0x10) cFE3DIconText(this, Unknown2C78, D_00337C58->Unknown60);
    icon->func_002ACB70(370.0f, position.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(icon->Unknown114)->func_002B1638("ic2");
    icon->ID = 20;
    icon->Unknown70 = 1;
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown2C78->func_002762E0(icon);

    Unknown2C7C = new ("cFE3DWText", 0x10)
        cFE3DWText(this, 0, D_00337C58->Unknown60);
    func_002B0FB8(Unknown2C7C, "Status message");
    Unknown2C7C->ID = 17;
    Unknown2C7C->unknownSlot4(0);
    Unknown2C7C->Unknown70 = 1;
    cFE3DWText* status = Unknown2C7C;
    if (mSave) {
        t4Vector target(20.0f, 255.0f, 0.0f, 0.0f);
        t4Vector offset(target - status->Unknown80);
        offset.Vector.W = 1.0f;
        status->unknownSlot13(offset);
    } else {
        t4Vector target(20.0f, 280.0f, 0.0f, 0.0f);
        t4Vector offset(target - status->Unknown80);
        offset.Vector.W = 1.0f;
        status->unknownSlot13(offset);
    }
    Unknown2C7C->unknownSlot38(t4Vector(600.0f, 50.0f, 0.0f, 0.0f));
    static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(Unknown2C7C);
    Unknown2C80 = new ("cFE3DWText", 0x10)
        cFE3DWText(this, 0, D_00337C58->Unknown60);
    Unknown2C80->ID = 18;
    Unknown2C80->unknownSlot4(0);
    Unknown2C80->Unknown70 = 1;
    cFE3DWText* prompt = Unknown2C80;
    {
        t4Vector target(0.0f, 325.0f, 0.0f, 0.0f);
        t4Vector offset(target - prompt->Unknown80);
        offset.Vector.W = 1.0f;
        prompt->unknownSlot13(offset);
    }
    Unknown2C80->unknownSlot38(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(Unknown2C80);
    func_002742E8();
    if (mAction != 1) {
        update();
    }
    Unknown494 = 0;
    func_002763E0()->func_002ACB70(0.0f, 0.0f, 0.0f, 1.0f);
    func_002763E0()->Unknown20 = 0;
    func_002763D0()->func_002ACB70(0.0f, 0.0f, 0.0f, 1.0f);
    func_002763D0()->Unknown20 = 0;
    t4Vector low;
    t4Vector high;
    func_002763C8()->unknownSlot36(&low, &high);
    func_002763C8()->func_002ACB70(0.0f, 480.0f - (high.Vector.Y - low.Vector.Y), 0.0f, 1.0f);
    func_002763C8()->Unknown20 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002717E8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002717E8()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3B00__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::func_001D3B00()
{
    tFE3DUnknown74* first = D_00337C58->Unknown734->Unknown74[0];
    tFE3DUnknown74* second = D_00337C58->Unknown734->Unknown74[1];
    if (mAction == 0) {
        switch (mState) {
        case 9:
            if (func_0026CDE8(&first->Unknown00) || func_0026CDE8(&second->Unknown00)) {
                return 0;
            }
            break;
        case 7:
        case 23:
        case 28:
            if (func_0026CE68(&first->Unknown00) || func_0026CE68(&second->Unknown00)) {
                return 0x40;
            }
            break;
        case 10:
            if (func_0026CE30(&first->Unknown00) || func_0026CE30(&second->Unknown00)) {
                if (func_0026CDF8(&first->Unknown00) || func_0026CDF8(&second->Unknown00)) {
                    return 0;
                }
                return 0x20;
            }
            if (func_0026CE08(first) || func_0026CE08(second)) {
                if (func_0026CDE8(&first->Unknown00) || func_0026CDE8(&second->Unknown00)) {
                    return 0;
                }
                return 0x800;
            }
            break;
        }
    }
    if (func_0026CE08(first) || func_0026CE08(second)) {
        return 0x800;
    }
    if (func_0026CE30(&first->Unknown00) || func_0026CE30(&second->Unknown00)) {
        return 0x20;
    }
    if (func_0026CE78(&first->Unknown00) || func_0026CE78(&second->Unknown00)) {
        return 0x20001;
    }
    if (func_0026CE88(&first->Unknown00) || func_0026CE88(&second->Unknown00)) {
        return 0x40002;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00290FC8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::func_00290FC8()
{
    return Unknown484;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D11B0__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D11B0()
{
    cMCOverlayManager::func_001D11B0();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00275148__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00275148()
{
    cFE3DState::func_00275148();
    cMCOverlayManager::update();
    if (Unknown2C80->Unknown14) {
        tVec4F colour = Unknown2C80->Unknown60;
        colour.X = mFlash;
        Unknown2C80->unknownSlot9(colour);
    }
    if (mAction == 0 && mState < 4 && mState >= 2) {
        if (!isUnknown10(2)) {
            getWidget(this, 0xB)->unknownSlot4(0);
            Unknown2C78->unknownSlot4(0);
            D_00348028 = 0;
        } else if (D_00348028 == 0) {
            getWidget(this, 0xB)->unknownSlot4(1);
            D_00348028 = 1;
            mFlash = 1.0f;
            mFlashStep = 0.01667f;
        }
    }
    if (isManagerDone()) {
        Unknown480 = 1;
    } else if (isManagerLoaded() && mFileType != 1) {
        Unknown484 = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3AD8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3AD8()
{
    if (!mFileType) {
        D_0032B390.func_00166800();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3AD0__17cFEStateMCOverlay);
#ifdef SKIP_ASM
// 89.5%, see doc/problematic_functions.md
void cFEStateMCOverlay::func_001D3AD0()
{
    switch (mFileType) {
    case 1:
        MEM_fill(&Unknown4A4, 0, sizeof(Unknown4A4));
        readFile(mFileCursor, reinterpret_cast<char*>(&Unknown4A4), sizeof(Unknown4A4));
        break;
    case 0: {
        void* block = D_0032B390.Unknown36FC;
        Unknown488 = 1;
        Unknown4A0 = static_cast<char*>(block);
        readFile(mFileCursor, static_cast<char*>(block), sizeof(tAIUnknownRoster));
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadUpdate__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
// 95.2%, see doc/problematic_functions.md
int cFEStateMCOverlay::callbackReadUpdate(int remaining)
{
    if (mFileType != 0) {
        return 0;
    }
    if (Unknown488) {
        tAIUnknownRoster* roster = reinterpret_cast<tAIUnknownRoster*>(Unknown4A0);
        Unknown488 = 0;
        int checksum = roster->Unknown334;
        roster->Unknown334 = 0;
        int sum = func_002CE04C(roster, sizeof(tAIUnknownRoster));
        Unknown4A0 += sizeof(tAIUnknownRoster);
        if (sum != checksum) {
            return 0;
        }
    }
    if (remaining > 0) {
        if (remaining > 0x4000) {
            remaining = 0x4000;
        }
        ReadData(Unknown4A0, remaining);
        Unknown4A0 += remaining;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadEnd__17cFEStateMCOverlay);
#ifdef SKIP_ASM
// 94.4%, see doc/problematic_functions.md
int cFEStateMCOverlay::callbackReadEnd()
{
    switch (mFileType) {
    case 1: {
        int checksum = Unknown4A4.Unknown27CC;
        Unknown4A4.Unknown27CC = 0;
        if (func_002CE04C(&Unknown4A4, sizeof(Unknown4A4)) != checksum) {
            return 0;
        }
        tAIUnknownTable* table = &D_0032B390;
        tAIUnknownOptions* options = &table->Options;
        MEM_copy(options, &Unknown4A4, sizeof(Unknown4A4));
        D_00337C58->Unknown734->UnknownA4->unknownSlot38(options->Unknown1668);
        table->func_00161A98();
        Unknown49C = 1;
        break;
    }
    case 0: {
        char* data = static_cast<char*>(D_0032B390.Unknown36FC);
        const tWriteCheckSum* checkSum = reinterpret_cast<const tWriteCheckSum*>(data + 0x80000 - sizeof(tWriteCheckSum));
        int size = checkSum->Size;
        if (size <= 0) {
            return 0;
        }
        int sum = 0xDEADBEEF;
        data += sizeof(tAIUnknownRoster);
        for (int i = 0; i < size; i++) {
            sum += *data++;
        }
        if (sum != checkSum->CheckSum) {
            return 0;
        }
        D_0032B390.Unknown325C = D_00337C58->Unknown734->Unknown05 - 1;
        D_0032B390.func_00166870();
        Unknown498 = 1;
        break;
    }
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadFailed__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackReadFailed()
{
    if (!mFileType) {
        D_0032B390.func_00166840();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3AF8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3AF8()
{
    switch (mFileType) {
    case 0:
        break;
    case 1:
        SettingsWriteStart();
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackWriteUpdate__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
int cFEStateMCOverlay::callbackWriteUpdate(int)
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3AE0__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3AE0()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackWriteEnd__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackWriteEnd()
{
    switch (mFileType) {
    case 0:
        break;
    case 1:
        D_0032B390.func_00161A98();
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3A70__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3A70(int device)
{
    unsigned short text[0x80];
    MEM_fill(text, 0, sizeof(text));
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, 0));
    func_002718F0(0x140);
    cFE3DWBufferedSingleLineText* entry = static_cast<cFE3DWBufferedSingleLineText*>(menu->List.getByIndex(device));
    cFE3DWidget* button = static_cast<cFE3DWidget*>(func_00271848(0x40));
    if (!mDevices[device].bPluggedIn || !mDevices[device].bValid) {
        entry->unknownSlot31(0);
        if (device == Unknown21C) {
            button->unknownSlot31(0);
        }
    } else {
        entry->unknownSlot31(1);
        if (device == Unknown21C) {
            button->unknownSlot31(1);
        }
    }
    GetDeviceDisplayString(device, text, 0x80);
    entry->func_002B15D0(text);
    menu->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightNextDevice__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightNextDevice()
{
    cMCOverlayManager::OnHighlightNextDevice();
    func_001D3A70(Unknown21C);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightPrevDevice__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightPrevDevice()
{
    cMCOverlayManager::OnHighlightPrevDevice();
    func_001D3A70(Unknown21C);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3A58__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3A58()
{
    cFE3DWidget* widget = getWidget(this, 0);
    widget->unknownSlot4(0);
    widget->unknownSlot29(0);
    widget = getWidget(this, 0xB);
    widget->unknownSlot31(1);
    widget->unknownSlot4(1);
    if (mSave) {
        func_002718F0(0xB00);
    } else {
        func_002718F0(0x500);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", SetState__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::SetState(int state)
{
    unsigned short title[0x30];
    unsigned short text[0x200];
    cFE3DWidget* widget;
    if (mAction == 1) {
        cMCOverlayManager::SetState(state);
        switch (mState) {
        case 2:
        case 3:
            GetMessage(text, 0x200);
            func_00292810(text);
            break;
        case 1:
            func_00274878();
            func_00274B48();
            break;
        }
        return;
    }
    func_002923B8();
    func_002928C0();
    func_002927A8();
    cMCOverlayManager::SetState(state);
    switch (mState) {
    case 2:
    case 3:
        func_00292E70();
        widget = getWidget(this, 0x16);
        widget->unknownSlot4(0);
        GetMessage(text, 0x200);
        func_00292810(text);
        break;
    case 6:
        widget = getWidget(this, 0x16);
        widget->unknownSlot4(0);
        func_00292D80();
        GetMessage(text, 0x200);
        func_00292810(text);
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 29:
    case 30:
    case 31:
    case 32:
        GetMessage(text, 0x200);
        func_00292810(text);
        func_00292638();
        func_00275468(0);
        break;
    case 11:
    case 24:
    case 25:
        GetMessage(text, 0x200);
        func_00292810(text);
        func_00292638();
        break;
    case 4:
    case 5:
    case 22:
        GetMessage(text, 0x200);
        func_00291E00(text, 0, 3);
        break;
    case 9:
        GetMessage(text, 0x200);
        func_00291E00(text, 0, 0xC0);
        break;
    case 21:
        GetMessage(text, 0x200);
        func_00291E00(text, 0, 4);
        break;
    case 19:
        func_00291DA8(0x1BF, 0, 4);
        break;
    case 33:
        if (mFileType) {
            func_00291DA8(0x173, 0, 0x10);
        }
        break;
    case 10:
        GetMessage(text, 0x200);
        func_00291E00(text, 0, 0x22);
        break;
    case 23:
        GetMessage(text, 0x200);
        func_00291E00(text, 0, 0xA);
        break;
    case 12:
    case 20:
    case 27:
    case 34:
        GetMessage(text, 0x200);
        func_00291E00(text, 0, 0x10);
        break;
    case 26:
        func_00291DA8(0x158, 0, 0x10);
        break;
    case 7:
    case 28: {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, 0xB));
        for (int i = 0; i < 4; i++) {
            cFE3DWidget* line = static_cast<cFE3DWEntry*>(menu->List.getByIndex(i))->Unknown114;
            if (mState == 28) {
                if (mpMemCard->IsFileSlotDisabled(i)) {
                    func_0017CC80(title, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15F));
                } else {
                    mpMemCard->GetTitleString(i, title);
                }
            } else {
                mpMemCard->GetTitleString(i, title);
            }
            static_cast<cFE3DWSingleLineText*>(line)->func_002B15D0(title);
            if (mFileType) {
                break;
            }
        }
        menu->unknownSlot39();
        func_00292968();
        menu->unknownSlot43(mFileCursor);
        func_00275468(menu);
        func_00292E70();
        break;
    }
    case 1:
        func_00274878();
        func_00274B48();
        if (Unknown498) {
            D_0032B390.func_00167060(D_00337C58->Unknown734->Unknown05 - 1);
            D_00337C58->Unknown734->Unknown06 = 1;
        } else if (Unknown49C) {
            cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
            tRGB scale = graphics->GetRGBScale();
            float brightness = D_0032B390.Options.Unknown16AC + 0.5f;
            // cPS2GraphicsMan::SetFilterBrightness, inlined in retail
            float low = 0.0f;
            float high = 2.0f;
            if (brightness < low) {
                brightness = low;
            } else if (high < brightness) {
                brightness = high;
            }
            graphics->FilterBrightness = brightness;
            graphics->SetRGBScale(tRGB(scale.R, scale.G, scale.B));
            D_00337C58->Unknown724->SetTVDisplayFormat(static_cast<GMDisplayFormat>(D_0032B390.Options.Unknown167C));
            D_00337C58->Unknown734->UnknownA8.func_00275A70();
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291DA8__17cFEStateMCOverlayiii);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00291DA8(int id, int arg, int flags)
{
    func_00291E00(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id), arg, flags);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291E00__17cFEStateMCOverlayPCUsii);
#ifdef SKIP_ASM
// 97.3%, see doc/problematic_functions.md
void cFEStateMCOverlay::func_00291E00(const unsigned short* text, int visible, int flags)
{
    t4Vector lineSize;
    t4Vector boxSize;
    t4Vector boxPosition;
    t4Vector firstSize;
    t4Vector secondSize;
    cFE3DWText* line = static_cast<cFE3DWText*>(Unknown2C78->List.getByIndex(0));
    line->func_002B0F18(text);
    line->func_002B4E60(0);
    line->func_002B4CC0(D_00337C58->Unknown60->MaxCharHeight + 4.0f);
    line->unknownSlot37(&lineSize);
    Unknown2C78->unknownSlot37(&boxSize);
    boxPosition = Unknown2C78->Unknown80;
    line->func_002ACB70(0.0f, boxPosition.Vector.Y + boxSize.Vector.Y * 0.5f - lineSize.Vector.Y * 0.5f, 0.0f, 1.0f);
    line->unknownSlot39();
    line->unknownSlot4(1);
    Unknown2C78->unknownSlot31(1);
    Unknown2C78->unknownSlot4(1);
    cFE3DWEntry* first = static_cast<cFE3DWEntry*>(Unknown2C78->List.getByID(0x13));
    first->unknownSlot4(0);
    cFE3DWEntry* second = static_cast<cFE3DWEntry*>(Unknown2C78->List.getByID(0x14));
    second->unknownSlot4(0);
    if (flags & 0x10) {
        first->func_002AE098(0x51, 0x155);
        first->unknownSlot4(1);
    }
    if (flags & 1) {
        first->func_002AE098(0x51, 0x1BA);
        first->unknownSlot4(1);
    }
    if (flags & 4) {
        first->func_002AE098(0x51, 0x155);
        first->unknownSlot4(1);
    }
    if (flags & 8) {
        first->func_002AE098(0x51, 0x157);
        first->unknownSlot4(1);
    }
    if (flags & 0x20) {
        first->func_002AE098(0x50, 0x162);
        first->unknownSlot4(1);
    }
    if (flags & 0x40) {
        first->func_002AE098(0x51, 0x1D6);
        first->unknownSlot4(1);
    }
    if (flags & 2) {
        if (!first->Unknown14) {
            first->func_002AE098(0x50, 0x154);
            first->unknownSlot4(1);
        } else {
            if (mState == 10) {
                second->func_002AE098(0x51, 0x154);
            } else {
                second->func_002AE098(0x50, 0x154);
            }
            second->unknownSlot4(1);
        }
    }
    if (flags & 0x80) {
        second->func_002AE098(0x50, 0x188);
        second->unknownSlot4(1);
    }
    first->unknownSlot37(&firstSize);
    if (second->Unknown14) {
        first->func_002ACB70(320.0f - (firstSize.Vector.X + 50.0f), boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
        first->func_002ACC40(1.0f, 1.0f, 1.0f, 1.0f);
        second->func_002ACC40(1.0f, 1.0f, 1.0f, 1.0f);
        second->unknownSlot37(&secondSize);
        second->func_002ACB70(370.0f, boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    } else {
        first->func_002ACC40(1.0f, 1.0f, 1.0f, 1.0f);
        first->func_002ACB70(320.0f - firstSize.Vector.X * 0.5f, boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    }
    func_002924D0(0);
    func_00292428(visible);
    func_00275468(Unknown2C78);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002923B8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002923B8()
{
    Unknown2C78->unknownSlot4(0);
    Unknown2C78->unknownSlot29(0);
    func_00292428(1);
    func_002924D0(1);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292428__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00292428(int visible)
{
    getWidget(this, 0xB)->unknownSlot4(visible);
    getWidget(this, 0x15)->unknownSlot4(visible);
    getWidget(this, 0x16)->unknownSlot4(visible);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002924D0__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002924D0(int visible)
{
    cFE3DWidget* widget;
    if (visible) {
        widget = static_cast<cFE3DWidget*>(func_00271848(0x100));
        widget->unknownSlot31(1);
        if (mSave) {
            widget = static_cast<cFE3DWidget*>(func_00271848(0x800));
            widget->unknownSlot31(1);
            widget = static_cast<cFE3DWidget*>(func_00271848(0x200));
            widget->unknownSlot31(1);
        } else {
            widget = static_cast<cFE3DWidget*>(func_00271848(0x400));
            widget->unknownSlot31(1);
        }
    } else {
        widget = static_cast<cFE3DWidget*>(func_00271848(0x100));
        widget->unknownSlot31(0);
        if (mSave) {
            widget = static_cast<cFE3DWidget*>(func_00271848(0x800));
            widget->unknownSlot31(0);
            widget = static_cast<cFE3DWidget*>(func_00271848(0x200));
            widget->unknownSlot31(0);
        } else {
            widget = static_cast<cFE3DWidget*>(func_00271848(0x400));
            widget->unknownSlot31(0);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292638__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00292638()
{
    if (mpMemCard->IsRemovable()) {
        func_002B0F68(Unknown2C80, 0x15E);
    } else {
        func_002B0F68(Unknown2C80, 0xDEB);
    }
    t4Vector textSize;
    Unknown2C7C->unknownSlot37(&textSize);
    float height = textSize.Vector.Y;
    t4Vector textPosition(Unknown2C7C->Unknown80);
    t4Vector position(Unknown2C80->Unknown80);
    t4Vector size;
    Unknown2C80->unknownSlot37(&size);
    Unknown2C80->func_002B4CC0(D_00337C58->Unknown60->MaxCharHeight + 4.0f);
    position.Vector.X = 320.0f - size.Vector.X * 0.5f;
    position.Vector.Y = textPosition.Vector.Y + height + 5.0f;
    cFE3DWText* prompt = Unknown2C80;
    t4Vector offset(position - prompt->Unknown80);
    offset.Vector.W = 1.0f;
    prompt->unknownSlot13(offset);
    Unknown2C80->unknownSlot4(1);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002927A8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002927A8()
{
    Unknown2C80->unknownSlot4(0);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002927D8__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002927D8(int id)
{
    func_00292810(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id));
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292810__17cFEStateMCOverlayPCUs);
#ifdef SKIP_ASM
// 88.4%, see doc/problematic_functions.md
void cFEStateMCOverlay::func_00292810(const unsigned short* text)
{
    Unknown2C7C->func_002B0F18(text);
    Unknown2C7C->func_002B4E60(0);
    Unknown2C7C->unknownSlot39();
    Unknown2C7C->unknownSlot4(1);
    Unknown2C7C->func_002B4CC0(D_00337C58->Unknown60->MaxCharHeight + 4.0f);
    if (mAction == 0) {
        func_002924D0(0);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002928C0__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002928C0()
{
    Unknown2C7C->unknownSlot4(0);
    if (mAction == 0) {
        func_002924D0(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightNextFile__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightNextFile()
{
    cMCOverlayManager::OnHighlightNextFile();
    func_00292968();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightPrevFile__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightPrevFile()
{
    cMCOverlayManager::OnHighlightPrevFile();
    func_00292968();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292968__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00292968()
{
    unsigned short title[0x28];
    cFE3DWidget* second = 0;
    cFE3DWidget* first;
    mpMemCard->GetTitleString(mFileCursor, title);
    if (mSave) {
        first = static_cast<cFE3DWidget*>(func_00271848(0x200));
        second = static_cast<cFE3DWidget*>(func_00271848(0x800));
        if (!mpMemCard->IsFormatted() || !mpMemCard->IsEncodingCorrect() || mpMemCard->IsDamaged()) {
            first->unknownSlot31(1);
            second->unknownSlot31(0);
            return;
        }
        if (!mpMemCard->IsAvailable()) {
            first->unknownSlot31(0);
            second->unknownSlot31(0);
            return;
        }
    } else {
        first = static_cast<cFE3DWidget*>(func_00271848(0x400));
        if (!mpMemCard->IsAvailable()) {
            first->unknownSlot31(0);
            return;
        }
    }
    if (memcmp(title, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15F),
               func_0017CC48(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15F)) * 2) == 0
        || !mpMemCard->HasFileName(mFileCursor)) {
        if (mSave) {
            first->unknownSlot31(1);
        } else {
            first->unknownSlot31(0);
        }
        if (second) {
            second->unknownSlot31(0);
        }
    } else if (memcmp(title, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x148),
                      func_0017CC48(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x148)) * 2) == 0) {
        first->unknownSlot31(0);
        if (second) {
            second->unknownSlot31(1);
        }
    } else {
        first->unknownSlot31(1);
        if (second) {
            second->unknownSlot31(1);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D0EC8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D0EC8()
{
    cMCOverlayManager::func_001D0EC8();
    func_002923B8();
    func_002928C0();
    func_002930A8();
    cFE3DWidget* widget = getWidget(this, 0);
    widget->unknownSlot4(1);
    func_00275468(widget);
    getWidget(this, 0xB)->unknownSlot4(0);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00275888__17cFEStateMCOverlayP11cFE3DWidget);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00275888(cFE3DWidget* widget)
{
    if (mState != 7 && mState != 0x1C) {
        cFE3DState::func_00275888(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", SetAction__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::SetAction(int action)
{
    cMCOverlayManager::SetAction(action);
    if (!mAction) {
        func_00292D80();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292D80__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00292D80()
{
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, 0xB));
    int i = 0;
    do {
        cFE3DWEntry* entry = static_cast<cFE3DWEntry*>(menu->List.getByIndex(i));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown114)
            ->func_002B15D0(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15F));
        if (mFileType == 1) {
            break;
        }
        i++;
    } while (i < 4);
    menu->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292E70__17cFEStateMCOverlay);
#ifdef SKIP_ASM
// 95.7%, see doc/problematic_functions.md
void cFEStateMCOverlay::func_00292E70()
{
    t4Vector size;
    t4Vector position;
    unsigned short text[0x80];
    cFE3DWidget* widget = getWidget(this, 0x15);
    mpMemCard->GetDeviceName(Unknown21C, text, 0x80);
    static_cast<cFE3DWSingleLineText*>(widget)->func_002B15D0(text);
    widget->unknownSlot37(&size);
    float height = size.Vector.Y;
    position.Vector.X = 320.0f - size.Vector.X * 0.5f;
    position.Vector.Y = Unknown38->Unknown80.Vector.Y + 60.0f;
    {
        t4Vector offset(position - widget->Unknown80);
        offset.Vector.W = 1.0f;
        widget->unknownSlot13(offset);
    }
    widget->unknownSlot4(1);
    widget = getWidget(this, 0x16);
    mpMemCard->GetStatus(text);
    static_cast<cFE3DWText*>(widget)->func_002B0F18(text);
    widget->unknownSlot37(&size);
    position.Vector.X = 320.0f - size.Vector.X * 0.5f;
    position.Vector.Y = Unknown38->Unknown80.Vector.Y + 60.0f + height + 7.0f;
    {
        t4Vector offset(position - widget->Unknown80);
        offset.Vector.W = 1.0f;
        widget->unknownSlot13(offset);
    }
    widget->unknownSlot4(1);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002930A8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002930A8()
{
    getWidget(this, 0x15)->unknownSlot4(0);
    getWidget(this, 0x16)->unknownSlot4(0);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002759A0__17cFEStateMCOverlayP11cFE3DWidget);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002759A0(cFE3DWidget* widget)
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00274DF0__17cFEStateMCOverlayP10cFE3DState);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00274DF0(cFE3DState* other)
{
    cFE3DState::func_00274DF0(other);
    func_00274BE0();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", _GLOBAL_$I$__17cFEStateMCOverlayii);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3A90__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3A90()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3A88__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3A88()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00293220__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::func_00293220()
{
    return Unknown480;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00276430__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::func_00276430()
{
    return 13;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __tf17cFEStateMCOverlay);

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot22__13cFE3DIconText);
#ifdef SKIP_ASM
int cFE3DIconText::unknownSlot22()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot41__13cFE3DIconText);
#ifdef SKIP_ASM
int cFE3DIconText::unknownSlot41()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot19__13cFE3DIconText);
#ifdef SKIP_ASM
int cFE3DIconText::unknownSlot19()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_13cFE3DIconText);
#ifdef SKIP_ASM
cFE3DIconText::~cFE3DIconText()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __tf13cFE3DIconText);

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot40__14cFE3DIconEntry);
#ifdef SKIP_ASM
int cFE3DIconEntry::unknownSlot40()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot19__14cFE3DIconEntry);
#ifdef SKIP_ASM
int cFE3DIconEntry::unknownSlot19()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_14cFE3DIconEntry);
#ifdef SKIP_ASM
cFE3DIconEntry::~cFE3DIconEntry()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __tf14cFE3DIconEntry);
