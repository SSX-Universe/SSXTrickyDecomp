#ifdef SKIP_ASM
#pragma implementation "lensfx.h"
#endif
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "bx/appman.h"
#include "main/game.h"
#include "object/objunknown346488.h"
#include "render/lightman.h"
#include "render/graphicsman.h"
#ifdef SKIP_ASM
#include "math/eamath.h"
#include "math/matrix.h"
#include "math/vector.h"
#endif
#include "object/lensfx.h"

#ifdef SKIP_ASM
float fSin(float angle); // the sine of an angle
float fCos(float angle); // the cosine of an angle

// Descriptive name: transform with the vector first. placeHalos computes the vector before it reads the matrix's
// address; with the matrix first it is at 98.8%.
inline t4Vector transformed(const t4Vector& v, const t4Matrix& m)
{
    return transform(m, v);
}

// Descriptive name: a corner's x and y from a vector. placeHalos sets four corners with it;
// written in place, it is at 92.9%.
inline void setPoint(t2Vector& point, const t4Vector& v)
{
    point.Vector.X = v.Vector.X;
    point.Vector.Y = v.Vector.Y;
}
#endif

void addHalos(cCourseData* obj, cLensFXObjNode* node);

INCLUDE_ASM("object/lensfx", __14cLensFXObjNodei);
#ifdef SKIP_ASM
cLensFXObjNode::cLensFXObjNode(const int bucket) : cBxObjNode(bucket)
{
    ReadyBuffer = Buffer = -1;
    for (int buffer = 0; buffer < 2; buffer++) {
        for (int view = 0; view < 2; view++) {
            NumHalos[buffer][view] = 0;
        }
    }
    for (int buffer = 0; buffer < 2; buffer++) {
        NumViews[buffer] = 0;
    }
    cAppMan::TheAppMan->GraphicsMan->SetLensFXCallBack(_drawFrameCallBack, this);
    Intensity = 1.0f;
    Texture = cAppMan::TheAppMan->EffectsLoader->Textures[28];
}
#endif

INCLUDE_ASM("object/lensfx", _$_14cLensFXObjNode);
#ifdef SKIP_ASM
cLensFXObjNode::~cLensFXObjNode()
{
    cAppMan::TheAppMan->GraphicsMan->SetLensFXCallBack(0, 0);
}
#endif

INCLUDE_ASM("object/lensfx", render__14cLensFXObjNode);
#ifdef SKIP_ASM
// Fills the current view's camera and starts its halos; the buffer is ready when its last view is filled.
void cLensFXObjNode::render()
{
    View = cAppMan::TheAppMan->Game->CurrentView;
    if (View == 0) {
        Buffer = (Buffer + 1) & 1;
    }
    NumViews[Buffer] = cAppMan::TheAppMan->Game->NumViews;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    Views[Buffer][View].mViewRect = graphics->GetViewportWindow();
    Views[Buffer][View].mViewMat = graphics->GetView();
    graphics->GetViewportPerspective(Views[Buffer][View].mFOV, Views[Buffer][View].mZNear, Views[Buffer][View].mZFar);
    NumHalos[Buffer][View] = 0;
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(cAppMan::TheAppMan->Game->CourseConf);
    Unknown2FC4[0] = Intensity * settings->Unknown3C;
    Unknown2FC4[1] = Intensity * settings->Unknown40;
    Unknown2FC4[2] = Intensity * settings->Unknown44;
    Unknown2FC4[3] = Intensity * settings->Unknown24;
    Unknown2FC4[4] = Intensity * settings->Unknown10;
    TextureWidth = graphics->GetTextureWidth(Texture);
    TextureHeight = graphics->GetTextureHeight(Texture);
    addHalos(&gCourseData, this);
    placeSun();
    placeHalos();
    if (View == NumViews[Buffer] - 1) {
        ReadyBuffer = Buffer;
    }
}
#endif

INCLUDE_ASM("object/lensfx", func_001CC088__14cLensFXObjNodeP12tLightRecordf);
#ifdef SKIP_ASM
void cLensFXObjNode::func_001CC088(tLightRecord* light, float distance)
{
    int numHalos = NumHalos[Buffer][View];
    tLensHalo* halo;
    if (numHalos >= 10) {
        float farthest = 0.0f;
        int index = -1;
        for (int i = 0; i < numHalos; i++) {
            if (farthest < Halos[Buffer][View][i].Distance) {
                farthest = Halos[Buffer][View][i].Distance;
                index = i;
            }
        }
        if (!(distance < farthest)) {
            return;
        }
        halo = &Halos[Buffer][View][index];
    } else {
        halo = &Halos[Buffer][View][NumHalos[Buffer][View]++];
    }
    halo->Light = light;
    halo->Distance = distance;
    halo->Active = 1;
}
#endif

INCLUDE_ASM("object/lensfx", placeHalos__14cLensFXObjNode);
#ifdef SKIP_ASM
// Places the current view's halos: the part of the z buffer their depth is tested in, two upright rectangles and one
// that turns with the place on the screen. The last two grow towards the middle of the view.
// 99.6%, see doc/problematic_functions.md
void cLensFXObjNode::placeHalos()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(cAppMan::TheAppMan->Game->CourseConf);
    int numHalos = NumHalos[Buffer][View]; // read once, before the calls in the loop
    for (int i = 0; i < numHalos; i++) {
        tLensHalo* halo = &Halos[Buffer][View][i];
        t4Vector position(halo->Light->m_fvWorldPos, 1.0f);
        halo->Centre = graphics->GetScreenCoord(position);
        halo->Unknown24.W = 16;
        halo->Unknown24.H = 8;
        halo->Unknown24.X = static_cast<int>(halo->Centre.x() - 8.0f);
        halo->Unknown24.Y = static_cast<int>(halo->Centre.y() - 4.0f);
        halo->Unknown34 = halo->Unknown24;
        halo->Unknown34.X = bracket(0, halo->Unknown34.X, Views[Buffer][View].mViewRect.X + Views[Buffer][View].mViewRect.W - 16);
        // The limit of y is taken from the rectangle's X, as in retail.
        halo->Unknown34.Y = bracket(0, halo->Unknown34.Y, Views[Buffer][View].mViewRect.X + Views[Buffer][View].mViewRect.H - 8);

        // All three kinds have one of these flags (addHalos adds no others).
        float radius;
        float depth;
        switch (halo->Light->Unknown04 & 0x70) {
        case 0x10:
            radius = 100.73963f;
            depth = 300.0f;
            break;
        case 0x20:
            radius = 200.07841f;
            depth = 500.0f;
            break;
        case 0x40:
            radius = 500.0f;
            depth = 800.0f;
            break;
        }

        // The depth is taken at a point a little nearer to the camera. Without a name for front it's 98.5%.
        t3Vector toCamera(Views[Buffer][View].mViewMat.Rows[0].Vector.Z, Views[Buffer][View].mViewMat.Rows[1].Vector.Z,
                          Views[Buffer][View].mViewMat.Rows[2].Vector.Z);
        t4Vector front = position - t4Vector(toCamera * depth, 0.0f);
        halo->Unknown20 = graphics->GetScreenCoord(front).z();

        t4Vector right = transformed(t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Views[Buffer][View].mViewMat);
        t4Vector above = transformed(t4Vector(0.0f, -1.0f, 0.0f, 0.0f), Views[Buffer][View].mViewMat);
        t4Vector rightEdge = position + right * radius;
        t4Vector aboveEdge = position + above * radius;
        rightEdge.w() = 1.0f;
        aboveEdge.w() = 1.0f;
        t4Vector screenRight = graphics->GetScreenCoord(rightEdge);
        t4Vector screenAbove = graphics->GetScreenCoord(aboveEdge);
        halo->Quads[0].W = static_cast<int>((screenRight.x() - halo->Centre.x()) * 2.0f);
        halo->Quads[0].H = static_cast<int>((screenAbove.y() - halo->Centre.y()) * 2.0f);
        halo->Quads[0].X = static_cast<int>(halo->Centre.x() - halo->Quads[0].W * 0.5f);
        halo->Quads[0].Y = static_cast<int>(halo->Centre.y() - halo->Quads[0].H * 0.5f);
        halo->Quads[0].U = static_cast<int>(TextureWidth * 0.0f);
        halo->Quads[0].V = static_cast<int>(TextureHeight * 0.0f);
        halo->Quads[0].UW = static_cast<int>(TextureWidth * 0.5f);
        halo->Quads[0].VH = static_cast<int>(TextureHeight * 0.5f);

        // The place in the view, from -1 to 1, and how near it is to the middle.
        float x = halo->Centre.x() - Views[Buffer][View].mViewRect.X;
        float y = halo->Centre.y() - Views[Buffer][View].mViewRect.Y;
        x = (x + x) / Views[Buffer][View].mViewRect.W - 1.0f;
        y = (y + y) / Views[Buffer][View].mViewRect.H - 1.0f;
        float nearness = (1.41422f - EA::Math::fSqrt(x * x + y * y)) * 0.70710355f;
        nearness *= nearness;
        nearness *= nearness;
        float size = radius * (settings->Unknown34 + nearness * 1.0095813f);
        rightEdge = position + right * size;
        aboveEdge = position + above * size;
        rightEdge.w() = 1.0f;
        aboveEdge.w() = 1.0f;
        screenRight = graphics->GetScreenCoord(rightEdge);
        screenAbove = graphics->GetScreenCoord(aboveEdge);
        halo->Quads[1].W = static_cast<int>((screenRight.x() - halo->Centre.x()) * 2.0f);
        halo->Quads[1].H = static_cast<int>((screenAbove.y() - halo->Centre.y()) * 2.0f);
        halo->Quads[1].X = static_cast<int>(halo->Centre.x() - halo->Quads[1].W * 0.5f);
        halo->Quads[1].Y = static_cast<int>(halo->Centre.y() - halo->Quads[1].H * 0.5f);
        halo->Quads[1].U = static_cast<int>(TextureWidth * 0.5f);
        halo->Quads[1].V = static_cast<int>(TextureHeight * 0.0f);
        halo->Quads[1].UW = static_cast<int>(TextureWidth * 0.5f);
        halo->Quads[1].VH = static_cast<int>(TextureHeight * 0.5f);

        // The third rectangle turns by up to a quarter to each side.
        float angle = -(x * 3.1415927f * 0.5f);
        right = transformed(t4Vector(fCos(angle), fSin(angle), 0.0f, 0.0f), Views[Buffer][View].mViewMat);
        angle += 3.1415927f / 2.0f;
        above = transformed(t4Vector(-fCos(angle), -fSin(angle), 0.0f, 0.0f), Views[Buffer][View].mViewMat);
        float turnedSize = radius * (settings->Unknown38 + nearness * 1.2522545f);
        rightEdge = position + right * turnedSize;
        aboveEdge = position + above * turnedSize;
        rightEdge.w() = 1.0f;
        aboveEdge.w() = 1.0f;
        screenRight = graphics->GetScreenCoord(rightEdge) - halo->Centre;
        screenAbove = graphics->GetScreenCoord(aboveEdge) - halo->Centre;
        setPoint(halo->Corners[0], halo->Centre - screenRight - screenAbove);
        setPoint(halo->Corners[1], halo->Centre + screenRight - screenAbove);
        setPoint(halo->Corners[2], halo->Centre + screenRight + screenAbove);
        setPoint(halo->Corners[3], halo->Centre - screenRight + screenAbove);
        halo->U = static_cast<int>(TextureWidth * 0.0f);
        halo->V = static_cast<int>(TextureHeight * 0.5f);
        halo->UW = static_cast<int>(TextureWidth * 0.5f);
        halo->VH = static_cast<int>(TextureHeight * 0.5f);

        t3Vector colour = !(halo->Light->Colour * halo->Light->Unknown08);
        halo->Red = colour.Vector.X;
        halo->Green = colour.Vector.Y;
        halo->Blue = colour.Vector.Z;
        halo->Unknown48 = 1.0f;
        float half = settings->HaloDistance * 0.5f;
        if (half < halo->Distance) {
            halo->Unknown48 = (half - (halo->Distance - half)) / half;
        } else {
            halo->Unknown48 = 1.0f;
        }
    }
}
#endif

INCLUDE_RODATA("object/lensfx", _vt$14cLensFXObjNode);

#ifdef SKIP_ASM
// Descriptive name: The angle and alpha of the sun's rays.
static const tLensRay kSunRays[37] = {
    { 0.0f, 0.285714f },
    { 0.261799f, 0.47619f },
    { 0.453786f, 0.761905f },
    { 0.541052f, 0.571429f },
    { 0.698132f, 0.285714f },
    { 0.959931f, 0.428571f },
    { 1.169371f, 0.523809f },
    { 1.343903f, 0.809524f },
    { 1.413717f, 0.714286f },
    { 1.518436f, 0.380952f },
    { 1.745329f, 0.809524f },
    { 1.815142f, 0.666667f },
    { 1.937315f, 0.857143f },
    { 1.989675f, 0.238095f },
    { 2.268928f, 0.428571f },
    { 2.478367f, 0.714286f },
    { 2.583087f, 0.809524f },
    { 2.6529f, 0.571429f },
    { 2.80998f, 0.285714f },
    { 3.071779f, 0.190476f },
    { 3.368485f, 0.333333f },
    { 3.612831f, 0.714286f },
    { 3.717551f, 0.619048f },
    { 3.857177f, 0.714286f },
    { 3.961897f, 0.238095f },
    { 4.24115f, 0.428571f },
    { 4.450589f, 0.333333f },
    { 4.694935f, 0.714286f },
    { 4.799655f, 0.428571f },
    { 5.009095f, 0.666667f },
    { 5.131268f, 0.47619f },
    { 5.323254f, 0.761905f },
    { 5.410521f, 0.523809f },
    { 5.585053f, 0.190476f },
    { 5.881759f, 0.761905f },
    { 5.969026f, 0.523809f },
    { 6.143559f, 0.619048f },
};

void fSinCos(float angle, float* sine, float* cosine); // the sine and cosine of an angle

#endif

INCLUDE_RODATA("object/lensfx", D_00391C60);

INCLUDE_ASM("object/lensfx", placeSun__14cLensFXObjNode);
#ifdef SKIP_ASM
// Places the current view's sun: its rectangle on the screen, and the fan of rays from it to the view's edges.
void cLensFXObjNode::placeSun()
{
    tLensSun* sun = &Suns[Buffer][View];
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(cAppMan::TheAppMan->Game->CourseConf);
    if (!settings->SunEnabled) {
        sun->Active = 0;
        return;
    }

    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    // A sun beyond the far plane is brought in front of it and made smaller.
    float distance;
    float size;
    if (Views[Buffer][View].mZFar < settings->SunDistance) {
        distance = Views[Buffer][View].mZFar - 1.0f;
        size = settings->SunSize * (distance / settings->SunDistance);
    } else {
        size = settings->SunSize;
        distance = settings->SunDistance;
    }

    float sinHeading, cosHeading, sinPitch, cosPitch;
    fSinCos(settings->SunHeading * (3.1415927f / 180.0f), &sinHeading, &cosHeading);
    fSinCos(settings->SunPitch * (3.1415927f / 180.0f), &sinPitch, &cosPitch);
    t4Vector position;
    t4Vector sunPosition;
    position = -1.0f * Views[Buffer][View].mViewMat.getOffset();
    position = transform(Views[Buffer][View].mViewMat, position);
    position.w() = 0.0f;
    sunPosition = t4Vector(cosHeading * cosPitch, sinHeading * cosPitch, sinPitch, 1.0f);
    sunPosition *= distance;
    sunPosition += position;
    sunPosition.w() = 1.0f;
    if (graphics->GetOutCode(sunPosition)) {
        sun->Active = 0;
        return;
    }

    sun->Active = 1;
    sun->Centre = graphics->GetScreenCoord(sunPosition);
    sun->Unknown24.H = sun->Unknown24.W = 16;
    sun->Unknown24.X = static_cast<int>(sun->Centre.x() - 8.0f);
    sun->Unknown24.Y = static_cast<int>(sun->Centre.y() - 8.0f);
    sun->Unknown34 = sun->Unknown24;
    sun->Unknown34.X = bracket(0, sun->Unknown34.X, Views[Buffer][View].mViewRect.X + Views[Buffer][View].mViewRect.W - 16);
    // The limit of y is taken from the rectangle's X, as in retail.
    sun->Unknown34.Y = bracket(0, sun->Unknown34.Y, Views[Buffer][View].mViewRect.X + Views[Buffer][View].mViewRect.H - 16);
    sun->Unknown20 = sun->Centre.z();

    // The size on the screen, from a point to the right of the sun and one above it.
    int buffer = Buffer;
    int viewIndex = View;
    t4Vector right = transform(Views[buffer][viewIndex].mViewMat, t4Vector(1.0f, 0.0f, 0.0f, 0.0f)) * size;
    t4Vector above = transform(Views[buffer][viewIndex].mViewMat, t4Vector(0.0f, -1.0f, 0.0f, 0.0f)) * size;
    right += sunPosition;
    above += sunPosition;
    right.w() = 1.0f;
    above.w() = 1.0f;
    t4Vector screenRight = graphics->GetScreenCoord(right);
    t4Vector screenAbove = graphics->GetScreenCoord(above);
    sun->Quad.W = static_cast<int>((screenRight.x() - sun->Centre.x()) * 2.0f);
    sun->Quad.H = static_cast<int>((screenAbove.y() - sun->Centre.y()) * 2.0f);
    sun->Quad.X = static_cast<int>(sun->Centre.x() - sun->Quad.W * 0.5f);
    sun->Quad.Y = static_cast<int>(sun->Centre.y() - sun->Quad.H * 0.5f);
    sun->Quad.U = static_cast<int>(TextureWidth * 0.5f);
    sun->Quad.V = static_cast<int>(TextureHeight * 0.0f);
    sun->Quad.UW = static_cast<int>(TextureWidth * 0.5f);
    sun->Quad.VH = static_cast<int>(TextureHeight * 0.5f);
    sun->Unknown68 = 1.0f;
    sun->Red = settings->SunRed / 255.0f;
    sun->Green = settings->SunGreen / 255.0f;
    sun->Blue = settings->SunBlue / 255.0f;
    sun->Unknown78 = 1.0f;
    sun->RayRed = settings->RayRed / 255.0f;
    sun->RayGreen = settings->RayGreen / 255.0f;
    sun->RayBlue = settings->RayBlue / 255.0f;

    // The rays are laid out in a square from -1 to 1 that covers the view. An extra ray goes to each of its corners.
    float x = Views[Buffer][View].mViewRect.X;
    float y = Views[Buffer][View].mViewRect.Y;
    float w = Views[Buffer][View].mViewRect.W;
    float h = Views[Buffer][View].mViewRect.H;
    t2Vector centre;
    centre.x() = (sun->Centre.x() - x) * 2.0f / w - 1.0f;
    centre.y() = (sun->Centre.y() - y) * 2.0f / h - 1.0f;
    t2Vector edge;
    t2Vector corners[4];
    corners[0].x() = 1.0f;
    corners[0].y() = 1.0f;
    corners[1].x() = -1.0f;
    corners[1].y() = 1.0f;
    corners[2].x() = -1.0f;
    corners[2].y() = -1.0f;
    corners[3].x() = 1.0f;
    corners[3].y() = -1.0f;
    float angles[4];
    float sine, cosine;
    for (int i = 0; i < 4; i++) {
        cosine = corners[i].x() - centre.x();
        sine = corners[i].y() - centre.y();
        float angle;
        if (0.0f < cosine) {
            angle = EA::Math::fATan(sine / cosine);
        } else if (cosine < 0.0f) {
            angle = EA::Math::fATan(sine / cosine) + 3.1415927f;
        } else if (0.0f < sine) {
            angle = 3.1415927f / 2.0f;
        } else {
            angle = -(3.1415927f / 2.0f);
        }
        if (angle < 0.0f) {
            angle += 6.2831855f;
        }
        angles[i] = angle;
    }

    int numPoints = 0;
    int corner = 0;
    for (int i = 0; i < 37; i++) {
        float angle;
        float alpha;
        if (corner < 4 && angles[corner] < kSunRays[i].Angle) {
            angle = angles[corner];
            alpha = kSunRays[i - 1].Alpha;
            corner++;
            i--;
        } else {
            angle = kSunRays[i].Angle;
            alpha = kSunRays[i].Alpha;
        }
        fSinCos(angle, &sine, &cosine);
        float scaleX = 10.0f;
        float scaleY = 10.0f;
        if (0.0f < cosine) {
            scaleX = (1.0f - centre.x()) / cosine;
        } else if (cosine < 0.0f) {
            scaleX = (-1.0f - centre.x()) / cosine;
        }
        if (0.0f < sine) {
            scaleY = (1.0f - centre.y()) / sine;
        } else if (sine < 0.0f) {
            scaleY = (-1.0f - centre.y()) / sine;
        }
        if (scaleX < scaleY) {
            edge.y() = centre.y() + scaleX * sine;
            if (0.0f < cosine) {
                edge.x() = 1.0f;
            } else {
                edge.x() = -1.0f;
            }
        } else {
            edge.x() = centre.x() + scaleY * cosine;
            if (0.0f < sine) {
                edge.y() = 1.0f;
            } else {
                edge.y() = -1.0f;
            }
        }
        sun->Points[numPoints].x() = x + (edge.x() + 1.0f) * 0.5f * (w - 1.0f);
        sun->Points[numPoints].y() = y + (edge.y() + 1.0f) * 0.5f * (h - 1.0f);
        float length = (edge.x() - centre.x()) * (edge.x() - centre.x()) + (edge.y() - centre.y()) * (edge.y() - centre.y());
        if (3.0f < length) {
            length = 3.0f;
        }
        sun->Alphas[numPoints].Centre = alpha;
        sun->Alphas[numPoints].Edge = (3.0f - length) / 3.0f;
        numPoints++;
    }
    // The last point closes the fan.
    sun->Points[numPoints] = sun->Points[0];
    sun->Alphas[numPoints].Centre = sun->Alphas[0].Centre;
    sun->Alphas[numPoints].Edge = sun->Alphas[0].Edge;
    numPoints++;
    sun->NumPoints = numPoints;
}
#endif

INCLUDE_ASM("object/lensfx", _drawFrameCallBack__14cLensFXObjNodePv);
#ifdef SKIP_ASM
void cLensFXObjNode::_drawFrameCallBack(void* data)
{
    static_cast<cLensFXObjNode*>(data)->drawReadyBuffer();
}
#endif

INCLUDE_ASM("object/lensfx", drawReadyBuffer__14cLensFXObjNode);
#ifdef SKIP_ASM
// Tests the depth of the ready buffer's suns and halos, then draws them if any can be seen.
void cLensFXObjNode::drawReadyBuffer()
{
    int buffer = ReadyBuffer;
    if (buffer >= 0) {
        bool visible = false;
        for (int view = 0; view < NumViews[buffer]; view++) {
            tLensSun* sun = &Suns[buffer][view];
            if (sun->Active) {
                sun->Visibility = sampleZBuffer(sun->Unknown34, sun->Unknown24, sun->Unknown20);
                if (sun->Visibility != 0.0f) {
                    visible = true;
                }
            }
            for (int i = 0; i < NumHalos[buffer][view]; i++) {
                tLensHalo* halo = &Halos[buffer][view][i];
                if (halo->Active) {
                    halo->Visibility = sampleZBuffer(halo->Unknown34, halo->Unknown24, halo->Unknown20);
                    if (halo->Visibility != 0.0f) {
                        visible = true;
                    }
                }
            }
        }
        if (visible) {
            beginPacket();
            for (int view = 0; view < NumViews[buffer]; view++) {
                setView(&Views[buffer][view]);
                tLensSun* sun = &Suns[buffer][view];
                if (sun->Active) {
                    drawSun(sun);
                }
                for (int i = 0; i < NumHalos[buffer][view]; i++) {
                    drawHalo(&Halos[buffer][view][i]);
                }
                func_001EAB88();
            }
            endPacket();
        }
    }
}
#endif

INCLUDE_ASM("object/lensfx", setIntensity__14cLensFXObjNodef);
#ifdef SKIP_ASM
void cLensFXObjNode::setIntensity(float intensity)
{
    Intensity = bracket(0.0f, intensity, 1.0f);
}
#endif

INCLUDE_ASM("object/lensfx", getIntensity__14cLensFXObjNode);
#ifdef SKIP_ASM
float cLensFXObjNode::getIntensity()
{
    return Intensity;
}
#endif

INCLUDE_RODATA("object/lensfx", D_00391CFC);

INCLUDE_ASM("object/lensfx", __tf14cLensFXObjNode);

INCLUDE_ASM("object/lensfx", func_001CE058);

INCLUDE_ASM("object/lensfx", func_001CE088);

INCLUDE_ASM("object/lensfx", func_001CE0C0);
