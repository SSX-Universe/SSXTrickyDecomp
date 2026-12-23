#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "object/lensfx.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"

#ifdef SKIP_ASM
extern const tLensRay D_00391CF8[37]; // the sun's rays

void func_00250C10(float angle, float* sine, float* cosine); // the sine and cosine of an angle

// SSX 3's (from bxshadow.cpp): v times the matrix's columns.
static inline t4Vector transform(const t4Matrix& m, const t4Vector& v)
{
    return t4Vector(v.Vector.X * m.Rows[0].Vector.X + v.Vector.Y * m.Rows[0].Vector.Y +
                        v.Vector.Z * m.Rows[0].Vector.Z + v.Vector.W * m.Rows[0].Vector.W,
                    v.Vector.X * m.Rows[1].Vector.X + v.Vector.Y * m.Rows[1].Vector.Y +
                        v.Vector.Z * m.Rows[1].Vector.Z + v.Vector.W * m.Rows[1].Vector.W,
                    v.Vector.X * m.Rows[2].Vector.X + v.Vector.Y * m.Rows[2].Vector.Y +
                        v.Vector.Z * m.Rows[2].Vector.Z + v.Vector.W * m.Rows[2].Vector.W,
                    v.Vector.X * m.Rows[3].Vector.X + v.Vector.Y * m.Rows[3].Vector.Y +
                        v.Vector.Z * m.Rows[3].Vector.Z + v.Vector.W * m.Rows[3].Vector.W);
}
#endif

INCLUDE_ASM("render/lightman", func_001CD040__14cLensFXObjNode);
#ifdef SKIP_ASM
// Places the current view's sun: its rectangle on the screen, and the fan of rays from it to the view's edges.
void cLensFXObjNode::func_001CD040()
{
    tLensSun* sun = &Suns[Buffer][View];
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(D_00337C58->Unknown730->Unknown2C);
    if (!settings->SunEnabled) {
        sun->Active = 0;
        return;
    }

    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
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
    func_00250C10(settings->SunHeading * (3.1415927f / 180.0f), &sinHeading, &cosHeading);
    func_00250C10(settings->SunPitch * (3.1415927f / 180.0f), &sinPitch, &cosPitch);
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
        if (corner < 4 && angles[corner] < D_00391CF8[i].Angle) {
            angle = angles[corner];
            alpha = D_00391CF8[i - 1].Alpha;
            corner++;
            i--;
        } else {
            angle = D_00391CF8[i].Angle;
            alpha = D_00391CF8[i].Alpha;
        }
        func_00250C10(angle, &sine, &cosine);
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

INCLUDE_ASM("render/lightman", func_001CDC78__14cLensFXObjNode);
#ifdef SKIP_ASM
void cLensFXObjNode::func_001CDC78()
{
    func_001CDC80();
}
#endif

INCLUDE_ASM("render/lightman", func_001CDC80__14cLensFXObjNode);
#ifdef SKIP_ASM
// Tests the depth of the ready buffer's suns and halos, then draws them if any can be seen.
void cLensFXObjNode::func_001CDC80()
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
            func_001EA990();
            for (int view = 0; view < NumViews[buffer]; view++) {
                func_001EAA68(&Views[buffer][view]);
                tLensSun* sun = &Suns[buffer][view];
                if (sun->Active) {
                    func_001EB0A8(sun);
                }
                for (int i = 0; i < NumHalos[buffer][view]; i++) {
                    func_001EAB90(&Halos[buffer][view][i]);
                }
                func_001EAB88();
            }
            func_001EAA40();
        }
    }
}
#endif

INCLUDE_ASM("render/lightman", func_001CDFC0__14cLensFXObjNodef);
#ifdef SKIP_ASM
void cLensFXObjNode::func_001CDFC0(float intensity)
{
    Intensity = bracket(0.0f, intensity, 1.0f);
}
#endif

INCLUDE_ASM("render/lightman", func_001CE000__14cLensFXObjNode);
#ifdef SKIP_ASM
float cLensFXObjNode::func_001CE000()
{
    return Intensity;
}
#endif

INCLUDE_ASM("render/lightman", __tf14cLensFXObjNode);

INCLUDE_ASM("render/lightman", func_001CE058);

INCLUDE_ASM("render/lightman", __dv__C8t3Vectorf);
#ifdef SKIP_ASM
t3Vector t3Vector::operator/(float scale) const
{
    float inverse = 1.0f / scale;
    return t3Vector(Vector.X * inverse, Vector.Y * inverse, Vector.Z * inverse);
}
#endif

INCLUDE_ASM("render/lightman", __ml__C8t3VectorRC8t3Vector);
#ifdef SKIP_ASM
float t3Vector::operator*(const t3Vector& v) const
{
    return Vector.X * v.Vector.X + Vector.Y * v.Vector.Y + Vector.Z * v.Vector.Z;
}
#endif

INCLUDE_ASM("render/lightman", __9cLightMan);
#ifdef SKIP_ASM
cLightMan::cLightMan()
{
    TheLightMan = this;
}
#endif

INCLUDE_ASM("render/lightman", _$_9cLightMan);
#ifdef SKIP_ASM
cLightMan::~cLightMan()
{
    TheLightMan = 0;
}
#endif

INCLUDE_ASM("render/lightman", func_001CE140__FP10tLightMatsPC8t4VectorT1T1T1T1T1T1);
#ifdef SKIP_ASM
// The directions are the columns of the first matrix, the colours the rows of the second; a colour's first component goes
// last.
void func_001CE140(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2, const t4Vector* colour2)
{
    mats->Matrix0.Rows[0].Vector.X = direction0->Vector.X;
    mats->Matrix0.Rows[1].Vector.X = direction0->Vector.Y;
    mats->Matrix0.Rows[2].Vector.X = direction0->Vector.Z;
    mats->Matrix0.Rows[3].Vector.X = 0.0f;
    mats->Matrix0.Rows[0].Vector.Y = direction1->Vector.X;
    mats->Matrix0.Rows[1].Vector.Y = direction1->Vector.Y;
    mats->Matrix0.Rows[2].Vector.Y = direction1->Vector.Z;
    mats->Matrix0.Rows[3].Vector.Y = 0.0f;
    mats->Matrix0.Rows[0].Vector.Z = direction2->Vector.X;
    mats->Matrix0.Rows[1].Vector.Z = direction2->Vector.Y;
    mats->Matrix0.Rows[2].Vector.Z = direction2->Vector.Z;
    mats->Matrix0.Rows[3].Vector.Z = 0.0f;
    mats->Matrix0.Rows[0].Vector.W = 0.0f;
    mats->Matrix0.Rows[1].Vector.W = 0.0f;
    mats->Matrix0.Rows[2].Vector.W = 0.0f;
    mats->Matrix0.Rows[3].Vector.W = 1.0f;
    mats->Matrix1.Rows[0].Vector.X = colour0->Vector.Y;
    mats->Matrix1.Rows[1].Vector.X = colour1->Vector.Y;
    mats->Matrix1.Rows[2].Vector.X = colour2->Vector.Y;
    mats->Matrix1.Rows[3].Vector.X = ambient->Vector.Y;
    mats->Matrix1.Rows[0].Vector.Y = colour0->Vector.Z;
    mats->Matrix1.Rows[1].Vector.Y = colour1->Vector.Z;
    mats->Matrix1.Rows[2].Vector.Y = colour2->Vector.Z;
    mats->Matrix1.Rows[3].Vector.Y = ambient->Vector.Z;
    mats->Matrix1.Rows[0].Vector.Z = colour0->Vector.W;
    mats->Matrix1.Rows[1].Vector.Z = colour1->Vector.W;
    mats->Matrix1.Rows[2].Vector.Z = colour2->Vector.W;
    mats->Matrix1.Rows[3].Vector.Z = ambient->Vector.W;
    mats->Matrix1.Rows[0].Vector.W = colour0->Vector.X;
    mats->Matrix1.Rows[1].Vector.W = colour1->Vector.X;
    mats->Matrix1.Rows[2].Vector.W = colour2->Vector.X;
    mats->Matrix1.Rows[3].Vector.W = ambient->Vector.X;
    mats->Matrix1 *= 128.0f;
}
#endif

INCLUDE_ASM("render/lightman", func_001CE278__FP10tLightMats);
#ifdef SKIP_ASM
// Clears the light directions and sets the colours to full ambient.
void func_001CE278(tLightMats* mats)
{
    mats->Matrix0.Rows[0].Vector.X = 0.0f;
    mats->Matrix0.Rows[1].Vector.X = 0.0f;
    mats->Matrix0.Rows[2].Vector.X = 0.0f;
    mats->Matrix0.Rows[3].Vector.X = 0.0f;
    mats->Matrix0.Rows[0].Vector.Y = 0.0f;
    mats->Matrix0.Rows[1].Vector.Y = 0.0f;
    mats->Matrix0.Rows[2].Vector.Y = 0.0f;
    mats->Matrix0.Rows[3].Vector.Y = 0.0f;
    mats->Matrix0.Rows[0].Vector.Z = 0.0f;
    mats->Matrix0.Rows[1].Vector.Z = 0.0f;
    mats->Matrix0.Rows[2].Vector.Z = 0.0f;
    mats->Matrix0.Rows[3].Vector.Z = 0.0f;
    mats->Matrix0.Rows[0].Vector.W = 0.0f;
    mats->Matrix0.Rows[1].Vector.W = 0.0f;
    mats->Matrix0.Rows[2].Vector.W = 0.0f;
    mats->Matrix0.Rows[3].Vector.W = 1.0f;
    mats->Matrix1.Rows[0].Vector.X = 0.0f;
    mats->Matrix1.Rows[1].Vector.X = 0.0f;
    mats->Matrix1.Rows[2].Vector.X = 0.0f;
    mats->Matrix1.Rows[3].Vector.X = 128.0f;
    mats->Matrix1.Rows[0].Vector.Y = 0.0f;
    mats->Matrix1.Rows[1].Vector.Y = 0.0f;
    mats->Matrix1.Rows[2].Vector.Y = 0.0f;
    mats->Matrix1.Rows[3].Vector.Y = 128.0f;
    mats->Matrix1.Rows[0].Vector.Z = 0.0f;
    mats->Matrix1.Rows[1].Vector.Z = 0.0f;
    mats->Matrix1.Rows[2].Vector.Z = 0.0f;
    mats->Matrix1.Rows[3].Vector.Z = 128.0f;
    mats->Matrix1.Rows[0].Vector.W = 0.0f;
    mats->Matrix1.Rows[1].Vector.W = 0.0f;
    mats->Matrix1.Rows[2].Vector.W = 0.0f;
    mats->Matrix1.Rows[3].Vector.W = 128.0f;
}
#endif

INCLUDE_ASM("render/lightman", func_001CE310__FP10tLightMatsPC8t4Matrix);
#ifdef SKIP_ASM
// Turns the light directions by a model's matrix, whose position is left out.
void func_001CE310(tLightMats* mats, const t4Matrix* transform)
{
    {
        t4Matrix product = *transform * mats->Matrix0;
        mats->Matrix0.Rows[0] = product.Rows[0];
        mats->Matrix0.Rows[1] = product.Rows[1];
        mats->Matrix0.Rows[2] = product.Rows[2];
    }
    mats->Matrix0.Rows[3] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("render/lightman", ClearChannel__9cLightMani);

INCLUDE_ASM("render/lightman", SetChannel__9cLightManii);

INCLUDE_ASM("render/lightman", LoadLight__9cLightManii);

INCLUDE_ASM("render/lightman", CreateAmbient__9cLightManiRC5tARGBf);

INCLUDE_ASM("render/lightman", func_001CE400);

INCLUDE_ASM("render/lightman", __tf9cLightMan);

INCLUDE_ASM("render/lightman", func_001CE450);
