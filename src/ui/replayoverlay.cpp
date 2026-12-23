// Descriptive file name (the real one isn't known).
#include "common.h"

#ifdef SKIP_ASM
#include "ui/replayoverlay.h"
#include "ai/ai.h"
#include "replay/replay.h"
#include "render/ps2graphicsman.h"

void func_001785C0(int a, int b);
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EB6B8);

INCLUDE_ASM("ui/replayoverlay", func_001EB6D0);

INCLUDE_ASM("ui/replayoverlay", func_001EC548);

INCLUDE_ASM("ui/replayoverlay", func_001EC6E8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EC6E8()
{
    if (Unknown488 == 2) {
        Unknown350 = Unknown358;
    } else if (Unknown488 == 1) {
        Unknown350 = Unknown354;
    } else {
        Unknown350 = 480.0f;
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EC728);

INCLUDE_ASM("ui/replayoverlay", func_001EC7D8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EC7D8()
{
    if (!D_00337C58->Unknown730->Unknown40->Loaded) {
        func_001785C0(0, 0);
    }
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EC808);

INCLUDE_ASM("ui/replayoverlay", func_001ECEA0);

INCLUDE_ASM("ui/replayoverlay", func_001ED490);

INCLUDE_ASM("ui/replayoverlay", func_001EDED0__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EDED0(int value)
{
    Unknown480 = value;
    Unknown478 = 1.0f;
    Unknown47C = 60;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EDEF0);

INCLUDE_ASM("ui/replayoverlay", func_001EE660__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EE660()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 512.0f, 448.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EE6E8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001EE6E8()
{
    D_00337C58->Unknown724->PopViewport();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001EE720);

INCLUDE_ASM("ui/replayoverlay", func_001EEE00);

INCLUDE_ASM("ui/replayoverlay", func_001EF610);

INCLUDE_ASM("ui/replayoverlay", func_001EF750);

INCLUDE_ASM("ui/replayoverlay", func_001EF7F0);

INCLUDE_ASM("ui/replayoverlay", func_001EF918);

INCLUDE_ASM("ui/replayoverlay", func_001EF990__14cReplayOverlayi);

INCLUDE_ASM("ui/replayoverlay", func_001EFDB0__14cReplayOverlayi);

INCLUDE_ASM("ui/replayoverlay", func_001EFE38);

INCLUDE_ASM("ui/replayoverlay", func_001EFEF0);

INCLUDE_ASM("ui/replayoverlay", func_001F00C8);

INCLUDE_ASM("ui/replayoverlay", func_001F01E8);

INCLUDE_ASM("ui/replayoverlay", func_001F0308);

INCLUDE_ASM("ui/replayoverlay", func_001F0400);

INCLUDE_ASM("ui/replayoverlay", func_001D3AE0__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001D3AE0()
{
    D_00337C58->Unknown730->Unknown40->func_00194870();
}
#endif

INCLUDE_ASM("ui/replayoverlay", callbackWriteEnd__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::callbackWriteEnd()
{
    D_00337C58->Unknown730->Unknown40->func_001948C0();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001D3B00__14cReplayOverlay);
#ifdef SKIP_ASM
int cReplayOverlay::func_001D3B00()
{
    return func_001A8688(-1);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F04B8);

INCLUDE_ASM("ui/replayoverlay", func_001F0560__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001F0560(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F0578__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F0578()
{
    func_001A8648();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F0580__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F0580()
{
    func_001A8658();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F0588__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F0588()
{
    func_001A8668();
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F0590__14cReplayOverlayi);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F0590(int value)
{
    Unknown440 = value;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F0598__14cReplayOverlay);
#ifdef SKIP_ASM
cReplayOverlay* cReplayOverlay::func_001F0598()
{
    return this;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F05A0);

INCLUDE_ASM("ui/replayoverlay", __tf14cReplayOverlay);

INCLUDE_ASM("ui/replayoverlay", func_001F07D8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F07D8()
{
    Unknown498 = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F07E0__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F07E0()
{
    Unknown49C = 0;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F07E8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F07E8()
{
    Unknown498 = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", func_001F07F8__14cReplayOverlay);
#ifdef SKIP_ASM
void cReplayOverlay::func_001F07F8()
{
    Unknown49C = 1;
}
#endif

INCLUDE_ASM("ui/replayoverlay", __tf21cReplayControlOverlay);
