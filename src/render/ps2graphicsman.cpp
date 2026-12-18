#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("render/ps2graphicsman", _$_10cBezierMan);

INCLUDE_ASM("render/ps2graphicsman", __tf10cBezierMan);

INCLUDE_ASM("render/ps2graphicsman", func_001DB970);

INCLUDE_ASM("render/ps2graphicsman", func_001DB9B0);

INCLUDE_ASM("render/ps2graphicsman", func_001DB9F0);

INCLUDE_ASM("render/ps2graphicsman", bxCreateGraphicsMan);

INCLUDE_ASM("render/ps2graphicsman", func_001DBAB0);

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan__Init);

INCLUDE_ASM("render/ps2graphicsman", cPS2GraphicsMan__Exit);

INCLUDE_ASM("render/ps2graphicsman", func_001DC210);

INCLUDE_ASM("render/ps2graphicsman", func_001DC2C8);

INCLUDE_ASM("render/ps2graphicsman", func_001DC328);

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

INCLUDE_ASM("render/ps2graphicsman", func_001DD450);

INCLUDE_ASM("render/ps2graphicsman", func_001DD4F0);

INCLUDE_ASM("render/ps2graphicsman", func_001DD5C8);

INCLUDE_ASM("render/ps2graphicsman", func_001DD9F8);

INCLUDE_ASM("render/ps2graphicsman", func_001DE0E0);

INCLUDE_ASM("render/ps2graphicsman", func_001DE7C8);

INCLUDE_ASM("render/ps2graphicsman", func_001DEA88);

INCLUDE_ASM("render/ps2graphicsman", func_001DEB40);

INCLUDE_ASM("render/ps2graphicsman", func_001DEBD0);

INCLUDE_ASM("render/ps2graphicsman", func_001DEC38);

INCLUDE_ASM("render/ps2graphicsman", func_001DECF0);

INCLUDE_ASM("render/ps2graphicsman", func_001DEE58);

INCLUDE_ASM("render/ps2graphicsman", func_001DEE80);

INCLUDE_ASM("render/ps2graphicsman", func_001DF120);

INCLUDE_ASM("render/ps2graphicsman", func_001DF2D8);

INCLUDE_ASM("render/ps2graphicsman", func_001DF478);

INCLUDE_ASM("render/ps2graphicsman", func_001DFE30);

INCLUDE_ASM("render/ps2graphicsman", func_001DFF88);

INCLUDE_ASM("render/ps2graphicsman", func_001E04B8);

INCLUDE_ASM("render/ps2graphicsman", func_001E05D0);

INCLUDE_ASM("render/ps2graphicsman", func_001E0680);

INCLUDE_ASM("render/ps2graphicsman", func_001E06E0);

INCLUDE_ASM("render/ps2graphicsman", func_001E09E0);

INCLUDE_ASM("render/ps2graphicsman", func_001E0DB8);

INCLUDE_ASM("render/ps2graphicsman", func_001E0EB8);

INCLUDE_ASM("render/ps2graphicsman", func_001E0FB8);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E3FE0);

INCLUDE_ASM("render/ps2graphicsman", func_001E4028);

INCLUDE_ASM("render/ps2graphicsman", func_001E4060);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E6670);

INCLUDE_ASM("render/ps2graphicsman", func_001E6698);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E8970);

INCLUDE_ASM("render/ps2graphicsman", func_001E89C0);

INCLUDE_ASM("render/ps2graphicsman", func_001E8C18);

INCLUDE_ASM("render/ps2graphicsman", func_001E8CD8);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E8E20);

INCLUDE_ASM("render/ps2graphicsman", func_001E8EA0);

INCLUDE_ASM("render/ps2graphicsman", func_001E8EA8);

INCLUDE_ASM("render/ps2graphicsman", GetCurrentField__15cPS2GraphicsMan);
#ifdef SKIP_ASM
int cPS2GraphicsMan::GetCurrentField()
{
    return (*reinterpret_cast<volatile unsigned long*>(0x12001000) >> 13) & 1;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E8F28);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E91E8);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E9478);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E9508);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E9698);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E9F48);

INCLUDE_ASM("render/ps2graphicsman", func_001E9F50);

INCLUDE_ASM("render/ps2graphicsman", func_001E9F58);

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

INCLUDE_ASM("render/ps2graphicsman", func_001E9FC0);

INCLUDE_ASM("render/ps2graphicsman", func_001E9FC8);

INCLUDE_ASM("render/ps2graphicsman", func_001E9FD0);

INCLUDE_ASM("render/ps2graphicsman", func_001E9FD8);

INCLUDE_ASM("render/ps2graphicsman", func_001E9FE0);

INCLUDE_ASM("render/ps2graphicsman", GetTextureMan__15cPS2GraphicsMan);
#ifdef SKIP_ASM
cPS2TexMan* cPS2GraphicsMan::GetTextureMan()
{
    return mTexMan;
}
#endif

INCLUDE_ASM("render/ps2graphicsman", func_001E9FF0);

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

INCLUDE_ASM("render/ps2graphicsman", func_001EA020);

INCLUDE_ASM("render/ps2graphicsman", func_001EA068);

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
