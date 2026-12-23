// Descriptive file name (the real one isn't known).
#include "common.h"
#include "string.h"
#ifdef SKIP_ASM
#include "fe/fe3dstatemcoverlay.h"
#include "main/gamedata.h"
#include "bx/appman.h"
#include "ui/overlayman_callees.h"
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __17cFEStateMCOverlayii);

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_17cFEStateMCOverlay);
#ifdef SKIP_ASM
cFEStateMCOverlay::~cFEStateMCOverlay()
{
    ManagerLoseState();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00276460__17cFEStateMCOverlay);

void func_00290DD8()
{
}

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3B00__17cFEStateMCOverlay);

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
// 92.4%, see doc/problematic_functions.md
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
        Unknown4A0 = reinterpret_cast<int>(block);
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
        ReadData(reinterpret_cast<char*>(Unknown4A0), remaining);
        Unknown4A0 += remaining;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadEnd__17cFEStateMCOverlay);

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

void func_002914A0()
{
}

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

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291DA8__17cFEStateMCOverlayiii);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00291DA8(int id, int arg, int flags)
{
    func_00291E00(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id), arg, flags);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291E00__17cFEStateMCOverlayPCUsii);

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
    Unknown2C7C->func_002B4CC0(reinterpret_cast<tFE3DFont*>(D_00337C58->Unknown60)->Unknown0C + 4.0f);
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

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292E70__17cFEStateMCOverlay);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002930A8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_002930A8()
{
    getWidget(this, 0x15)->unknownSlot4(0);
    getWidget(this, 0x16)->unknownSlot4(0);
}
#endif

void func_00293118()
{
}

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00274DF0__17cFEStateMCOverlayP10cFE3DState);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00274DF0(cFE3DState* other)
{
    cFE3DState::func_00274DF0(other);
    func_00274BE0();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00293168);

void func_00293210()
{
}

void func_00293218()
{
}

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
