#include "common.h"
#include "ai/ai.h"
#include "bx/bxobjnode.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", __13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::cAirPredictor()
{
    Unknown60 = 0;
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", reset__13cAirPredictor);
#ifdef SKIP_ASM
// Clears the prediction (SSX 3's cAirPredictor::reset).
void cAirPredictor::reset()
{
    Unknown4C = 0.0f;
    Unknown44 = 0.0f;
    Unknown50 = 0.0f;
    Unknown48 = 0.0f;
    Unknown30 = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    Unknown20 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Unknown08 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", func_00123B10__13cAirPredictor);
#ifdef SKIP_ASM
// Predicts the flight of a rider who leaves the ground: the time of its highest point, then where, when and how fast he
// lands, from line tests along steps that grow (compare SSX 3's cAirPredictor::startLaunchIntoAir and simStep).
void cAirPredictor::func_00123B10()
{
    t4Vector position;
    t4Vector velocity;
    reset();
    float time = 0.0f;
    if (Unknown60->Unknown150.Vector.Z > 0.0f) {
        float low = 0.0f;
        float high = 4.0f;
        int i = 0;
        time = 2.0f;
        float range;
        do {
            position = Unknown60->Unknown140;
            velocity = Unknown60->Unknown150;
            Unknown60->predictFlight(position, velocity, time, 0);
            if (velocity.Vector.Z >= 0.0f) {
                low = time;
            } else {
                high = time;
            }
            i++;
            if (i >= 10) {
                break;
            }
            range = high - low;
            time = (high + low) * 0.5f;
        } while (!(range < 0.01f));
        Unknown48 = time;
    }

    float step = 8.0f / 60.0f;
    position = Unknown60->Unknown140;
    velocity = Unknown60->Unknown150;
    Unknown08 = step;
    Unknown60->predictFlight(position, velocity, step, 1);
    t4Vector lastPosition = position;
    t4Vector lastVelocity = velocity;
    float scale = 1.0f;
    for (int i = 0; i < 25; i++) {
        step = scale * (1.0f / 60.0f);
        Unknown08 += step;
        Unknown60->predictFlight(position, velocity, step, 1);
        t4Vector start = lastPosition;
        t4Vector end = position;
        t4Vector extension = end - start;
        extension *= 0.02f;
        start -= extension;
        end += extension;
        tIntersectInfo info;
        cWorldLine line(start, end, 0.0f, kIntPrecision_Low);
        float depth = terrainIntersect(&gCourseData, &line, &info, 0);
        if (depth >= 0.0f) {
            Unknown08 -= step * (1.0f - depth);
            Unknown10 = info.Ipos;
            Unknown20 = velocity * depth + lastVelocity * (1.0f - depth);
            Unknown30 = info.Inorm;
            Unknown40 = info.Stype;
            Unknown44 = Unknown08;
            Unknown50 = Unknown48;
            return;
        }
        lastPosition = position;
        lastVelocity = velocity;
        scale *= 1.28f;
    }
    Unknown08 = 0.0f;
    Unknown10 = Unknown60->Unknown140;
    Unknown20 = Unknown60->Unknown150;
    Unknown30 = Unknown60->Unknown2A0;
    Unknown40 = -1;
    Unknown50 = 0.0f;
    Unknown44 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", updateTimes__13cAirPredictor);
#ifdef SKIP_ASM
// Moves the prediction's times on by a frame.
void cAirPredictor::updateTimes()
{
    Unknown4C += 1.0f / 60.0f;
    Unknown08 = Unknown44 - Unknown4C;
    Unknown50 = Unknown48 - Unknown4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", land__13cAirPredictor);
#ifdef SKIP_ASM
void cAirPredictor::land()
{
    Unknown44 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", writeToReplayFrame__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirPredictor::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateSize = 0x60;
    StateMarker = 0xDEADBEF9;
    frame->write(reinterpret_cast<const char*>(this), 0x60);
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", readFromReplayFrame__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirPredictor::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x60);
}
#endif

INCLUDE_ASM("_Unknown/tu_00123A88", _GLOBAL_$I$__13cAirPredictor);
