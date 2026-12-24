// Descriptive file name.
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

enum {
    NUM_LENS_BUFFERS = 2,
    MAX_LENS_VIEWS = 2,
    MAX_LENS_HALOS = 10, // in a view
    NUM_SUN_RAYS = 37,
};

// Descriptive name: a rectangle in pixels.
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
    /* 0x20 */ float Depth; // of a point a little nearer to the camera
    /* 0x24 */ tLensRect TestBox; // where the depth is tested
    /* 0x34 */ tLensRect SampleRect; // the same kept inside the view: the part of the z buffer that is read
    /* 0x44 */ float Visibility; // what the depth test gave, a factor of the alpha
    /* 0x48 */ float Fade; // the other factor of the alpha: 1 near the camera, down to 0 at the course's halo distance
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
    /* 0x020 */ float Depth;
    /* 0x024 */ tLensRect TestBox; // where the depth is tested
    /* 0x034 */ tLensRect SampleRect; // the same kept inside the view: the part of the z buffer that is read
    /* 0x044 */ float Visibility; // what the depth test gave, a factor of the alpha
    /* 0x048 */ tLensQuad Quad;
    /* 0x068 */ float Alpha; // always 1, and never read, like RayAlpha
    /* 0x06C */ float Red;
    /* 0x070 */ float Green;
    /* 0x074 */ float Blue;
    /* 0x078 */ float RayAlpha;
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

// The camera a view's halos are projected with. Size 0x60.
struct tViewInfo {
    /* 0x00 */ tViewportWindow mViewRect;
    /* 0x10 */ t4Matrix mViewMat;
    /* 0x50 */ float mFOV;
    /* 0x54 */ float mZNear;
    /* 0x58 */ float mZFar;
};

// The node that draws the lens effects: two buffers, one filled while the other is drawn, for two views.
class cLensFXObjNode : public cBxObjNode {
public:
    cLensFXObjNode(const int bucket);
    virtual ~cLensFXObjNode();
    virtual void render();
    // How much of a box is in front of what was drawn at a depth, from 0 to 1.
    virtual float sampleZBuffer(tLensRect& sampleRect, tLensRect& box, float z) = 0;
    // Descriptive names, from here to addHalo: starts the packet.
    virtual void beginPacket() = 0;
    // Sets the view to draw in and clips to its rectangle.
    virtual void setView(tViewInfo* viewInfo) = 0;
    virtual void drawHalo(tLensHalo* halo) = 0;
    virtual void drawSun(tLensSun* sun) = 0;
    virtual void endView() = 0;
    virtual void endPacket() = 0;

    // Adds a halo to the view, or replaces the farthest when all are used.
    void addHalo(tLightRecord* light, float distance);
    // Descriptive name: works out where the halos of the current view are on the screen.
    void placeHalos();
    // Descriptive name: works out where the sun of the current view is on the screen.
    void placeSun();
    static void _drawFrameCallBack(void* data);
    // Descriptive name: tests which suns and halos of the ready buffer can be seen, and draws them.
    void drawReadyBuffer();
    // Descriptive name: sets how strong all lens effects are, from 0 to 1.
    void setIntensity(float intensity);
    // Descriptive name: how strong they are.
    float getIntensity();

    /* 0x000C */ int Buffer;      // the buffer being filled
    /* 0x0010 */ int ReadyBuffer; // the last buffer whose views are all filled, or -1
    /* 0x0014 */ int View;
    /* 0x0018 */ int TextureWidth;
    /* 0x001C */ int TextureHeight;
    /* 0x0020 */ int NumViews[NUM_LENS_BUFFERS];
    /* 0x0028 */ char Unknown0028[8];
    /* 0x0030 */ tViewInfo Views[NUM_LENS_BUFFERS][MAX_LENS_VIEWS];
    /* 0x01B0 */ int NumHalos[NUM_LENS_BUFFERS][MAX_LENS_VIEWS];
    /* 0x01C0 */ tLensHalo Halos[NUM_LENS_BUFFERS][MAX_LENS_VIEWS][MAX_LENS_HALOS];
    /* 0x2240 */ tLensSun Suns[NUM_LENS_BUFFERS][MAX_LENS_VIEWS];
    /* 0x2FC0 */ int Texture;
    /* 0x2FC4 */ float HaloAlphas[3]; // of a halo's three rectangles, for the course
    /* 0x2FD0 */ float SunAlpha;
    /* 0x2FD4 */ float RayAlpha;
    /* 0x2FD8 */ float Intensity; // 0 to 1
};
// Descriptive name: makes the object that draws the lens effects, this platform's kind (visualfx/ps2lensfx).
cLensFXObjNode* createLensFX(int bucket, int flags);

#endif /* OBJECT_LENSFX_H */
