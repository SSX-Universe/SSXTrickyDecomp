// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dstatemcoverlay.h"
#include "main/gamedata.h"
#include "bx/appman.h"
#include "ui/overlayman_callees.h"
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __17cFEStateMCOverlayii);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_0028F380);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_0028F3E0);

void func_00290DD8()
{
}

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00290DE0);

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

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00290FD8);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_001D3AD8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_001D3AD8()
{
    if (!mFileType) {
        D_0032B390.func_00166800();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291198);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291240);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002912E8);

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

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002916C8);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002917B0);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291DA8__17cFEStateMCOverlayiii);
#ifdef SKIP_ASM
void cFEStateMCOverlay::func_00291DA8(int id, int arg, int flags)
{
    func_00291E00(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id), arg, flags);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00291E00__17cFEStateMCOverlayPCUsii);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002923B8);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292428);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002924D0);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292638);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002927A8);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002927D8);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292810);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002928C0);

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

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292C70);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292D18);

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

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00292E70);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_002930A8);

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
