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

INCLUDE_ASM("object/spline3d", getPos__C14cSplineSegmentfP6t4vectT2);
#ifdef SKIP_ASM
// The point at a distance along the spline and the direction there, a unit vector. The distance goes through a cubic
// that gives the curve's parameter, and that through the segment's curve and its derivative.
void cSplineSegment::getPos(float distance, t4vect* position, t4vect* direction) const
{
    float x = (distance - mDistance) * 0.01f;
    const t4vect& cubic = mInv;
    float t = ((cubic.Vector.X * x + cubic.Vector.Y) * x + cubic.Vector.Z) * x + cubic.Vector.W;
    float t2 = t * t;
    // The match needs the names of the two vectors.
    t4Vector powers(t2 * t, t2, t, 1.0f);
    *position = mBasisMat * powers;
    t4Vector derivative(t2 * 3.0f, t + t, 1.0f, 0.0f);
    *direction = mBasisMat * derivative;
    *direction = !static_cast<t4Vector&>(*direction);
}
#endif

INCLUDE_ASM("object/spline3d", init__13cSplineCursori);
#ifdef SKIP_ASM
void cSplineCursor::init(int index)
{
    Index = index;
    Segment = gCourseData.Resolver.RefMan.getSpline(index)->mpStartSegment;
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", findSegmentForward__13cSplineCursorf);
#ifdef SKIP_ASM
// Goes forward to the segment that holds the distance.
cSplineSegment* cSplineCursor::findSegmentForward(float distance)
{
    while (Segment->mpNext != 0) {
        if (Segment->mDistance <= distance && distance < Segment->mDistance + Segment->mLength) {
            return Segment;
        }
        Segment = Segment->mpNext;
    }
    return Segment;
}
#endif

INCLUDE_ASM("object/spline3d", findSegmentBackward__13cSplineCursorf);
#ifdef SKIP_ASM
// Goes back to the segment that holds the distance.
cSplineSegment* cSplineCursor::findSegmentBackward(float distance)
{
    while (Segment->mpPrevious != 0) {
        if (Segment->mDistance <= distance && distance < Segment->mDistance + Segment->mLength) {
            return Segment;
        }
        Segment = Segment->mpPrevious;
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
    if (distance < Segment->mDistance) {
        Segment = findSegmentBackward(distance);
    } else if (Segment->mDistance + Segment->mLength < distance) {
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
    tSplineRecord* spline = gCourseData.Resolver.RefMan.getSpline(getIndex());
    // Retail makes the smallest corner first, which needs the names.
    t4Vector min(spline->mBoxMin, 1.0f);
    t4Vector max(spline->mBoxMax, 1.0f);
    return cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(min, max) != GM_CLIPCODE_OUTSIDE;
}
#endif

INCLUDE_ASM("object/spline3d", draw__13cSplineCursorPC5tARGB);
#ifdef SKIP_ASM
// Descriptive name: the points of the strip that a segment is drawn as.
enum { NUM_DRAWN_POINTS = 10 };

// Draws each segment in view as a strip of lines.
void cSplineCursor::draw(const tARGB* colour)
{
    int numSegments = Segment->mpSpline->mNumSegments;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cSplineSegment* segment = Segment->mpSpline->mpStartSegment;
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    for (int i = 0; i < numSegments; i++) {
        if (segment->isVisible()) {
            t4Vector point;
            float t = 0.0f;
            tBxVertex vertices[NUM_DRAWN_POINTS];
            for (int j = 0; j < NUM_DRAWN_POINTS; j++) {
                point.Vector.W = 1.0f;
                point.Vector.Z = t;
                point.Vector.Y = t * t;
                point.Vector.X = t * t * t;
                point = segment->mBasisMat * point;
                vertices[j].U = 0.0f;
                vertices[j].V = 0.0f;
                vertices[j].Q = 1.0f;
                vertices[j].R = static_cast<int>(colour->R * 128.0f);
                vertices[j].G = static_cast<int>(colour->G * 128.0f);
                vertices[j].B = static_cast<int>(colour->B * 128.0f);
                vertices[j].A = static_cast<int>(colour->A * 128.0f);
                vertices[j].Position = point;
                t += 1.0f / (NUM_DRAWN_POINTS - 1);
            }
            graphics->RenderLineStrip(NUM_DRAWN_POINTS, vertices, 0);
        }
        segment = segment->mpNext;
    }
}
#endif

INCLUDE_ASM("object/spline3d", calcLength__13cSplineCursor);
#ifdef SKIP_ASM
// The length of the whole path.
float cSplineCursor::calcLength()
{
    float length = 0.0f;
    tSplineRecord* spline = Segment->mpSpline;
    cSplineSegment* segment = spline->mpStartSegment;
    for (int i = 0; i < spline->mNumSegments; i++) {
        length += segment->mLength;
        segment = segment->mpNext;
    }
    return length;
}
#endif

INCLUDE_ASM("object/spline3d", writeToReplayFrame__13cSplineCursorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplineCursor::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = kStateMarker_SplineCursor;
    StateSize = SPLINE_CURSOR_REPLAY_SIZE;
    data->write(reinterpret_cast<const char*>(this), SPLINE_CURSOR_REPLAY_SIZE);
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
    data->read(reinterpret_cast<char*>(this), SPLINE_CURSOR_REPLAY_SIZE);
    data->read(reinterpret_cast<char*>(&offset), sizeof(offset));
    Segment = reinterpret_cast<cSplineSegment*>(reinterpret_cast<int>(gCourseData.Resolver.getSplines()) + offset);
    Length = calcLength();
}
#endif

INCLUDE_ASM("object/spline3d", isVisible__C14cSplineSegment);
#ifdef SKIP_ASM
// Is any of the segment's box in view? Retail passes the smallest corner twice.
int cSplineSegment::isVisible() const
{
    return cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(t4Vector(mBoxMin, 1.0f), t4Vector(mBoxMin, 1.0f)) !=
        GM_CLIPCODE_OUTSIDE;
}
#endif

INCLUDE_ASM("object/spline3d", _GLOBAL_$I$getPos__C14cSplineSegmentfP6t4vectT2);

INCLUDE_RODATA("object/spline3d", D_003A5CE0);
