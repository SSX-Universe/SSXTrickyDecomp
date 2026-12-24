#include "common.h"
#ifdef SKIP_ASM
#include "visualfx/transitionman.h"
#include "bx/appman.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#endif

INCLUDE_ASM("visualfx/transitionman", __14cTransitionMan);
#ifdef SKIP_ASM
cTransitionMan::cTransitionMan()
{
    Active = 0;
    Squeezed = 0;
    Phase = kTransitionPhase_Done;
    Type = kTransition_None;
}
#endif

INCLUDE_ASM("visualfx/transitionman", update__14cTransitionMan);
#ifdef SKIP_ASM
void cTransitionMan::update()
{
    if (!Active) {
        return;
    }
    Time += 1.0f / 60.0f;
    switch (Type) {
    case kTransition_Squeeze:
        Format = OldFormat;
        if (Time >= InTime) {
            Format.mfTVYOffset = YOffset.Target;
            Format.mfTVYScale = YScale.Target;
            Format.mfXAspectAdjust = XAspect.Target;
            Format.mfYAspectAdjust = YAspect.Target;
            Phase = kTransitionPhase_Done;
            Type = kTransition_None;
            Active = 0;
        } else {
            float part = Time / InTime;
            Format.mfTVYOffset += part * YOffset.Delta;
            Format.mfTVYScale += part * YScale.Delta;
            Format.mfXAspectAdjust += part * XAspect.Delta;
            Format.mfYAspectAdjust += part * YAspect.Delta;
        }
        cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(Format);
        break;
    case kTransition_Restore:
        Format = OldFormat;
        if (Time >= OutTime) {
            Format.mfTVYOffset = YOffset.Target;
            Format.mfTVYScale = YScale.Target;
            Format.mfXAspectAdjust = XAspect.Target;
            Format.mfYAspectAdjust = YAspect.Target;
            Phase = kTransitionPhase_Done;
            Type = kTransition_None;
            Active = 0;
            Squeezed = 0;
        } else {
            float part = 1.0f - Time / OutTime;
            Format.mfTVYOffset -= part * YOffset.Delta;
            Format.mfTVYScale -= part * YScale.Delta;
            Format.mfXAspectAdjust -= part * XAspect.Delta;
            Format.mfYAspectAdjust -= part * YAspect.Delta;
        }
        cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(Format);
        break;
    case kTransition_Fade:
        switch (Phase) {
        case kTransitionPhase_In:
            if (Time >= InTime) {
                Phase = kTransitionPhase_Hold;
                Time -= InTime;
                Alpha = 1.0f;
            } else {
                Alpha = Time / InTime;
            }
            break;
        case kTransitionPhase_Hold:
            if (Time >= HoldTime) {
                Phase = kTransitionPhase_Out;
                Time -= HoldTime;
            }
            Alpha = 1.0f;
            break;
        case kTransitionPhase_Out:
            if (Time >= OutTime) {
                Phase = kTransitionPhase_Done;
                Type = kTransition_None;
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

INCLUDE_ASM("visualfx/transitionman", renderFade__14cTransitionMan);
#ifdef SKIP_ASM
void cTransitionMan::renderFade()
{
    if (Active && Type == kTransition_Fade) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->PushView();
        graphics->PushDrawState();
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetDrawLayer(0x13);
        graphics->SetDepthMask(1);
        graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
        graphics->SetBlendMode(BlendMode);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(Alpha, Colour);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->PopDrawState();
        graphics->PopView();
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", startSqueeze__FP14cTransitionManf);
#ifdef SKIP_ASM
void startSqueeze(cTransitionMan* obj, float value)
{
    int restoring = 0;
    if (obj->Squeezed) {
        if (!obj->Active || obj->Type != kTransition_Restore) {
            return;
        }
        restoring = 1;
    }
    if (obj->Active && !restoring) {
        obj->stop();
    }
    obj->InTime = value;
    obj->Phase = kTransitionPhase_In;
    obj->Type = kTransition_Squeeze;
    obj->Active = 1;
    obj->Squeezed = 1;
    obj->Time = 0.0f;
    if (!restoring) {
        obj->OldFormat = cAppMan::TheAppMan->GraphicsMan->GetTVDisplayFormat();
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

INCLUDE_ASM("visualfx/transitionman", startRestore__14cTransitionManf);
#ifdef SKIP_ASM
void cTransitionMan::startRestore(float value)
{
    if (!Squeezed) {
        return;
    }
    if (Active && Type != kTransition_Squeeze) {
        if (Type == kTransition_Fade) {
            return;
        }
        stop();
    }
    Type = kTransition_Restore;
    Phase = kTransitionPhase_Out;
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

INCLUDE_ASM("visualfx/transitionman", setFullHeight__14cTransitionMan);
#ifdef SKIP_ASM
// Sets the player's picture at its full height, if it was squeezed.
void cTransitionMan::setFullHeight()
{
    if (Squeezed) {
        tTVDisplayFormat format = OldFormat;
        format.mfTVYOffset = 0.0f;
        format.mfTVYScale = 1.0f;
        cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(format);
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", applyDisplayFormat__14cTransitionMan);
#ifdef SKIP_ASM
// Sets the squeezed picture again.
void cTransitionMan::applyDisplayFormat()
{
    if (Squeezed) {
        cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(Format);
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", startFade__FP14cTransitionManRC4tRGBfffi);
#ifdef SKIP_ASM
// Starts a fade to a colour, unless something runs.
void startFade(cTransitionMan* obj, const tRGB& colour, float inTime, float holdTime, float outTime, int value)
{
    if (!obj->Active) {
        obj->Type = kTransition_Fade;
        obj->Active = 1;
        obj->InTime = inTime;
        obj->HoldTime = holdTime;
        obj->OutTime = outTime;
        obj->Time = 0.0f;
        obj->Phase = kTransitionPhase_In;
        obj->Colour = colour;
        obj->BlendMode = value;
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", func_001FF698__Fv);
#ifdef SKIP_ASM
void func_001FF698()
{
}
#endif

INCLUDE_ASM("visualfx/transitionman", stop__14cTransitionMan);
#ifdef SKIP_ASM
void cTransitionMan::stop()
{
    switch (Type) {
    case kTransition_Squeeze:
    case kTransition_Restore:
        break;
    case kTransition_Fade:
    case 3:
        Active = 0;
        break;
    }
}
#endif

INCLUDE_ASM("visualfx/transitionman", func_001FF6C8__9c2DRenderG4tRGBf);

INCLUDE_ASM("visualfx/transitionman", func_001FF6D8__9c2DRenderffff);

INCLUDE_RODATA("visualfx/transitionman", D_0039AE98);
