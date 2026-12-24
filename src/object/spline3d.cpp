#include "common.h"

#ifdef SKIP_ASM
#include "ai/airefman.h"
#include "bx/appman.h"
#include "math/matrix.h"
#include "object/objunknown346488.h"
#include "object/splinepathnode.h"
#include "render/graphicsman.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("object/spline3d", getPos__C15tAIUnknownRef80fP6t4vectT2);
#ifdef SKIP_ASM
// The point at a distance along the spline and the direction there, a unit vector. The distance goes through a cubic
// that gives the curve's parameter, and that through the segment's curve and its derivative.
void tAIUnknownRef80::getPos(float distance, t4vect* position, t4vect* direction) const
{
    float x = (distance - Start) * 0.01f;
    const t4vect& cubic = Unknown40;
    float t = ((cubic.Vector.X * x + cubic.Vector.Y) * x + cubic.Vector.Z) * x + cubic.Vector.W;
    float t2 = t * t;
    // The match needs the names of the two vectors (91.5% without).
    t4Vector powers(t2 * t, t2, t, 1.0f);
    *position = Curve * powers;
    t4Vector derivative(t2 * 3.0f, t + t, 1.0f, 0.0f);
    *direction = Curve * derivative;
    *direction = !static_cast<t4Vector&>(*direction);
}
#endif

INCLUDE_ASM("object/spline3d", init__13cSplineCursori);
#ifdef SKIP_ASM
void cSplineCursor::init(int index)
{
    Index = index;
    Segment = gCourseData.Resolver.RefMan.getSpline(index)->Segment;
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", findSegmentForward__13cSplineCursorf);
#ifdef SKIP_ASM
// Goes forward to the segment that holds the distance.
tAIUnknownRef80* cSplineCursor::findSegmentForward(float distance)
{
    while (Segment->Unknown54Segment != 0) {
        if (Segment->Start <= distance && distance < Segment->Start + Segment->Length) {
            return Segment;
        }
        Segment = Segment->Unknown54Segment;
    }
    return Segment;
}
#endif

INCLUDE_ASM("object/spline3d", findSegmentBackward__13cSplineCursorf);
#ifdef SKIP_ASM
// Goes back to the segment that holds the distance.
tAIUnknownRef80* cSplineCursor::findSegmentBackward(float distance)
{
    while (Segment->Unknown50Segment != 0) {
        if (Segment->Start <= distance && distance < Segment->Start + Segment->Length) {
            return Segment;
        }
        Segment = Segment->Unknown50Segment;
    }
    return Segment;
}
#endif

INCLUDE_ASM("object/spline3d", getPos__13cSplineCursorP6t4vectT1f);
#ifdef SKIP_ASM
// The point and direction at a distance along the whole path, which starts again at its end.
void cSplineCursor::getPos(t4vect* position, t4vect* direction, float distance)
{
    while (Length <= distance) {
        distance -= Length;
    }
    if (distance < Segment->Start) {
        Segment = findSegmentBackward(distance);
    } else if (Segment->Start + Segment->Length < distance) {
        Segment = findSegmentForward(distance);
    }
    Segment->getPos(distance, position, direction);
}
#endif

INCLUDE_ASM("object/spline3d", isVisible__13cSplineCursor);
#ifdef SKIP_ASM
// Is any of the path's box in view?
int cSplineCursor::isVisible()
{
    tAIUnknownRef28* spline = gCourseData.Resolver.RefMan.getSpline(getIndex());
    // Retail makes the smallest corner first, which needs the names (21.1% without).
    t4Vector min(spline->BoundMin, 1.0f);
    t4Vector max(spline->BoundMax, 1.0f);
    return cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(min, max) != GM_CLIPCODE_OUTSIDE;
}
#endif

INCLUDE_ASM("object/spline3d", draw__13cSplineCursorPC14tUnknown1FA108);
#ifdef SKIP_ASM
// Draws each segment in view as a strip of ten points.
void cSplineCursor::draw(const tUnknown1FA108* colour)
{
    int numSegments = Segment->Spline->NumSegments;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    tAIUnknownRef80* segment = Segment->Spline->Segment;
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    for (int i = 0; i < numSegments; i++) {
        if (segment->isVisible()) {
            t4Vector point;
            float t = 0.0f;
            tBxVertex vertices[10];
            for (int j = 0; j < 10; j++) {
                point.Vector.W = 1.0f;
                point.Vector.Z = t;
                point.Vector.Y = t * t;
                point.Vector.X = t * t * t;
                point = segment->Curve * point;
                vertices[j].U = 0.0f;
                vertices[j].V = 0.0f;
                vertices[j].Q = 1.0f;
                vertices[j].R = static_cast<int>(colour->Unknown04 * 128.0f);
                vertices[j].G = static_cast<int>(colour->Unknown08 * 128.0f);
                vertices[j].B = static_cast<int>(colour->Unknown0C * 128.0f);
                vertices[j].A = static_cast<int>(colour->Unknown00 * 128.0f);
                vertices[j].Position = point;
                t += 1.0f / 9.0f;
            }
            graphics->RenderLineStrip(10, vertices, 0);
        }
        segment = segment->Unknown54Segment;
    }
}
#endif

INCLUDE_ASM("object/spline3d", calcLength__13cSplineCursor);
#ifdef SKIP_ASM
// The length of the whole path.
float cSplineCursor::calcLength()
{
    float length = 0.0f;
    tAIUnknownRef28* spline = Segment->Spline;
    tAIUnknownRef80* segment = spline->Segment;
    for (int i = 0; i < spline->NumSegments; i++) {
        length += segment->Length;
        segment = segment->Unknown54Segment;
    }
    return length;
}
#endif

INCLUDE_ASM("object/spline3d", writeToReplayFrame__13cSplineCursorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplineCursor::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBF1A;
    StateSize = 0xC;
    data->write(reinterpret_cast<const char*>(this), 0xC);
    // The segment is saved as its offset from the splines.
    int offset = reinterpret_cast<int>(Segment) - reinterpret_cast<int>(gCourseData.Resolver.getSplines());
    data->write(reinterpret_cast<const char*>(&offset), sizeof(offset));
}
#endif

INCLUDE_ASM("object/spline3d", readFromReplayFrame__13cSplineCursorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplineCursor::readFromReplayFrame(cBxReplayFrame* data)
{
    int offset;
    data->read(reinterpret_cast<char*>(this), 0xC);
    data->read(reinterpret_cast<char*>(&offset), sizeof(offset));
    Segment = reinterpret_cast<tAIUnknownRef80*>(reinterpret_cast<int>(gCourseData.Resolver.getSplines()) + offset);
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", isVisible__C15tAIUnknownRef80);
#ifdef SKIP_ASM
// Is any of the segment's box in view? Retail passes the smallest corner twice.
int tAIUnknownRef80::isVisible() const
{
    return cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(t4Vector(BoundMin, 1.0f),
            t4Vector(BoundMin, 1.0f)) != GM_CLIPCODE_OUTSIDE;
}
#endif

INCLUDE_ASM("object/spline3d", _GLOBAL_$I$getPos__C15tAIUnknownRef80fP6t4vectT2);

INCLUDE_RODATA("object/spline3d", D_003A5CE0);
