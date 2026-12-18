#include "common.h"
#include "render/ps2graphicsman.h"
#include "eekernel.h"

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

INCLUDE_ASM("render/ps2graphicsman", _$_10cBezierMan);

INCLUDE_ASM("render/ps2graphicsman", __tf10cBezierMan);

INCLUDE_ASM("render/ps2graphicsman", func_001DB970);

INCLUDE_ASM("render/ps2graphicsman", func_001DB9B0);

INCLUDE_ASM("render/ps2graphicsman", func_001DB9F0);

INCLUDE_ASM("render/ps2graphicsman", bxCreateGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", _$_12cGraphicsMan);
#ifdef SKIP_ASM
cGraphicsMan::~cGraphicsMan()
{
}
#endif

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan__Init);

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan__Exit);

INCLUDE_ASM("render/ps2graphicsman", GetDisplayMode__15cPS2GraphicsManiiii);
#ifdef SKIP_ASM
// 74%, see doc/problematic_functions.md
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
// 99%, see doc/problematic_functions.md
bool cPS2GraphicsMan::SetDisplayMode(int mode)
{
    if (CurrentDisplayMode == mode) {
        return true;
    }
    tDisplayMode* displayMode = &DisplayModes[mode];
    func_001E06E0(displayMode->FrameWidth, displayMode->FrameHeight, displayMode->FramePSM, displayMode->ZPSM, 0,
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

INCLUDE_ASM("render/ps2graphicsman", func_001DCC10);

INCLUDE_ASM("render/ps2graphicsman", func_001DCE08);

INCLUDE_ASM("render/ps2graphicsman", SetTVDisplayFormat__15cPS2GraphicsMan15GMDisplayFormat);
#ifdef SKIP_ASM
// 90%, see doc/problematic_functions.md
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

INCLUDE_ASM("render/ps2graphicsman", func_001DD4F0);

INCLUDE_ASM("render/ps2graphicsman", func_001DD5C8);

INCLUDE_ASM("render/ps2graphicsman", func_001DD9F8);

INCLUDE_ASM("render/ps2graphicsman", func_001DE0E0);

INCLUDE_ASM("render/ps2graphicsman", func_001DE7C8);

INCLUDE_ASM("render/ps2graphicsman", func_001DEA88__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 74%, see doc/problematic_functions.md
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
// 64%, see doc/problematic_functions.md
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

INCLUDE_ASM("render/ps2graphicsman", func_001DECF0);

INCLUDE_ASM("render/ps2graphicsman", func_001DEE58);

INCLUDE_ASM("render/ps2graphicsman", func_001DEE80);

INCLUDE_ASM("render/ps2graphicsman", func_001DF120);

INCLUDE_ASM("render/ps2graphicsman", func_001DF2D8);

INCLUDE_ASM("render/ps2graphicsman", func_001DF478);

INCLUDE_ASM("render/ps2graphicsman", func_001DFE30);

INCLUDE_ASM("render/ps2graphicsman", func_001DFF88);

INCLUDE_ASM("render/ps2graphicsman", func_001E04B8);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E0680);

INCLUDE_ASM("render/ps2graphicsman", func_001E06E0__15cPS2GraphicsManUiUiUiUiibi);

INCLUDE_ASM("render/ps2graphicsman", func_001E09E0);

INCLUDE_ASM("render/ps2graphicsman", SetRGBScale__15cPS2GraphicsManRC4tRGB);
#ifdef SKIP_ASM
// 97%, see doc/problematic_functions.md
void cPS2GraphicsMan::SetRGBScale(const tRGB& colour)
{
    RGBScale[0] = static_cast<unsigned int>(bracket(0.0f, colour.R, 1.0f) * 128.0f);
    RGBScale[1] = static_cast<unsigned int>(bracket(0.0f, colour.G, 1.0f) * 128.0f);
    RGBScale[2] = static_cast<unsigned int>(bracket(0.0f, colour.B, 1.0f) * 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", GetRGBScale__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 89%, see doc/problematic_functions.md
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
// 93%, see doc/problematic_functions.md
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
// 86%, see doc/problematic_functions.md
float cPS2GraphicsMan::GetScreenBrightness()
{
    return 1.0f - static_cast<float>(ScreenFade) * (1.0f / 128.0f);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E1088);

INCLUDE_ASM("render/ps2graphicsman", func_001E1090);

INCLUDE_ASM("render/ps2graphicsman", func_001E10B0);

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan__GsAlloc);

INCLUDE_ASM("render/ps2graphicsman", func_001E1188);

INCLUDE_ASM("render/ps2graphicsman", func_001E11D0);

INCLUDE_ASM("render/ps2graphicsman", func_001E1358);

INCLUDE_ASM("render/ps2graphicsman", func_001E14B8);

INCLUDE_ASM("render/ps2graphicsman", func_001E1510);

INCLUDE_ASM("render/ps2graphicsman", func_001E1648);

INCLUDE_ASM("render/ps2graphicsman", func_001E1668);

INCLUDE_ASM("render/ps2graphicsman", func_001E16F0);

INCLUDE_ASM("render/ps2graphicsman", func_001E1710);

INCLUDE_ASM("render/ps2graphicsman", func_001E1730);

INCLUDE_ASM("render/ps2graphicsman", func_001E1B10);

INCLUDE_ASM("render/ps2graphicsman", func_001E1E10);

INCLUDE_ASM("render/ps2graphicsman", func_001E1E68);

INCLUDE_ASM("render/ps2graphicsman", func_001E1EC8);

INCLUDE_ASM("render/ps2graphicsman", func_001E1F28);

INCLUDE_ASM("render/ps2graphicsman", func_001E1F70);

INCLUDE_ASM("render/ps2graphicsman", func_001E2948);

INCLUDE_ASM("render/ps2graphicsman", func_001E2A60);

INCLUDE_ASM("render/ps2graphicsman", func_001E2E60);

INCLUDE_ASM("render/ps2graphicsman", func_001E3260);

INCLUDE_ASM("render/ps2graphicsman", func_001E3A98);

INCLUDE_ASM("render/ps2graphicsman", func_001E3FA8);

INCLUDE_ASM("render/ps2graphicsman", func_001E3FE0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E3FE0()
{
    Unknown6F4++;
    if (KickState == 4 && Unknown6F4 >= Unknown6F0) {
        KickState = 5;
        Unknown6F4 = 0;
        iSignalSema(Unknown700);
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E4028);

INCLUDE_ASM("render/ps2graphicsman", func_001E4060__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E4060()
{
    if (KickState == 1) {
        KickState = 2;
        iSignalSema(Unknown700);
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

INCLUDE_ASM("render/ps2graphicsman", func_001E4120);

INCLUDE_ASM("render/ps2graphicsman", func_001E4140);

INCLUDE_ASM("render/ps2graphicsman", func_001E4288);

INCLUDE_ASM("render/ps2graphicsman", func_001E4E20);

INCLUDE_ASM("render/ps2graphicsman", func_001E4EB8);

INCLUDE_ASM("render/ps2graphicsman", func_001E50D8);

INCLUDE_ASM("render/ps2graphicsman", func_001E64D8);

INCLUDE_ASM("render/ps2graphicsman", _$_9cGridMesh);
#ifdef SKIP_ASM
cGridMesh::~cGridMesh()
{
}
#endif

INCLUDE_ASM("render/ps2graphicsman", _$_12cPS2GridMesh);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
cPS2GridMesh::~cPS2GridMesh()
{
    delete[] Unknown24;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E66E8);

INCLUDE_ASM("render/ps2graphicsman", func_001E6820);

INCLUDE_ASM("render/ps2graphicsman", func_001E6950);

INCLUDE_ASM("render/ps2graphicsman", func_001E6AD8);

INCLUDE_ASM("render/ps2graphicsman", func_001E6DF8);

INCLUDE_ASM("render/ps2graphicsman", func_001E6E28);

INCLUDE_ASM("render/ps2graphicsman", func_001E7298);

INCLUDE_ASM("render/ps2graphicsman", func_001E74E8);

INCLUDE_ASM("render/ps2graphicsman", SetLensFXCallBack__15cPS2GraphicsManPFPv_vPv);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SetLensFXCallBack(void (*callback)(void* data), void* data)
{
    m_lensFxCallback = callback;
    m_lensFxCallbackArg = data;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E7AC0);

INCLUDE_ASM("render/ps2graphicsman", func_001E7CF8);

INCLUDE_ASM("render/ps2graphicsman", func_001E7D38);

INCLUDE_ASM("render/ps2graphicsman", func_001E7DA0);

INCLUDE_ASM("render/ps2graphicsman", func_001E7E08);

INCLUDE_ASM("render/ps2graphicsman", func_001E7FC0);

INCLUDE_ASM("render/ps2graphicsman", func_001E80A0);

INCLUDE_ASM("render/ps2graphicsman", func_001E81F8);

INCLUDE_ASM("render/ps2graphicsman", func_001E8210);

INCLUDE_ASM("render/ps2graphicsman", func_001E85B0);

INCLUDE_ASM("render/ps2graphicsman", func_001E8838);

INCLUDE_ASM("render/ps2graphicsman", func_001E88C8);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E89C0);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E8DC8);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E8EA0);

INCLUDE_ASM("render/ps2graphicsman", func_001E8EA8);

INCLUDE_ASM("render/ps2graphicsman", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentField()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E8F28__15cPS2GraphicsManRC8t4Vector);
#ifdef SKIP_ASM
// 98%, see doc/problematic_functions.md
int cPS2GraphicsMan::func_001E8F28(const t4Vector& point)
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

INCLUDE_ASM("render/ps2graphicsman", func_001E8FD8);

INCLUDE_ASM("render/ps2graphicsman", func_001E9008);

INCLUDE_ASM("render/ps2graphicsman", func_001E9038);

INCLUDE_ASM("render/ps2graphicsman", func_001E9068);

INCLUDE_ASM("render/ps2graphicsman", func_001E9098);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E9128);

INCLUDE_ASM("render/ps2graphicsman", func_001E91A0__15cPS2GraphicsManUci);
#ifdef SKIP_ASM
// 78%, see doc/problematic_functions.md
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
// 21%, see doc/problematic_functions.md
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

INCLUDE_ASM("render/ps2graphicsman", func_001E9378__15cPS2GraphicsManii);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9378(int value, int selector)
{
    tDrawState* state = mCurrentDrawState;
    if (selector == 0) {
        if (state->Unknown08 != value) {
            state->Unknown08 = value;
            mDrawStateDirty2 = 1;
        }
        return;
    }
    if (state->Unknown0A != value) {
        state->Unknown0A = value;
        mDrawStateDirty2 = 1;
    }
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E93B8__15cPS2GraphicsManii);
#ifdef SKIP_ASM
// 77%, see doc/problematic_functions.md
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
// 77%, see doc/problematic_functions.md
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
// 89%, see doc/problematic_functions.md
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
    func_001E9378(settings.Unknown20, 0);
    func_001E9378(settings.Unknown24, 1);
    func_001E9338(settings.Unknown28, 0);
    func_001E9338(settings.Unknown2C, 1);
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9628);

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
// 74%, see doc/problematic_functions.md
void cPS2GraphicsMan::func_001E9698()
{
    void* saved = mCurrentDrawState[1].Unknown18;
    mCurrentDrawState[1] = mCurrentDrawState[0];
    tDrawState* previous = mCurrentDrawState;
    mCurrentDrawState++;
    mDrawStateDepth++;
    previous[1].Unknown18 = saved;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9708);

INCLUDE_ASM("render/ps2graphicsman", func_001E9880);

INCLUDE_ASM("render/ps2graphicsman", IdentityView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
// 0%, see doc/problematic_functions.md
void cPS2GraphicsMan::IdentityView()
{
    *CurrentView = t4Matrix::Identity;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E98F0);

INCLUDE_ASM("render/ps2graphicsman", GetView__15cPS2GraphicsMan);
#ifdef SKIP_ASM
const t4Matrix& cPS2GraphicsMan::GetView()
{
    return *CurrentView;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", SetView__15cPS2GraphicsManRC8t4Matrix);
#ifdef SKIP_ASM
// 0%, see doc/problematic_functions.md
void cPS2GraphicsMan::SetView(const t4Matrix& view)
{
    *CurrentView = view;
    NetMatrixValid = 0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E99A8);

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
// 23%, see doc/problematic_functions.md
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
// 85.6%, see doc/problematic_functions.md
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
    return Unknown6A0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FC8__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::func_001E9FC8()
{
    return Unknown6B0;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FD0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::func_001E9FD0()
{
    return Unknown6D4;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FD8__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_001E9FD8(int value)
{
    Unknown6F0 = value;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FE0__15cPS2GraphicsMan);
#ifdef SKIP_ASM
void* cPS2GraphicsMan::func_001E9FE0()
{
    return Unknown480;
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
    return Unknown484;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan___rtti_init);

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan__cPS2GraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA130);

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

INCLUDE_ASM("render/ps2graphicsman", func_001EA210);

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

INCLUDE_ASM("render/ps2graphicsman", func_001EA238);

INCLUDE_ASM("render/ps2graphicsman", __tf12cPS2LightMan);

INCLUDE_ASM("render/ps2graphicsman", func_001EA290);

INCLUDE_ASM("render/ps2graphicsman", __tf9cGridMesh);

INCLUDE_ASM("render/ps2graphicsman", func_001EA2D8);

void func_001EA2E0()
{
}

void func_001EA2E8()
{
}

void func_001EA2F0()
{
}

INCLUDE_ASM("render/ps2graphicsman", func_001EA2F8);

INCLUDE_ASM("render/ps2graphicsman", func_001EA300);

INCLUDE_ASM("render/ps2graphicsman", func_001EA308);

INCLUDE_ASM("render/ps2graphicsman", func_001EA310);
