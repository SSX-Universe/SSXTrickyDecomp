#ifdef SKIP_ASM
#pragma implementation "linebuilder.h"
#endif
#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#include "eekernel.h"
#include "realmem.h"
#include "render/ps2intc.h"
#include "render/linebuilder.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "bx/appman.h"
#include "string.h"
#include "eedmac.h"
#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"
#include <stdio.h>

// Clamps value to low..high.
static inline float bracket(float low, float value, float high)
{
    if (value < low) {
        return low;
    }
    if (high < value) {
        return high;
    }
    return value;
}

// The same for whole numbers.
static inline int bracketInt(int low, int value, int high)
{
    if (value < low) {
        return low;
    }
    if (high < value) {
        return high;
    }
    return value;
}

// Whether the block lies in the pool.
static inline int isInPool(const tMemPool* pool, const void* block)
{
    int offset = reinterpret_cast<int>(block) - pool->Start;
    return offset > 0 && offset < pool->Size;
}

INCLUDE_ASM("render/ps2graphicsman", _$_10cBezierMan);
#ifdef SKIP_ASM
cBezierMan::~cBezierMan()
{
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __tf10cBezierMan);

INCLUDE_ASM("render/ps2graphicsman", func_001DB970__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_001DB970(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001DB9B0__FPv);
#ifdef SKIP_ASM
// The same for arrays.
void func_001DB9B0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", construct__9cLightMan);
#ifdef SKIP_ASM
// The PS2 build always makes the PS2 light manager.
cLightMan* cLightMan::construct()
{
    return new ("PS2LightMan", 0) cPS2LightMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", construct__12cGraphicsMan);
#ifdef SKIP_ASM
// 23%, see doc/problematic_functions.md
// The PS2 build always makes the PS2 graphics manager.
cGraphicsMan* cGraphicsMan::construct()
{
    return new ("PS2GraphicsMan", 0) cPS2GraphicsMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", _$_12cGraphicsMan);
#ifdef SKIP_ASM
cGraphicsMan::~cGraphicsMan()
{
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Init__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 94%, see doc/problematic_functions.md
// Sets the renderer up: the DMA/VIF/VU/GS reset, the packet buffers, the render thread with its semaphores and the GS
// and DMA channel 1 interrupt handlers, the display modes, the texture, draw state and patch managers, then the default
// dither, clear colour, brightness, display format and mode.
void cPS2GraphicsMan::Init()
{
    char* mats = new ("blendedmats", 0) char[0x4010];
    BlendedMats = reinterpret_cast<t4Matrix*>((reinterpret_cast<int>(mats) + 0xF) & ~0xF);
    CurrentView = ViewStack;
    mViewStackIdx = 0;
    mViewportStackIdx = 0;
    ViewportStack[0].ZBias = 0.0f;
    mCurrentDrawState = DrawStateStack;
    mCurrentDrawState->func_001C71B0();
    mDrawStateDirty = 1;
    mDrawStateDirty2 = 1;
    mDrawStateDepth = 0;
    CurrentDisplayMode = -1;
    sceDevVif0Reset();
    func_002E62C8();
    func_002E6778();
    sceGsResetPath();
    sceDmaReset(1);
    NetMatrixValid = 0;

    char* vif = new ("VifBuff", 0) char[0x198F80 * 2 + 0x40];
    VifBuffMem = vif;
    CurrentVifBuf = 0;
    VifBuffBase = (reinterpret_cast<unsigned int>(vif) + 0x7F) & ~0x7F;
    VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase);
    VifPtr = reinterpret_cast<unsigned long*>(VifBuffBase);
    ActiveVifHead = reinterpret_cast<unsigned long*>(new ("Lens VifBuff", 0) char[0x8000]);
    SetLensFXCallBack(0, 0);

    *reinterpret_cast<volatile int*>(0x1000E010) = 0xA006;
    *reinterpret_cast<volatile int*>(0x10009000) = 0x81;
    *reinterpret_cast<volatile int*>(0x1000A000) = 0x81;
    *reinterpret_cast<volatile int*>(0x10003000) = 1;
    *reinterpret_cast<volatile int*>(0x10003C10) = 9;
    *reinterpret_cast<volatile int*>(0x10003C20) = 0;
    for (int i = 0; i < 10000; i++) {
    }
    reinterpret_cast<unsigned long*>(0x70000000)[0] = 0;
    reinterpret_cast<unsigned long*>(0x70000000)[1] = 0;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    *reinterpret_cast<volatile int*>(0x10009010) = 0x80000000;
    *reinterpret_cast<volatile int*>(0x10009020) = 1;
    *reinterpret_cast<volatile int*>(0x10009000) = 0x101;
    while (*reinterpret_cast<volatile int*>(0x10009000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x1000A000) & 0x100) {
    }
    while (*reinterpret_cast<volatile int*>(0x10003C00) & 0x1F000003) {
    }
    while ((*reinterpret_cast<volatile unsigned long*>(0x12001000) & 0xC000) != 0x4000) {
    }

    KickState = 0;
    VifBufState[0] = 0;
    VifBufState[1] = 0;
    ActiveVifBuf = -1;
    ReadyVifBuf = 1;
    MinFlipWait = 1;
    FlipWaitCount = 0;
    SemaParam sema;
    libc__unoptimized_memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x10;
    sema.initCount = 0;
    SemaId = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 1;
    FrameSemaId = CreateSema(&sema);
    ThreadParam thread;
    libc__unoptimized_memset(&thread, 0, sizeof(thread));
    thread.stackSize = 0x1000;
    thread.status = 0x10;
    thread.entry = RenderThreadEntry;
    thread.stack = ThreadStack;
    thread.gpReg = &_gp;
    thread.initPriority = 5;
    thread.currentPriority = 5;
    thread.attr = 0;
    thread.option = 0;
    ThreadId = CreateThread(&thread);
    DisableIntc(2);
    IntcHandlerId = AddIntcHandler2(2, GSInterruptHandler, 0, this);
    EnableIntc(2);
    DisableDmac(1);
    DmacHandlerId = AddDmacHandler_00306500(1, DMAInterruptHandler, 0, this);
    EnableDmac(1);
    StartThread(ThreadId, this);

    EnumerateDisplayModes();
    mTexMan = new ("TEX MAN", 0) cPS2TexMan;
    mTexMan->Init();
    mDrawStateMan = new ("REND MAN", 0) cPS2DrawStateMan;
    mDrawStateMan->func_001C4088();
    mBezierMan = new ("BEZ MAN", 0) cPS2BezierMan;
    mBezierMan->Init();
    D_0033D7B0.func_001C0920();
    func_001E9628();
    DitherEnable = 1;
    long dither[16] = {0, 4, 1, 5, 6, 2, 7, 3, 1, 5, 0, 4, 7, 3, 6, 2};
    SetDitherMatrix(dither);
    SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    FilterEnabled = 1;
    FilterBrightness = 1.0f;
    SetRGBScale(tRGB(1.0f, 1.0f, 1.0f));
    SetScreenBrightness(0.0f);
    SetTVDisplayFormat(GM_FULLSCREEN);
    Unknown640 = 1;
    SetDisplayMode(512, 448, 24, 24);
    mShinyBoarder = 0;
    func_001DEA88();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Purge__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 97%, see doc/problematic_functions.md
void cPS2GraphicsMan::Purge()
{
    delete[] BlendedMats;
    DisableIntc(2); // the GS interrupt
    RemoveIntcHandler(2, IntcHandlerId);
    DisableDmac(1); // DMA channel 1 (VIF1)
    RemoveDmacHandler(0, DmacHandlerId);
    TerminateThread(ThreadId);
    DeleteThread(ThreadId);
    DeleteSema(SemaId);
    DeleteSema(FrameSemaId);
    mTexMan->Purge();
    delete mTexMan;
    mDrawStateMan->func_001C4158();
    delete mDrawStateMan;
    D_0033D7B0.func_001C0958();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDisplayMode__15cPS2GraphicsManiiii);
#ifdef SKIP_ASM
// 73%, see doc/problematic_functions.md
int cPS2GraphicsMan::GetDisplayMode(int width, int height, int colourBits, int zBits)
{
    tDisplayMode* displayMode = DisplayModes;
    for (int i = 0; i < NumDisplayModes; i++, displayMode++) {
        if (displayMode->FrameWidth != width || displayMode->FrameHeight != height) {
            continue;
        }
        int colourMatches = 0;
        switch (colourBits) {
        case 24:
            colourMatches = displayMode->FramePSM == 1;
            break;
        case 32:
            colourMatches = displayMode->FramePSM == 0;
            break;
        }
        int zMatches = 0;
        if (zBits == 24) {
            zMatches = displayMode->ZPSM == 0x31;
        }
        if (colourMatches == 0 || zMatches == 0) {
            continue;
        }
        return i;
    }
    return -1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDisplayMode__15cPS2GraphicsManiiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::SetDisplayMode(int width, int height, int colourBits, int zBits)
{
    int mode = GetDisplayMode(width, height, colourBits, zBits);
    if (mode >= 0) {
        return SetDisplayMode(mode);
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDisplayMode__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
bool cPS2GraphicsMan::SetDisplayMode(int mode)
{
    if (CurrentDisplayMode == mode) {
        return true;
    }
    tDisplayMode* displayMode = &DisplayModes[mode];
    ApplyDisplayMode(displayMode->FrameWidth, displayMode->FrameHeight, displayMode->FramePSM, displayMode->ZPSM, 0,
                     displayMode->Unknown90 != 0, 0);
    CurrentDisplayMode = mode;
    func_001E1090();
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportPerspective__15cPS2GraphicsManRfT1T1);
#ifdef SKIP_ASM
void cPS2GraphicsMan::GetViewportPerspective(float& fov, float& nearZ, float& farZ)
{
    tViewportEntry* viewport = &ViewportStack[mViewportStackIdx];
    fov = viewport->FOV;
    nearZ = viewport->NearZ;
    farZ = viewport->FarZ;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001DC3E0);

INCLUDE_ASM("render/ps2graphicsman", SetViewportZBias__15cPS2GraphicsManfRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", func_001DCE08);

INCLUDE_ASM("render/ps2graphicsman", SetTVDisplayFormat__15cPS2GraphicsMan15GMDisplayFormat);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTVDisplayFormat(GMDisplayFormat format)
{
    mTVDisplayFormat.mDisplayFormat = format;
    switch (format) {
    case GM_FULLSCREEN:
        mTVDisplayFormat.mfTVYOffset = 0.0f;
        mTVDisplayFormat.mfTVYScale = 1.0f;
        mTVDisplayFormat.mfXAspectAdjust = 1.0f;
        mTVDisplayFormat.mfYAspectAdjust = 1.0f;
        break;
    case GM_WIDESCREEN:
        mTVDisplayFormat.mfTVYOffset = 0.125f;
        mTVDisplayFormat.mfTVYScale = 0.75f;
        mTVDisplayFormat.mfXAspectAdjust = 0.75f;
        mTVDisplayFormat.mfYAspectAdjust = 0.75f;
        break;
    case GM_ANIMORPHIC:
        mTVDisplayFormat.mfXAspectAdjust = 0.75f;
        mTVDisplayFormat.mfTVYOffset = 0.0f;
        mTVDisplayFormat.mfTVYScale = 1.0f;
        mTVDisplayFormat.mfYAspectAdjust = 1.0f;
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawFrame__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 96%, see doc/problematic_functions.md
void cPS2GraphicsMan::DrawFrame()
{
    unsigned long* chain = VifPtr;
    mDrawStateMan->func_001C4FE0(VifPtr);
    WaitSema(FrameSemaId);
    ReadyVifBuf = CurrentVifBuf;
    ReadyVifChain = chain;
    VifBufState[ReadyVifBuf] = 2;
    SignalSema(FrameSemaId);
    SignalSema(SemaId);
    CurrentVifBuf = !CurrentVifBuf;
    VifPtr = VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase + CurrentVifBuf * 0x198F80);
    func_001E9628();
    mDrawStateMan->func_001C41A0();
    mTexMan->func_001C3348();
    D_0033D7B0.func_001C09C8();
    func_001DEC38(0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB);

INCLUDE_ASM("render/ps2graphicsman", DrawString3D__15cPS2GraphicsManR5cFontffPCcffffRC5tARGBf);

INCLUDE_ASM("render/ps2graphicsman", DrawString3D__15cPS2GraphicsManR5cFontffPCUsffffRC5tARGBf);

INCLUDE_ASM("render/ps2graphicsman", DrawMenuStrip__15cPS2GraphicsManiPC9tBxVertexi);

INCLUDE_ASM("render/ps2graphicsman", func_001DEA88__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001DEA88()
{
    ListHeads[0] = 0;
    ListHeads[1] = 0;
    ListHeads[2] = 0;
    ListCounts[0] = 0;
    ListCounts[1] = 0;
    ListCounts[2] = 0;
    int i = 0;
    do {
        Nodes[i].ListIndex = 3;
        Nodes[i].Object = 0;
        Nodes[i].Unknown10 = 0;
        func_001DEB40(&Nodes[i], 0);
        i++;
    } while (i < 64);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001DEB40__15cPS2GraphicsManP13tGraphicsNodei);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001DEB40(tGraphicsNode* node, int list)
{
    if (node->ListIndex != 3) {
        func_001DEBD0(node);
    }
    node->Prev = 0;
    node->ListIndex = list;
    node->Next = ListHeads[list];
    if (ListHeads[list] != 0) {
        ListHeads[list]->Prev = node;
    }
    ListHeads[list] = node;
    ListCounts[list]++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001DEBD0__15cPS2GraphicsManP13tGraphicsNode);
#ifdef SKIP_ASM
// 68%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001DEBD0(tGraphicsNode* node)
{
    if (node->Prev == 0) {
        ListHeads[node->ListIndex] = node->Next;
    } else {
        node->Prev->Next = node->Next;
    }
    if (node->Next != 0) {
        node->Next->Prev = node->Prev;
    }
    int list = node->ListIndex;
    node->ListIndex = 3;
    ListCounts[list]--;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001DEC38__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001DEC38(int force)
{
    if (ListCounts[2] == 0) {
        return;
    }
    tGraphicsNode* iter = ListHeads[2];
    if (iter == 0) {
        return;
    }
    do {
        tGraphicsNode* node = iter;
        iter = iter->Next;
        if (force || node->Unknown10 + 2 <= static_cast<unsigned int>(Unknown6C4)) {
            delete node->Object;
            node->Object = 0;
            node->Unknown10 = 0;
            func_001DEB40(node, 0);
        }
    } while (iter != 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CreateGridMesh__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
// With flag 0x20000000 a mesh that didn't set itself up is deleted and none is returned.
cGridMesh* cPS2GraphicsMan::CreateGridMesh(int width, int height, int flags)
{
    if (ListCounts[0] == 0) {
        return 0;
    }
    cPS2GridMesh* mesh = new ("cPS2GridMesh", flags) cPS2GridMesh(width, height, this, flags);
    if (flags & 0x20000000) {
        if (!mesh) {
            return 0;
        }
        if (!mesh->IsOk()) {
            delete mesh;
            return 0;
        }
    }
    tGraphicsNode* node = ListHeads[0];
    node->Object = mesh;
    mesh->Unknown54 = node;
    node->Unknown10 = 0;
    func_001DEB40(node, 1);
    return mesh;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DeleteGridMesh__15cPS2GraphicsManP9cGridMesh);
#ifdef SKIP_ASM
int cPS2GraphicsMan::DeleteGridMesh(cGridMesh* mesh)
{
    func_001DEB40(static_cast<cPS2GridMesh*>(mesh)->Unknown54, 2);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001DEE80);

INCLUDE_ASM("render/ps2graphicsman", func_001DF120);

INCLUDE_ASM("render/ps2graphicsman", func_001DF2D8);

INCLUDE_ASM("render/ps2graphicsman", func_001DF478);

INCLUDE_ASM("render/ps2graphicsman", func_001DFE30);

INCLUDE_ASM("render/ps2graphicsman", func_001DFF88);

INCLUDE_ASM("render/ps2graphicsman", EnumerateDisplayModes__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 77%, see doc/problematic_functions.md
// The display mode table (Tricky has one mode; SSX 3's has eight).
extern tDisplayMode modes[];

// Names each mode "WxHxBPP (size k)".
void cPS2GraphicsMan::EnumerateDisplayModes()
{
    NumDisplayModes = 1;
    DisplayModes = modes;
    tDisplayMode* mode = modes;
    int i = 0;
    do {
        int bpp = mode->FramePSM == 2 ? 16 : (mode->FramePSM == 1 ? 24 : 32);
        float size = (GetBufferBlocks(mode->FrameWidth, mode->FrameHeight, mode->FramePSM, mode->ZPSM) << 8) / 1024.0f;
        sprintf(mode->Name, "%dx%dx%d (%.2fk)", mode->FrameWidth, mode->FrameHeight, bpp, size);
        i++;
        mode++;
    } while (i < NumDisplayModes);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetBufferBlocks__15cPS2GraphicsManiiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetBufferBlocks(int width, int height, int psm, int zpsm)
{
    int pagesWide = (width + 63) >> 6;
    int pages;
    switch (psm) {
    case 0x00:
    case 0x01:
    case 0x30:
    case 0x31:
        pages = pagesWide * ((height + 31) >> 5);
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        pages = pagesWide * ((height + 63) >> 6);
        break;
    default:
        pages = 0;
        break;
    }
    int pagesZ;
    switch (zpsm) {
    case 0x30:
    case 0x31:
        pagesZ = pagesWide * ((height + 31) >> 5);
        break;
    case 0x32:
    case 0x3A:
        pagesZ = pagesWide * ((height + 63) >> 6);
        break;
    default:
        pagesZ = 0;
        break;
    }
    return (pages * 2 + pagesZ) << 5;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsZFormatCompatible__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// GS formats: 32-, 24- and 16S-bit colour go with a 32-, 24- or 16S-bit z buffer, 16-bit colour with a 16-bit one.
bool cPS2GraphicsMan::IsZFormatCompatible(int frameFormat, int zFormat)
{
    switch (frameFormat) {
    case 0x00:
    case 0x01:
    case 0x0A:
    case 0x30:
    case 0x31:
    case 0x3A:
        if (zFormat == 0x30 || zFormat == 0x31 || zFormat == 0x3A) {
            return true;
        }
        break;
    case 0x02:
    case 0x32:
        if (zFormat == 0x32) {
            return true;
        }
        break;
    }
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyDisplayMode__15cPS2GraphicsManUiUiUiUisss);
#ifdef SKIP_ASM
// 99.2%, see doc/problematic_functions.md
extern unsigned int D_003BBA6C; // the display's width and height
extern unsigned int D_003BBA70;

bool cPS2GraphicsMan::ApplyDisplayMode(unsigned int frameWidth, unsigned int frameHeight, unsigned int frameFormat,
                                       unsigned int zFormat, short resetMode, short interlace, short fieldMode)
{
    if (!IsZFormatCompatible(frameFormat, zFormat)) {
        return false;
    }
    mFramePSM = frameFormat;
    mZPSM = zFormat;
    Unknown6C4 = 0;
    FrameWidth = frameWidth;
    FrameHeight = frameHeight;
    D_003BBA70 = frameHeight;
    D_003BBA6C = frameWidth;
    Interlace = interlace;
    FieldMode = fieldMode;
    OutputMode = 2;
    DisplayMagV = 0;
    switch (frameWidth) {
    case 256:
        DisplayMagH = 9;
        break;
    case 320:
        DisplayMagH = 7;
        break;
    case 384:
        DisplayMagH = 6;
        break;
    case 512:
        DisplayMagH = 4;
        break;
    case 640:
        DisplayMagH = 3;
        break;
    }
    FrameBufferWidth = (FrameWidth + 0x3F) >> 6;
    switch (mFramePSM) {
    case 0x00: // PSMCT32
    case 0x01: // PSMCT24
    case 0x30: // PSMZ32
    case 0x31: // PSMZ24
        DitherEnable = 0;
        FrameBufferPages = FrameBufferWidth * ((FrameHeight + 0x1F) >> 5);
        break;
    case 0x02: // PSMCT16
    case 0x0A: // PSMCT16S
    case 0x32: // PSMZ16
    case 0x3A: // PSMZ16S
        DitherEnable = 1;
        FrameBufferPages = FrameBufferWidth * ((FrameHeight + 0x3F) >> 6);
        break;
    }
    switch (static_cast<unsigned int>(mZPSM)) {
    case 0x30:
    case 0x31:
        ZBufferPages = FrameBufferWidth * ((FrameHeight + 0x1F) >> 5);
        break;
    case 0x32:
    case 0x3A:
        ZBufferPages = FrameBufferWidth * ((FrameHeight + 0x3F) >> 6);
        break;
    }
    FrameBufferBase = 0;
    DisplayBufferBase = FrameBufferPages;
    ZBufferPage = FrameBufferPages * 2;
    // What is left of the GS memory goes to the textures
    Unknown1714 = (FrameBufferPages * 2 + ZBufferPages) << 5;
    Unknown1718 = 0x4000 - Unknown1714;
    Unknown171C = 0;
    if (mFramePSM == 1) {
        if (mZPSM == 0x31) {
            Unknown1720 = FrameBufferPages * 0x60;
        } else {
            Unknown1720 = FrameBufferPages * 0x40;
        }
    } else {
        Unknown1720 = 0;
    }
    FlushCache(0);
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // GS_CSR: clear the VSync interrupt flag
    while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
    }
    *reinterpret_cast<volatile unsigned long*>(0x12001000);
    sceGsResetGraph(resetMode, Interlace, OutputMode, FieldMode);
    PageFlip(false);
    mDrawStateMan->func_001C4638(mZPSM, ZBufferPage);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDitherMatrix__15cPS2GraphicsManPCl);
#ifdef SKIP_ASM
// Sets each dither matrix entry from fields, then clears each entry's reserved bit.
void cPS2GraphicsMan::SetDitherMatrix(const long* fields)
{
    DitherMatrix.DM00 = fields[0];
    DitherMatrix.DM01 = fields[1];
    DitherMatrix.DM02 = fields[2];
    DitherMatrix.DM03 = fields[3];
    DitherMatrix.DM10 = fields[4];
    DitherMatrix.DM11 = fields[5];
    DitherMatrix.DM12 = fields[6];
    DitherMatrix.DM13 = fields[7];
    DitherMatrix.DM20 = fields[8];
    DitherMatrix.DM21 = fields[9];
    DitherMatrix.DM22 = fields[10];
    DitherMatrix.DM23 = fields[11];
    DitherMatrix.DM30 = fields[12];
    DitherMatrix.DM31 = fields[13];
    DitherMatrix.DM32 = fields[14];
    DitherMatrix.DM33 = fields[15];
    DitherMatrix.DM00Reserved = 0;
    DitherMatrix.DM01Reserved = 0;
    DitherMatrix.DM02Reserved = 0;
    DitherMatrix.DM03Reserved = 0;
    DitherMatrix.DM10Reserved = 0;
    DitherMatrix.DM11Reserved = 0;
    DitherMatrix.DM12Reserved = 0;
    DitherMatrix.DM13Reserved = 0;
    DitherMatrix.DM20Reserved = 0;
    DitherMatrix.DM21Reserved = 0;
    DitherMatrix.DM22Reserved = 0;
    DitherMatrix.DM23Reserved = 0;
    DitherMatrix.DM30Reserved = 0;
    DitherMatrix.DM31Reserved = 0;
    DitherMatrix.DM32Reserved = 0;
    DitherMatrix.DM33Reserved = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetRGBScale__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
// 96%, see doc/problematic_functions.md
void cPS2GraphicsMan::SetRGBScale(const tRGB& colour)
{
    RGBScale[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    RGBScale[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    RGBScale[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetRGBScale__15cPS2GraphicsMan);
#ifdef SKIP_ASM
tRGB cPS2GraphicsMan::GetRGBScale()
{
    float colour[3];
    colour[0] = RGBScale[0] * (1.0f / 128.0f);
    colour[1] = RGBScale[1] * (1.0f / 128.0f);
    colour[2] = RGBScale[2] * (1.0f / 128.0f);
    return tRGB(colour[0], colour[1], colour[2]);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetScreenBrightness__15cPS2GraphicsManf);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetScreenBrightness(float brightness)
{
    float low = 0.0f;
    float high = 1.0f;
    float level;
    if (brightness < low) {
        level = low;
    } else if (high < brightness) {
        level = high;
    } else {
        level = brightness;
    }
    ScreenFade = static_cast<unsigned int>((1.0f - level) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetScreenBrightness__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetScreenBrightness()
{
    return 1.0f - static_cast<float>(ScreenFade) * (1.0f / 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E1088__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E1088(int value)
{
    mTexMan->func_001C3480(value);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E1090__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E1090()
{
    mTexMan->func_001C1F50(Unknown1714, Unknown1718, Unknown171C, Unknown1720);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E10B0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E10B0()
{
    mTexMan->func_001C3560();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPC5SHAPEPCc14eGMTexLockType);
#ifdef SKIP_ASM
// Makes a texture from a shape: 4 bit shapes take their palette from the image that follows them.
int cPS2GraphicsMan::AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType)
{
    int texelFormat = 0;
    int clutFormat = 0;
    const char* clut = 0;
    switch (static_cast<unsigned int>(*reinterpret_cast<const unsigned char*>(shape))) {
    case 2: {
        texelFormat = 4;
        const char* palette = (shape->Unknown00 & 0xFFFFFF00) ? reinterpret_cast<const char*>(shape) + (shape->Unknown00 >> 8) : 0;
        clut = palette + 0x10;
        clutFormat = 1;
        break;
    }
    case 3:
        texelFormat = 2;
        break;
    case 5:
        texelFormat = 0;
        break;
    }
    return AddTexture(reinterpret_cast<const char*>(shape) + 0x10, name, shape->width, shape->height,
                      shape->Unknown0C >> 28, texelFormat, clutFormat, clut, lockType);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPCcT1UiUiUiiiT114eGMTexLockType);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                                unsigned int mipLevels, int texelFormat, int clutFormat, const char* clut,
                                eGMTexLockType lockType)
{
    return mTexMan->AddTexture(data, width, height, mipLevels, texelFormat, name, clut, clutFormat, lockType);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetNewTextureData__15cPS2GraphicsManiPC5SHAPE);

INCLUDE_ASM("render/ps2graphicsman", SetNewTextureData__15cPS2GraphicsManiPCcT2);

INCLUDE_ASM("render/ps2graphicsman", LockFrameToTexture__15cPS2GraphicsManib);
#ifdef SKIP_ASM
// Points the GS at a texture so later drawing goes into it.
bool cPS2GraphicsMan::LockFrameToTexture(int textureId, bool flag)
{
    unsigned long* start = VifPtr;
    mTexMan->AddFrameTargetPacket(textureId, VifPtr);
    unsigned long* end = VifPtr;
    VifPtr += 2;
    AddDMAToWorld(start, end, false);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RestoreFrameLock__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Points the GS back at the frame buffer.
bool cPS2GraphicsMan::RestoreFrameLock()
{
    unsigned long* start = VifPtr;
    start[0] = 0x10000005;
    start[1] = 0;
    start[2] = 0x1300000000000000;
    start[3] = 0x5000000400000000;
    start[4] = 0x1000000000008003;
    start[5] = 0xE;
    // FRAME_1: FBP, FBW, PSM
    start[6] = static_cast<unsigned long>(FrameBufferPage) | (static_cast<unsigned long>(FrameBufferWidth) << 16) |
               (static_cast<unsigned long>(mFramePSM) << 24);
    start[7] = 0x4C;
    // SCISSOR_1: the scissor
    start[8] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16) |
               (static_cast<unsigned long>(Scissor.Y) << 32) | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    start[9] = 0x40;
    // XYOFFSET_1: the frame centred on the GS's 2048 origin
    start[10] = static_cast<unsigned long>((0x800 - (FrameWidth >> 1)) << 4) |
                (static_cast<unsigned long>((0x800 - (FrameHeight >> 1)) << 4) << 32);
    start[11] = 0x18;
    unsigned long* end = start + 12;
    VifPtr = end + 2;
    AddDMAToWorld(start, end, true);
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddLockedFrameTexture__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::AddLockedFrameTexture(int width, int height, int texelFormat)
{
    return mTexMan->AddLockedFrameTexture(width, height, texelFormat);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ShadowClearLockTexture__15cPS2GraphicsManiRC5tARGB);
#ifdef SKIP_ASM
// Fills a locked texture with a colour.
void cPS2GraphicsMan::ShadowClearLockTexture(int textureId, const tARGB& colour)
{
    unsigned long* start = VifPtr;
    SetTexture(textureId, 0);
    mTexMan->AddClearPacket(textureId, colour, VifPtr);
    unsigned long* end = VifPtr;
    VifPtr += 2;
    AddDMAToWorld(start, end, true);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureWidth__15cPS2GraphicsMani);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetTextureWidth(int textureId)
{
    return mTexMan->Textures[textureId].Width;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureHeight__15cPS2GraphicsMani);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetTextureHeight(int textureId)
{
    return mTexMan->Textures[textureId].Height;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E1730);

INCLUDE_ASM("render/ps2graphicsman", func_001E1B10__15cPS2GraphicsManRC8t4VectorT1);

INCLUDE_ASM("render/ps2graphicsman", ClipBoundBox__15cPS2GraphicsManRC8t4VectorT1RC8t4Matrix);

INCLUDE_ASM("render/ps2graphicsman", func_001E1E68);

INCLUDE_ASM("render/ps2graphicsman", func_001E1EC8);

INCLUDE_ASM("render/ps2graphicsman", func_001E1F28);

INCLUDE_ASM("render/ps2graphicsman", RenderModel__15cPS2GraphicsManPC15tInstanceRecordPC20tMaterialBlockRecordRC8t4MatrixPC8t4MatrixT4i);

INCLUDE_ASM("render/ps2graphicsman", func_001E2948);

INCLUDE_ASM("render/ps2graphicsman", func_001E2A60);

INCLUDE_ASM("render/ps2graphicsman", func_001E2E60);

INCLUDE_ASM("render/ps2graphicsman", func_001E3260);

INCLUDE_ASM("render/ps2graphicsman", func_001E3A98);

INCLUDE_ASM("render/ps2graphicsman", GSInterruptHandler__FiPvT1);

INCLUDE_ASM("render/ps2graphicsman", OnGSInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::OnGSInterrupt()
{
    FlipWaitCount++;
    if (KickState == 4 && FlipWaitCount >= MinFlipWait) {
        KickState = 5;
        FlipWaitCount = 0;
        iSignalSema(SemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DMAInterruptHandler__FiPvT1);

INCLUDE_ASM("render/ps2graphicsman", OnDMAInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::OnDMAInterrupt()
{
    if (KickState == 1) {
        KickState = 2;
        iSignalSema(SemaId);
    } else if (KickState == 3) {
        KickState = 4;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFrameReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 68%, see doc/problematic_functions.md
bool cPS2GraphicsMan::IsFrameReady()
{
    volatile int* state = VifBufState;
    state += CurrentVifBuf;
    if (*state == 0 || *state == 1) {
        if (*state == 0) {
            *state = 1;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E40F0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::func_001E40F0()
{
    if (KickState != 0) {
        return false;
    }
    func_001DEC38(1);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderThreadEntry__15cPS2GraphicsManPv);
#ifdef SKIP_ASM
// 17%, see doc/problematic_functions.md
void cPS2GraphicsMan::RenderThreadEntry(void* arg)
{
    static_cast<cPS2GraphicsMan*>(arg)->RunDmaKickThread();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RunDmaKickThread__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 94%, see doc/problematic_functions.md
void cPS2GraphicsMan::RunDmaKickThread()
{
    for (;;) {
        WaitSema(SemaId);
        WaitSema(FrameSemaId);
        if (KickState == 5) {
            VifBufState[ActiveVifBuf] = 0;
            KickState = 0;
            FlipDisplayBuffers(true, false);
        }
        if (KickState == 0 && VifBufState[ReadyVifBuf] == 2) {
            ActiveVifBuf = ReadyVifBuf;
            VifBufState[ActiveVifBuf] = 3;
            KickState = 1;
            FlushCache(0);
            *reinterpret_cast<volatile int*>(0x10009030) = reinterpret_cast<int>(ReadyVifChain); // D1_TADR
            *reinterpret_cast<volatile int*>(0x10009000) = 0x185;
        } else if (KickState == 2) {
            ActiveVifHead[0] = 0x70000000;
            ActiveVifHead[1] = 0;
            if (m_lensFxCallback) {
                m_lensFxCallback(m_lensFxCallbackArg);
            }
            KickState = 3;
            FlushCache(0);
            *reinterpret_cast<volatile int*>(0x10009030) = reinterpret_cast<int>(ActiveVifHead);
            *reinterpret_cast<volatile int*>(0x10009000) = 0x185;
        }
        SignalSema(FrameSemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FlipDisplayBuffers__15cPS2GraphicsManbb);

INCLUDE_ASM("render/ps2graphicsman", UploadImage__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::UploadImage(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5)
{
    FlushCache(0);
    UploadImageRows(unknown5, FrameBufferPage << 5, unknown3, unknown4, FrameWidth, mFramePSM, unknown1, unknown2);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImageRows__15cPS2GraphicsManiiiiiiii);

INCLUDE_ASM("render/ps2graphicsman", ClipLineSegment__15cPS2GraphicsManP9tBxVertexP8t4VectorPi);

INCLUDE_ASM("render/ps2graphicsman", __12cPS2GridMeshiiP15cPS2GraphicsMani);
#ifdef SKIP_ASM
// 87%, see doc/problematic_functions.md
// One block holds both packed vertex buffers and both strip arrays; mbOK says whether it was allocated.
cPS2GridMesh::cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags)
{
    m_pGfxMan = gfxMan;
    m_iWidth = width;
    m_iHeight = height;
    m_iNumStrip = height - 1;
    m_iStripLen = width * 2;
    int size = GetPacketSize(m_iNumStrip, m_iStripLen);
    char* mem = new ("GridMeshMem", flags) char[size * 2 + m_iNumStrip * 32];
    m_pMem = mem;
    if (mem == 0) {
        mbOK = false;
    } else {
        Packets[0] = mem;
        Packets[1] = mem + size;
        Strips[0] = reinterpret_cast<tGridStrip*>(mem + size + size);
        Strips[1] = Strips[0] + m_iNumStrip;
        mbOK = true;
        BuildPacket(m_iNumStrip, m_iStripLen, Strips[0], Packets[0]);
        BuildPacket(m_iNumStrip, m_iStripLen, Strips[1], Packets[1]);
        m_bUpdate = 0;
        m_ActiveHandle = -1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", _$_9cGridMesh);
#ifdef SKIP_ASM
cGridMesh::~cGridMesh()
{
}
#endif

INCLUDE_ASM("render/ps2graphicsman", _$_12cPS2GridMesh);
#ifdef SKIP_ASM
cPS2GridMesh::~cPS2GridMesh()
{
    delete[] m_pMem;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3Vector);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
// Packs each strip's two rows of vertices, interleaved, into the buffer not in use.
void cPS2GridMesh::Update(t3Vector* verts)
{
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        int width = m_iWidth;
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        int i = 0;
        if (i < m_iWidth) {
            do {
                PackVertex(pAStrip->Verts, k, verts[row]);
                PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
                k += 2;
                row++;
                nextRow++;
                i++;
            } while (i < m_iWidth);
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t2Vector);
#ifdef SKIP_ASM
// As Update(t3Vector*), for the UVs.
void cPS2GridMesh::Update(t2Vector* uvs)
{
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        int width = m_iWidth;
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        int i = 0;
        if (i < m_iWidth) {
            do {
                PackUv(pAStrip->Uvs, k, uvs[row]);
                PackUv(pAStrip->Uvs, k + 1, uvs[nextRow]);
                k += 2;
                row++;
                nextRow++;
                i++;
            } while (i < m_iWidth);
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3VectorT1);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
// Packs each strip's two rows of vertices and colours, interleaved, into the buffer not in use.
void cPS2GridMesh::Update(t3Vector* verts, t3Vector* colours)
{
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        int width = m_iWidth;
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        int i = 0;
        if (i < m_iWidth) {
            do {
                PackColour(pAStrip->Colours, k, colours[row]);
                PackVertex(pAStrip->Verts, k, verts[row]);
                PackColour(pAStrip->Colours, k + 1, colours[nextRow]);
                PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
                k += 2;
                row++;
                nextRow++;
                i++;
            } while (i < m_iWidth);
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3VectorT1P8t2Vector);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
// Packs each strip's two rows of vertices, colours and UVs, interleaved, into the buffer not in use, or into both the
// first time.
void cPS2GridMesh::Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs)
{
    bool both = false;
    if (m_ActiveHandle < 0) {
        both = true;
        m_ActiveHandle = 0;
    }
    int buffer = m_ActiveHandle == 0;
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * m_iWidth;
        int nextRow = row + m_iWidth;
        int k = 0;
        for (int i = 0; i < m_iWidth; i++) {
            PackUv(pAStrip->Uvs, k, uvs[row]);
            PackColour(pAStrip->Colours, k, colours[row]);
            PackVertex(pAStrip->Verts, k, verts[row]);
            PackUv(pAStrip->Uvs, k + 1, uvs[nextRow]);
            PackColour(pAStrip->Colours, k + 1, colours[nextRow]);
            PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
            k += 2;
            row++;
            nextRow++;
        }
    }
    if (both) {
        for (int strip = 0; strip < m_iNumStrip; strip++) {
            tGridStrip* pAStrip = &Strips[1][strip];
            int row = strip * m_iWidth;
            int nextRow = row + m_iWidth;
            int k = 0;
            for (int i = 0; i < m_iWidth; i++) {
                PackUv(pAStrip->Uvs, k, uvs[row]);
                PackColour(pAStrip->Colours, k, colours[row]);
                PackVertex(pAStrip->Verts, k, verts[row]);
                PackUv(pAStrip->Uvs, k + 1, uvs[nextRow]);
                PackColour(pAStrip->Colours, k + 1, colours[nextRow]);
                PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
                k += 2;
                row++;
                nextRow++;
            }
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Render__12cPS2GridMeshPC8t4MatrixPC20tMaterialBlockRecordP8t4Matrix);
#ifdef SKIP_ASM
void cPS2GridMesh::Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix)
{
    Render(instanceMatrix, materials->Materials[0]->Texture, textureMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Render__12cPS2GridMeshPC8t4MatrixiP8t4Matrix);

INCLUDE_ASM("render/ps2graphicsman", GetPacketSize__12cPS2GridMeshii);
#ifdef SKIP_ASM
// 95%, see doc/problematic_functions.md
// Splits the strips into chunks of at most 0xDD quadwords, then totals the DMA packet quadwords of one buffer.
int cPS2GridMesh::GetPacketSize(int numStrip, int stripLen)
{
    NumChunks = 0;
    Chunks[0].NumStrips = 0;
    Chunks[0].NumVertices = 0;
    do {
        if (NumChunks == 0) {
            Chunks[NumChunks].Size = 12;
        } else {
            Chunks[NumChunks].Size = 1;
        }
        Chunks[NumChunks].Size += Chunks[NumChunks].NumStrips;
        Chunks[NumChunks].Size += Chunks[NumChunks].NumVertices * 3;
        int size = Chunks[NumChunks].Size + (stripLen * 3 + 1);
        if (size < 0xDE) {
            Chunks[NumChunks].Size = size;
            numStrip--;
            Chunks[NumChunks].NumStrips++;
            Chunks[NumChunks].NumVertices += stripLen;
            if (numStrip == 0) {
                NumChunks++;
            }
        } else {
            NumChunks++;
            Chunks[NumChunks].NumStrips = 0;
            Chunks[NumChunks].NumVertices = 0;
        }
    } while (numStrip > 0);
    BufferQwc = 1;
    for (int i = 0; i < NumChunks; i++) {
        // Each array's size in quadwords, rounded up (bytes / 16 plus one for a remainder).
        int total = 4;
        total += ((Chunks[i].NumStrips * 2) & 15 ? 1 : 0) + (Chunks[i].NumStrips * 2) / 16;
        total += 3;
        total += ((Chunks[i].NumVertices * 4) & 15 ? 1 : 0) + (Chunks[i].NumVertices * 4) / 16;
        total += 3;
        total += ((Chunks[i].NumVertices * 6) & 15 ? 1 : 0) + (Chunks[i].NumVertices * 6) / 16;
        total += 1;
        total += ((Chunks[i].NumVertices * 6) & 15 ? 1 : 0) + (Chunks[i].NumVertices * 6) / 16;
        total += 1;
        BufferQwc += total;
    }
    BufferQwc += 2;
    return BufferQwc << 4;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", BuildPacket__12cPS2GridMeshiiP10tGridStripPc);

INCLUDE_ASM("render/ps2graphicsman", SetLensFXCallBack__15cPS2GraphicsManPFPv_vPv);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLensFXCallBack(void (*callback)(void* data), void* data)
{
    m_lensFxCallback = callback;
    m_lensFxCallbackArg = data;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E7AC0);

INCLUDE_ASM("render/ps2graphicsman", PackUv__12cPS2GridMeshPsiRC8t2Vector);
#ifdef SKIP_ASM
// 93%, see doc/problematic_functions.md
void cPS2GridMesh::PackUv(short* uvs, int index, const t2Vector& uv)
{
    uvs[index * 2 + 0] = static_cast<int>(uv.Vector.X * 4096.0f);
    uvs[index * 2 + 1] = static_cast<int>(uv.Vector.Y * 4096.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackColour__12cPS2GridMeshPsiRC8t3Vector);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
void cPS2GridMesh::PackColour(short* verts, int index, const t3Vector& pos)
{
    int i = index * 3;
    verts[i] = static_cast<int>(pos.Vector.X * 32767.0f);
    verts[i + 1] = static_cast<int>(pos.Vector.Y * 32767.0f);
    verts[i + 2] = static_cast<int>(pos.Vector.Z * 32767.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackVertex__12cPS2GridMeshPsiRC8t3Vector);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
void cPS2GridMesh::PackVertex(short* verts, int index, const t3Vector& pos)
{
    int i = index * 3;
    verts[i] = static_cast<int>(pos.Vector.X * 32767.0f);
    verts[i + 1] = static_cast<int>(pos.Vector.Y * 32767.0f);
    verts[i + 2] = static_cast<int>(pos.Vector.Z * 32767.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", BeginStrip__12cLineBuilderRC9tBxVertexRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", AddVertex__12cLineBuilderRC9tBxVertexRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", _$_12cLineBuilder);

INCLUDE_ASM("render/ps2graphicsman", __12cLineBuilderRPUl);

INCLUDE_ASM("render/ps2graphicsman", func_001E8210);

INCLUDE_ASM("render/ps2graphicsman", ComputeNetMatrix__15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", AddDMAToWorld__15cPS2GraphicsManPUlT1b);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AddDMAToWorld(unsigned long* start, unsigned long* end, bool flag)
{
    if (mDrawStateDirty != 0) {
        mDrawStateMan->func_001C4D68(mCurrentDrawState);
        mDrawStateDirty = 0;
    }
    if (mDrawStateDirty2 != 0) {
        mDrawStateMan->func_001C4D30(mCurrentDrawState->Unknown08, mCurrentDrawState->Unknown0A);
        mDrawStateDirty2 = 0;
    }
    mDrawStateMan->func_001C4F28(start, end, flag);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E88C8__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E88C8()
{
    if (mDrawStateDirty != 0) {
        mDrawStateMan->func_001C4D68(mCurrentDrawState);
        mDrawStateDirty = 0;
    }
    if (mDrawStateDirty2 != 0) {
        mDrawStateMan->func_001C4D30(mCurrentDrawState->Unknown08, mCurrentDrawState->Unknown0A);
        mDrawStateDirty2 = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTVDisplayFormat__15cPS2GraphicsManRC16tTVDisplayFormat);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTVDisplayFormat(const tTVDisplayFormat& format)
{
    mTVDisplayFormat = format;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportFOV__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetViewportFOV()
{
    return ViewportStack[mViewportStackIdx].FOV;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetViewportWindow__15cPS2GraphicsMan);
#ifdef SKIP_ASM
tViewportWindow cPS2GraphicsMan::GetViewportWindow()
{
    const tViewportEntry& entry = ViewportStack[mViewportStackIdx];
    return tViewportWindow(static_cast<int>(entry.WindowX), static_cast<int>(entry.WindowY),
                           static_cast<int>(entry.WindowW), static_cast<int>(entry.WindowH));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportWindow__15cPS2GraphicsManffff);
#ifdef SKIP_ASM
// 75%, see doc/problematic_functions.md
// Sets the top viewport's window, kept inside the TV's safe area, and its scissor.
void cPS2GraphicsMan::SetViewportWindow(float x, float y, float w, float h)
{
    switch (mTVDisplayFormat.mDisplayFormat) {
    case GM_FULLSCREEN:
    case GM_WIDESCREEN:
    case GM_ANIMORPHIC: {
        float top = mTVDisplayFormat.mfTVYOffset * GetScreenHeight();
        if (y < top) {
            y = top;
        }
        float bottom = mTVDisplayFormat.mfTVYScale * GetScreenHeight();
        if (bottom < h) {
            h = bottom;
        }
        break;
    }
    }
    ViewportStack[mViewportStackIdx].WindowX = x;
    ViewportStack[mViewportStackIdx].WindowY = y;
    ViewportStack[mViewportStackIdx].WindowW = w;
    ViewportStack[mViewportStackIdx].WindowH = h;
    Scissor.X = bracketInt(0, static_cast<int>(x), GetScreenWidth() - 1);
    Scissor.Y = bracketInt(0, static_cast<int>(y), GetScreenHeight() - 1);
    Scissor.W = bracketInt(0, static_cast<int>(w), GetScreenWidth() - Scissor.X);
    Scissor.H = bracketInt(0, static_cast<int>(h), GetScreenHeight() - Scissor.Y);
    mDrawStateMan->func_001C4C38(&Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PopViewport__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PopViewport()
{
    mViewportStackIdx--;
    tViewportEntry* entry = &ViewportStack[mViewportStackIdx];
    SetViewportWindow(entry->WindowX, entry->WindowY, entry->WindowW, entry->WindowH);
    if (entry->Orthographic) {
        SetViewportOrthographic(entry->Left, entry->Top, entry->Right, entry->Bottom, entry->NearZ, entry->FarZ);
    } else {
        SetViewportPerspective(entry->FOV, entry->NearZ, entry->FarZ);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PushViewport__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PushViewport()
{
    ViewportStack[mViewportStackIdx + 1] = ViewportStack[mViewportStackIdx];
    mViewportStackIdx++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetScreenHeight__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenHeight()
{
    return DisplayModes[CurrentDisplayMode].FrameHeight;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetScreenWidth__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned int cPS2GraphicsMan::GetScreenWidth()
{
    return DisplayModes[CurrentDisplayMode].FrameWidth;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDisplayMode__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayMode()
{
    return CurrentDisplayMode;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDisplayModeName__15cPS2GraphicsMani);
#ifdef SKIP_ASM
const char* cPS2GraphicsMan::GetDisplayModeName(int mode)
{
    return DisplayModes[mode].Name;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetNumDisplayModes__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetNumDisplayModes()
{
    return NumDisplayModes;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsOk__12cPS2GridMesh);
#ifdef SKIP_ASM
bool cPS2GridMesh::IsOk()
{
    return mbOK;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __tf12cPS2GridMesh);

INCLUDE_ASM("render/ps2graphicsman", SetScreenClearColour__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetScreenClearColour(const tRGB& colour)
{
    ScreenClearColour = static_cast<unsigned int>(colour.R * 255.0f) |
                        static_cast<unsigned int>(colour.G * 255.0f) << 8 |
                        static_cast<unsigned int>(colour.B * 255.0f) << 16;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PageFlip__15cPS2GraphicsManb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PageFlip(bool flag)
{
    FlipDisplayBuffers(flag, true);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", WaitVSync__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Waits for the next vertical sync and returns the field being displayed (GS_CSR bit 13).
int cPS2GraphicsMan::WaitVSync()
{
    *reinterpret_cast<volatile unsigned long*>(0x12001000) = 8; // clear the VSync interrupt flag
    while (!(*reinterpret_cast<volatile unsigned long*>(0x12001000) & 8)) {
    }
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentField()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", projOutCode__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// 97%, see doc/problematic_functions.md
int cPS2GraphicsMan::projOutCode(const t4Vector& point)
{
    int code = 0;
    if (point.Vector.X < ScreenMin.Vector.X) {
        code = 2;
    }
    if (ScreenMax.Vector.X < point.Vector.X) {
        code |= 1;
    }
    if (point.Vector.Y < ScreenMin.Vector.Y) {
        code |= 8;
    }
    if (ScreenMax.Vector.Y < point.Vector.Y) {
        code |= 4;
    }
    if (point.Vector.W < 0.0f) {
        return code ^ 0x2F;
    }
    if (ScreenMin.Vector.Z < point.Vector.Z) {
        code |= 0x20;
    }
    if (point.Vector.Z < ScreenMax.Vector.Z) {
        code |= 0x10;
    }
    return code;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E8FD8__15cPS2GraphicsManPC8t4VectorPC8t4MatrixT2fi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E8FD8(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                                    int index)
{
    mBezierMan->func_001D9EB8(vector, first, second, value, index);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9008__15cPS2GraphicsManP12tPatchRecordPCUcPC14tPatchCacheRefb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9008(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag)
{
    mBezierMan->AddPatch(patch, lod, cache, flag);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9038__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9038()
{
    mBezierMan->DrawPatches(this);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9068__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9068()
{
    mBezierMan->ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetLightMats__15cPS2GraphicsManRC10tLightMats);
#ifdef SKIP_ASM
// 78%, see doc/problematic_functions.md
void cPS2GraphicsMan::SetLightMats(const tLightMats& mats)
{
    LightMatrix0 = mats.Matrix0;
    LightMatrix1 = mats.Matrix1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsRenderIdle__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderIdle()
{
    return func_001E40F0();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsRenderReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsRenderReady()
{
    return IsFrameReady();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", CalcSortZ__15cPS2GraphicsManRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", func_001E91A0__15cPS2GraphicsManUci);
#ifdef SKIP_ASM
// 77%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001E91A0(unsigned char value, int selector)
{
    tDrawState* state = mCurrentDrawState;
    if (selector == 0) {
        if (state->Unknown0C != value) {
            state->Unknown0C = value;
            mDrawStateDirty = 1;
        }
    } else if (state->Unknown0D != value) {
        state->Unknown0D = value;
        mDrawStateDirty = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E91E8__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// 20%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001E91E8(int mode)
{
    tDrawState* state = mCurrentDrawState;
    int a;
    int b = 3;
    switch (mode) {
    case 0:
        a = 3;
        b = 0;
        break;
    case 1:
        a = 6;
        break;
    case 2:
        a = 7;
        break;
    case 4:
        a = 9;
        break;
    case 5:
        a = 0xA;
        break;
    default:
        a = 1;
        break;
    }
    if (state->Unknown17 != a || state->Unknown15 != b) {
        state->Unknown17 = a;
        mDrawStateDirty = 1;
        state->Unknown15 = b;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9338__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// 52%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001E9338(int value, int selector)
{
    tDrawState* state = mCurrentDrawState;
    if (selector == 0) {
        if (state->Unknown14 != value) {
            state->Unknown14 = value;
            mDrawStateDirty = 1;
        }
        return;
    }
    if (state->Unknown16 != value) {
        state->Unknown16 = value;
        mDrawStateDirty = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTexture__15cPS2GraphicsManiUi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTexture(int textureId, unsigned int context)
{
    tDrawState* state = mCurrentDrawState;
    if (context == 0) {
        if (state->Unknown08 != textureId) {
            state->Unknown08 = textureId;
            mDrawStateDirty2 = 1;
        }
        return;
    }
    if (state->Unknown0A != textureId) {
        state->Unknown0A = textureId;
        mDrawStateDirty2 = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E93B8__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// 76%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001E93B8(int value, int value2)
{
    tDrawState* state = mCurrentDrawState;
    if (!(state->Unknown10 == value && state->Unknown00 == value2)) {
        state->Unknown00 = value2;
        mDrawStateDirty = 1;
        state->Unknown10 = value;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E93E8__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E93E8(int value, int value2)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Unknown0E != value || state->Unknown04 != value2) {
        state->Unknown04 = value2;
        mDrawStateDirty = 1;
        state->Unknown0E = value;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9418__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// 76%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001E9418(int value)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Unknown15 != value || state->Unknown17 != value) {
        state->Unknown17 = value;
        mDrawStateDirty = 1;
        state->Unknown15 = value;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9448__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned char cPS2GraphicsMan::func_001E9448()
{
    return mCurrentDrawState->Unknown0F;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9458__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9458(int value)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Unknown0F != value) {
        state->Unknown0F = value;
        mDrawStateDirty = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9478__15cPS2GraphicsManiif);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9478(int value, int value2, float f)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Unknown12 != value || state->Unknown13 != value2 || static_cast<float>(state->Unknown06) != f) {
        mDrawStateDirty = 1;
        state->Unknown12 = value;
        state->Unknown13 = value2;
        state->Unknown06 = static_cast<short>(f * 128.0f);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E94E8__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E94E8(int value)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Unknown11 != value) {
        state->Unknown11 = value;
        mDrawStateDirty = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9508__15cPS2GraphicsManRC18tDrawStateSettings);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9508(const tDrawStateSettings& settings)
{
    func_001E94E8(settings.Unknown00);
    func_001E9478(settings.Unknown04, settings.Unknown08, settings.Unknown0C);
    func_001E9458(settings.Unknown10);
    func_001E9418(settings.Unknown14);
    func_001E93E8(settings.Unknown18, settings.Unknown1C);
    SetTexture(settings.Unknown20, 0);
    SetTexture(settings.Unknown24, 1);
    func_001E9338(settings.Unknown28, 0);
    func_001E9338(settings.Unknown2C, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9628__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9628()
{
    mCurrentDrawState->func_001C71B0();
    mDrawStateDirty = 1;
    mDrawStateDirty2 = 1;
    func_001E88C8();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9670__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9670()
{
    mCurrentDrawState--;
    mDrawStateDepth--;
    mDrawStateDirty = 1;
    mDrawStateDirty2 = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9698__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Pushes a copy of the draw state (the implicit assignment keeps the destination's vtable pointer).
void cPS2GraphicsMan::func_001E9698()
{
    mCurrentDrawState[1] = mCurrentDrawState[0];
    mCurrentDrawState++;
    mDrawStateDepth++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RotateView__15cPS2GraphicsManfRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", TranslateView__15cPS2GraphicsManRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", IdentityView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::IdentityView()
{
    *CurrentView = t4Matrix::Identity;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AppendView__15cPS2GraphicsManRC8t4Matrix);

INCLUDE_ASM("render/ps2graphicsman", GetView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetView()
{
    return *CurrentView;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetView(const t4Matrix& view)
{
    *CurrentView = view;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetView__15cPS2GraphicsManfffRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", PopView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PopView()
{
    CurrentView--;
    mViewStackIdx--;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PushView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 60%, see doc/problematic_functions.md
void cPS2GraphicsMan::PushView()
{
    CurrentView[1] = CurrentView[0];
    CurrentView++;
    mViewStackIdx++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetShinyBoarder__15cPS2GraphicsManb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetShinyBoarder(bool shiny)
{
    mShinyBoarder = shiny;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GS_ID__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GS_ID()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 24) & 0xFF;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GS_Revision__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GS_Revision()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 16) & 0xFF;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9F48__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9F48(int value)
{
    Unknown640 = value;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9F50__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9F50(int value)
{
    Unknown644 = value;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9F58__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9F58(int value)
{
    Unknown648 = value;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetFilterBrightness__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetFilterBrightness()
{
    return FilterBrightness;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetFilterBrightness__15cPS2GraphicsManf);
#ifdef SKIP_ASM
// 85%, see doc/problematic_functions.md
void cPS2GraphicsMan::SetFilterBrightness(float brightness)
{
    float low = 0.0f;
    float high = 2.0f;
    if (brightness < low) {
        brightness = low;
    } else if (high < brightness) {
        brightness = high;
    }
    FilterBrightness = brightness;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DisableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DisableFilter()
{
    FilterEnabled = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EnableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::EnableFilter()
{
    FilterEnabled = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FC0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::func_001E9FC0()
{
    return mFramePSM;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FC8__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::func_001E9FC8()
{
    return FrameBufferWidth;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FD0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::func_001E9FD0()
{
    return Unknown6D4;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetMinFlipWait__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetMinFlipWait(int wait)
{
    MinFlipWait = wait;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FE0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void* cPS2GraphicsMan::func_001E9FE0()
{
    return mDrawStateMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTextureMan__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2TexMan* cPS2GraphicsMan::GetTextureMan()
{
    return mTexMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FF0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void* cPS2GraphicsMan::func_001E9FF0()
{
    return reinterpret_cast<void*>(Unknown6C4);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FF8__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned char cPS2GraphicsMan::func_001E9FF8()
{
    return mCurrentDrawState->Unknown0E;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001EA008__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned char cPS2GraphicsMan::func_001EA008()
{
    return mCurrentDrawState->Unknown15;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetTVDisplayFormat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
const tTVDisplayFormat& cPS2GraphicsMan::GetTVDisplayFormat()
{
    return mTVDisplayFormat;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportWindow__15cPS2GraphicsManRC15tViewportWindow);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetViewportWindow(const tViewportWindow& window)
{
    SetViewportWindow(static_cast<float>(window.X), static_cast<float>(window.Y), static_cast<float>(window.W),
                      static_cast<float>(window.H));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001EA068__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void* cPS2GraphicsMan::func_001EA068()
{
    return mBezierMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan___rtti_init);

INCLUDE_ASM("render/ps2graphicsman", __15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", _$_15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA138);

INCLUDE_ASM("render/ps2graphicsman", func_001EA198);

void func_001EA1D8()
{
}

void func_001EA1E0()
{
}

void func_001EA1E8()
{
}

void func_001EA1F0()
{
}

void func_001EA1F8()
{
}

void func_001EA200()
{
}

void func_001EA208()
{
}

INCLUDE_ASM("render/ps2graphicsman", func_001EA210__Fv);
#ifdef SKIP_ASM
int func_001EA210()
{
    return 0;
}
#endif

void func_001EA218()
{
}

void func_001EA220()
{
}

void func_001EA228()
{
}

void func_001EA230()
{
}

INCLUDE_ASM("render/ps2graphicsman", func_001EA238__Fv);
#ifdef SKIP_ASM
int func_001EA238()
{
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __tf12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", _$_12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", __tf9cGridMesh);

INCLUDE_ASM("render/ps2graphicsman", func_001EA2D8__Fv);
#ifdef SKIP_ASM
int func_001EA2D8()
{
    return 0;
}
#endif

void func_001EA2E0()
{
}

void func_001EA2E8()
{
}

void func_001EA2F0()
{
}

INCLUDE_ASM("render/ps2graphicsman", func_001EA2F8__Fv);
#ifdef SKIP_ASM
int func_001EA2F8()
{
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001EA300__Fv);
#ifdef SKIP_ASM
int func_001EA300()
{
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001EA308__Fv);
#ifdef SKIP_ASM
int func_001EA308()
{
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001EA310__Fv);
#ifdef SKIP_ASM
int func_001EA310()
{
    return 1;
}
#endif
