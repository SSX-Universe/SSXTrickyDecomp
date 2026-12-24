#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/boarderhandler.h"
#include "bx/bxobjnode.h"
#include "intersect/intersect.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"
#include "ui/overlaycolours.h"
#include "util/surfprop.h"
#endif

INCLUDE_ASM("ai/airpredictor", __13cAirPredictor);
#ifdef SKIP_ASM
cAirPredictor::cAirPredictor()
{
    Rider = 0;
    reset();
}
#endif

INCLUDE_ASM("ai/airpredictor", reset__13cAirPredictor);
#ifdef SKIP_ASM
void cAirPredictor::reset()
{
    CurAirTime = 0.0f;
    TotalAirTime = 0.0f;
    ApexTimeLeft = 0.0f;
    ApexTime = 0.0f;
    GuessLandNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    GuessLandVelocity = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    AirTimeLeft = 0.0f;
}
#endif

INCLUDE_ASM("ai/airpredictor", startLaunchIntoAir__13cAirPredictor);
#ifdef SKIP_ASM
// Predicts the flight of a rider who leaves the ground. First the time of its highest point, by halving the range it can be
// in; then where, when and how fast they land, from line tests along steps that grow.
void cAirPredictor::startLaunchIntoAir()
{
    t4Vector position;
    t4Vector velocity;
    reset();
    float time = 0.0f;
    if (Rider->Velocity.Vector.Z > 0.0f) {
        float low = 0.0f;
        float high = 4.0f;
        int i = 0;
        time = 2.0f; // seconds
        while (true) {
            position = Rider->Position;
            velocity = Rider->Velocity;
            Rider->predictFlight(time, position, velocity, 0);
            if (velocity.Vector.Z >= 0.0f) {
                low = time;
            } else {
                high = time;
            }
            i++;
            if (i >= 10) {
                break;
            }
            float range = high - low;
            time = (high + low) * 0.5f;
            if (range < 0.01f) {
                break;
            }
        }
        ApexTime = time;
    }

    float step = 8.0f / 60.0f;
    position = Rider->Position;
    velocity = Rider->Velocity;
    AirTimeLeft = step;
    Rider->predictFlight(step, position, velocity, 1);
    t4Vector lastPosition = position;
    t4Vector lastVelocity = velocity;
    float scale = 1.0f;
    for (int i = 0; i < 25; i++) {
        step = scale * (1.0f / 60.0f);
        AirTimeLeft += step;
        Rider->predictFlight(step, position, velocity, 1);
        t4Vector start = lastPosition;
        t4Vector end = position;
        // A little longer at both ends, so that nothing slips through between two steps.
        t4Vector extension = end - start;
        extension *= 0.02f;
        start -= extension;
        end += extension;
        tIntersectInfo info;
        cWorldLine line(start, end, 0.0f, kIntPrecision_Low);
        float depth = terrainIntersect(&gCourseData, &line, &info, 0);
        if (depth >= 0.0f) {
            AirTimeLeft -= step * (1.0f - depth);
            GuessLandPosition = info.Ipos;
            GuessLandVelocity = velocity * depth + lastVelocity * (1.0f - depth);
            GuessLandNormal = info.Inorm;
            GuessLandSurface = info.Stype;
            TotalAirTime = AirTimeLeft;
            ApexTimeLeft = ApexTime;
            return;
        }
        lastPosition = position;
        lastVelocity = velocity;
        scale *= 1.28f;
    }
    // No ground in reach.
    AirTimeLeft = 0.0f;
    GuessLandPosition = Rider->Position;
    GuessLandVelocity = Rider->Velocity;
    GuessLandNormal = Rider->GroundNormal;
    GuessLandSurface = eST_Undefined;
    ApexTimeLeft = 0.0f;
    TotalAirTime = 0.0f;
}
#endif

INCLUDE_ASM("ai/airpredictor", updateTimes__13cAirPredictor);
#ifdef SKIP_ASM
void cAirPredictor::updateTimes()
{
    CurAirTime += 1.0f / 60.0f;
    AirTimeLeft = TotalAirTime - CurAirTime;
    ApexTimeLeft = ApexTime - CurAirTime;
}
#endif

INCLUDE_ASM("ai/airpredictor", land__13cAirPredictor);
#ifdef SKIP_ASM
void cAirPredictor::land()
{
    TotalAirTime = 0.0f;
}
#endif

INCLUDE_ASM("ai/airpredictor", writeToReplayFrame__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirPredictor::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateSize = kStateSize;
    StateMarker = kStateMarker_AirPredictor;
    frame->write(reinterpret_cast<const char*>(this), kStateSize);
}
#endif

INCLUDE_ASM("ai/airpredictor", readFromReplayFrame__13cAirPredictorP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirPredictor::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), kStateSize);
}
#endif

INCLUDE_ASM("ai/airpredictor", _GLOBAL_$I$__13cAirPredictor);
