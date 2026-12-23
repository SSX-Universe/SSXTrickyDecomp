#ifdef SKIP_ASM
#pragma implementation "lensfx.h"
#endif
#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "object/lensfx.h"
#include "object/objunknown346488.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"

#ifdef SKIP_ASM
float func_00250D60(float angle); // the sine of an angle
float func_00250E98(float angle); // the cosine of an angle

// Descriptive name: the vector with a length of 1, or the vector itself when it has none (SSX 3 writes it as
// operator!). One use: written in place, func_001CC190 is at 98.9% instead of matching.
inline t3vect normalised(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Descriptive name: transform with the vector first. func_001CC190 computes the vector before it reads the matrix's
// address; with the matrix first it is at 98.8%.
inline t4Vector transformed(const t4Vector& v, const t4Matrix& m)
{
    return transform(m, v);
}

// Descriptive name: a corner's x and y from a vector. func_001CC190 sets four corners with it;
// written in place, it is at 92.9%.
inline void setPoint(t2Vector& point, const t4Vector& v)
{
    point.Vector.X = v.Vector.X;
    point.Vector.Y = v.Vector.Y;
}
#endif

void func_002006E8(cObjUnknown346488* obj, cLensFXObjNode* node);

INCLUDE_ASM("_Unknown/tu_001CBDB8", __14cLensFXObjNodei);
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
    D_00337C58->Unknown724->SetLensFXCallBack(_drawFrameCallBack, this);
    Intensity = 1.0f;
    Texture = D_00337C58->Unknown30->Textures[28];
}
#endif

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

INCLUDE_ASM("_Unknown/tu_001CBDB8", func_001CC088__14cLensFXObjNodeP12tLightRecordf);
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

INCLUDE_ASM("_Unknown/tu_001CBDB8", func_001CC190__14cLensFXObjNode);
#ifdef SKIP_ASM
// Places the current view's halos: the part of the z buffer their depth is tested in, two upright rectangles and one
// that turns with the place on the screen. The last two grow towards the middle of the view.
// 99.6%, see doc/problematic_functions.md
void cLensFXObjNode::func_001CC190()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(D_00337C58->Unknown730->Unknown2C);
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

        // All three kinds have one of these flags (func_002006E8 adds no others).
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
        right = transformed(t4Vector(func_00250E98(angle), func_00250D60(angle), 0.0f, 0.0f), Views[Buffer][View].mViewMat);
        angle += 3.1415927f / 2.0f;
        above = transformed(t4Vector(-func_00250E98(angle), -func_00250D60(angle), 0.0f, 0.0f), Views[Buffer][View].mViewMat);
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

        t3vect colour = normalised(halo->Light->Colour * halo->Light->Unknown08);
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

INCLUDE_RODATA("_Unknown/tu_001CBDB8", _vt$14cLensFXObjNode);

