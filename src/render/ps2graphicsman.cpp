#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "util/menu.h"
#include "render/ps2graphicsman.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "ai/boardermodel.h"
#endif
#include "eeasm.h"
#include "render/graphicsman.h"
#include "render/bxps2tex.h"
#include "render/ps2drawstateman.h"
#include "eekernel.h"
#include "realmem.h"
#include "eeregs.h"
#include "render/gsregs.h"
#include "refpack.h"
#include "render/ps2intc.h"
#include "render/font.h"
#include "math/eamath.h"
#include "math/vu0micro.h"
#include "render/dmautil.h"
#include "render/ps2bezierman.h"
#include "render/charmodel.h"
#include "object/counternode.h"
#include "math.h"
#include "string.h"
#include "memmove.h"
#include "eedmac.h"
#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"
#include <stdio.h>

// The VU1 programs' entry points, by their address in its memory.
extern char D_0[];   // the particles
extern char D_70[];  // the matrix upload
extern char D_130[]; // a grid mesh's first chunk
extern char D_1E0[]; // a grid mesh's other chunks
extern char D_4B0[]; // a rider's mesh with morph targets
extern char D_5E0[]; // the menu strip

// The bits of a float, as the GS registers take them.
static inline int floatBits(float value)
{
    union {
        float Float;
        int Int;
    } bits;
    bits.Float = value;
    return bits.Int;
}

// Descriptive name: what SetVu1Program does, inlined.
static inline void setShader(tDrawState* state, bool& dirty, int shader, unsigned long* packet)
{
    if (state->Shader != shader || state->ShaderPacket != packet) {
        dirty = true;
        state->Shader = shader;
        state->ShaderPacket = packet;
    }
}

// Descriptive name: copies count quadwords into the packet.
static inline void copyQuadwords(unsigned long*& packet, const unsigned long* source, int count)
{
    while (count--) {
        *packet++ = *source++;
        *packet++ = *source++;
    }
}

// Descriptive name: turns matrix by angle about axis.
static inline void rotateMatrix(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    float s;
    float c;
    fSinCos(angle, &s, &c);
    float t = 1.0f - c;
    float tx = t * axis.Vector.X;
    float ty = t * axis.Vector.Y;
    float tz = t * axis.Vector.Z;
    float sx = s * axis.Vector.X;
    float sy = s * axis.Vector.Y;
    float sz = s * axis.Vector.Z;
    rotation.Rows[0].Vector.X = tx * axis.Vector.X + c;
    rotation.Rows[1].Vector.X = tx * axis.Vector.Y + sz;
    rotation.Rows[2].Vector.X = tx * axis.Vector.Z - sy;
    rotation.Rows[3].Vector.X = 0.0f;
    rotation.Rows[0].Vector.Y = ty * axis.Vector.X - sz;
    rotation.Rows[1].Vector.Y = ty * axis.Vector.Y + c;
    rotation.Rows[2].Vector.Y = ty * axis.Vector.Z + sx;
    rotation.Rows[3].Vector.Y = 0.0f;
    rotation.Rows[0].Vector.Z = tz * axis.Vector.X + sy;
    rotation.Rows[1].Vector.Z = tz * axis.Vector.Y - sx;
    rotation.Rows[2].Vector.Z = tz * axis.Vector.Z + c;
    rotation.Rows[3].Vector.Z = 0.0f;
    rotation.Rows[0].Vector.W = 0.0f;
    rotation.Rows[1].Vector.W = 0.0f;
    rotation.Rows[2].Vector.W = 0.0f;
    rotation.Rows[3].Vector.W = 1.0f;
    matrix *= rotation;
}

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
// The PS2 build always makes the PS2 graphics manager.
cPS2GraphicsMan* cGraphicsMan::construct()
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
    mCurrentDrawState->setDefaults();
    mDrawStateDirty = true;
    mDrawStateDirty2 = 1;
    mDrawStateDepth = 0;
    CurrentDisplayMode = -1;
    sceDevVif0Reset();
    func_002E62C8();
    func_002E6778();
    sceGsResetPath();
    sceDmaReset(1);
    NetMatrixValid = 0;

    char* vif = new ("VifBuff", 0) char[VIF_BUFFER_SIZE * 2 + 0x40];
    VifBuffMem = vif;
    CurrentVifBuf = 0;
    VifBuffBase = (reinterpret_cast<unsigned int>(vif) + 0x7F) & ~0x7F;
    VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase);
    VifPtr = reinterpret_cast<unsigned long*>(VifBuffBase);
    ActiveVifHead = reinterpret_cast<unsigned long*>(new ("Lens VifBuff", 0) char[0x8000]);
    SetLensFXCallBack(0, 0);

    *D_STAT = 0xA006;
    *D1_CHCR = 0x81;
    *D2_CHCR = 0x81;
    *GIF_CTRL = 1;
    *VIF1_FBRST = 9;
    *VIF1_ERR = 0;
    for (int i = 0; i < 10000; i++) {
    }
    reinterpret_cast<unsigned long*>(0x70000000)[0] = 0;
    reinterpret_cast<unsigned long*>(0x70000000)[1] = 0;
    unsigned int scratchpad = 0x70000000;
    while (*D1_CHCR & DMA_BUSY) {
    }
    *D1_MADR = (scratchpad & 0x3FF0) | 0x80000000; // the scratchpad's address for the DMA controller
    *D1_QWC = 1;
    *D1_CHCR = 0x101;
    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
    }

    KickState = KICK_IDLE;
    VifBufState[0] = VIFBUF_FREE;
    VifBufState[1] = VIFBUF_FREE;
    ActiveVifBuf = -1;
    ReadyVifBuf = 1;
    MinFlipWait = 1;
    FlipWaitCount = 0;
    SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 16;
    sema.initCount = 0;
    SemaId = CreateSema(&sema);
    sema.maxCount = 1;
    sema.initCount = 1;
    FrameSemaId = CreateSema(&sema);
    ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = reinterpret_cast<void (*)(void*)>(RenderThreadEntry);
    thread.stack = ThreadStack;
    thread.stackSize = sizeof(ThreadStack);
    thread.initPriority = 5;
    thread.currentPriority = 5;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    ThreadId = CreateThread(&thread);
    DisableIntc(INTC_VBLANK_START);
    IntcHandlerId = AddIntcHandler2(INTC_VBLANK_START, GSInterruptHandler, 0, this);
    EnableIntc(INTC_VBLANK_START);
    DisableDmac(DMAC_VIF1);
    DmacHandlerId = AddDmacHandler_00306500(DMAC_VIF1, DMAInterruptHandler, 0, this);
    EnableDmac(DMAC_VIF1);
    StartThread(ThreadId, this);

    EnumerateDisplayModes();
    mTexMan = new ("TEX MAN", 0) cPS2TexMan;
    mTexMan->Init();
    mDrawStateMan = new ("REND MAN", 0) cPS2DrawStateMan;
    mDrawStateMan->Init();
    mBezierMan = new ("BEZ MAN", 0) cPS2BezierMan;
    mBezierMan->Init();
    gPS2IntC.init();
    SetDefaultDrawState();
    DitherEnable = 1;
    long dither[16] = {0, 4, 1, 5, 6, 2, 7, 3, 1, 5, 0, 4, 7, 3, 6, 2};
    SetDitherMatrix(dither);
    SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    FilterEnabled = true;
    FilterBrightness = 1.0f;
    SetRGBScale(tRGB(1.0f, 1.0f, 1.0f));
    SetLastPictureWeight(0.0f);
    SetTVDisplayFormat(GM_FULLSCREEN);
    ModelSort = MODELSORT_DEPTH;
    SetDisplayMode(512, 448, 24, 24);
    mShinyBoarder = 0;
    InitNodeLists();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Purge__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::Purge()
{
    delete[] BlendedMats;
    DisableIntc(INTC_VBLANK_START);
    RemoveIntcHandler(INTC_VBLANK_START, IntcHandlerId);
    DisableDmac(DMAC_VIF1);
    RemoveDmacHandler(0, DmacHandlerId);
    TerminateThread(ThreadId);
    DeleteThread(ThreadId);
    DeleteSema(SemaId);
    DeleteSema(FrameSemaId);
    mTexMan->Purge();
    delete mTexMan;
    mDrawStateMan->Purge();
    delete mDrawStateMan;
    gPS2IntC.purge();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDisplayMode__15cPS2GraphicsManiiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDisplayMode(int width, int height, int colourBits, int zBits)
{
    tDisplayMode* displayModes = DisplayModes;
    for (int i = 0; i < NumDisplayModes; i++) {
        if (displayModes[i].FrameWidth != width || displayModes[i].FrameHeight != height) {
            continue;
        }
        int colourMatches = 0;
        int zMatches = 0;
        switch (colourBits) {
        case 24:
            if (displayModes[i].FramePSM == SCE_GS_PSMCT24) {
                colourMatches = 1;
            }
            break;
        case 32:
            if (displayModes[i].FramePSM == SCE_GS_PSMCT32) {
                colourMatches = 1;
            }
            break;
        }
        if (zBits == 24 && displayModes[i].ZPSM == SCE_GS_PSMZ24) {
            zMatches = 1;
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
bool cPS2GraphicsMan::SetDisplayMode(int mode)
{
    if (CurrentDisplayMode == mode) {
        return true;
    }
    ApplyDisplayMode(DisplayModes[mode].FrameWidth, DisplayModes[mode].FrameHeight, DisplayModes[mode].FramePSM,
                     DisplayModes[mode].ZPSM, 0, DisplayModes[mode].Interlace != 0, 0);
    CurrentDisplayMode = mode;
    UploadTextures();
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

INCLUDE_ASM("render/ps2graphicsman", SetViewportPerspective__15cPS2GraphicsManfff);
#ifdef SKIP_ASM
// Descriptive name: the depth range of a z buffer format and the scale and offset that
// put clip space's z on it. SetViewportOrthographic asks twice, for the range and then for the other two.
static inline void ZBufferRange(int format, float& range, float& scale, float& centre)
{
    if (format == SCE_GS_PSMZ24) {
        range = 16777215.0f;
        scale = -8388486.0f;
        centre = 8388486.0f;
    } else {
        range = 65535.0f;
        scale = -32767.5f;
        centre = 32767.5f;
    }
}

// Sets a perspective projection for the top viewport: the matrices to clip space, guard band and GS coordinates, the
// scissor and the sort key's range. The near plane is kept away from the camera, further while the race is set up.
void cPS2GraphicsMan::SetViewportPerspective(float fov, float nearZ, float farZ)
{
    tViewportEntry* viewport = &ViewportStack[mViewportStackIdx];
    viewport->Projection = PROJECTION_PERSPECTIVE;
    cGame* game = cAppMan::TheAppMan->Game;
    if (game && game->AI->CurrentAIState == AIS_PreRace) {
        nearZ = nearZ < 100.0f ? 100.0f : nearZ;
    } else if (cAppMan::TheAppMan->FE3D) {
        nearZ = 10.0f;
    } else {
        nearZ = nearZ < 10.0f ? 10.0f : nearZ;
    }
    viewport->NearZ = nearZ;
    viewport->FarZ = farZ;
    viewport->FOV = fov;
    float x = ViewportStack[mViewportStackIdx].WindowX;
    float y = ViewportStack[mViewportStackIdx].WindowY;
    float w = ViewportStack[mViewportStackIdx].WindowW;
    float h = ViewportStack[mViewportStackIdx].WindowH;
    float aspect;
    float zScale;
    float zCentre;
    float zMax;
    ZBufferRange(mZPSM, zMax, zScale, zCentre);
    CurrentFarZ = farZ;
    CurrentFOV = fov;
    unsigned int screenHeight = GetScreenHeight();
    unsigned int screenWidth = GetScreenWidth();
    aspect = static_cast<float>(screenHeight) * 1.3333334f / static_cast<float>(screenWidth);
    float s;
    float c;
    fSinCos(fov, &s, &c);
    float sx = w * 0.5f / (s / c);
    float sy = sx * aspect;
    int format = mTVDisplayFormat.mDisplayFormat;
    if (format < 3) {
        if (format >= 0) {
            sx *= mTVDisplayFormat.mfXAspectAdjust;
            sy *= mTVDisplayFormat.mfYAspectAdjust;
        }
    }
    float offX = 32768.0f - static_cast<float>(GetScreenWidth() * 8);
    float offY = 32768.0f - static_cast<float>(GetScreenHeight() * 8);
    float zz = -zMax * nearZ / (farZ - nearZ);
    ScreenMatrix.Rows[0].x() = sx * 16.0f;
    ScreenMatrix.Rows[1].x() = 0.0f;
    ScreenMatrix.Rows[2].x() = (w * 0.5f + x) * 16.0f + offX;
    ScreenMatrix.Rows[3].x() = 0.0f;
    ScreenMatrix.Rows[0].y() = 0.0f;
    ScreenMatrix.Rows[1].y() = -sy * 16.0f;
    ScreenMatrix.Rows[2].y() = (h * 0.5f + y) * 16.0f + offY;
    ScreenMatrix.Rows[3].y() = 0.0f;
    ScreenMatrix.Rows[0].z() = 0.0f;
    ScreenMatrix.Rows[1].z() = 0.0f;
    ScreenMatrix.Rows[2].z() = zz;
    float zOffset = -farZ * zz + viewport->ZBias;
    ScreenMatrix.Rows[3].z() = zOffset;
    ScreenMatrix.Rows[0].w() = 0.0f;
    ScreenMatrix.Rows[1].w() = 0.0f;
    ScreenMatrix.Rows[2].w() = 1.0f;
    ScreenMatrix.Rows[3].w() = 0.0f;
    ScreenMin.x() = x * 16.0f + offX;
    ScreenMin.y() = y * 16.0f + offY;
    ScreenMin.z() = zz * nearZ + zOffset;
    ScreenMax.x() = (x + w) * 16.0f + offX;
    ScreenMax.y() = (y + h) * 16.0f + offY;
    ScreenMax.z() = zz * farZ + zOffset;
    ScreenMin.w() = 1.0f / nearZ;
    ScreenMax.w() = 1.0f / farZ;
    NetMatrixValid = 0;
    float aspect2 = aspect * (w / h);
    float px = 1.0f / tanf(fov);
    float py = 1.0f / tanf(fov) * aspect2;
    format = mTVDisplayFormat.mDisplayFormat;
    if (format < 3) {
        if (format >= 0) {
            px *= mTVDisplayFormat.mfXAspectAdjust;
            py *= mTVDisplayFormat.mfYAspectAdjust;
        }
    }
    float width = static_cast<float>(GetScreenWidth());
    float cx = -(width * 0.5f) + w * 0.5f + x;
    float height = static_cast<float>(GetScreenHeight());
    float cy = -(height * 0.5f) + h * 0.5f + y;
    float zA = (farZ + nearZ) / (farZ - nearZ);
    float zB = -(2.0f * farZ * nearZ) / (farZ - nearZ);
    ProjMatrix.Rows[0].x() = px;
    ProjMatrix.Rows[0].y() = 0.0f;
    ProjMatrix.Rows[0].z() = 0.0f;
    ProjMatrix.Rows[0].w() = 0.0f;
    ProjMatrix.Rows[1].x() = 0.0f;
    ProjMatrix.Rows[1].y() = py;
    ProjMatrix.Rows[1].z() = 0.0f;
    ProjMatrix.Rows[1].w() = 0.0f;
    ProjMatrix.Rows[2].x() = 0.0f;
    ProjMatrix.Rows[2].y() = 0.0f;
    ProjMatrix.Rows[2].z() = zA;
    ProjMatrix.Rows[2].w() = 1.0f;
    ProjMatrix.Rows[3].x() = 0.0f;
    ProjMatrix.Rows[3].y() = 0.0f;
    ProjMatrix.Rows[3].z() = zB;
    ProjMatrix.Rows[3].w() = 0.0f;
    ScreenScale.x() = w * 0.5f;
    ScreenScale.y() = -(h * 0.5f);
    ScreenScale.z() = zScale;
    ScreenScale.w() = 0.0f;
    ScreenOffset.x() = cx + 2047.5f;
    ScreenOffset.y() = cy + 2047.5f;
    ScreenOffset.z() = zCentre + viewport->ZBias;
    ScreenOffset.w() = 0.0f;
    float gw = 896.0356f - 2.0f * EA::Math::fAbs(cx);
    float gh = 1024.0325f - 2.0f * EA::Math::fAbs(cy);
    GuardBandProjMatrix.Rows[0].x() = w / gw * px;
    GuardBandProjMatrix.Rows[0].y() = 0.0f;
    GuardBandProjMatrix.Rows[0].z() = 0.0f;
    GuardBandProjMatrix.Rows[0].w() = 0.0f;
    GuardBandProjMatrix.Rows[1].x() = 0.0f;
    GuardBandProjMatrix.Rows[1].y() = h / gh * py;
    GuardBandProjMatrix.Rows[1].z() = 0.0f;
    GuardBandProjMatrix.Rows[1].w() = 0.0f;
    GuardBandProjMatrix.Rows[2].x() = 0.0f;
    GuardBandProjMatrix.Rows[2].y() = 0.0f;
    GuardBandProjMatrix.Rows[2].z() = zA;
    GuardBandProjMatrix.Rows[2].w() = 1.0f;
    GuardBandProjMatrix.Rows[3].x() = 0.0f;
    GuardBandProjMatrix.Rows[3].y() = 0.0f;
    GuardBandProjMatrix.Rows[3].z() = zB;
    GuardBandProjMatrix.Rows[3].w() = 0.0f;
    GuardBandScale.x() = gw * 0.5f;
    GuardBandScale.y() = -(gh * 0.5f);
    GuardBandScale.z() = zScale;
    GuardBandScale.w() = 0.0f;
    GuardBandOffset.x() = cx + 2047.5f;
    GuardBandOffset.y() = cy + 2047.5f;
    GuardBandOffset.z() = zCentre + viewport->ZBias;
    GuardBandOffset.w() = 0.0f;
    Scissor.X = bracket(0, EA::Math::floatToInt(x), GetScreenWidth() - 1);
    Scissor.Y = bracket(0, EA::Math::floatToInt(y), GetScreenHeight() - 1);
    Scissor.W = bracket(0, EA::Math::floatToInt(w), GetScreenWidth() - Scissor.X);
    Scissor.H = bracket(0, EA::Math::floatToInt(h), GetScreenHeight() - Scissor.Y);
    SortZRange = 40000.0f;
    SortZScale.x() = 1023.0f;
    SortZScale.y() = 0.0f;
    SortZScale.z() = 0.0f;
    SortZScale.w() = 1023.0f / 40000.0f;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportZBias__15cPS2GraphicsManfRC8t4Vector);
#ifdef SKIP_ASM
// Moves the depth range so that what is drawn at pos comes out bias nearer or further along the view's z axis.
void cPS2GraphicsMan::SetViewportZBias(float bias, const t4Vector& pos)
{
    tViewportEntry* viewport = &ViewportStack[mViewportStackIdx];
    ComputeNetMatrix();
    float zBias;
    if (bias != 0.0f) {
        t4Vector axis(CurrentView->Rows[0].Vector.Z, CurrentView->Rows[1].Vector.Z, CurrentView->Rows[2].Vector.Z, 0.0f);
        t4Vector nearPos = CurrentNetMatrix * pos;
        t4Vector farPos = CurrentNetMatrix * (pos + axis * bias);
        float nearZ = nearPos.Vector.Z / nearPos.Vector.W;
        float farZ = farPos.Vector.Z / farPos.Vector.W;
        if (nearZ >= -1.0f && nearZ <= 1.0f && farZ >= -1.0f && farZ <= 1.0f) {
            zBias = ScreenScale.Vector.Z * (farZ - nearZ);
        } else {
            zBias = 0.0f;
        }
    } else {
        zBias = 0.0f;
    }
    if (zBias != viewport->ZBias) {
        viewport->ZBias = zBias;
        float zCentre = 32767.5f;
        if (mZPSM == SCE_GS_PSMZ24) {
            zCentre = 8388486.0f;
        }
        ScreenOffset.Vector.Z = zCentre + zBias;
        GuardBandOffset.Vector.Z = zCentre + viewport->ZBias;
        NetMatrixValid = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetViewportOrthographic__15cPS2GraphicsManffffff);
#ifdef SKIP_ASM
// The same for an orthographic projection of the box at (left, top), right wide and bottom high.
void cPS2GraphicsMan::SetViewportOrthographic(float left, float top, float right, float bottom, float nearZ, float farZ)
{
    tViewportEntry* viewport = &ViewportStack[mViewportStackIdx];
    viewport->Projection = PROJECTION_ORTHOGRAPHIC;
    viewport->Left = left;
    viewport->Top = top;
    viewport->Right = right;
    viewport->Bottom = bottom;
    viewport->NearZ = nearZ;
    viewport->FarZ = farZ;
    float x = ViewportStack[mViewportStackIdx].WindowX;
    float y = ViewportStack[mViewportStackIdx].WindowY;
    float w = ViewportStack[mViewportStackIdx].WindowW;
    float h = ViewportStack[mViewportStackIdx].WindowH;
    float zMax;
    float zScale;
    float zCentre;
    ZBufferRange(mZPSM, zMax, zScale, zCentre);
    float offX = 32768.0f - static_cast<float>(GetScreenWidth() * 8);
    float offY = 32768.0f - static_cast<float>(GetScreenHeight() * 8);
    float sx = w / right * 16.0f;
    float sy = h / bottom * 16.0f;
    float zz = -zMax / (farZ - nearZ);
    float zOffset = -farZ * zz;
    ScreenMatrix.Rows[0].x() = sx;
    ScreenMatrix.Rows[1].x() = 0.0f;
    ScreenMatrix.Rows[2].x() = 0.0f;
    ScreenMatrix.Rows[3].x() = x * 16.0f - sx * left + offX;
    ScreenMatrix.Rows[0].y() = 0.0f;
    ScreenMatrix.Rows[1].y() = sy;
    ScreenMatrix.Rows[2].y() = 0.0f;
    ScreenMatrix.Rows[3].y() = y * 16.0f - sy * top + offY;
    ScreenMatrix.Rows[0].z() = 0.0f;
    ScreenMatrix.Rows[1].z() = 0.0f;
    ScreenMatrix.Rows[2].z() = zz;
    ScreenMatrix.Rows[3].z() = zOffset;
    ScreenMatrix.Rows[0].w() = 0.0f;
    ScreenMatrix.Rows[1].w() = 0.0f;
    ScreenMatrix.Rows[2].w() = 0.0f;
    ScreenMatrix.Rows[3].w() = 1.0f;
    ScreenMin.x() = x * 16.0f + offX;
    ScreenMin.y() = y * 16.0f + offY;
    ScreenMin.z() = zz * nearZ + zOffset;
    ScreenMin.w() = 1.0f;
    ScreenMax.x() = (x + w) * 16.0f + offX;
    ScreenMax.y() = (y + h) * 16.0f + offY;
    ScreenMax.z() = zz * farZ + zOffset;
    ScreenMax.w() = 1.0f;
    NetMatrixValid = 0;
    ZBufferRange(mZPSM, zMax, zScale, zCentre);
    float px = 2.0f / right;
    float py = 2.0f / bottom;
    float width = static_cast<float>(GetScreenWidth());
    float cx = -(width * 0.5f) + w * 0.5f + x;
    float height = static_cast<float>(GetScreenHeight());
    float cy = -(height * 0.5f) + h * 0.5f + y;
    float zA = 2.0f / (farZ - nearZ);
    float zB = -(farZ + nearZ) / (farZ - nearZ);
    ProjMatrix.Rows[0].x() = px;
    ProjMatrix.Rows[0].y() = 0.0f;
    ProjMatrix.Rows[0].z() = 0.0f;
    ProjMatrix.Rows[0].w() = 0.0f;
    ProjMatrix.Rows[1].x() = 0.0f;
    ProjMatrix.Rows[1].y() = py;
    ProjMatrix.Rows[1].z() = 0.0f;
    ProjMatrix.Rows[1].w() = 0.0f;
    ProjMatrix.Rows[2].x() = 0.0f;
    ProjMatrix.Rows[2].y() = 0.0f;
    ProjMatrix.Rows[2].z() = zA;
    ProjMatrix.Rows[2].w() = 0.0f;
    ProjMatrix.Rows[3].x() = -1.0f;
    ProjMatrix.Rows[3].y() = -1.0f;
    ProjMatrix.Rows[3].z() = zB;
    ProjMatrix.Rows[3].w() = 1.0f;
    ScreenScale.x() = w * 0.5f;
    ScreenScale.y() = h * 0.5f;
    ScreenScale.z() = zScale;
    ScreenScale.w() = 0.0f;
    ScreenOffset.x() = cx + 2047.5f;
    ScreenOffset.y() = cy + 2047.5f;
    ScreenOffset.z() = zCentre;
    ScreenOffset.w() = 0.0f;
    float gw = 896.0356f - 2.0f * EA::Math::fAbs(cx);
    float gh = 1024.0325f - 2.0f * EA::Math::fAbs(cy);
    float gx = w / gw;
    float gy = h / gh;
    GuardBandProjMatrix.Rows[0].x() = gx * px;
    GuardBandProjMatrix.Rows[0].y() = 0.0f;
    GuardBandProjMatrix.Rows[0].z() = 0.0f;
    GuardBandProjMatrix.Rows[0].w() = 0.0f;
    GuardBandProjMatrix.Rows[1].x() = 0.0f;
    GuardBandProjMatrix.Rows[1].y() = gy * py;
    GuardBandProjMatrix.Rows[1].z() = 0.0f;
    GuardBandProjMatrix.Rows[1].w() = 0.0f;
    GuardBandProjMatrix.Rows[2].x() = 0.0f;
    GuardBandProjMatrix.Rows[2].y() = 0.0f;
    GuardBandProjMatrix.Rows[2].z() = zA;
    GuardBandProjMatrix.Rows[2].w() = 0.0f;
    GuardBandProjMatrix.Rows[3].x() = -gx;
    GuardBandProjMatrix.Rows[3].y() = -gy;
    GuardBandProjMatrix.Rows[3].z() = zB;
    GuardBandProjMatrix.Rows[3].w() = 1.0f;
    GuardBandScale.x() = gw * 0.5f;
    GuardBandScale.y() = gh * 0.5f;
    GuardBandScale.z() = zScale;
    GuardBandScale.w() = 0.0f;
    GuardBandOffset.x() = cx + 2047.5f;
    GuardBandOffset.y() = cy + 2047.5f;
    GuardBandOffset.z() = zCentre;
    GuardBandOffset.w() = 0.0f;
    Scissor.X = bracket(0, EA::Math::floatToInt(x), GetScreenWidth() - 1);
    Scissor.Y = bracket(0, EA::Math::floatToInt(y), GetScreenHeight() - 1);
    Scissor.W = bracket(0, EA::Math::floatToInt(w), GetScreenWidth() - Scissor.X);
    Scissor.H = bracket(0, EA::Math::floatToInt(h), GetScreenHeight() - Scissor.Y);
    SortZRange = 40000.0f;
    SortZScale.x() = 1023.0f;
    SortZScale.y() = 0.0f;
    SortZScale.z() = 0.0f;
    SortZScale.w() = 1023.0f / 40000.0f;
}
#endif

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
void cPS2GraphicsMan::DrawFrame()
{
    unsigned long* chain = VifPtr;
    mDrawStateMan->BuildChain(VifPtr);
    WaitSema(FrameSemaId);
    ReadyVifBuf = CurrentVifBuf;
    ReadyVifChain = chain;
    VifBufState[ReadyVifBuf] = VIFBUF_READY;
    SignalSema(FrameSemaId);
    SignalSema(SemaId);
    CurrentVifBuf = !CurrentVifBuf;
    VifPtr = VifBuff = reinterpret_cast<unsigned long*>(VifBuffBase + CurrentVifBuf * VIF_BUFFER_SIZE);
    SetDefaultDrawState();
    mDrawStateMan->Clear();
    mTexMan->UpdateTextures();
    gPS2IntC.func_001C09C8();
    DeleteQueuedObjects(0);
}
#endif

#ifdef SKIP_ASM
// The clip outcode of a point already in clip space, an inline.
inline int cPS2GraphicsMan::projOutCode(const t4Vector& point)
{
    int code = 0;
    if (point.x() < ScreenMin.x()) {
        code = OUT_LEFT;
    }
    if (ScreenMax.x() < point.x()) {
        code |= OUT_RIGHT;
    }
    if (point.y() < ScreenMin.y()) {
        code |= OUT_ABOVE;
    }
    if (ScreenMax.y() < point.y()) {
        code |= OUT_BELOW;
    }
    if (point.w() < 0.0f) {
        code ^= OUT_LEFT | OUT_RIGHT | OUT_ABOVE | OUT_BELOW | OUT_NEAR;
    } else {
        if (point.z() > ScreenMin.z()) {
            code |= OUT_NEAR;
        }
        if (point.z() < ScreenMax.z()) {
            code |= OUT_FAR;
        }
    }
    return code;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB);
#ifdef SKIP_ASM
// A screen-facing sprite of size around position: skipped when both corners are outside the same side of the clip
// bounds, otherwise a GS sprite (ST, RGBAQ and XYZ2, then ST and XYZ2) queued with the draw state.
void cPS2GraphicsMan::DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                                 const tARGB& colour)
{
    ComputeNetMatrix();
    t4Vector centre = ScreenNetMatrix * position;
    float width = size.Vector.X;
    float height = size.Vector.Y;
    float inverseW = 1.0f / centre.w();
    centre.x() *= inverseW;
    centre.y() *= inverseW;
    centre.w() = inverseW;
    t4Vector half(ScreenMatrix.Rows[0].x() * width * inverseW, ScreenMatrix.Rows[1].y() * height * inverseW, 0.0f,
                  0.0f);
    t4Vector low = centre - half;
    t4Vector high = centre + half;
    if (projOutCode(low) & projOutCode(high)) {
        return;
    }
    unsigned long* start = VifPtr;
    *VifPtr++ = DMA_CNT(5);
    *VifPtr++ = 0;
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_DIRECT(4));
    *VifPtr++ = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 6);
    *VifPtr++ = 0x525120; // PRIM, ST, RGBAQ, XYZ2, ST, XYZ2
    *VifPtr++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0);
    *VifPtr++ = SCE_GS_SET_ST(floatBits(uv0.Vector.X), floatBits(uv0.Vector.Y));
    *VifPtr++ = SCE_GS_SET_RGBAQ(static_cast<int>(colour.R * 128.0f), static_cast<int>(colour.G * 128.0f),
                                 static_cast<int>(colour.B * 128.0f), static_cast<int>(colour.A * 128.0f), floatBits(1.0f));
    *VifPtr++ = SCE_GS_SET_XYZ(static_cast<int>(low.x()), static_cast<int>(low.y()),
                               static_cast<int>(low.z() * low.w()));
    *VifPtr++ = SCE_GS_SET_ST(floatBits(uv1.Vector.X), floatBits(uv1.Vector.Y));
    *VifPtr++ = SCE_GS_SET_XYZ(static_cast<int>(high.x()), static_cast<int>(high.y()),
                               static_cast<int>(high.z() * high.w()));
    unsigned long* end = VifPtr;
    VifPtr += 2;
    AddDMAToWorld(start, end, false);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawString3D__15cPS2GraphicsManR5cFontffPCcffffRC5tARGBf);
#ifdef SKIP_ASM
// Draws text at (x, y) on the plane at depth z as one GS sprite per glyph, scaled by (scaleX, scaleY), with texture
// coordinates scaled by (scaleU, scaleV). An orthographic view maps the corners through the screen matrix; a perspective
// one projects each glyph's centre and sizes it by 1 / w.
void cPS2GraphicsMan::DrawString3D(cFont& font, float x, float y, const char* text, float scaleX, float scaleY,
                                   float scaleU, float scaleV, const tARGB& colour, float z)
{
    ComputeNetMatrix();
    unsigned long* out = VifPtr;
    unsigned long* start = out;
    out += 10;
    int count = 0;
    if (ViewportStack[mViewportStackIdx].Projection != PROJECTION_PERSPECTIVE) {
        float depth = ScreenMatrix.Rows[2].z() * z + ScreenMatrix.Rows[3].z();
        t4Vector topLeft;
        t4Vector bottomRight;
        topLeft.z() = depth;
        topLeft.w() = 1.0f;
        bottomRight.z() = depth;
        bottomRight.w() = 1.0f;
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(static_cast<unsigned char>(*text));
            if (glyph) {
                count++;
                t2Vector uv0(glyph->u * scaleU, glyph->v * scaleV);
                t2Vector uv1((glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                topLeft.x() =
                    (x + glyph->xoffset * scaleX) * ScreenMatrix.Rows[0].x() + ScreenMatrix.Rows[3].x();
                topLeft.y() =
                    (y + glyph->yoffset * scaleY) * ScreenMatrix.Rows[1].y() + ScreenMatrix.Rows[3].y();
                bottomRight.x() = topLeft.x() + glyph->width * scaleX * ScreenMatrix.Rows[0].x();
                bottomRight.y() = topLeft.y() + glyph->height * scaleY * ScreenMatrix.Rows[1].y();
                out[0] = SCE_GS_SET_ST(floatBits(uv0.Vector.X), floatBits(uv0.Vector.Y));
                out[1] = SCE_GS_SET_XYZ(static_cast<int>(topLeft.x()), static_cast<int>(topLeft.y()),
                                        static_cast<int>(topLeft.z()));
                out[2] = SCE_GS_SET_ST(floatBits(uv1.Vector.X), floatBits(uv1.Vector.Y));
                out[3] = SCE_GS_SET_XYZ(static_cast<int>(bottomRight.x()), static_cast<int>(bottomRight.y()),
                                        static_cast<int>(bottomRight.z()));
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    } else {
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(static_cast<unsigned char>(*text));
            if (glyph) {
                count++;
                t2Vector uv0(glyph->u * scaleU, glyph->v * scaleV);
                t2Vector uv1((glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                t2Vector half(glyph->width * scaleX * 0.5f, glyph->height * scaleY * 0.5f);
                t4Vector centre(x + glyph->xoffset * scaleX + half.Vector.X, y + glyph->yoffset * scaleY + half.Vector.Y, z,
                                1.0f);
                t4Vector projected = ScreenNetMatrix * centre;
                float inverseW = 1.0f / projected.w();
                projected.x() *= inverseW;
                projected.y() *= inverseW;
                projected.w() = inverseW;
                t4Vector extent(ScreenMatrix.Rows[0].x() * half.Vector.X * inverseW,
                                ScreenMatrix.Rows[1].y() * half.Vector.Y * inverseW, 0.0f, 0.0f);
                t4Vector topLeft = projected - extent;
                t4Vector bottomRight = projected + extent;
                out[0] = SCE_GS_SET_ST(floatBits(uv0.Vector.X), floatBits(uv0.Vector.Y));
                out[1] = SCE_GS_SET_XYZ(static_cast<int>(topLeft.x()), static_cast<int>(topLeft.y()),
                                        static_cast<int>(topLeft.z() * topLeft.w()));
                out[2] = SCE_GS_SET_ST(floatBits(uv1.Vector.X), floatBits(uv1.Vector.Y));
                out[3] = SCE_GS_SET_XYZ(static_cast<int>(bottomRight.x()), static_cast<int>(bottomRight.y()),
                                        static_cast<int>(bottomRight.z() * bottomRight.w()));
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    }
    start[0] = DMA_CNT(count * 2 + 4);
    start[1] = 0;
    start[2] = 0;
    start[3] = VIF_CODES(0, VIF_DIRECT(count * 2 + 3));
    start[4] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 2);
    start[5] = 0x10; // PRIM, RGBAQ
    start[6] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0);
    start[7] = SCE_GS_SET_RGBAQ(static_cast<int>(colour.R * 242.25f), static_cast<int>(colour.G * 242.25f),
                                static_cast<int>(colour.B * 242.25f), static_cast<int>(colour.A * 128.0f), floatBits(1.0f));
    start[8] = SCE_GIF_SET_TAG(count, 1, 0, 0, SCE_GIF_REGLIST, 4);
    start[9] = 0x5252; // ST and XYZ2 of two corners
    VifPtr = out + 2;
    AddDMAToWorld(start, out, false);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawString3D__15cPS2GraphicsManR5cFontffPCUsffffRC5tARGBf);
#ifdef SKIP_ASM
// Draws text at (x, y) on the plane at depth z as one GS sprite per glyph, scaled by (scaleX, scaleY), with texture
// coordinates scaled by (scaleU, scaleV). An orthographic view maps the corners through the screen matrix; a perspective
// one projects each glyph's centre and sizes it by 1 / w.
void cPS2GraphicsMan::DrawString3D(cFont& font, float x, float y, const unsigned short* text, float scaleX, float scaleY,
                                   float scaleU, float scaleV, const tARGB& colour, float z)
{
    ComputeNetMatrix();
    unsigned long* out = VifPtr;
    unsigned long* start = out;
    out += 10;
    int count = 0;
    if (ViewportStack[mViewportStackIdx].Projection != PROJECTION_PERSPECTIVE) {
        float depth = ScreenMatrix.Rows[2].z() * z + ScreenMatrix.Rows[3].z();
        t4Vector topLeft;
        t4Vector bottomRight;
        topLeft.z() = depth;
        topLeft.w() = 1.0f;
        bottomRight.z() = depth;
        bottomRight.w() = 1.0f;
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(*text);
            if (glyph) {
                count++;
                t2Vector uv0(glyph->u * scaleU, glyph->v * scaleV);
                t2Vector uv1((glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                topLeft.x() =
                    (x + glyph->xoffset * scaleX) * ScreenMatrix.Rows[0].x() + ScreenMatrix.Rows[3].x();
                topLeft.y() =
                    (y + glyph->yoffset * scaleY) * ScreenMatrix.Rows[1].y() + ScreenMatrix.Rows[3].y();
                bottomRight.x() = topLeft.x() + glyph->width * scaleX * ScreenMatrix.Rows[0].x();
                bottomRight.y() = topLeft.y() + glyph->height * scaleY * ScreenMatrix.Rows[1].y();
                out[0] = SCE_GS_SET_ST(floatBits(uv0.Vector.X), floatBits(uv0.Vector.Y));
                out[1] = SCE_GS_SET_XYZ(static_cast<int>(topLeft.x()), static_cast<int>(topLeft.y()),
                                        static_cast<int>(topLeft.z()));
                out[2] = SCE_GS_SET_ST(floatBits(uv1.Vector.X), floatBits(uv1.Vector.Y));
                out[3] = SCE_GS_SET_XYZ(static_cast<int>(bottomRight.x()), static_cast<int>(bottomRight.y()),
                                        static_cast<int>(bottomRight.z()));
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    } else {
        for (; *text; text++) {
            const tGlyph* glyph = font.findChar(*text);
            if (glyph) {
                count++;
                t2Vector uv0(glyph->u * scaleU, glyph->v * scaleV);
                t2Vector uv1((glyph->u + glyph->width) * scaleU, (glyph->v + glyph->height) * scaleV);
                t2Vector half(glyph->width * scaleX * 0.5f, glyph->height * scaleY * 0.5f);
                t4Vector centre(x + glyph->xoffset * scaleX + half.Vector.X, y + glyph->yoffset * scaleY + half.Vector.Y, z,
                                1.0f);
                t4Vector projected = ScreenNetMatrix * centre;
                float inverseW = 1.0f / projected.w();
                projected.x() *= inverseW;
                projected.y() *= inverseW;
                projected.w() = inverseW;
                t4Vector extent(ScreenMatrix.Rows[0].x() * half.Vector.X * inverseW,
                                ScreenMatrix.Rows[1].y() * half.Vector.Y * inverseW, 0.0f, 0.0f);
                t4Vector topLeft = projected - extent;
                t4Vector bottomRight = projected + extent;
                out[0] = SCE_GS_SET_ST(floatBits(uv0.Vector.X), floatBits(uv0.Vector.Y));
                out[1] = SCE_GS_SET_XYZ(static_cast<int>(topLeft.x()), static_cast<int>(topLeft.y()),
                                        static_cast<int>(topLeft.z() * topLeft.w()));
                out[2] = SCE_GS_SET_ST(floatBits(uv1.Vector.X), floatBits(uv1.Vector.Y));
                out[3] = SCE_GS_SET_XYZ(static_cast<int>(bottomRight.x()), static_cast<int>(bottomRight.y()),
                                        static_cast<int>(bottomRight.z() * bottomRight.w()));
                out += 4;
                x += glyph->advance * scaleX;
            }
        }
    }
    start[0] = DMA_CNT(count * 2 + 4);
    start[1] = 0;
    start[2] = 0;
    start[3] = VIF_CODES(0, VIF_DIRECT(count * 2 + 3));
    start[4] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 2);
    start[5] = 0x10; // PRIM, RGBAQ
    start[6] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0);
    start[7] = SCE_GS_SET_RGBAQ(static_cast<int>(colour.R * 242.25f), static_cast<int>(colour.G * 242.25f),
                                static_cast<int>(colour.B * 242.25f), static_cast<int>(colour.A * 128.0f), floatBits(1.0f));
    start[8] = SCE_GIF_SET_TAG(count, 1, 0, 0, SCE_GIF_REGLIST, 4);
    start[9] = 0x5252; // ST and XYZ2 of two corners
    VifPtr = out + 2;
    AddDMAToWorld(start, out, false);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawMenuStrip__15cPS2GraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
// Draws a strip of menu vertices in packets of at most 73, each overlapping the last by two.
void cPS2GraphicsMan::DrawMenuStrip(int numVertices, const tBxVertex* vertices, int)
{
    unsigned int program = reinterpret_cast<unsigned int>(D_5E0) >> 3;
    tDrawState* state = mCurrentDrawState;
    if (state->Shader != SHADER_MODEL || state->ShaderPacket != 0) {
        state->Shader = SHADER_MODEL;
        state->ShaderPacket = 0;
        mDrawStateDirty = true;
    }
    ComputeNetMatrix();
    unsigned long prim;
    unsigned long regs;
    if (mCurrentDrawState->Texture0 >= 0) {
        prim = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0);
        regs = GIF_ST_RGBAQ_XYZF;
    } else {
        prim = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 0, 0, 1, 0, 0, 0, 0);
        regs = GIF_RGBAQ_XYZF;
    }
    unsigned long* start = VifPtr;
    int vertex = 0;
    bool overlap = false;
    while (numVertices != 0) {
        int n;
        if (overlap) {
            n = numVertices < 72 ? numVertices : 71;
            vertex -= 2;
            numVertices -= n;
            n += 2;
        } else {
            n = numVertices < 74 ? numVertices : 73;
            numVertices -= n;
        }
        *VifPtr++ = DMA_CNT(n * 3 + 4);
        *VifPtr++ = 0;
        *VifPtr++ = 0;
        *VifPtr++ = VIF_CODES(0, VIF_UNPACK(n * 3 + 2, VIF_TOPS));
        *VifPtr++ = SCE_GIF_SET_TAG(n, 1, 1, prim, SCE_GIF_PACKED, 3);
        *VifPtr++ = regs;
        *VifPtr++ = static_cast<long>(n) * 3;
        *VifPtr++ = 0;
        tBxVertex* dest = reinterpret_cast<tBxVertex*>(VifPtr);
        int count = n;
        while (count--) {
            *dest++ = vertices[vertex];
            vertex++;
        }
        VifPtr = reinterpret_cast<unsigned long*>(reinterpret_cast<tBxVertex*>(VifPtr) + n);
        *VifPtr++ = 0;
        *VifPtr++ = VIF_CODES(0, VIF_MSCAL(program));
        overlap = true;
    }
    unsigned long* end = VifPtr;
    VifPtr += 2;
    AddDMAToWorld(start, end, false);
    setShader(mCurrentDrawState, mDrawStateDirty, SHADER_NONE, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitNodeLists__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitNodeLists()
{
    ListHeads[0] = 0;
    ListHeads[1] = 0;
    ListHeads[2] = 0;
    ListCounts[0] = 0;
    ListCounts[1] = 0;
    ListCounts[2] = 0;
    for (int i = 0; i < 64; i++) {
        Nodes[i].ListIndex = GRAPHICSLIST_NONE;
        Nodes[i].Object = 0;
        Nodes[i].LastFrame = 0;
        AddNode(&Nodes[i], GRAPHICSLIST_FREE);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddNode__15cPS2GraphicsManP13tGraphicsNodei);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AddNode(tGraphicsNode* node, int list)
{
    if (node->ListIndex != GRAPHICSLIST_NONE) {
        RemoveNode(node);
    }
    node->Prev = 0;
    node->ListIndex = static_cast<eGraphicsList>(list);
    node->Next = ListHeads[list];
    if (ListHeads[list] != 0) {
        ListHeads[list]->Prev = node;
    }
    ListHeads[list] = node;
    ListCounts[list]++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RemoveNode__15cPS2GraphicsManP13tGraphicsNode);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RemoveNode(tGraphicsNode* node)
{
    if (node->Prev == 0) {
        ListHeads[node->ListIndex] = node->Next;
    } else {
        node->Prev->Next = node->Next;
    }
    if (node->Next != 0) {
        node->Next->Prev = node->Prev;
    }
    ListCounts[node->ListIndex]--;
    node->ListIndex = GRAPHICSLIST_NONE;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DeleteQueuedObjects__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DeleteQueuedObjects(int force)
{
    if (ListCounts[GRAPHICSLIST_DELETED] == 0) {
        return;
    }
    tGraphicsNode* iter = ListHeads[GRAPHICSLIST_DELETED];
    if (iter == 0) {
        return;
    }
    do {
        tGraphicsNode* node = iter;
        iter = iter->Next;
        if (force || node->LastFrame + 2 <= static_cast<unsigned int>(FrameCount)) {
            delete node->Object;
            node->Object = 0;
            node->LastFrame = 0;
            AddNode(node, GRAPHICSLIST_FREE);
        }
    } while (iter != 0);
}
#endif

INCLUDE_RODATA("render/ps2graphicsman", D_003931D8);

INCLUDE_ASM("render/ps2graphicsman", CreateGridMesh__15cPS2GraphicsManiii);
#ifdef SKIP_ASM
// With MEMF_MAYFAIL a mesh that didn't set itself up is deleted and none is returned.
cGridMesh* cPS2GraphicsMan::CreateGridMesh(int width, int height, int flags)
{
    if (ListCounts[GRAPHICSLIST_FREE] == 0) {
        return 0;
    }
    cPS2GridMesh* mesh = new ("cPS2GridMesh", flags) cPS2GridMesh(width, height, this, flags);
    if (flags & MEMF_MAYFAIL) {
        if (!mesh) {
            return 0;
        }
        if (!mesh->IsOk()) {
            delete mesh;
            return 0;
        }
    }
    tGraphicsNode* node = ListHeads[GRAPHICSLIST_FREE];
    node->Object = mesh;
    mesh->Node = node;
    node->LastFrame = 0;
    AddNode(node, GRAPHICSLIST_USED);
    return mesh;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DeleteGridMesh__15cPS2GraphicsManP9cGridMesh);
#ifdef SKIP_ASM
int cPS2GraphicsMan::DeleteGridMesh(cGridMesh* mesh)
{
    AddNode(static_cast<cPS2GridMesh*>(mesh)->Node, GRAPHICSLIST_DELETED);
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", sendLightsAndMatrices__15cPS2GraphicsManiPCPCUl);
#ifdef SKIP_ASM
void cPS2GraphicsMan::sendLightsAndMatrices(int numMatrices, const unsigned long* const* matrices)
{
    unsigned long* start = VifPtr;
    *VifPtr++ = DMA_RET(numMatrices * 4 + 9);
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_FLUSH);
    *VifPtr++ = VIF_CODES(0, VIF_UNPACK(numMatrices * 4 + 7, 7));
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[0];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[1];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[2];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[3];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[4];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[5];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[0];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[1];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[2];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[3];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[4];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[5];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[6];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[7];
    for (int i = 0; i < numMatrices; i++) {
        const unsigned long* matrix = matrices[i];
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
    }
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_MSCAL(reinterpret_cast<unsigned int>(D_70) >> 3));
    setShader(mCurrentDrawState, mDrawStateDirty, SHADER_CHARACTER, start);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitCharMatrices__15cPS2GraphicsManf);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitCharMatrices(float scale)
{
    unsigned long* start = VifPtr;
    *VifPtr++ = DMA_RET(8);
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_FLUSH);
    *VifPtr++ = VIF_CODES(0, VIF_UNPACK(7, 0x7));
    LightMatrix0 *= 1.0f / scale;
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[0];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[1];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[2];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[3];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[4];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix0)[5];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[0];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[1];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[2];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[3];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[4];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[5];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[6];
    *VifPtr++ = reinterpret_cast<const unsigned long*>(&LightMatrix1)[7];
    setShader(mCurrentDrawState, mDrawStateDirty, SHADER_CHARACTER, start);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", sendMatrices__15cPS2GraphicsManiPCPCUl);
#ifdef SKIP_ASM
void cPS2GraphicsMan::sendMatrices(int numMatrices, const unsigned long* const* matrices)
{
    *VifPtr++ = DMA_CNT(numMatrices * 4 + 2);
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_FLUSH);
    *VifPtr++ = VIF_CODES(0, VIF_UNPACK(numMatrices * 4, 14));
    for (int i = 0; i < numMatrices; i++) {
        const unsigned long* matrix = matrices[i];
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
        *VifPtr++ = *matrix++;
    }
    unsigned int program = reinterpret_cast<unsigned int>(D_70) >> 3;
    *VifPtr++ = static_cast<unsigned long>(numMatrices) << 32 | VIF_UNPACK_S_32 | (1 << 16) | 0x3FF;
    *VifPtr++ = VIF_CODES(VIF_FLUSH, VIF_MSCAL(program));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawCharModel__15cPS2GraphicsManPC10tCharModelPC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DrawCharModel(const tCharModel* model, const t4Matrix* matrices)
{
    const unsigned long* blendMatrices[28];
    unsigned long* start;
    unsigned long* end;
    tMpfMatrixBlock block;
    tMpfMatrixBlock morphBlock;
    unsigned int program = reinterpret_cast<unsigned int>(D_4B0) >> 3;
    int i;
    int m;
    const tMdfMaterial* material;
    int numParts = model->NumParts;
    InitCharMatrices(model->Parts->Scale);
    ComputeNetMatrix();
    for (i = 0; i < numParts; i++) {
        const cBoarderModelPart* part = &model->Parts[i];
        int firstBlock = 0;
        material = part->Materials;
        float scale = part->Scale * 2560.0f;
        for (m = 0; m < part->Header->mNumMaterialGroups; m++) {
            SetTexture(material->TextureId, 0);
            int texture;
            if (!mShinyBoarder) {
                unsigned char envMap = material->EnvMap < 0 ? -material->EnvMap : material->EnvMap;
                tDrawState* state = mCurrentDrawState;
                if (state->FixAlpha1 != envMap) {
                    state->FixAlpha1 = envMap;
                    mDrawStateDirty = true;
                }
                if (material->EnvMap >= 0) {
                    texture = EnvMapTexture;
                    SetSecondTextureMode(GM_SECOND_ADD_FIXED, 1);
                    SetTextureClamp(GM_CLAMP_EDGE, 1);
                } else {
                    texture = EnvMapTexture2;
                    SetSecondTextureMode(GM_SECOND_ADD_FIXED, 1);
                    SetTextureClamp(GM_CLAMP_EDGE, 1);
                }
            } else {
                texture = cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_ENVR];
                SetTextureClamp(GM_CLAMP_REPEAT, 1);
                SetSecondTextureMode(GM_SECOND_ALPHA_FIXED, 1);
                tDrawState* state = mCurrentDrawState;
                if (state->FixAlpha1 != 33) {
                    state->FixAlpha1 = 33;
                    mDrawStateDirty = true;
                }
            }
            SetTexture(texture, 1);
            SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
            if (material->Flags & MDF_MATERIAL_BLENDED) {
                SetAlphaSort(GM_ALPHASORT_SECOND, 0);
            } else {
                SetAlphaSort(GM_ALPHASORT_FIRST, 0);
            }
            if (material->Flags & MDF_MATERIAL_PLAIN) {
                start = VifPtr;
                for (int j = 0; j < material->NumTracks; j++) {
                    block = part->MatrixBlocks[firstBlock + j];
                    for (int k = 0; k < block.Count; k++) {
                        int id = part->BlendedMatrices[block.Ids[k]].m_iMatrixId;
                        blendMatrices[k] = reinterpret_cast<const unsigned long*>(&BlendedMats[id]);
                    }
                    sendMatrices(block.Count, blendMatrices);
                    *VifPtr++ = DMA_TAG(DMA_CALL(0), material->Tracks[j].Keys[0].Packet);
                    *VifPtr++ = 0;
                }
                end = VifPtr;
                VifPtr += 2;
                AddDMAToWorld(start, end, false);
            }
            if (material->Flags & MDF_MATERIAL_MORPH) {
                const float* weights = part->Skeleton->MorphWeights;
                start = VifPtr;
                for (int j = 0; j < material->NumTracks; j++) {
                    morphBlock = part->MatrixBlocks[firstBlock + j];
                    for (int k = 0; k < morphBlock.Count; k++) {
                        int id = part->BlendedMatrices[morphBlock.Ids[k]].m_iMatrixId;
                        blendMatrices[k] = reinterpret_cast<const unsigned long*>(&BlendedMats[id]);
                    }
                    sendMatrices(morphBlock.Count, blendMatrices);
                    if (part->Skeleton->HasMorphWeights) {
                        int numKeys = material->Tracks[j].NumKeys;
                        bool even = !(numKeys & 1);
                        if (!even) {
                            numKeys++;
                        }
                        for (int k = 0; k < numKeys; k += 2) {
                            unsigned int morph = material->Tracks[j].Keys[k].MorphPacket;
                            int size = material->Tracks[j].Keys[k].MorphSize;
                            *VifPtr++ = DMA_TAG(DMA_CALL(0), material->Tracks[j].Keys[k].Packet);
                            *VifPtr++ = 0;
                            *VifPtr++ = DMA_TAG(DMA_CALL(1), morph);
                            *VifPtr++ = 0;
                            *VifPtr++ = VIF_CODES(0, VIF_UNPACK_V2_32 | (1 << 16) | 0x3FF);
                            float* values = reinterpret_cast<float*>(VifPtr++);
                            values[0] = weights[0];
                            values[1] = scale;
                            int next = k;
                            if (even || k != numKeys - 2) {
                                next = k + 1;
                            }
                            unsigned int morph2 = material->Tracks[j].Keys[next].MorphPacket;
                            int size2 = material->Tracks[j].Keys[next].MorphSize;
                            *VifPtr++ = DMA_TAG(DMA_CALL(0), material->Tracks[j].Keys[next].Packet);
                            *VifPtr++ = 0;
                            *VifPtr++ = DMA_TAG(DMA_CALL(0), morph2);
                            *VifPtr++ = 0;
                            *VifPtr++ = DMA_CNT(1);
                            *VifPtr++ = 0;
                            *VifPtr++ = 0;
                            *VifPtr++ = 0;
                            for (int w = 1; w < part->Header->mNumMorphTargs; w++) {
                                if (weights[w] > 0.01f) {
                                    *VifPtr++ = DMA_TAG(DMA_CALL(1), morph + w * size);
                                    *VifPtr++ = 0;
                                    *VifPtr++ = VIF_CODES(0, VIF_UNPACK_V2_32 | (1 << 16) | 0x3FF);
                                    float* values = reinterpret_cast<float*>(VifPtr++);
                                    values[0] = weights[w];
                                    values[1] = scale;
                                    *VifPtr++ = DMA_TAG(DMA_CALL(0), morph2 + w * size2);
                                    *VifPtr++ = 0;
                                    *VifPtr++ = DMA_CNT(1);
                                    *VifPtr++ = 0;
                                    *VifPtr++ = 0;
                                    *VifPtr++ = 0;
                                }
                            }
                            *VifPtr++ = DMA_CNT(1);
                            *VifPtr++ = 0;
                            *VifPtr++ = VIF_MSCAL(program);
                            *VifPtr++ = VIF_CODES(VIF_MSCAL(program), VIF_FLUSH);
                        }
                    } else {
                        *VifPtr++ = DMA_TAG(DMA_CALL(0), material->Tracks[j].Keys[0].Packet);
                        *VifPtr++ = 0;
                        for (int k = 1; k < material->Tracks[j].NumKeys; k++) {
                            *VifPtr++ = DMA_TAG(DMA_CALL(1), material->Tracks[j].Keys[k].Packet);
                            *VifPtr++ = 0;
                            *VifPtr++ = 0;
                            *VifPtr++ = VIF_CODES(0, VIF_MSCAL(program));
                        }
                        *VifPtr++ = DMA_CNT(1);
                        *VifPtr++ = 0;
                        *VifPtr++ = 0;
                        *VifPtr++ = VIF_CODES(0, VIF_MSCAL(program));
                    }
                }
                end = VifPtr;
                VifPtr += 2;
                AddDMAToWorld(start, end, false);
            }
            firstBlock += material->NumTracks;
            material++;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetShadowCharMatrices__15cPS2GraphicsManiiPCUlT3T3);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetShadowCharMatrices(int unknown, int unknown2, const unsigned long* matrix,
    const unsigned long* vector,
                                    const unsigned long* vector2)
{
    unsigned long* start = VifPtr;
    *VifPtr++ = DMA_RET(7);
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_FLUSHE);
    *VifPtr++ = VIF_CODES(0, VIF_UNPACK(6, 0x0));
    *VifPtr++ = matrix[0];
    *VifPtr++ = matrix[1];
    *VifPtr++ = matrix[2];
    *VifPtr++ = matrix[3];
    *VifPtr++ = matrix[4];
    *VifPtr++ = matrix[5];
    *VifPtr++ = matrix[6];
    *VifPtr++ = matrix[7];
    *VifPtr++ = vector[0];
    *VifPtr++ = vector[1];
    *VifPtr++ = vector2[0];
    *VifPtr++ = vector2[1];
    setShader(mCurrentDrawState, mDrawStateDirty, SHADER_CHARACTER_SHADOW, start);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawCharShadowModel__15cPS2GraphicsManiiPC13cBoarderModelRC5tARGB);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
// Draws the rider's shadow model with its bones, in one colour.
void cPS2GraphicsMan::DrawCharShadowModel(int flag, int unknown, const cBoarderModel* model, const tARGB& colour)
{
    int numBones = 0;
    int partOffsets[32];
    memset(partOffsets, 0, sizeof(partOffsets));
    const tCharModel* charModel = model->Models;
    const t4Matrix* bones = model->BoneMatrices;
    for (int i = 0; i < charModel->NumParts; i++) {
        const cBoarderModelPart* part = &charModel->Parts[i];
        partOffsets[part->Header->mPartId] = numBones;
        for (int j = 0; j < part->Header->mNumBones; j++) {
            gBoneMatrices[numBones + j] = part->InverseStartMatrices[j] * bones[numBones + j];
        }
        numBones += part->Header->mNumBones;
    }
    const tCharModel* shadow = model->ShadowModel;
    GenerateBlendedMatrices(gBoneMatrices, partOffsets, shadow->BlendedMatrices, shadow->NumBlendedMatrices, 0);
    int numParts = shadow->NumParts;
    for (int i = 0; i < numParts; i++) {
        const cBoarderModelPart* part = &shadow->Parts[i];
        if (part->Header->mPartId == 1 && !flag) {
            continue;
        }
        const tMdfMaterial* material = part->Materials;
        int firstBlock = 0;
        for (int m = 0; m < part->Header->mNumMaterialGroups; m++) {
            SetTexture(-1, 0);
            SetTexture(-1, 1);
            if (material->Flags & MDF_MATERIAL_PLAIN) {
                for (int j = 0; j < material->NumTracks; j++) {
                    const unsigned long* matrices[28];
                    tMpfMatrixBlock block = part->MatrixBlocks[firstBlock + j];
                    for (int k = 0; k < block.Count; k++) {
                        int id = part->BlendedMatrices[block.Ids[k]].m_iMatrixId;
                        matrices[k] = reinterpret_cast<const unsigned long*>(&BlendedMats[id]);
                    }
                    unsigned long* start = VifPtr;
                    sendMatrices(block.Count, matrices);
                    *VifPtr++ = DMA_CNT(3);
                    *VifPtr++ = 0;
                    *VifPtr++ = 0;
                    *VifPtr++ = VIF_CODES(0, VIF_DIRECT(2));
                    *VifPtr++ = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
                    *VifPtr++ = GIF_ADDRESS_DATA;
                    *VifPtr++ = SCE_GS_SET_RGBAQ(static_cast<int>(colour.R * 128.0f), static_cast<int>(colour.G * 128.0f),
                                                 static_cast<int>(colour.B * 128.0f), static_cast<int>(colour.A * 128.0f),
                                                  floatBits(1.0f));
                    *VifPtr++ = SCE_GS_RGBAQ;
                    *VifPtr++ = DMA_TAG(DMA_CALL(0), material->Tracks[j].Keys[0].Packet);
                    *VifPtr++ = 0;
                    unsigned long* end = VifPtr;
                    VifPtr += 2;
                    AddDMAToWorld(start, end, true);
                }
            }
            firstBlock += material->NumTracks;
            material++;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EnumerateDisplayModes__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// The display modes: there is only one.
tDisplayMode modes[1] = { { "", 512, 448, SCE_GS_PSMCT24, SCE_GS_PSMZ24, 1 } };

// Names each mode "WxHxBPP (size k)".
void cPS2GraphicsMan::EnumerateDisplayModes()
{
    NumDisplayModes = 1;
    DisplayModes = modes;
    for (int i = 0; i < NumDisplayModes; i++) {
        sprintf(modes[i].Name, "%dx%dx%d (%.2fk)", modes[i].FrameWidth, modes[i].FrameHeight,
                modes[i].FramePSM == SCE_GS_PSMCT16 ? 16 : (modes[i].FramePSM == SCE_GS_PSMCT24 ? 24 : 32),
                (GetBufferBlocks(modes[i].FrameWidth, modes[i].FrameHeight, modes[i].FramePSM, modes[i].ZPSM) << 8) /
                    1024.0f);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetBufferBlocks__15cPS2GraphicsManiiii);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetBufferBlocks(int width, int height, int psm, int zpsm)
{
    int pagesWide = (width + 63) >> 6;
    int pages;
    switch (psm) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        pages = pagesWide * ((height + 31) >> 5);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        pages = pagesWide * ((height + 63) >> 6);
        break;
    default:
        pages = 0;
        break;
    }
    int pagesZ;
    switch (zpsm) {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        pagesZ = pagesWide * ((height + 31) >> 5);
        break;
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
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
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMZ16S:
        if (zFormat == SCE_GS_PSMZ32 || zFormat == SCE_GS_PSMZ24 || zFormat == SCE_GS_PSMZ16S) {
            return true;
        }
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMZ16:
        if (zFormat == SCE_GS_PSMZ16) {
            return true;
        }
        break;
    }
    return false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyDisplayMode__15cPS2GraphicsManUiUiUiUisss);
#ifdef SKIP_ASM
// Descriptive name: the width of the display mode's frame.
extern unsigned int gFrameWidth;
// Descriptive name: the height of the display mode's frame.
extern unsigned int gFrameHeight;

bool cPS2GraphicsMan::ApplyDisplayMode(unsigned int frameWidth, unsigned int frameHeight, unsigned int frameFormat,
                                       unsigned int zFormat, short resetMode, short interlace, short fieldMode)
{
    if (!IsZFormatCompatible(frameFormat, zFormat)) {
        return false;
    }
    mFramePSM = frameFormat;
    mZPSM = zFormat;
    FrameCount = 0;
    FrameWidth = frameWidth;
    FrameHeight = frameHeight;
    gFrameWidth = frameWidth;
    gFrameHeight = frameHeight;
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
    FrameBufferWidth = (FrameWidth + 63) >> 6;
    switch (mFramePSM) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        DitherEnable = 0;
        FrameBufferPages = FrameBufferWidth * ((FrameHeight + 31) >> 5);
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        DitherEnable = 1;
        FrameBufferPages = FrameBufferWidth * ((FrameHeight + 63) >> 6);
        break;
    }
    switch (static_cast<unsigned int>(mZPSM)) {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        ZBufferPages = FrameBufferWidth * ((FrameHeight + 31) >> 5);
        break;
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        ZBufferPages = FrameBufferWidth * ((FrameHeight + 63) >> 6);
        break;
    }
    FrameBufferBase = 0;
    DisplayBufferBase = FrameBufferPages;
    ZBufferPage = FrameBufferPages * 2;
    // What is left of the GS memory goes to the textures
    TextureMemory = (FrameBufferPages * 2 + ZBufferPages) << 5;
    TextureMemorySize = 0x4000 - TextureMemory;
    High8Memory = 0;
    if (mFramePSM == SCE_GS_PSMCT24) {
        if (mZPSM == SCE_GS_PSMZ24) {
            High8MemorySize = FrameBufferPages * 96;
        } else {
            High8MemorySize = FrameBufferPages * 64;
        }
    } else {
        High8MemorySize = 0;
    }
    FlushCache(0);
    *GS_CSR = GS_CSR_VSINT;
    while (!(*GS_CSR & GS_CSR_VSINT)) {
    }
    *GS_CSR;
    sceGsResetGraph(resetMode, Interlace, OutputMode, FieldMode);
    PageFlip(false);
    mDrawStateMan->SetZBuffer(mZPSM, ZBufferPage);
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

INCLUDE_ASM("render/ps2graphicsman", SetLastPictureWeight__15cPS2GraphicsManf);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLastPictureWeight(float weight)
{
    float low = 0.0f;
    float high = 1.0f;
    float level;
    if (weight < low) {
        level = low;
    } else if (high < weight) {
        level = high;
    } else {
        level = weight;
    }
    ScreenFade = static_cast<unsigned int>((1.0f - level) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetLastPictureWeight__15cPS2GraphicsMan);
#ifdef SKIP_ASM
float cPS2GraphicsMan::GetLastPictureWeight()
{
    return 1.0f - static_cast<float>(ScreenFade) * (1.0f / 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", InitTextures__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::InitTextures(int value)
{
    mTexMan->beginLoad(value);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadTextures__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::UploadTextures()
{
    mTexMan->layOutMemory(TextureMemory, TextureMemorySize, High8Memory, High8MemorySize);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PurgeTextures__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PurgeTextures()
{
    mTexMan->freeTextures();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AddTexture__15cPS2GraphicsManPC5SHAPEPCc14eGMTexLockType);
#ifdef SKIP_ASM
// Makes a texture from a shape: 8 bit shapes take their palette from the image that follows them.
int cPS2GraphicsMan::AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType)
{
    int texelFormat = GM_TEXEL_ARGB8888;
    int clutFormat = GM_CLUT_NONE;
    const char* clut = 0;
    switch (shape->type) {
    case SHAPETYPE_8BIT: {
        texelFormat = GM_TEXEL_INDEX8;
        clut = reinterpret_cast<const char*>(nextShape(shape) + 1);
        clutFormat = GM_CLUT_ARGB8888;
        break;
    }
    case SHAPETYPE_16BIT:
        texelFormat = GM_TEXEL_ARGB1555;
        break;
    case SHAPETYPE_32BIT:
        texelFormat = GM_TEXEL_ARGB8888;
        break;
    }
    return AddTexture(reinterpret_cast<const char*>(shape + 1), name, shape->width, shape->height,
                      shape->mipmaps, texelFormat, clutFormat, clut, lockType);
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
#ifdef SKIP_ASM
// The size a refpacked block unpacks to (three bytes, high byte first).
static inline int unpackedSize(const unsigned char* packed)
{
    int size = 0;
    int n = 3;
    packed += 2;
    while (n--) {
        size = (size << 8) + *packed++;
    }
    return size;
}

// Replaces a texture's pixels with a shape's. A refpacked shape is unpacked into a temporary copy first.
void cPS2GraphicsMan::SetNewTextureData(int textureId, const SHAPE* shape)
{
    const char* clut = (*reinterpret_cast<const int*>(shape) & 0xFFFFFF00) && nextShape(shape)
                           ? reinterpret_cast<const char*>(nextShape(shape) + 1)
                           : 0;
    if (reinterpret_cast<const unsigned char*>(shape + 1)[0] == 0x10 &&
        reinterpret_cast<const unsigned char*>(shape + 1)[1] == 0xFB) {
        // The size the block unpacks to: three bytes, high byte first.
        const unsigned char* sizeBytes = reinterpret_cast<const unsigned char*>(shape + 1) + 2;
        int unpackedSize = 0;
        int n = 3;
        while (n--) {
            unpackedSize = (unpackedSize << 8) + *sizeBytes++;
        }
        int size = unpackedSize + sizeof(SHAPE);
        SHAPE* buffer = static_cast<SHAPE*>(REAL__MEM_alloc("unpack", size, MEMF_FROMTOP));
        if (buffer) {
            MEM_fill(buffer, 0, size);
        }
        MEM_move(buffer, shape, sizeof(SHAPE));
        REF_decode(shape + 1, buffer + 1, 1);
        buffer->type &= 0x7F; // no longer packed
        mTexMan->SetNewTextureData(reinterpret_cast<const char*>(buffer + 1), clut, textureId);
        REAL__MEM_free(buffer);
    } else {
        mTexMan->SetNewTextureData(reinterpret_cast<const char*>(shape + 1), clut, textureId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetNewTextureData__15cPS2GraphicsManiPCcT2);
#ifdef SKIP_ASM
// Replaces a texture's pixels with those of an image in memory (its header, then the pixels), with a separate palette.
void cPS2GraphicsMan::SetNewTextureData(int textureId, const char* data, const char* clut)
{
    const SHAPE* shape = reinterpret_cast<const SHAPE*>(data);
    if (reinterpret_cast<const unsigned char*>(shape + 1)[0] == 0x10 &&
        reinterpret_cast<const unsigned char*>(shape + 1)[1] == 0xFB) {
        // The size the block unpacks to: three bytes, high byte first.
        const unsigned char* sizeBytes = reinterpret_cast<const unsigned char*>(shape + 1) + 2;
        int unpackedSize = 0;
        int n = 3;
        while (n--) {
            unpackedSize = (unpackedSize << 8) + *sizeBytes++;
        }
        int size = unpackedSize + sizeof(SHAPE);
        SHAPE* buffer = static_cast<SHAPE*>(REAL__MEM_alloc("unpack", size, MEMF_FROMTOP));
        if (buffer) {
            MEM_fill(buffer, 0, size);
        }
        MEM_move(buffer, shape, sizeof(SHAPE));
        REF_decode(shape + 1, buffer + 1, 1);
        buffer->type &= 0x7F; // no longer packed
        mTexMan->SetNewTextureData(reinterpret_cast<const char*>(buffer + 1), clut, textureId);
        REAL__MEM_free(buffer);
    } else {
        mTexMan->SetNewTextureData(reinterpret_cast<const char*>(shape + 1), clut, textureId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", LockFrameToTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// Points the GS at a texture so later drawing goes into it.
bool cPS2GraphicsMan::LockFrameToTexture(int textureId)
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
    start[0] = DMA_CNT(5);
    start[1] = 0;
    start[2] = VIF_CODES(0, VIF_FLUSHA);
    start[3] = VIF_CODES(0, VIF_DIRECT(4));
    start[4] = SCE_GIF_SET_TAG(3, 1, 0, 0, SCE_GIF_PACKED, 1);
    start[5] = GIF_ADDRESS_DATA;
    start[6] = SCE_GS_SET_FRAME(FrameBufferPage, FrameBufferWidth, mFramePSM, 0);
    start[7] = SCE_GS_FRAME_1;
    start[8] = SCE_GS_SET_SCISSOR(Scissor.X, Scissor.X + (Scissor.W - 1), Scissor.Y, Scissor.Y + (Scissor.H - 1));
    start[9] = SCE_GS_SCISSOR_1;
    start[10] = SCE_GS_SET_XYOFFSET((0x800 - (FrameWidth >> 1)) << 4, (0x800 - (FrameHeight >> 1)) << 4);
    start[11] = SCE_GS_XYOFFSET_1;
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

#ifdef SKIP_ASM
// Stands before ComputeNetMatrix, which has to stay a call here.
inline int cPS2GraphicsMan::CalcSortZ(const t4Vector& point)
{
    ComputeNetMatrix();
    return vu0CalcSortZ(point, CurrentNetMatrix, SortZScale);
}

// Rebuilds the matrices that depend on the view when it has changed.
inline void cPS2GraphicsMan::ComputeNetMatrix()
{
    if (!NetMatrixValid) {
        NetMatrixValid = 1;
        ScreenNetMatrix = *CurrentView * ScreenMatrix;
        ViewMatrix = *CurrentView;
        GuardBandMatrix = ViewMatrix * GuardBandProjMatrix;
        CurrentNetMatrix = ViewMatrix * ProjMatrix;
        mDrawStateMan->SelectViewState(&ViewMatrix);
        mDrawStateMan->SetScissor(&Scissor);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetScreenCoord__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// pos in whole screen pixels from the frame buffer's top left (the GS window is centred on 2048, 2048), with the
// depth clamped to 24 bits.
t4Vector cPS2GraphicsMan::GetScreenCoord(const t4Vector& pos)
{
    ComputeNetMatrix();
    t4Vector point = ProjectToScreen(pos);
    point.x() = EA::Math::floatToInt(point.x() - (2048.0f - (FrameWidth >> 1)));
    point.y() = EA::Math::floatToInt(point.y() - (2048.0f - (FrameHeight >> 1)));
    point.z() = bracket(0, EA::Math::floatToInt(point.z()), 0xFFFFFF);
    return point;
}
#endif

// Descriptive name: clips the box through the matrix on VU0: 1 when it is outside, else 2 or 0 by the micro code's other result.
static inline int clipBox(const t4Vector& min, const t4Vector& max, const t4Matrix& matrix)
{
    int vi1;
    int vi2;
    vu0ClipBox(min, max, matrix, vi1, vi2);
    int result = GM_CLIPCODE_OUTSIDE;
    if (vi2 == 0) {
        result = vi1 != 0 ? GM_CLIPCODE_CROSSING : GM_CLIPCODE_INSIDE;
    }
    return result;
}

INCLUDE_ASM("render/ps2graphicsman", ClipBoxToView__15cPS2GraphicsManRC8t4VectorT1);
#ifdef SKIP_ASM
int cPS2GraphicsMan::ClipBoxToView(const t4Vector& min, const t4Vector& max)
{
    ComputeNetMatrix();
    return clipBox(min, max, CurrentNetMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoundBox__15cPS2GraphicsManRC8t4VectorT1RC8t4Matrix);
#ifdef SKIP_ASM
int cPS2GraphicsMan::ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform)
{
    return clipBox(min, max, transform);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipBoxToGuardBand__15cPS2GraphicsManRC8t4VectorT1);
#ifdef SKIP_ASM
int cPS2GraphicsMan::ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max)
{
    return clipBox(min, max, GuardBandMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToScreen__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
t4Vector cPS2GraphicsMan::ProjectToScreen(const t4Vector& v)
{
    return vu0ProjectToScreen(v, CurrentNetMatrix, ScreenScale, ScreenOffset);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ProjectToClip__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
t4Vector cPS2GraphicsMan::ProjectToClip(const t4Vector& v)
{
    return vu0ProjectToClip(v, CurrentNetMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderModel__15cPS2GraphicsManPC12tModelRecordPC20tMaterialBlockRecordRC8t4MatrixPC8t4MatrixT4PC8t2Vector);
#ifdef SKIP_ASM
// A model that isn't animated gets its meshes' matrices from their parents', unless it's a single mesh with the identity matrix.
// The packet per context: the mesh matrix and the texture matrices for VU1, then a call to the context's own packet.
void cPS2GraphicsMan::RenderModel(const tModelRecord* model, const tMaterialBlockRecord* materials,
                                  const t4Matrix& transform, const t4Matrix* texMats, const t4Matrix* animMats,
                                  const t2Vector* uvOffset)
{
    int i;
    t4Matrix matrix;
    t4Vector scale;
    ComputeNetMatrix();
    tDrawState* state = mCurrentDrawState;
    if (state->Shader != SHADER_MODEL || state->ShaderPacket != 0) {
        state->Shader = SHADER_MODEL;
        state->ShaderPacket = 0;
        mDrawStateDirty = true;
    }
    const tMaterialID* materialList = materials->Materials;
    const t4Matrix* meshMats = animMats;
    SetBlendMode(GM_BLEND_ALPHA);
    scale = t4Vector(model->Scale.Vector.X, model->Scale.Vector.Y, model->Scale.Vector.Z, 1.0f);
    t4Matrix bones[24];
    if (!animMats) {
        const tModelMesh* mesh = model->m_Meshes;
        matrix = transform.scale(scale);
        if (model->m_iNumMeshes >= 2 || mesh->Matrix != &t4Matrix::Identity) {
            meshMats = bones;
            for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
                if (mesh->Parent != -1) {
                    bones[i] = *mesh->Matrix * meshMats[mesh->Parent];
                } else {
                    bones[i] = *mesh->Matrix;
                }
            }
        }
    }
    const tModelMesh* mesh = model->m_Meshes;
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        const tPS2Mesh* data = mesh->MeshLodHi;
        if (!data || !data->NumContexts) {
            continue;
        }
        if (meshMats) {
            matrix = meshMats[i].scale(scale) * transform;
        }
        for (int j = 0; j < data->NumContexts; j++) {
            const tPS2MeshContext* context = data->Contexts[j];
            const tMaterialRecord* material = materialList[context->MaterialIndex].m_pMaterial;
            SetTexture(material->Textures[0], 0);
            if (material->Flags & MATERIAL_SORTED) {
                if (ModelSort) {
                    SetAlphaSort(GM_ALPHASORT_KEY, CalcSortZ(transform.getOffset()));
                } else {
                    SetAlphaSort(GM_ALPHASORT_KEY, 1);
                }
            } else if (material->Flags & MATERIAL_BLENDED) {
                SetAlphaSort(GM_ALPHASORT_SECOND, 0);
            } else {
                SetAlphaSort(GM_ALPHASORT_FIRST, 0);
            }
            if (uvOffset) {
                unsigned long* uvPacket = context->UVOffsetPacket;
                uvPacket[0] = VIF_CODES(VIF_STMOD(1), VIF_STROW);
                uvPacket[1] = static_cast<long>(static_cast<int>(uvOffset->Vector.X * 4096.0f)) |
                              static_cast<long>(static_cast<int>(uvOffset->Vector.Y * 4096.0f)) << 32;
            }
            unsigned long* start = VifPtr;
            const unsigned long* longs = reinterpret_cast<const unsigned long*>(&matrix);
            const unsigned long* texLongs = reinterpret_cast<const unsigned long*>(&texMats[0]);
            const unsigned long* texLongs2 = reinterpret_cast<const unsigned long*>(&texMats[1]);
            start[0] = DMA_CNT(12);
            start[1] = 0;
            start[2] = 0;
            start[3] = VIF_CODES(0, VIF_UNPACK(11, VIF_TOPS));
            start[4] = longs[0];
            start[5] = longs[1];
            start[6] = longs[2];
            start[7] = longs[3];
            start[8] = longs[4];
            start[9] = longs[5];
            start[10] = longs[6];
            start[11] = longs[7];
            start[12] = texLongs[0];
            start[13] = texLongs[1];
            start[14] = texLongs[2];
            start[15] = texLongs[3];
            start[16] = texLongs[4];
            start[17] = texLongs[5];
            start[18] = texLongs2[0];
            start[19] = texLongs2[1];
            start[20] = texLongs2[2];
            start[21] = texLongs2[3];
            start[22] = texLongs2[4];
            start[23] = texLongs2[5];
            start[24] = texLongs2[6];
            start[25] = texLongs2[7];
            start[26] = DMA_TAG(DMA_CALL(0), context->Data);
            start[27] = 0;
            AddDMAToWorld(start, start + 28, false);
            VifPtr += 30;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetMeshQuad__15cPS2GraphicsManPC8tPS2MeshP8t3VectorT2P8t2Vector);
#ifdef SKIP_ASM
// Unpacks the four corners of a mesh's first context: vertices, normals and UVs (4.12 fixed point).
void cPS2GraphicsMan::GetMeshQuad(const tPS2Mesh* mesh, t3Vector* verts, t3Vector* normals, t2Vector* uvs)
{
    const char* data = mesh->Contexts[0]->Data;
    const short* packedUvs = reinterpret_cast<const short*>(data + 0x90);
    const short* packedNormals = reinterpret_cast<const short*>(data + 0xD0);
    const short* packedVerts = reinterpret_cast<const short*>(data + 0x100);
    for (int i = 0; i < 4; i++) {
        verts->Vector.X = packedVerts[0] * (1.0f / 32767.0f);
        verts->Vector.Y = packedVerts[1] * (1.0f / 32767.0f);
        verts->Vector.Z = packedVerts[2] * (1.0f / 32767.0f);
        packedVerts += 3;
        verts++;
        normals->Vector.X = packedNormals[0] * (1.0f / 32767.0f);
        normals->Vector.Y = packedNormals[1] * (1.0f / 32767.0f);
        normals->Vector.Z = packedNormals[2] * (1.0f / 32767.0f);
        packedNormals += 3;
        normals++;
        uvs->Vector.X = packedUvs[0] * (1.0f / 4096.0f);
        uvs->Vector.Y = packedUvs[1] * (1.0f / 4096.0f);
        packedUvs += 2;
        uvs++;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderParticleEmitter__15cPS2GraphicsManRC16tParticleEmitter);
#ifdef SKIP_ASM
// Sends the emitter to VU1 and runs the particle program on it.
void cPS2GraphicsMan::RenderParticleEmitter(const tParticleEmitter& emitter)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Shader != SHADER_PARTICLES || state->ShaderPacket != 0) {
        state->Shader = SHADER_PARTICLES;
        state->ShaderPacket = 0;
        mDrawStateDirty = true;
    }
    SetAlphaSort(GM_ALPHASORT_KEY, 0);
    unsigned long* start = VifPtr;
    *VifPtr++ = DMA_CNT(23);
    *VifPtr++ = 0;
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_UNPACK(20, VIF_TOPS));
    copyQuadwords(VifPtr, reinterpret_cast<const unsigned long*>(&emitter), 20);
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_MSCAL(reinterpret_cast<unsigned int>(D_0) >> 3));
    *VifPtr++ = VIF_CODES(0, VIF_FLUSHA);
    *VifPtr++ = 0;
    unsigned long* end = VifPtr;
    VifPtr += 2;
    ComputeNetMatrix();
    AddDMAToWorld(start, end, false);
    SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    setShader(mCurrentDrawState, mDrawStateDirty, SHADER_NONE, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderSnowBoxFlakes__15cPS2GraphicsManRC12tSnowBoxData);
#ifdef SKIP_ASM
// Sends the snow box to VU1 and runs the flake program on it.
void cPS2GraphicsMan::RenderSnowBoxFlakes(const tSnowBoxData& data)
{
    tDrawState* state = mCurrentDrawState;
    if (state->Shader != SHADER_SNOW || state->ShaderPacket != 0) {
        state->Shader = SHADER_SNOW;
        state->ShaderPacket = 0;
        mDrawStateDirty = true;
    }
    SetAlphaSort(GM_ALPHASORT_KEY, 0);
    unsigned long* start = VifPtr;
    *VifPtr++ = DMA_CNT(12);
    *VifPtr++ = 0;
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_UNPACK(9, VIF_TOPS));
    copyQuadwords(VifPtr, reinterpret_cast<const unsigned long*>(&data), 9);
    *VifPtr++ = 0;
    *VifPtr++ = VIF_CODES(0, VIF_MSCAL(reinterpret_cast<unsigned int>(D_0) >> 3));
    *VifPtr++ = VIF_CODES(0, VIF_FLUSHA);
    *VifPtr++ = 0;
    unsigned long* end = VifPtr;
    VifPtr += 2;
    ComputeNetMatrix();
    AddDMAToWorld(start, end, false);
    SetAlphaSort(GM_ALPHASORT_FIRST, 0);
    setShader(mCurrentDrawState, mDrawStateDirty, SHADER_NONE, 0);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderLineStrip__15cPS2GraphicsManiPC9tBxVertexi);
#ifdef SKIP_ASM
// Descriptive name: the line from the vertex before vertex to vertex itself, for ClipLineSegment.
#define SET_LINE_SEGMENT(ends, points, codes, previous, previousCode, vertex, point, code) \
    { \
        points[0] = previous; \
        ends[0] = (vertex)[-1]; \
        codes[0] = previousCode; \
        points[1] = point; \
        ends[1] = *(vertex); \
        codes[1] = code; \
    }

// Draws a line strip through the vertices' positions, clipped to the bounds ScreenMin to ScreenMax: a segment inside
// continues the open strip, one entering or leaving is clipped, and one crossing the bounds with both ends outside is
// drawn as a strip of its own.
void cPS2GraphicsMan::RenderLineStrip(int numVertices, const tBxVertex* vertices, int)
{
    ComputeNetMatrix();
    t4Vector previous;
    int previousCode = -1;
    cLineBuilder builder(VifPtr);
    for (int i = 0; i < numVertices; i++, vertices++) {
        t4Vector point = ScreenNetMatrix * vertices->Position;
        point.w() = 1.0f / point.w();
        point.x() *= point.w();
        point.y() *= point.w();
        int code = projOutCode(point);
        if (code == 0) {
            if (previousCode == 0) {
                builder.AddVertex(*vertices, point);
            } else if (i != 0) {
                tBxVertex ends[2];
                t4Vector points[2];
                int codes[2];
                SET_LINE_SEGMENT(ends, points, codes, previous, previousCode, vertices, point, code);
                ClipLineSegment(ends, points, codes);
                builder.BeginStrip(ends[0], points[0]);
                builder.AddVertex(*vertices, point);
            } else {
                builder.BeginStrip(*vertices, point);
            }
        } else if (previousCode == 0) {
            tBxVertex ends[2];
            t4Vector points[2];
            int codes[2];
            SET_LINE_SEGMENT(ends, points, codes, previous, previousCode, vertices, point, code);
            ClipLineSegment(ends, points, codes);
            builder.AddVertex(ends[1], points[1]);
        } else if ((previousCode & code) == 0) {
            tBxVertex ends[2];
            t4Vector points[2];
            int codes[2];
            SET_LINE_SEGMENT(ends, points, codes, previous, previousCode, vertices, point, code);
            if (ClipLineSegment(ends, points, codes)) {
                builder.BeginStrip(ends[0], points[0]);
                builder.AddVertex(ends[1], points[1]);
            }
        }
        previous = point;
        previousCode = code;
    }
}
#endif

#ifdef SKIP_ASM
inline cLineBuilder::cLineBuilder(unsigned long*& packet)
{
    mppPacket = &packet;
    DMATag = 0;
    CurrentPrim = 0;
}

// Closes the packet and queues it with the current draw state.
inline cLineBuilder::~cLineBuilder()
{
    if (DMATag != 0) {
        if (CurrentPrim != 0) {
            // Pad the packet to a quadword and write the open strip's tags (its vertex count in the GIF tag).
            if (StripLen & 1) {
                *(*mppPacket)++ = 0;
            }
            *CurrentPrim++ = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 1);
            *CurrentPrim++ = SCE_GS_PRIM;
            *CurrentPrim++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 1, 0, 0, 1, 0, 0, 0, 0);
            *CurrentPrim++ = 0;
            *CurrentPrim++ = SCE_GIF_SET_TAG(StripLen, 1, 0, 0, SCE_GIF_REGLIST, 3);
            *CurrentPrim++ = 0x521; // RGBAQ, ST, XYZ2
        }
        unsigned long* header = DMATag;
        unsigned long* end = *mppPacket;
        *mppPacket += 2;
        int qwc = (end - header) / 2;
        header[0] = DMA_CNT(qwc - 1);
        header[1] = 0;
        header[2] = 0;
        header[3] = VIF_CODES(0, VIF_DIRECT(qwc - 2));
        static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->AddDMAToWorld(DMATag, end, false);
    }
}

// RGBAQ, ST and XYZ for one vertex (pos.W is Q).
inline void cLineBuilder::AddVertex(const tBxVertex& vertex, const t4Vector& pos)
{
    union {
        float f;
        int i;
    } q, us, ut;
    q.f = pos.Vector.W;
    *(*mppPacket)++ = vertex.R | static_cast<unsigned long>(vertex.G) << 8 |
                      static_cast<unsigned long>(vertex.B) << 16 | static_cast<unsigned long>(vertex.A) << 24 |
                      static_cast<unsigned long>(q.i) << 32;
    us.f = vertex.U * pos.Vector.W;
    ut.f = vertex.V * pos.Vector.W;
    *(*mppPacket)++ = static_cast<unsigned long>(us.i) | (static_cast<unsigned long>(ut.i) << 32);
    *(*mppPacket)++ = static_cast<int>(pos.Vector.X) |
                      static_cast<unsigned long>(static_cast<int>(pos.Vector.Y)) << 16 |
                      static_cast<unsigned long>(static_cast<int>(pos.Vector.Z * pos.Vector.W)) << 32;
    StripLen++;
}

inline void cLineBuilder::BeginStrip(const tBxVertex& vertex, const t4Vector& pos)
{
    if (DMATag == 0) {
        DMATag = *mppPacket;
        *mppPacket += 4;
    } else if (CurrentPrim != 0) {
        // Pad the packet to a quadword and write the open strip's tags (its vertex count in the GIF tag).
        if (StripLen & 1) {
            *(*mppPacket)++ = 0;
        }
        *CurrentPrim++ = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 1);
        *CurrentPrim++ = SCE_GS_PRIM;
        *CurrentPrim++ = SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 1, 0, 0, 1, 0, 0, 0, 0);
        *CurrentPrim++ = 0;
        *CurrentPrim++ = SCE_GIF_SET_TAG(StripLen, 1, 0, 0, SCE_GIF_REGLIST, 3);
        *CurrentPrim++ = 0x521; // RGBAQ, ST, XYZ2
    }
    CurrentPrim = *mppPacket;
    StripLen = 0;
    *mppPacket += 6;
    AddVertex(vertex, pos);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DrawSphere__15cPS2GraphicsManRC8t4VectorfRC5tARGBi);
#ifdef SKIP_ASM
// Draws a sphere as a circle facing the camera, 16 points round (fewer with distance, or every detail-th), as an
// untextured line strip in view space. Nothing beyond 3000 units.
void cPS2GraphicsMan::DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail)
{
    t4Matrix view = GetView();
    t4Vector viewCenter = view * center;
    if (3000.0f < viewCenter.z()) {
        return;
    }
    int step;
    if (detail > 0) {
        step = detail;
    } else if (2000.0f < viewCenter.z()) {
        step = 4;
    } else if (750.0f < viewCenter.z()) {
        step = 2;
    } else {
        step = 1;
    }
    static t4Vector circle[16] = {
        t4Vector(0.0f, 1.0f, 0.0f, 0.0f),
        t4Vector(0.38f, 0.92f, 0.0f, 0.0f),
        t4Vector(0.71f, 0.71f, 0.0f, 0.0f),
        t4Vector(0.92f, 0.38f, 0.0f, 0.0f),
        t4Vector(1.0f, 0.0f, 0.0f, 0.0f),
        t4Vector(0.92f, -0.38f, 0.0f, 0.0f),
        t4Vector(0.71f, -0.71f, 0.0f, 0.0f),
        t4Vector(0.38f, -0.92f, 0.0f, 0.0f),
        t4Vector(0.0f, -1.0f, 0.0f, 0.0f),
        t4Vector(-0.38f, -0.92f, 0.0f, 0.0f),
        t4Vector(-0.71f, -0.71f, 0.0f, 0.0f),
        t4Vector(-0.92f, -0.38f, 0.0f, 0.0f),
        t4Vector(-1.0f, 0.0f, 0.0f, 0.0f),
        t4Vector(-0.92f, 0.38f, 0.0f, 0.0f),
        t4Vector(-0.71f, 0.71f, 0.0f, 0.0f),
        t4Vector(-0.38f, 0.92f, 0.0f, 0.0f),
    };
    SetTexture(-1, 0);
    SetBlendMode(GM_BLEND_OPAQUE);
    PushView();
    IdentityView();
    tBxVertex vertices[17];
    int count = 0;
    for (int i = 0; i < 16; i += step) {
        vertices[count].R = static_cast<int>(colour.R * 128.0f);
        vertices[count].G = static_cast<int>(colour.G * 128.0f);
        vertices[count].B = static_cast<int>(colour.B * 128.0f);
        vertices[count].A = static_cast<int>(colour.A * 128.0f);
        t4Vector point = viewCenter + radius * circle[i];
        vertices[count].Position = point;
        count++;
    }
    vertices[count].R = static_cast<int>(colour.R * 128.0f);
    vertices[count].G = static_cast<int>(colour.G * 128.0f);
    vertices[count].B = static_cast<int>(colour.B * 128.0f);
    vertices[count].A = static_cast<int>(colour.A * 128.0f);
    t4Vector point = viewCenter + radius * circle[0];
    vertices[count].Position = point;
    count++;
    RenderLineStrip(count, vertices, 0);
    SetBlendMode(GM_BLEND_OPAQUE);
    PopView();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GSInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
// The start of a vertical blank (interrupt 2); arg is the manager.
int GSInterruptHandler(int cause, void* arg, void* addr)
{
    if (cause != INTC_VBLANK_START) {
        EE_BREAK(0, 0);
    }
    static_cast<cPS2GraphicsMan*>(arg)->OnGSInterrupt();
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnGSInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::OnGSInterrupt()
{
    FlipWaitCount++;
    if (KickState == KICK_WAITING_FOR_FLIP && FlipWaitCount >= MinFlipWait) {
        KickState = KICK_FLIP;
        FlipWaitCount = 0;
        iSignalSema(SemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DMAInterruptHandler__FiPvT1);
#ifdef SKIP_ASM
// The end of a transfer on DMA channel 1 (VIF1); arg is the manager.
int DMAInterruptHandler(int channel, void* arg, void* addr)
{
    if (channel != DMAC_VIF1) {
        EE_BREAK(0, 0);
    }
    static_cast<cPS2GraphicsMan*>(arg)->OnDMAInterrupt();
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", OnDMAInterrupt__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::OnDMAInterrupt()
{
    if (KickState == KICK_SENDING_FRAME) {
        KickState = KICK_FRAME_SENT;
        iSignalSema(SemaId);
    } else if (KickState == KICK_SENDING_LENS_FX) {
        KickState = KICK_WAITING_FOR_FLIP;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IsFrameReady__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::IsFrameReady()
{
    if (VifBufState[CurrentVifBuf] == VIFBUF_FREE || VifBufState[CurrentVifBuf] == VIFBUF_FILLING) {
        if (VifBufState[CurrentVifBuf] == VIFBUF_FREE) {
            VifBufState[CurrentVifBuf] = VIFBUF_FILLING;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", isRenderThreadIdle__15cPS2GraphicsMan);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::isRenderThreadIdle()
{
    if (KickState != KICK_IDLE) {
        return false;
    }
    DeleteQueuedObjects(1);
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RenderThreadEntry__15cPS2GraphicsManPv);
#ifdef SKIP_ASM
int cPS2GraphicsMan::RenderThreadEntry(void* arg)
{
    return static_cast<cPS2GraphicsMan*>(arg)->RunDmaKickThread();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RunDmaKickThread__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::RunDmaKickThread()
{
    for (;;) {
        WaitSema(SemaId);
        WaitSema(FrameSemaId);
        if (KickState == KICK_FLIP) {
            VifBufState[ActiveVifBuf] = VIFBUF_FREE;
            KickState = KICK_IDLE;
            FlipDisplayBuffers(true, false);
        }
        if (KickState == KICK_IDLE && VifBufState[ReadyVifBuf] == VIFBUF_READY) {
            ActiveVifBuf = ReadyVifBuf;
            VifBufState[ActiveVifBuf] = VIFBUF_SENDING;
            KickState = KICK_SENDING_FRAME;
            FlushCache(0);
            *D1_TADR = reinterpret_cast<int>(ReadyVifChain);
            *D1_CHCR = 0x185; // start: a chain from memory, stopping at tags with an interrupt
        } else if (KickState == KICK_FRAME_SENT) {
            ActiveVifHead[0] = DMA_END(0);
            ActiveVifHead[1] = 0;
            if (m_lensFxCallback) {
                m_lensFxCallback(m_lensFxCallbackArg);
            }
            KickState = KICK_SENDING_LENS_FX;
            FlushCache(0);
            *D1_TADR = reinterpret_cast<int>(ActiveVifHead);
            *D1_CHCR = 0x185; // start: a chain from memory, stopping at tags with an interrupt
        }
        SignalSema(FrameSemaId);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", FlipDisplayBuffers__15cPS2GraphicsManbb);
#ifdef SKIP_ASM
// Descriptive name: the packet that FlipDisplayBuffers sends.
static unsigned long gFlipPacket[500] __attribute__((aligned(16)));

// Does not match yet, see doc/problematic_functions.md.
// Shows the frame that was drawn and gets the frame buffer ready for the next one. Unless the filter is off, the frame is
// copied to the other buffer, which applies the brightness. In widescreen the bars above and below the picture are black.
void cPS2GraphicsMan::FlipDisplayBuffers(bool enable1, bool waitVsync)
{
    FrameCount++;
    if (!FilterEnabled && (FrameCount & 1)) {
        FrameBufferPage = FrameBufferBase;
        DisplayBufferPage = DisplayBufferBase;
    } else {
        FrameBufferPage = DisplayBufferBase;
        DisplayBufferPage = FrameBufferBase;
    }

    while (*D1_CHCR & DMA_BUSY) {
    }
    while (*D2_CHCR & DMA_BUSY) {
    }
    while (*VIF1_STAT & VIF1_BUSY) {
    }
    while ((*GS_CSR & GS_CSR_FIFO) != GS_CSR_FIFO_EMPTY) {
    }
    if (waitVsync) {
        *GS_CSR = GS_CSR_VSINT;
        while (!(*GS_CSR & GS_CSR_VSINT)) {
        }
        *GS_CSR;
    }

    // PMODE: EN1, MMOD, ALP 0xFF
    *GS_PMODE =
        static_cast<unsigned long>(enable1) | (1UL << 5) | (0xFFUL << 8);
    // SMODE2: INT, FFMD
    *GS_SMODE2 =
        static_cast<unsigned long>(Interlace) | (static_cast<unsigned long>(FieldMode) << 1);
    // DISPFB1: FBP, FBW, PSM
    *GS_DISPFB1 =
        static_cast<unsigned long>(static_cast<unsigned int>(DisplayBufferPage)) |
        (static_cast<unsigned long>(FrameBufferWidth) << 9) | (static_cast<unsigned long>(mFramePSM) << 15);
    // DISPLAY1: DX, DY, MAGH, MAGV, DW, DH
    int fieldScale;
    if (Interlace != 0) {
        fieldScale = FieldMode == 1 ? 2 : 1;
    } else {
        fieldScale = 1;
    }
    *GS_DISPLAY1 =
        641UL | (50UL << 12) | (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagH)) << 23) |
        (static_cast<unsigned long>(static_cast<unsigned int>(DisplayMagV)) << 27) | (2560UL << 32) |
        (static_cast<unsigned long>((FrameHeight - 1) * fieldScale) << 44);
    *GS_BGCOLOR = 0;

    unsigned long* start = gFlipPacket;
    unsigned long* p = start;
    if (FilterEnabled) {
        // Copy the drawn frame into the display buffer
        p[0] = SCE_GIF_SET_TAG(9, 0, 0, 0, SCE_GIF_PACKED, 1);
        p[1] = GIF_ADDRESS_DATA;
        p[2] = SCE_GS_SET_FRAME(static_cast<unsigned int>(DisplayBufferPage), FrameBufferWidth, mFramePSM, 0);
        p[3] = SCE_GS_FRAME_1;
        p[4] = SCE_GS_SET_TEX1(1, 0, 1, 1, 0, 0, 0);
        p[5] = SCE_GS_TEX1_1;
        p[6] = SCE_GS_SET_TEX0(FrameBufferPage << 5, FrameBufferWidth, mFramePSM, 10, 9, 0, 0, 0, 0, 0, 0, 0);
        p[7] = SCE_GS_TEX0_1;
        p[8] = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_ALWAYS, 0, 0, 0, 0, 1, SCE_GS_DEPTH_ALWAYS);
        p[9] = SCE_GS_TEST_1;
        p[10] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
        p[11] = SCE_GS_ALPHA_1;
        p[12] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
        p[13] = SCE_GS_CLAMP_1;
        p[14] = SCE_GS_SET_SCISSOR(0, FrameWidth - 1, 0, FrameHeight - 1);
        p[15] = SCE_GS_SCISSOR_1;
        p[16] = SCE_GS_SET_SCISSOR(0, FrameWidth - 1, 0, FrameHeight - 1);
        p[17] = SCE_GS_SCISSOR_2;
        p[18] = 0;
        p[19] = SCE_GS_TEXFLUSH;
        p[20] = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_REGLIST, 10);
        p[21] = 0x5353535310; // PRIM, RGBAQ, then UV and XYZ2 of four corners
        int blend = ScreenFade != 128;
        p[22] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 1, 1, 0, blend, 0, 1, 0, 0);
        p += 23;
        *p++ = static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(RGBScale[0]) * FilterBrightness)) |
               (static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(RGBScale[1]) * FilterBrightness))
                << 8) |
               (static_cast<unsigned long>(EA::Math::floatToInt(static_cast<float>(RGBScale[2]) * FilterBrightness))
                << 16) |
               (static_cast<unsigned long>(ScreenFade) << 24) | (static_cast<unsigned long>(floatBits(1.0f)) << 32);
        *p++ = 8UL << 16;
        *p++ = static_cast<unsigned long>((-(FrameWidth >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>((-(FrameHeight >> 1) << 4) + 0x7FF8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(FrameWidth << 4) | (static_cast<unsigned long>((FrameHeight << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((FrameWidth >> 1) << 4) + 0x7FF8) |
               (static_cast<unsigned long>(((FrameHeight >> 1) << 4) + 0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>((FrameHeight << 4) - 8) << 16;
        *p++ = static_cast<unsigned long>((-(FrameWidth >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((FrameHeight >> 1) << 4) + 0x7FE8) << 16) | (0x8000UL << 32);
        *p++ = static_cast<unsigned long>(FrameWidth << 4) | (static_cast<unsigned long>((FrameHeight << 4) - 8) << 16);
        *p++ = static_cast<unsigned long>(((FrameWidth >> 1) << 4) + 0x8000) |
               (static_cast<unsigned long>(((FrameHeight >> 1) << 4) + 0x7FF8) << 16) | (0x8000UL << 32);
    }

    // What the next frame is drawn with
    *p++ = SCE_GIF_SET_TAG(16, 1, 0, 0, SCE_GIF_PACKED, 1);
    *p++ = GIF_ADDRESS_DATA;
    *p++ = SCE_GS_SET_FRAME(FrameBufferPage, FrameBufferWidth, mFramePSM, 0);
    *p++ = SCE_GS_FRAME_1;
    *p++ = SCE_GS_SET_FRAME(FrameBufferPage, FrameBufferWidth, mFramePSM, 0);
    *p++ = SCE_GS_FRAME_2;
    *p++ = SCE_GS_SET_ZBUF(static_cast<unsigned int>(ZBufferPage), static_cast<unsigned int>(mZPSM) - 0x30, 0);
    *p++ = SCE_GS_ZBUF_1;
    *p++ = SCE_GS_SET_ZBUF(static_cast<unsigned int>(ZBufferPage), static_cast<unsigned int>(mZPSM) - 0x30, 0);
    *p++ = SCE_GS_ZBUF_2;
    *p++ = SCE_GS_SET_XYOFFSET((0x800 - (FrameWidth >> 1)) << 4, (0x800 - (FrameHeight >> 1)) << 4);
    *p++ = SCE_GS_XYOFFSET_1;
    *p++ = SCE_GS_SET_XYOFFSET((0x800 - (FrameWidth >> 1)) << 4, (0x800 - (FrameHeight >> 1)) << 4);
    *p++ = SCE_GS_XYOFFSET_2;
    *p++ = 0;
    *p++ = SCE_GS_FBA_1;
    *p++ = 0;
    *p++ = SCE_GS_FBA_2;
    *p++ = (128UL << 32) | 128; // the alpha of texels that have none
    *p++ = SCE_GS_TEXA;
    *p++ = 1;
    *p++ = SCE_GS_PRMODECONT;
    *p++ = 1;
    *p++ = SCE_GS_COLCLAMP;
    *p++ = static_cast<unsigned int>(DitherEnable);
    *p++ = SCE_GS_DTHE;
    *p++ = *reinterpret_cast<unsigned long*>(&DitherMatrix);
    *p++ = SCE_GS_DIMX;
    *p++ = 0;
    *p++ = SCE_GS_PABE;
    *p++ = 0;
    *p++ = SCE_GS_SCANMSK;
    *p++ = 0;
    *p++ = SCE_GS_TEXFLUSH;
    if (mTVDisplayFormat.mfTVYScale != 1.0f) {
        // Three rectangles: the bar above the picture, the picture and the bar below it
        int pictureHeight = static_cast<int>(mTVDisplayFormat.mfTVYScale * static_cast<float>(FrameHeight));
        int bar = (FrameHeight - pictureHeight) >> 1;
        int top = 0x800 - (FrameHeight >> 1);
        int left = 0x800 - (FrameWidth >> 1);
        int x0 = left << 4;
        int x1 = (FrameWidth + left) << 4;
        int y0 = top << 4;
        int y1 = (bar + top) << 4;
        int y2 = (bar + pictureHeight + top) << 4;
        int y3 = (bar + top + (FrameHeight - bar)) << 4;
        *p++ = SCE_GIF_SET_TAG(14, 1, 0, 0, SCE_GIF_PACKED, 1);
        *p++ = GIF_ADDRESS_DATA;
        *p++ = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_ALWAYS);
        *p++ = SCE_GS_TEST_1;
        *p++ = SCE_GS_PRIM_SPRITE;
        *p++ = SCE_GS_PRIM;
        *p++ = SCE_GS_SET_RGBAQ(0, 0, 0, 128, 0x3F800000);
        *p++ = SCE_GS_RGBAQ;
        *p++ = SCE_GS_SET_XYZ(x0, y0, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_SET_XYZ(x1, y1, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_PRIM_SPRITE;
        *p++ = SCE_GS_PRIM;
        *p++ = SCE_GS_SET_RGBAQ(ScreenClearColour | 0x80000000, 0, 0, 0, 0x3F800000);
        *p++ = SCE_GS_RGBAQ;
        *p++ = SCE_GS_SET_XYZ(x0, y1, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_SET_XYZ(x1, y2, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_PRIM_SPRITE;
        *p++ = SCE_GS_PRIM;
        *p++ = SCE_GS_SET_RGBAQ(0, 0, 0, 128, 0x3F800000);
        *p++ = SCE_GS_RGBAQ;
        *p++ = SCE_GS_SET_XYZ(x0, y2, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_SET_XYZ(x1, y3, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 10, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
        *p++ = SCE_GS_TEST_1;
    } else {
        int top = 0x800 - (FrameHeight >> 1);
        int left = 0x800 - (FrameWidth >> 1);
        int x0 = left << 4;
        int x1 = (FrameWidth + left) << 4;
        int y0 = top << 4;
        int y1 = (FrameHeight + top) << 4;
        *p++ = SCE_GIF_SET_TAG(6, 1, 0, 0, SCE_GIF_PACKED, 1);
        *p++ = GIF_ADDRESS_DATA;
        *p++ = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_ALWAYS);
        *p++ = SCE_GS_TEST_1;
        *p++ = SCE_GS_PRIM_SPRITE;
        *p++ = SCE_GS_PRIM;
        *p++ = SCE_GS_SET_RGBAQ(ScreenClearColour | 0x80000000, 0, 0, 0, 0x3F800000);
        *p++ = SCE_GS_RGBAQ;
        *p++ = SCE_GS_SET_XYZ(x0, y0, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_SET_XYZ(x1, y1, 0);
        *p++ = SCE_GS_XYZ2;
        *p++ = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 10, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
        *p++ = SCE_GS_TEST_1;
    }
    FlushCache(0);
    sendGifDma(gFlipPacket, (reinterpret_cast<unsigned int>(p) - reinterpret_cast<unsigned int>(start)) >> 4, 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", UploadImage__15cPS2GraphicsManiiiii);
#ifdef SKIP_ASM
bool cPS2GraphicsMan::UploadImage(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5)
{
    FlushCache(0);
    UploadImageRows(unknown5, FrameBufferPage << 5, unknown3, unknown4, FrameWidth, mFramePSM, unknown1, unknown2);
    return true;
}
#endif

INCLUDE_RODATA("render/ps2graphicsman", D_00393550);

INCLUDE_ASM("render/ps2graphicsman", UploadImageRows__15cPS2GraphicsManiiiiiiii);
#ifdef SKIP_ASM
// Uploads an image to GS memory, in chunks of at most 0x7FFF0 bytes, which is what one transfer can take. The packets are
// built in the scratchpad.
void cPS2GraphicsMan::UploadImageRows(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay)
{
    int bpr = 0;
    unsigned long* packet = reinterpret_cast<unsigned long*>(0x70000000);

    switch (psm) {
    case SCE_GS_PSMCT32:
        bpr = w << 2;
        break;
    case SCE_GS_PSMCT24:
        bpr = w * 3;
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
        bpr = w << 1;
        break;
    case SCE_GS_PSMT8:
        bpr = w;
        break;
    case SCE_GS_PSMT4:
        bpr = w >> 1;
        break;
    }

    // Wait for the GIF channel.
    while (*D2_CHCR & DMA_BUSY) {
    }

    do {
        int qwc;
        int rows = 0x7FFF0 / bpr;
        if (height < rows) {
            rows = height;
        }
        packet[0] = DMA_CNT(7);
        packet[1] = 0;
        packet[2] = SCE_GIF_SET_TAG(5, 0, 0, 0, SCE_GIF_PACKED, 1);
        packet[3] = GIF_ADDRESS_DATA;
        packet[4] = SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw >> 6, psm);
        packet[5] = SCE_GS_BITBLTBUF;
        packet[6] = SCE_GS_SET_TRXPOS(0, 0, dsax, dsay);
        packet[7] = SCE_GS_TRXPOS;
        packet[9] = SCE_GS_TRXREG;
        packet[10] = 0;
        packet[11] = SCE_GS_TEXFLUSH;
        packet[12] = 0;
        packet[13] = SCE_GS_TRXDIR;
        packet[8] = SCE_GS_SET_TRXREG(w, rows);
        height -= rows;
        qwc = (bpr * rows) >> 4;
        packet[14] = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0);
        packet[15] = 0;
        packet[16] = (height != 0 ? 3UL << 28 : 0) | qwc |
                     (static_cast<unsigned long>(static_cast<unsigned int>(src)) << 32);
        dsay += rows;
        packet[17] = 0;
        packet += 18;
        src += bpr * rows;
    } while (height != 0);

    sendGifChain(reinterpret_cast<void*>(0x70000000), 6);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ClipLineSegment__15cPS2GraphicsManP9tBxVertexP8t4VectorPi);
#ifdef SKIP_ASM
// Cuts a line's ends to the screen, one plane at a time (codes are the ends' outcodes); returns false if none of it is left.
bool cPS2GraphicsMan::ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes)
{
    int outside = codes[0] | codes[1];
    if (outside & OUT_NEAR) {
        float w0 = points[0].w();
        float plane = ScreenMin.w();
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & OUT_NEAR) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dy = t * (points[0].y() - points[1].y());
        float tv = t * points[1].w() / plane;
        points[k].x() = points[0].x() - dx;
        points[k].y() = points[0].y() - dy;
        points[k].z() = ScreenMin.z();
        points[k].w() = ScreenMin.w();
        vertices[k].U = vertices[0].U + tv * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + tv * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + tv * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + tv * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + tv * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + tv * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenMin.x()) {
            codes[k] |= OUT_LEFT;
        }
        if (points[k].x() > ScreenMax.x()) {
            codes[k] |= OUT_RIGHT;
        }
        if (points[k].y() < ScreenMin.y()) {
            codes[k] |= OUT_ABOVE;
        }
        if (points[k].y() > ScreenMax.y()) {
            codes[k] |= OUT_BELOW;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & OUT_FAR) {
        float w0 = points[0].w();
        float plane = ScreenMax.w();
        float t = (w0 - plane) / (w0 - points[1].w());
        int k = (codes[0] & OUT_FAR) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dy = t * (points[0].y() - points[1].y());
        float tv = t * points[1].w() / plane;
        points[k].x() = points[0].x() - dx;
        points[k].y() = points[0].y() - dy;
        points[k].z() = ScreenMax.z();
        points[k].w() = ScreenMax.w();
        vertices[k].U = vertices[0].U + tv * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + tv * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + tv * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + tv * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + tv * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + tv * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenMin.x()) {
            codes[k] |= OUT_LEFT;
        }
        if (points[k].x() > ScreenMax.x()) {
            codes[k] |= OUT_RIGHT;
        }
        if (points[k].y() < ScreenMin.y()) {
            codes[k] |= OUT_ABOVE;
        }
        if (points[k].y() > ScreenMax.y()) {
            codes[k] |= OUT_BELOW;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & OUT_ABOVE) {
        float t = (points[0].y() - ScreenMin.y()) / (points[0].y() - points[1].y());
        int k = (codes[0] & OUT_ABOVE) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = points[0].x() - dx;
        points[k].y() = ScreenMin.y();
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenMin.x()) {
            codes[k] |= OUT_LEFT;
        }
        if (points[k].x() > ScreenMax.x()) {
            codes[k] |= OUT_RIGHT;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & OUT_BELOW) {
        float t = (points[0].y() - ScreenMax.y()) / (points[0].y() - points[1].y());
        int k = (codes[0] & OUT_BELOW) == 0;
        float dx = t * (points[0].x() - points[1].x());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = points[0].x() - dx;
        points[k].y() = ScreenMax.y();
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
        if (points[k].x() < ScreenMin.x()) {
            codes[k] |= OUT_LEFT;
        }
        if (points[k].x() > ScreenMax.x()) {
            codes[k] |= OUT_RIGHT;
        }
        if (codes[0] & codes[1]) {
            return false;
        }
        outside = codes[0] | codes[1];
    }
    if (outside & OUT_LEFT) {
        float plane = ScreenMin.x();
        float t = (points[0].x() - plane) / (points[0].x() - points[1].x());
        int k = (codes[0] & OUT_LEFT) == 0;
        float dy = t * (points[0].y() - points[1].y());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = plane;
        points[k].y() = points[0].y() - dy;
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
    }
    if (outside & OUT_RIGHT) {
        float plane = ScreenMax.x();
        float t = (points[0].x() - plane) / (points[0].x() - points[1].x());
        int k = (codes[0] & OUT_RIGHT) == 0;
        float dy = t * (points[0].y() - points[1].y());
        float dz = t * (points[0].z() - points[1].z());
        float dw = t * (points[0].w() - points[1].w());
        points[k].x() = plane;
        points[k].y() = points[0].y() - dy;
        points[k].z() = points[0].z() - dz;
        points[k].w() = points[0].w() - dw;
        vertices[k].U = vertices[0].U + t * (vertices[1].U - vertices[0].U);
        vertices[k].V = vertices[0].V + t * (vertices[1].V - vertices[0].V);
        vertices[k].R = static_cast<int>(vertices[0].R + t * (vertices[1].R - vertices[0].R));
        vertices[k].G = static_cast<int>(vertices[0].G + t * (vertices[1].G - vertices[0].G));
        vertices[k].B = static_cast<int>(vertices[0].B + t * (vertices[1].B - vertices[0].B));
        vertices[k].A = static_cast<int>(vertices[0].A + t * (vertices[1].A - vertices[0].A));
        codes[k] = 0;
    }
    return true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __12cPS2GridMeshiiP15cPS2GraphicsMani);
#ifdef SKIP_ASM
// One block holds both packed vertex buffers and both strip arrays; mbOK says whether it was allocated.
cPS2GridMesh::cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags)
{
    m_pGfxMan = gfxMan;
    m_iWidth = width;
    m_iHeight = height;
    m_iNumStrip = height - 1;
    m_iStripLen = width * 2;
    int size = GetPacketSize(m_iNumStrip, m_iStripLen);
    int total = size * 2;
    total += m_iNumStrip * 32;
    char* mem = new ("GridMeshMem", flags) char[total];
    m_pMem = mem;
    if (mem == 0) {
        mbOK = false;
    } else {
        char* cursor = mem;
        mbOK = true;
        Packets[0] = cursor;
        cursor += size;
        Packets[1] = cursor;
        cursor += size;
        Strips[0] = reinterpret_cast<tGridStrip*>(cursor);
        cursor += m_iNumStrip * sizeof(tGridStrip);
        Strips[1] = reinterpret_cast<tGridStrip*>(cursor);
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
        for (int i = 0; i < m_iWidth; i++) {
            PackVertex(pAStrip->Verts, k, verts[row]);
            PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
            k += 2;
            row++;
            nextRow++;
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
        for (int i = 0; i < m_iWidth; i++) {
            PackUv(pAStrip->Uvs, k, uvs[row]);
            PackUv(pAStrip->Uvs, k + 1, uvs[nextRow]);
            k += 2;
            row++;
            nextRow++;
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3VectorT1);
#ifdef SKIP_ASM
// Packs each strip's two rows of vertices and colours, interleaved, into the buffer not in use.
void cPS2GridMesh::Update(t3Vector* verts, t3Vector* colours)
{
    int buffer = 0;
    if (m_ActiveHandle == 0) {
        buffer = 1;
    }
    for (int strip = 0; strip < m_iNumStrip; strip++) {
        int width = m_iWidth;
        tGridStrip* pAStrip = &Strips[buffer][strip];
        int row = strip * width;
        int nextRow = row + width;
        int k = 0;
        for (int i = 0; i < m_iWidth; i++) {
            PackColour(pAStrip->Colours, k, colours[row]);
            PackVertex(pAStrip->Verts, k, verts[row]);
            PackColour(pAStrip->Colours, k + 1, colours[nextRow]);
            PackVertex(pAStrip->Verts, k + 1, verts[nextRow]);
            k += 2;
            row++;
            nextRow++;
        }
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Update__12cPS2GridMeshP8t3VectorT1P8t2Vector);
#ifdef SKIP_ASM
// Packs each strip's two rows of vertices, colours and UVs, interleaved, into the buffer not in use, or into both the
// first time.
void cPS2GridMesh::Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs)
{
    int first = 0;
    if (m_ActiveHandle < 0) {
        m_ActiveHandle = 0;
        first = 1;
    }
    int buffer = 0;
    if (m_ActiveHandle == 0) {
        buffer = 1;
    }
    int strip;
    for (strip = 0; strip < m_iNumStrip; strip++) {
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
    if (first) {
        buffer = 1;
        for (strip = 0; strip < m_iNumStrip; strip++) {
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
    }
    m_bUpdate = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Render__12cPS2GridMeshPC8t4MatrixPC20tMaterialBlockRecordP8t4Matrix);
#ifdef SKIP_ASM
void cPS2GridMesh::Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix)
{
    Render(instanceMatrix, materials->Materials[0].m_pMaterial->Textures[0], textureMatrix);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", Render__12cPS2GridMeshPC8t4MatrixiP8t4Matrix);
#ifdef SKIP_ASM
// Shows the strip buffer that was updated last, then queues the grid: the instance's matrix, the texture's and a call to the
// current strip buffer.
void cPS2GridMesh::Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix)
{
    int update = m_bUpdate;
    Node->LastFrame = m_pGfxMan->FrameCount;
    if (update) {
        m_bUpdate = 0;
        m_ActiveHandle = (m_ActiveHandle + 1) & 1;
    }
    m_pGfxMan->ComputeNetMatrix();
    tDrawState* state = m_pGfxMan->mCurrentDrawState;
    if (state->Shader != SHADER_MODEL || state->ShaderPacket != 0) {
        state->Shader = SHADER_MODEL;
        state->ShaderPacket = 0;
        m_pGfxMan->mDrawStateDirty = true;
    }
    m_pGfxMan->SetBlendMode(GM_BLEND_ALPHA);
    m_pGfxMan->SetTexture(texture, 0);
    unsigned long* start = m_pGfxMan->VifPtr;
    const unsigned long* matrix = reinterpret_cast<const unsigned long*>(instanceMatrix);
    const unsigned long* uvMatrix = reinterpret_cast<const unsigned long*>(textureMatrix);
    start[0] = DMA_CNT(12);
    start[1] = 0;
    start[2] = 0;
    start[3] = VIF_CODES(0, VIF_UNPACK(11, VIF_TOPS));
    start[4] = matrix[0];
    start[5] = matrix[1];
    start[6] = matrix[2];
    start[7] = matrix[3];
    start[8] = matrix[4];
    start[9] = matrix[5];
    start[10] = matrix[6];
    start[11] = matrix[7];
    start[12] = uvMatrix[0];
    start[13] = uvMatrix[1];
    start[14] = uvMatrix[2];
    start[15] = uvMatrix[3];
    start[16] = uvMatrix[4];
    start[17] = uvMatrix[5];
    start[18] = uvMatrix[8];
    start[19] = uvMatrix[9];
    start[20] = uvMatrix[10];
    start[21] = uvMatrix[11];
    start[22] = uvMatrix[12];
    start[23] = uvMatrix[13];
    start[24] = uvMatrix[14];
    start[25] = uvMatrix[15];
    start[26] = DMA_TAG(DMA_CALL(0), Packets[m_ActiveHandle]);
    start[27] = 0;
    unsigned long* end = start + 28;
    m_pGfxMan->VifPtr = end + 2;
    m_pGfxMan->AddDMAToWorld(start, end, false);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetPacketSize__12cPS2GridMeshii);
#ifdef SKIP_ASM
// Splits the strips into chunks of at most 0xDD quadwords, then totals the DMA packet quadwords of one buffer.
int cPS2GridMesh::GetPacketSize(int numStrip, int stripLen)
{
    int step = stripLen * 3 + 1;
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
        int size = Chunks[NumChunks].Size + step;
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
#ifdef SKIP_ASM
// A VIF UNPACK code. With flg the address counts from the buffer that VU1 is not working on.
static inline unsigned int VifUnpackCode(int addr, int num, int flg, unsigned int cmd)
{
    return (addr | cmd) | ((num << 16) | (flg << 15));
}

// Builds one strip buffer's DMA packet in mem (a VIF unpack of the strip lengths, UVs, colours and vertices for each
// chunk, then the program call) and points the strips at their data in it.
void cPS2GridMesh::BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem)
{
    unsigned int first = reinterpret_cast<unsigned int>(D_130) >> 3;
    unsigned int next = reinterpret_cast<unsigned int>(D_1E0) >> 3;
    MEM_fill(mem, 0, BufferQwc << 4);
    unsigned long* p = reinterpret_cast<unsigned long*>(mem);
    int strip = 0;
    // The packet's quadwords, which nothing reads.
    int qwc = 0;
    unsigned long nreg = 3;
    unsigned long prim = SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 0, 0, 0);
    unsigned long regs = GIF_ST_RGBAQ_XYZF;
    *p++ = DMA_CNT(BufferQwc - 3);
    *p++ = 0;
    for (int i = 0; i < NumChunks; i++) {
        int base = i == 0 ? 0xB : 0;
        *p++ = VIF_CODES(0, VIF_STCYCL(1, 1));
        *p++ = VIF_CODES(0, VIF_UNPACK(2, VIF_TOPS) | base);
        *p++ = SCE_GIF_SET_TAG(Chunks[i].NumVertices, 1, 1, prim, SCE_GIF_PACKED, nreg);
        *p++ = regs;
        *p++ = Chunks[i].NumStrips;
        *p++ = Chunks[i].NumVertices;
        *p++ = VIF_CODES(0, VIF_STCYCL(1, 1));
        *p++ = VIF_CODES(0, VifUnpackCode(base + 2, Chunks[i].NumStrips, 1, VIF_UNPACK_V2_8));
        unsigned char* lengths = reinterpret_cast<unsigned char*>(p);
        for (int j = 0; j < Chunks[i].NumStrips; j++) {
            *lengths++ = static_cast<unsigned char>(stripLen) * 3;
            *lengths++ = 0;
        }
        int lengthQwords = (Chunks[i].NumStrips * 2) / 16;
        unsigned long* uvCode = p + ((Chunks[i].NumStrips * 2) & 15 ? lengthQwords + 1 : lengthQwords) * 2;
        qwc += (Chunks[i].NumStrips * 2) & 15 ? (Chunks[i].NumStrips * 2) / 16 + 1 : (Chunks[i].NumStrips * 2) / 16;
        int colourBase = base + 1;
        int vertBase = base + 2;
        int offset = Chunks[i].NumStrips + 2;
        int uvAddr = base + offset;
        int colourAddr = colourBase + offset;
        int vertAddr = vertBase + offset;
        uvCode[0] = VIF_CODES(VIF_STMOD(0), VIF_STROW);
        uvCode[1] = 0;
        uvCode[2] = 0x0000100000001000; // the row: 1.0f and 1.0f in 4.12 fixed point
        uvCode[3] = VIF_CODES(VIF_STMASK, 0x50505050);
        uvCode[4] = VIF_CODES(0, VIF_STCYCL(3, 1));
        uvCode[5] = VIF_CODES(0, VifUnpackCode(uvAddr, Chunks[i].NumVertices, 1, VIF_UNPACK_V2_16_MASKED));
        p = uvCode + 6;
        short* uvs = reinterpret_cast<short*>(p);
        int uvQwords = (Chunks[i].NumVertices * 4) / 16;
        unsigned long* colourCode = p + ((Chunks[i].NumVertices * 4) & 15 ? uvQwords + 1 : uvQwords) * 2;
        qwc += (Chunks[i].NumVertices * 4) & 15 ? (Chunks[i].NumVertices * 4) / 16 + 1 : (Chunks[i].NumVertices * 4) / 16;
        colourCode[0] = VIF_CODES(VIF_STMOD(0), VIF_STROW);
        colourCode[1] = 0;
        colourCode[2] = 0x0000800000000000; // the row
        colourCode[3] = VIF_CODES(VIF_STMASK, 0x40404040);
        colourCode[4] = VIF_CODES(0, VIF_STCYCL(3, 1));
        colourCode[5] = VIF_CODES(0, VifUnpackCode(colourAddr, Chunks[i].NumVertices, 1, VIF_UNPACK_V3_16_MASKED));
        p = colourCode + 6;
        short* colours = reinterpret_cast<short*>(p);
        int colourQwords = (Chunks[i].NumVertices * 6) / 16;
        unsigned long* vertCode = p + ((Chunks[i].NumVertices * 6) & 15 ? colourQwords + 1 : colourQwords) * 2;
        qwc += (Chunks[i].NumVertices * 6) & 15 ? (Chunks[i].NumVertices * 6) / 16 + 1 : (Chunks[i].NumVertices * 6) / 16;
        vertCode[0] = VIF_CODES(0, VIF_STCYCL(3, 1));
        vertCode[1] = VIF_CODES(0, VifUnpackCode(vertAddr, Chunks[i].NumVertices, 1, VIF_UNPACK_V3_16_MASKED));
        p = vertCode + 2;
        short* verts = reinterpret_cast<short*>(p);
        int vertQwords = (Chunks[i].NumVertices * 6) / 16;
        unsigned long* callCode = p + ((Chunks[i].NumVertices * 6) & 15 ? vertQwords + 1 : vertQwords) * 2;
        qwc += (Chunks[i].NumVertices * 6) & 15 ? (Chunks[i].NumVertices * 6) / 16 + 1 : (Chunks[i].NumVertices * 6) / 16;
        if (i == 0) {
            callCode[0] = 0;
            callCode[1] = VIF_CODES(0, VIF_MSCAL(first));
            p = callCode + 2;
        } else {
            callCode[0] = 0;
            callCode[1] = VIF_CODES(0, VIF_MSCAL(next));
            p = callCode + 2;
        }
        for (int j = 0; j < Chunks[i].NumStrips; j++) {
            int vertex = j * stripLen;
            strips[strip].cnt = stripLen;
            strips[strip].Uvs = uvs + vertex * 2;
            strips[strip].Colours = colours + vertex * 3;
            strips[strip].Verts = verts + vertex * 3;
            strip++;
        }
    }
    *p++ = DMA_RET(1);
    *p++ = 0;
    *p++ = 0;
    *p++ = VIF_CODES(0, VIF_STCYCL(1, 1));
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetLensFXCallBack__15cPS2GraphicsManPFPv_vPv);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLensFXCallBack(void (*callback)(void* data), void* data)
{
    m_lensFxCallback = callback;
    m_lensFxCallbackArg = data;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GenerateBlendedMatrices__15cPS2GraphicsManPC8t4MatrixPiPC17tMdfBlendedMatrixiP8t4Matrix);
#ifdef SKIP_ASM
// Builds each blended matrix as the weighted sum of its bone matrices.
void cPS2GraphicsMan::GenerateBlendedMatrices(const t4Matrix* matrices, int* partOffsets, const tMdfBlendedMatrix* table,
                                              int count, t4Matrix* out)
{
    if (!out) {
        out = BlendedMats;
    }
    for (int i = 0; i < count; i++) {
        const tMdfBlendedMatrix* entry = &table[i];
        t4Matrix* blended = &out[i];
        const tMdfBlendedMatrixComponent* component = entry->m_matrixList;
        *blended = matrices[partOffsets[component->m_iPartId] + component->m_iMatrixId];
        *blended *= component->m_iWeight / 100.0f;
        component++;
        for (int j = 1; j < entry->m_iNumMatrices; j++) {
            t4Matrix matrix = matrices[partOffsets[component->m_iPartId] + component->m_iMatrixId];
            matrix *= component->m_iWeight / 100.0f;
            *blended = *blended + matrix;
            component++;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackUv__12cPS2GridMeshPsiRC8t2Vector);
#ifdef SKIP_ASM
void cPS2GridMesh::PackUv(short* uvs, int index, const t2Vector& uv)
{
    uvs[index * 2 + 0] = static_cast<int>(uv.Vector.X * 4096.0f);
    uvs[index * 2 + 1] = static_cast<int>(uv.Vector.Y * 4096.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PackColour__12cPS2GridMeshPsiRC8t3Vector);
#ifdef SKIP_ASM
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

INCLUDE_ASM("render/ps2graphicsman", GetOutCode__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetOutCode(const t4Vector& pos)
{
    ComputeNetMatrix();
    t4Vector point = ScreenNetMatrix * pos;
    point.w() = 1.0f / point.w();
    point.x() *= point.w();
    point.y() *= point.w();
    return projOutCode(point);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ComputeNetMatrix__15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", AddDMAToWorld__15cPS2GraphicsManPUlT1b);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AddDMAToWorld(unsigned long* start, unsigned long* end, bool flag)
{
    if (mDrawStateDirty) {
        mDrawStateMan->setState(mCurrentDrawState);
        mDrawStateDirty = false;
    }
    if (mDrawStateDirty2 != 0) {
        mDrawStateMan->SetTextures(mCurrentDrawState->Texture0, mCurrentDrawState->Texture1);
        mDrawStateDirty2 = 0;
    }
    mDrawStateMan->AddDMA(start, end, flag);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", ApplyDrawState__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::ApplyDrawState()
{
    if (mDrawStateDirty) {
        mDrawStateMan->setState(mCurrentDrawState);
        mDrawStateDirty = false;
    }
    if (mDrawStateDirty2 != 0) {
        mDrawStateMan->SetTextures(mCurrentDrawState->Texture0, mCurrentDrawState->Texture1);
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
    Scissor.X = bracket(0, EA::Math::floatToInt(x), GetScreenWidth() - 1);
    Scissor.Y = bracket(0, EA::Math::floatToInt(y), GetScreenHeight() - 1);
    Scissor.W = bracket(0, EA::Math::floatToInt(w), GetScreenWidth() - Scissor.X);
    Scissor.H = bracket(0, EA::Math::floatToInt(h), GetScreenHeight() - Scissor.Y);
    mDrawStateMan->SetScissor(&Scissor);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PopViewport__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PopViewport()
{
    mViewportStackIdx--;
    tViewportEntry* entry = &ViewportStack[mViewportStackIdx];
    SetViewportWindow(entry->WindowX, entry->WindowY, entry->WindowW, entry->WindowH);
    if (entry->Projection != PROJECTION_PERSPECTIVE) {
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

INCLUDE_RODATA("render/ps2graphicsman", _vt$12cPS2GridMesh);

INCLUDE_RODATA("render/ps2graphicsman", _vt$15cPS2GraphicsMan);

INCLUDE_RODATA("render/ps2graphicsman", _vt$12cPS2LightMan);

INCLUDE_RODATA("render/ps2graphicsman", _vt$9cGridMesh);

INCLUDE_RODATA("render/ps2graphicsman", _vt$12cGraphicsMan);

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
    *GS_CSR = GS_CSR_VSINT;
    while (!(*GS_CSR & GS_CSR_VSINT)) {
    }
    return (*GS_CSR >> 13) & 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentField()
{
    return (*GS_CSR >> 13) & 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", projOutCode__15cPS2GraphicsManRC8t4Vector);

INCLUDE_ASM("render/ps2graphicsman", AddProjectiveTexture__15cPS2GraphicsManPC8t4VectorPC8t4MatrixT2fi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AddProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                                    int index)
{
    mBezierMan->QueueProjectiveTexture(vector, first, second, value, index);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", addPatch__15cPS2GraphicsManP12tPatchRecordPCUcPC14tPatchCacheRefb);
#ifdef SKIP_ASM
void cPS2GraphicsMan::addPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag)
{
    mBezierMan->AddPatch(patch, lod, cache, flag);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", drawPatches__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::drawPatches()
{
    mBezierMan->DrawPatches(this);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", clearPatches__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::clearPatches()
{
    mBezierMan->ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetLightMats__15cPS2GraphicsManRC10tLightMats);
#ifdef SKIP_ASM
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
    return isRenderThreadIdle();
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

INCLUDE_ASM("render/ps2graphicsman", SetFixAlpha__15cPS2GraphicsManUci);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetFixAlpha(unsigned char alpha, int context)
{
    if (context == 0) {
        if (mCurrentDrawState->FixAlpha0 != alpha) {
            mCurrentDrawState->FixAlpha0 = alpha;
            mDrawStateDirty = true;
        }
    } else {
        if (mCurrentDrawState->FixAlpha1 != alpha) {
            mCurrentDrawState->FixAlpha1 = alpha;
            mDrawStateDirty = true;
        }
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetSecondTextureMode__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetSecondTextureMode(int mode, int context)
{
    tDrawState* state;
    switch (mode) {
    case GM_SECOND_INVERT:
        state = mCurrentDrawState;
        if (state->BlendMode1 != GM_BLEND_INVERT || state->BlendMode0 != GM_BLEND_ALPHA) {
            state->BlendMode0 = GM_BLEND_ALPHA;
            state->BlendMode1 = GM_BLEND_INVERT;
            mDrawStateDirty = true;
        }
        break;
    case GM_SECOND_SUBTRACT:
        state = mCurrentDrawState;
        if (state->BlendMode1 != GM_BLEND_SUBTRACT || state->BlendMode0 != GM_BLEND_ALPHA) {
            state->BlendMode0 = GM_BLEND_ALPHA;
            state->BlendMode1 = GM_BLEND_SUBTRACT;
            mDrawStateDirty = true;
        }
        break;
    case GM_SECOND_ALPHA:
        state = mCurrentDrawState;
        if (state->BlendMode1 != GM_BLEND_ALPHA || state->BlendMode0 != GM_BLEND_OPAQUE) {
            state->BlendMode0 = GM_BLEND_OPAQUE;
            state->BlendMode1 = GM_BLEND_ALPHA;
            mDrawStateDirty = true;
        }
        break;
    case GM_SECOND_ALPHA_FIXED:
        state = mCurrentDrawState;
        if (state->BlendMode1 != GM_BLEND_ALPHA_FIXED || state->BlendMode0 != GM_BLEND_ALPHA) {
            state->BlendMode0 = GM_BLEND_ALPHA;
            state->BlendMode1 = GM_BLEND_ALPHA_FIXED;
            mDrawStateDirty = true;
        }
        break;
    case GM_SECOND_ADD_FIXED:
        state = mCurrentDrawState;
        if (state->BlendMode1 != GM_BLEND_ADD_FIXED || state->BlendMode0 != GM_BLEND_ALPHA) {
            state->BlendMode0 = GM_BLEND_ALPHA;
            state->BlendMode1 = GM_BLEND_ADD_FIXED;
            mDrawStateDirty = true;
        }
        break;
    case -1:
    case GM_SECOND_KEEP:
        state = mCurrentDrawState;
        if (state->BlendMode1 != GM_BLEND_KEEP || state->BlendMode0 != GM_BLEND_ALPHA) {
            state->BlendMode0 = GM_BLEND_ALPHA;
            state->BlendMode1 = GM_BLEND_KEEP;
            mDrawStateDirty = true;
        }
        break;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTextureClamp__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTextureClamp(int clamp, int context)
{
    tDrawState* state = mCurrentDrawState;
    if (context == 0) {
        if (state->TextureClamp0 == clamp) {
            return;
        }
        state->TextureClamp0 = clamp;
        mDrawStateDirty = true;
        return;
    }
    if (state->TextureClamp1 != clamp) {
        state->TextureClamp1 = clamp;
        mDrawStateDirty = true;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetTexture__15cPS2GraphicsManiUi);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetTexture(int textureId, unsigned int context)
{
    tDrawState* state = mCurrentDrawState;
    if (context == 0) {
        if (state->Texture0 != textureId) {
            state->Texture0 = textureId;
            mDrawStateDirty2 = 1;
        }
        return;
    }
    if (state->Texture1 != textureId) {
        state->Texture1 = textureId;
        mDrawStateDirty2 = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetVu1Program__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetVu1Program(int shader, int program)
{
    tDrawState* state = mCurrentDrawState;
    unsigned long* packet = reinterpret_cast<unsigned long*>(program);
    if (state->Shader != shader || state->ShaderPacket != packet) {
        mDrawStateDirty = true;
        state->Shader = shader;
        state->ShaderPacket = packet;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetAlphaSort__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetAlphaSort(int sort, int key)
{
    tDrawState* state = mCurrentDrawState;
    if (state->AlphaSort != sort || state->AlphaSortKey != key) {
        state->AlphaSort = sort;
        state->AlphaSortKey = key;
        mDrawStateDirty = true;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetBlendMode__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetBlendMode(int mode)
{
    tDrawState* state = mCurrentDrawState;
    if (state->BlendMode0 != mode || state->BlendMode1 != mode) {
        state->BlendMode0 = mode;
        state->BlendMode1 = mode;
        mDrawStateDirty = true;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDrawLayer__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetDrawLayer()
{
    return mCurrentDrawState->DrawLayer;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDrawLayer__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDrawLayer(int layer)
{
    tDrawState* state = mCurrentDrawState;
    if (state->DrawLayer != layer) {
        state->DrawLayer = layer;
        mDrawStateDirty = true;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetPixelTest__15cPS2GraphicsManiif);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetPixelTest(int depthTest, int alphaTest, float alphaReference)
{
    tDrawState* state = mCurrentDrawState;
    if (state->DepthTest != depthTest || state->AlphaTest != alphaTest ||
        static_cast<float>(state->AlphaReference) != alphaReference) {
        mDrawStateDirty = true;
        state->DepthTest = depthTest;
        state->AlphaTest = alphaTest;
        state->AlphaReference = static_cast<short>(alphaReference * 128.0f);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDepthMask__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDepthMask(int mask)
{
    tDrawState* state = mCurrentDrawState;
    if (state->DepthMask != mask) {
        state->DepthMask = mask;
        mDrawStateDirty = true;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDrawState__15cPS2GraphicsManRC18tDrawStateSettings);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDrawState(const tDrawStateSettings& settings)
{
    SetDepthMask(settings.DepthMask);
    SetPixelTest(settings.DepthTest, settings.AlphaTest, settings.AlphaReference);
    SetDrawLayer(settings.DrawLayer);
    SetBlendMode(settings.BlendMode);
    SetAlphaSort(settings.AlphaSort, settings.AlphaSortKey);
    SetTexture(settings.Texture0, 0);
    SetTexture(settings.Texture1, 1);
    SetTextureClamp(settings.TextureClamp0, 0);
    SetTextureClamp(settings.TextureClamp1, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetDefaultDrawState__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetDefaultDrawState()
{
    mCurrentDrawState->setDefaults();
    mDrawStateDirty = true;
    mDrawStateDirty2 = 1;
    ApplyDrawState();
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PopDrawState__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::PopDrawState()
{
    mCurrentDrawState--;
    mDrawStateDepth--;
    mDrawStateDirty = true;
    mDrawStateDirty2 = 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", PushDrawState__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Pushes a copy of the draw state (the implicit assignment keeps the destination's vtable pointer).
void cPS2GraphicsMan::PushDrawState()
{
    mCurrentDrawState[1] = mCurrentDrawState[0];
    mCurrentDrawState++;
    mDrawStateDepth++;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", RotateView__15cPS2GraphicsManfRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::RotateView(float angle, const t4Vector& axis)
{
    rotateMatrix(*CurrentView, axis, angle);
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", TranslateView__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
void cPS2GraphicsMan::TranslateView(const t4Vector& translation)
{
    CurrentView->translate(translation);
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", IdentityView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::IdentityView()
{
    *CurrentView = t4Matrix::Identity;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", AppendView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
void cPS2GraphicsMan::AppendView(const t4Matrix& view)
{
    *CurrentView *= view;
    NetMatrixValid = 0;
}
#endif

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
#ifdef SKIP_ASM
// A view looking from position with the three angles, turned so that z is up.
void cPS2GraphicsMan::SetView(float xAngle, float zAngle, float yAngle, const t4Vector& position)
{
    *CurrentView = t4Matrix::Identity;
    CurrentView->Rows[1].y() = 0.0f;
    CurrentView->Rows[2].y() = 1.0f;
    CurrentView->Rows[1].z() = 1.0f;
    CurrentView->Rows[2].z() = 0.0f;
    rotateMatrix(*CurrentView, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), -xAngle);
    rotateMatrix(*CurrentView, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -zAngle);
    rotateMatrix(*CurrentView, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), -yAngle);
    t4Vector offset = -1.0f * position;
    offset.Vector.W = -offset.Vector.W;
    CurrentView->translate(offset);
    NetMatrixValid = 0;
}
#endif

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
    return (*GS_CSR >> 24) & 0xFF;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GS_Revision__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GS_Revision()
{
    return (*GS_CSR >> 16) & 0xFF;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", setModelSort__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::setModelSort(int sort)
{
    ModelSort = static_cast<eModelSort>(sort);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", setEnvMapTexture__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::setEnvMapTexture(int textureId)
{
    EnvMapTexture = textureId;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", setEnvMapTexture2__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::setEnvMapTexture2(int textureId)
{
    EnvMapTexture2 = textureId;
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
void cPS2GraphicsMan::SetFilterBrightness(float brightness)
{
    FilterBrightness = bracket(0.0f, brightness, 2.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", DisableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::DisableFilter()
{
    FilterEnabled = false;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", EnableFilter__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::EnableFilter()
{
    FilterEnabled = true;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetPSMFormat__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetPSMFormat()
{
    return mFramePSM;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetFrameBufferWidth__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetFrameBufferWidth()
{
    return FrameBufferWidth;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", getDisplayBufferPage__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::getDisplayBufferPage()
{
    return DisplayBufferPage;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetMinFlipWait__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetMinFlipWait(int wait)
{
    MinFlipWait = wait;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetDrawStateMan__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void* cPS2GraphicsMan::GetDrawStateMan()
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

INCLUDE_ASM("render/ps2graphicsman", getCurrentFrameCount__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void* cPS2GraphicsMan::getCurrentFrameCount()
{
    return reinterpret_cast<void*>(FrameCount);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetAlphaSort__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned char cPS2GraphicsMan::GetAlphaSort()
{
    return mCurrentDrawState->AlphaSort;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetBlendMode__15cPS2GraphicsMan);
#ifdef SKIP_ASM
unsigned char cPS2GraphicsMan::GetBlendMode()
{
    return mCurrentDrawState->BlendMode0;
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

INCLUDE_ASM("render/ps2graphicsman", GetBezierMan__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cBezierMan* cPS2GraphicsMan::GetBezierMan()
{
    return mBezierMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", __tf15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", __15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", _$_15cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA138);

INCLUDE_ASM("render/ps2graphicsman", func_001EA198);

INCLUDE_ASM("render/ps2graphicsman", ClearChannel__12cPS2LightMani);

INCLUDE_ASM("render/ps2graphicsman", SetChannel__12cPS2LightManii);

INCLUDE_ASM("render/ps2graphicsman", LoadLight__12cPS2LightManii);

INCLUDE_ASM("render/ps2graphicsman", CreateSpot__12cPS2LightManiRC5tARGBRC8t3VectorT3ffif);

INCLUDE_ASM("render/ps2graphicsman", CreatePoint__12cPS2LightManiRC5tARGBRC8t3Vectorfi);

INCLUDE_ASM("render/ps2graphicsman", CreateDirectional__12cPS2LightManiRC5tARGBRC8t3Vectorf);

INCLUDE_ASM("render/ps2graphicsman", SetAmbient__12cPS2LightManRC5tARGB);

INCLUDE_ASM("render/ps2graphicsman", GetDynamicLight__12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", ResetDynamicLights__12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", CreateLights__12cPS2LightManP12tLightRecordii);

INCLUDE_ASM("render/ps2graphicsman", Purge__12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", Init__12cPS2LightMani);

INCLUDE_ASM("render/ps2graphicsman", GetLightObj__12cPS2LightMani);

INCLUDE_ASM("render/ps2graphicsman", __tf12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", _$_12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", __tf9cGridMesh);

INCLUDE_ASM("render/ps2graphicsman", getCurrentFrameCount__12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA2E0__12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", SetMorphWeights__12cGraphicsManP17cBoarderModelPartPf);

INCLUDE_ASM("render/ps2graphicsman", SetShinyBoarder__12cGraphicsManb);

INCLUDE_ASM("render/ps2graphicsman", func_001EA2F8__12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA300__12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", IsRenderIdle__12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", IsRenderReady__12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", __tf12cGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA358);

INCLUDE_ASM("render/ps2graphicsman", func_001EA388);

INCLUDE_ASM("render/ps2graphicsman", func_001EA3C8);
