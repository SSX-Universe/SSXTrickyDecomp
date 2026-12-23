#ifdef SKIP_ASM
#pragma implementation "lensfx.h"
#endif
#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "object/lensfx.h"
#include "object/objunknown346488.h"
#include "render/ps2graphicsman.h"

// The course's lighting settings as the lens effects read them (0x2C of the game; descriptive name).
struct tLensSettings {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ float Unknown10;
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ float Unknown24;
    /* 0x28 */ char Unknown28[0x14];
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
};

void func_002006E8(cObjUnknown346488* obj, cLensFXObjNode* node);

INCLUDE_ASM("_Unknown/tu_001CBDB8", __14cLensFXObjNodei);

INCLUDE_ASM("_Unknown/tu_001CBDB8", _$_14cLensFXObjNode);
#ifdef SKIP_ASM
cLensFXObjNode::~cLensFXObjNode()
{
    D_00337C58->Unknown724->SetLensFXCallBack(0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001CBDB8", func_0017DF00__14cLensFXObjNode);
#ifdef SKIP_ASM
// Fills the current view's camera and starts its halos; the buffer is ready when its last view is filled.
void cLensFXObjNode::func_0017DF00()
{
    View = D_00337C58->Unknown730->CurrentView;
    if (View == 0) {
        Buffer = (Buffer + 1) & 1;
    }
    NumViews[Buffer] = D_00337C58->Unknown730->Unknown298;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    Views[Buffer][View].mViewRect = graphics->GetViewportWindow();
    Views[Buffer][View].mViewMat = graphics->GetView();
    graphics->GetViewportPerspective(Views[Buffer][View].mFOV, Views[Buffer][View].mZNear, Views[Buffer][View].mZFar);
    NumHalos[Buffer][View] = 0;
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(D_00337C58->Unknown730->Unknown2C);
    Unknown2FC4[0] = Intensity * settings->Unknown3C;
    Unknown2FC4[1] = Intensity * settings->Unknown40;
    Unknown2FC4[2] = Intensity * settings->Unknown44;
    Unknown2FC4[3] = Intensity * settings->Unknown24;
    Unknown2FC4[4] = Intensity * settings->Unknown10;
    TextureWidth = graphics->GetTextureWidth(Texture);
    TextureHeight = graphics->GetTextureHeight(Texture);
    func_002006E8(&D_00346488, this);
    func_001CD040();
    func_001CC190();
    if (View == NumViews[Buffer] - 1) {
        ReadyBuffer = Buffer;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001CBDB8", func_001CC088);

INCLUDE_ASM("_Unknown/tu_001CBDB8", func_001CC190__14cLensFXObjNode);
