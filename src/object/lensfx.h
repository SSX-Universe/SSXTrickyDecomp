// Descriptive file name (the real one isn't known).
#ifndef OBJECT_LENSFX_H
#define OBJECT_LENSFX_H

#pragma interface

#include "common.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "math/vector2.h"
#include "render/graphicsman.h"

struct tLightRecord;

// A rectangle in pixels: util/menu.h's tRect, whose header can't be included with render/ps2graphicsman.h (both define
// tRGB; descriptive name).
struct tLensRect {
    int X;
    int Y;
    int W;
    int H;
};

// A rectangle and the texture area it shows, in pixels (descriptive name).
struct tLensQuad {
    /* 0x00 */ int X;
    /* 0x04 */ int Y;
    /* 0x08 */ int W;
    /* 0x0C */ int H;
    /* 0x10 */ int U;
    /* 0x14 */ int V;
    /* 0x18 */ int UW;
    /* 0x1C */ int VH;
};

// A light's halo on the screen: two upright rectangles and a turned one (descriptive name). Size 0xD0.
struct tLensHalo {
    /* 0x00 */ int Active; // nothing is drawn while this is 0
    /* 0x04 */ char Unknown04[0xC];
    /* 0x10 */ t4Vector Centre; // on the screen
    /* 0x20 */ float Unknown20; // the depth
    /* 0x24 */ tLensRect Unknown24;
    /* 0x34 */ tLensRect Unknown34; // the part of the z buffer the depth test reads
    /* 0x44 */ float Visibility; // what the depth test gave, a factor of the alpha
    /* 0x48 */ float Unknown48; // the other factor of the alpha
    /* 0x4C */ float Red;
    /* 0x50 */ float Green;
    /* 0x54 */ float Blue;
    /* 0x58 */ tLensQuad Quads[2];
    /* 0x98 */ t2Vector Corners[4]; // in order around the rectangle
    /* 0xB8 */ int U;
    /* 0xBC */ int V;
    /* 0xC0 */ int UW;
    /* 0xC4 */ int VH;
    /* 0xC8 */ float Distance; // from the camera
    /* 0xCC */ tLightRecord* Light;
};

// The alpha of a point of the sun's rays, at the centre and at the edge (descriptive name).
struct tLensRayAlpha {
    /* 0x0 */ float Centre;
    /* 0x4 */ float Edge;
};

// The sun's halo: a rectangle and a fan of rays around the centre (descriptive name). It's laid out like tLensHalo up
// to Visibility. Size 0x360.
struct tLensSun {
    /* 0x000 */ int Active; // nothing is drawn while this is 0
    /* 0x004 */ char Unknown004[0xC];
    /* 0x010 */ t4Vector Centre; // on the screen
    /* 0x020 */ float Unknown20; // the depth
    /* 0x024 */ tLensRect Unknown24;
    /* 0x034 */ tLensRect Unknown34; // the part of the z buffer the depth test reads
    /* 0x044 */ float Visibility; // what the depth test gave, a factor of the alpha
    /* 0x048 */ tLensQuad Quad;
    /* 0x068 */ float Unknown68; // set to 1, as Unknown78 (the colours' alphas?)
    /* 0x06C */ float Red;
    /* 0x070 */ float Green;
    /* 0x074 */ float Blue;
    /* 0x078 */ float Unknown78;
    /* 0x07C */ float RayRed;
    /* 0x080 */ float RayGreen;
    /* 0x084 */ float RayBlue;
    /* 0x088 */ int NumPoints;
    /* 0x08C */ t2Vector Points[45];
    /* 0x1F4 */ tLensRayAlpha Alphas[45];
    /* 0x35C */ char Unknown35C[4];
};

// An entry of the rays' table at kSunRays (descriptive name).
struct tLensRay {
    /* 0x0 */ float Angle; // in radians, rising
    /* 0x4 */ float Alpha;
};

// The course's lens effect settings, at 0x2C of the game (descriptive name). The colours are 0 to 255.
struct tLensSettings {
    /* 0x00 */ int SunEnabled;
    /* 0x04 */ int RayRed;
    /* 0x08 */ int RayGreen;
    /* 0x0C */ int RayBlue;
    /* 0x10 */ float Unknown10; // the rays' alpha
    /* 0x14 */ float SunSize;
    /* 0x18 */ int SunRed;
    /* 0x1C */ int SunGreen;
    /* 0x20 */ int SunBlue;
    /* 0x24 */ float Unknown24; // the sun's alpha
    /* 0x28 */ float SunHeading; // in degrees, as the pitch
    /* 0x2C */ float SunPitch;
    /* 0x30 */ float SunDistance;
    /* 0x34 */ float Unknown34; // the least sizes of a halo's second and turned rectangles, as factors of its radius
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C; // the alphas of a halo's three rectangles
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ char Unknown48[0x14];
    /* 0x5C */ float HaloDistance; // a halo fades out from half of it
};

// The camera a view's halos are projected with (SSX 3's name and members). Size 0x60.
struct tViewInfo {
    /* 0x00 */ tViewportWindow mViewRect;
    /* 0x10 */ t4Matrix mViewMat;
    /* 0x50 */ float mFOV;
    /* 0x54 */ float mZNear;
    /* 0x58 */ float mZFar;
};

// The node that draws the lens effects (RTTI name): two buffers, one filled while the other is drawn,
// for two views. The virtuals from slot 10 on are named after cPS2LensFXObjNode's functions.
class cLensFXObjNode : public cBxObjNode {
public:
    cLensFXObjNode(const int bucket);
    virtual ~cLensFXObjNode();
    virtual void render();
    virtual float sampleZBuffer(tLensRect& sampleRect, tLensRect& box, float z) = 0; // SSX 3's name; its own signature
    virtual void beginPacket() = 0;                    // starts the packet
    virtual void setView(tViewInfo* viewInfo) = 0; // sets the view and its scissor rectangle
    virtual void drawHalo(tLensHalo* halo) = 0;     // draws a halo
    virtual void drawSun(tLensSun* sun) = 0;       // draws the sun
    virtual void func_001EAB88() = 0;
    virtual void endPacket() = 0; // ends the packet

    void func_001CC088(tLightRecord* light, float distance); // adds a halo, or replaces the farthest when all are used
    // Descriptive name: works out where the halos of the current view are on the screen.
    void placeHalos();
    // Descriptive name: works out where the sun of the current view is on the screen.
    void placeSun();
    static void _drawFrameCallBack(void* data); // SSX 3's name
    // Descriptive name: tests which suns and halos of the ready buffer can be seen, and draws them.
    void drawReadyBuffer();
    // Descriptive name: Sets the intensity of the lens flare.
    void setIntensity(float intensity);
    // Descriptive name: Returns the intensity of the lens flare.
    float getIntensity();

    /* 0x000C */ int Buffer;      // the buffer being filled
    /* 0x0010 */ int ReadyBuffer; // the last buffer whose views are all filled, or -1
    /* 0x0014 */ int View;
    /* 0x0018 */ int TextureWidth;
    /* 0x001C */ int TextureHeight;
    /* 0x0020 */ int NumViews[2]; // [buffer]
    /* 0x0028 */ char Unknown0028[8];
    /* 0x0030 */ tViewInfo Views[2][2];     // [buffer][view]
    /* 0x01B0 */ int NumHalos[2][2];        // [buffer][view]
    /* 0x01C0 */ tLensHalo Halos[2][2][10]; // [buffer][view]
    /* 0x2240 */ tLensSun Suns[2][2];       // [buffer][view]
    /* 0x2FC0 */ int Texture;
    /* 0x2FC4 */ float Unknown2FC4[5]; // alphas: a halo's three rectangles, the sun's rectangle and its rays
    /* 0x2FD8 */ float Intensity; // 0 to 1
};
// Descriptive name: makes the object that draws the lens effects, this platform's kind (visualfx/ps2lensfx).
cLensFXObjNode* createLensFX(int bucket, int flags);

#endif /* OBJECT_LENSFX_H */
