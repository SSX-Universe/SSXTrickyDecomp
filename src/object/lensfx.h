// Descriptive file name (the real one isn't known).
#ifndef OBJECT_LENSFX_H
#define OBJECT_LENSFX_H

#pragma interface

#include "common.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/ps2graphicsman.h"

// The part of a halo the depth test uses (descriptive name). Size 0xD0.
struct tLensHalo {
    /* 0x00 */ int Active;
    /* 0x04 */ char Unknown04[0x1C];
    /* 0x20 */ float Unknown20;
    /* 0x24 */ int Unknown24[4];
    /* 0x34 */ int Unknown34[4];
    /* 0x44 */ float Visibility; // what the depth test gave
    /* 0x48 */ char Unknown48[0x88];
};

// A view's sun (descriptive name). Size 0x360.
struct tLensSun : public tLensHalo {
    /* 0xD0 */ char UnknownD0[0x290];
};

// The camera a view's halos are projected with (SSX 3's struct; descriptive name). Size 0x60.
struct tLensView {
    /* 0x00 */ tViewportWindow ViewRect;
    /* 0x10 */ t4Matrix ViewMat;
    /* 0x50 */ float FOV;
    /* 0x54 */ float ZNear;
    /* 0x58 */ float ZFar;
};

// The node that draws the lens effects (RTTI name): two buffers, one filled while the other is drawn, for two views.
class cLensFXObjNode : public cBxObjNode {
public:
    virtual ~cLensFXObjNode();
    virtual void func_0017DF00();
    virtual float unknownSlot9(float depth, const int* rect, const int* sampleRect) = 0; // tests a halo's depth
    virtual void unknownSlot10() = 0;
    virtual void unknownSlot11(tLensView* view) = 0;
    virtual void unknownSlot12(tLensHalo* halo) = 0;
    virtual void unknownSlot13(tLensSun* sun) = 0;
    virtual void unknownSlot14() = 0;
    virtual void unknownSlot15() = 0;

    void func_001CC190();
    void func_001CD040();
    void func_001CDC78();
    void func_001CDC80();
    void func_001CDFC0(float intensity);
    float func_001CE000();

    /* 0x000C */ int Buffer;      // the buffer being filled
    /* 0x0010 */ int ReadyBuffer; // the last buffer whose views are all filled, or -1
    /* 0x0014 */ int View;
    /* 0x0018 */ int TextureWidth;
    /* 0x001C */ int TextureHeight;
    /* 0x0020 */ int NumViews[2]; // [buffer]
    /* 0x0028 */ char Unknown0028[8];
    /* 0x0030 */ tLensView Views[2][2];     // [buffer][view]
    /* 0x01B0 */ int NumHalos[2][2];        // [buffer][view]
    /* 0x01C0 */ tLensHalo Halos[2][2][10]; // [buffer][view]
    /* 0x2240 */ tLensSun Suns[2][2];       // [buffer][view]
    /* 0x2FC0 */ int Texture;
    /* 0x2FC4 */ float Unknown2FC4[5];
    /* 0x2FD8 */ float Intensity; // 0 to 1
};

#endif /* OBJECT_LENSFX_H */
