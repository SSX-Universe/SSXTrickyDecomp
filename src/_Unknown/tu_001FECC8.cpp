#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_001FECC8.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "render/unknown337fe8.h"
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", __13cAIUnknown72C);
#ifdef SKIP_ASM
cAIUnknown72C::cAIUnknown72C()
{
    Active = 0;
    Squeezed = 0;
    Phase = 3;
    Type = 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", update__13cAIUnknown72C);
#ifdef SKIP_ASM
void cAIUnknown72C::update()
{
    if (!Active) {
        return;
    }
    Time += 1.0f / 60.0f;
    switch (Type) {
    case 0:
        Format = OldFormat;
        if (Time >= InTime) {
            Format.mfTVYOffset = YOffset.Target;
            Format.mfTVYScale = YScale.Target;
            Format.mfXAspectAdjust = XAspect.Target;
            Format.mfYAspectAdjust = YAspect.Target;
            Phase = 3;
            Type = 4;
            Active = 0;
        } else {
            float part = Time / InTime;
            Format.mfTVYOffset += part * YOffset.Delta;
            Format.mfTVYScale += part * YScale.Delta;
            Format.mfXAspectAdjust += part * XAspect.Delta;
            Format.mfYAspectAdjust += part * YAspect.Delta;
        }
        cAppMan::TheAppMan->Unknown724->SetTVDisplayFormat(Format);
        break;
    case 1:
        Format = OldFormat;
        if (Time >= OutTime) {
            Format.mfTVYOffset = YOffset.Target;
            Format.mfTVYScale = YScale.Target;
            Format.mfXAspectAdjust = XAspect.Target;
            Format.mfYAspectAdjust = YAspect.Target;
            Phase = 3;
            Type = 4;
            Active = 0;
            Squeezed = 0;
        } else {
            float part = 1.0f - Time / OutTime;
            Format.mfTVYOffset -= part * YOffset.Delta;
            Format.mfTVYScale -= part * YScale.Delta;
            Format.mfXAspectAdjust -= part * XAspect.Delta;
            Format.mfYAspectAdjust -= part * YAspect.Delta;
        }
        cAppMan::TheAppMan->Unknown724->SetTVDisplayFormat(Format);
        break;
    case 2:
        switch (Phase) {
        case 0:
            if (Time >= InTime) {
                Phase = 1;
                Time -= InTime;
                Alpha = 1.0f;
            } else {
                Alpha = Time / InTime;
            }
            break;
        case 1:
            if (Time >= HoldTime) {
                Phase = 2;
                Time -= HoldTime;
            }
            Alpha = 1.0f;
            break;
        case 2:
            if (Time >= OutTime) {
                Phase = 3;
                Type = 4;
                Time -= OutTime;
                Active = 0;
                Alpha = 0.0f;
            } else {
                Alpha = 1.0f - Time / OutTime;
            }
            break;
        }
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", renderFade__13cAIUnknown72C);
#ifdef SKIP_ASM
void cAIUnknown72C::renderFade()
{
    if (Active && Type == 2) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        graphics->PushView();
        graphics->PushDrawState();
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetDrawLayer(0x13);
        graphics->SetDepthMask(1);
        graphics->SetPixelTest(2, 0, 0.08f);
        graphics->SetBlendMode(Unknown78);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0018DF60(Colour, Alpha);
        D_00337FE8.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->PopDrawState();
        graphics->PopView();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", startSqueeze__FP13cAIUnknown72Cf);
#ifdef SKIP_ASM
void startSqueeze(cAIUnknown72C* obj, float value)
{
    int restoring = 0;
    if (obj->Squeezed) {
        if (!obj->Active || obj->Type != 1) {
            return;
        }
        restoring = 1;
    }
    if (obj->Active && !restoring) {
        obj->stop();
    }
    obj->InTime = value;
    obj->Phase = 0;
    obj->Type = 0;
    obj->Active = 1;
    obj->Squeezed = 1;
    obj->Time = 0.0f;
    if (!restoring) {
        obj->OldFormat = cAppMan::TheAppMan->Unknown724->GetTVDisplayFormat();
        obj->Format = obj->OldFormat;
    }
    switch (obj->OldFormat.mDisplayFormat) {
    case GM_FULLSCREEN:
        obj->YOffset.Target = 0.125f;
        obj->YOffset.Delta = 0.125f - obj->OldFormat.mfTVYOffset;
        obj->YScale.Target = 0.75f;
        obj->YScale.Delta = 0.75f - obj->OldFormat.mfTVYScale;
        obj->XAspect.Target = 0.75f;
        obj->XAspect.Delta = 0.75f - obj->OldFormat.mfXAspectAdjust;
        obj->YAspect.Target = 0.75f;
        obj->YAspect.Delta = 0.75f - obj->OldFormat.mfYAspectAdjust;
        break;
    case GM_WIDESCREEN:
        obj->YOffset.Target = obj->OldFormat.mfTVYOffset;
        obj->YOffset.Delta = 0.0f;
        obj->YScale.Target = obj->OldFormat.mfTVYScale;
        obj->YScale.Delta = 0.0f;
        obj->XAspect.Target = obj->OldFormat.mfXAspectAdjust;
        obj->XAspect.Delta = 0.0f;
        obj->YAspect.Target = obj->OldFormat.mfYAspectAdjust;
        obj->YAspect.Delta = 0.0f;
        break;
    case GM_ANIMORPHIC:
        obj->YOffset.Target = 0.125f;
        obj->YOffset.Delta = 0.125f - obj->OldFormat.mfTVYOffset;
        obj->YScale.Target = 0.75f;
        obj->YScale.Delta = 0.75f - obj->OldFormat.mfTVYScale;
        obj->XAspect.Target = obj->OldFormat.mfXAspectAdjust;
        obj->XAspect.Delta = 0.0f;
        obj->YAspect.Target = obj->OldFormat.mfYAspectAdjust;
        obj->YAspect.Delta = 0.0f;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", func_001FF4C8__13cAIUnknown72Cf);
#ifdef SKIP_ASM
void cAIUnknown72C::func_001FF4C8(float value)
{
    if (!Squeezed) {
        return;
    }
    if (Active && Type != 0) {
        if (Type == 2) {
            return;
        }
        stop();
    }
    Type = 1;
    Phase = 2;
    Active = 1;
    OutTime = value;
    Time = 0.0f;
    YOffset.Target = OldFormat.mfTVYOffset;
    YOffset.Delta = OldFormat.mfTVYOffset - Format.mfTVYOffset;
    YScale.Target = OldFormat.mfTVYScale;
    YScale.Delta = OldFormat.mfTVYScale - Format.mfTVYScale;
    XAspect.Target = OldFormat.mfXAspectAdjust;
    XAspect.Delta = OldFormat.mfXAspectAdjust - Format.mfXAspectAdjust;
    YAspect.Target = OldFormat.mfYAspectAdjust;
    YAspect.Delta = OldFormat.mfYAspectAdjust - Format.mfYAspectAdjust;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", func_001FF590__13cAIUnknown72C);
#ifdef SKIP_ASM
// Sets the player's picture at its full height, if it was squeezed.
void cAIUnknown72C::func_001FF590()
{
    if (Squeezed) {
        tTVDisplayFormat format = OldFormat;
        format.mfTVYOffset = 0.0f;
        format.mfTVYScale = 1.0f;
        cAppMan::TheAppMan->Unknown724->SetTVDisplayFormat(format);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", applyDisplayFormat__13cAIUnknown72C);
#ifdef SKIP_ASM
// Sets the squeezed picture again.
void cAIUnknown72C::applyDisplayFormat()
{
    if (Squeezed) {
        cAppMan::TheAppMan->Unknown724->SetTVDisplayFormat(Format);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", startFade__FP13cAIUnknown72CRC4tRGBfffi);
#ifdef SKIP_ASM
// Starts a fade to a colour, unless something runs.
void startFade(cAIUnknown72C* obj, const tRGB& colour, float inTime, float holdTime, float outTime, int value)
{
    if (!obj->Active) {
        obj->Type = 2;
        obj->Active = 1;
        obj->InTime = inTime;
        obj->HoldTime = holdTime;
        obj->OutTime = outTime;
        obj->Time = 0.0f;
        obj->Phase = 0;
        obj->Colour = colour;
        obj->Unknown78 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", func_001FF698__Fv);
#ifdef SKIP_ASM
void func_001FF698()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", stop__13cAIUnknown72C);
#ifdef SKIP_ASM
void cAIUnknown72C::stop()
{
    switch (Type) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        Active = 0;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", func_001FF6C8__14cUnknown337FE8G4tRGBf);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001FF6C8(tRGB colour, float alpha)
{
    func_0014F5F0(alpha, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_001FECC8", func_001FF6D8__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001FF6D8(float a, float r, float g, float b)
{
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif
