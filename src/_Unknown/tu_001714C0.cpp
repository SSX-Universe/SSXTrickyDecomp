#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "camera/camregion.h"
#include "ai/boarderstate.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "ui/overlaycolours.h"

float angleDifference(float angle, float centre); // how far one angle is from another, less than half a turn
int stageAreaToWorld(int which, t4Vector* position, float* angle);
#endif

INCLUDE_ASM("_Unknown/tu_001714C0", __9CamRegionPCc);
#ifdef SKIP_ASM
CamRegion::CamRegion(const char* name)
{
    Data = static_cast<tCamRegionData*>(find(name, 4));
}
#endif

#ifdef SKIP_ASM
// Descriptive name. An inline function: with the length written in place in isInState, GCC makes a 0 or 1 of the
// comparison first, where retail branches on it.
static inline float distance(const t3Vector& a, const t3Vector& b) { return ~(a - b); }
#endif

INCLUDE_ASM("_Unknown/tu_001714C0", isInState__9CamRegionP10tCamTarget);
#ifdef SKIP_ASM
// Whether the region's target is in the state the region is for.
int CamRegion::isInState(tCamTarget* targets)
{
    if (Data->Unknown184) {
        cBoarder* boarder = targets[Data->Unknown154].Boarder;
        if (boarder && boarder->AirPredictor.AirTimeLeft > 0.33f) {
            if (distance(asVector3(boarder->AirPredictor.GuessLandPosition),
                targets[Data->Unknown154].Position) >= Data->Unknown188) {
                return 1;
            }
        }
    } else if (Data->Unknown18C) {
        cBoarder* boarder = targets[Data->Unknown154].Boarder;
        if (boarder && (boarder->getUnknown424() == 5 || boarder->getUnknown424() == 6)) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001714C0", isInside__9CamRegionP10tCamTarget);
#ifdef SKIP_ASM
// Whether the region's target is inside it, and in the state it is for.
int CamRegion::isInside(tCamTarget* targets)
{
    Data->Values = &Data->Unknown000;
    t3Vector position;
    position.x() = Data->Unknown000.Unknown03C;
    position.y() = Data->Unknown000.Unknown068;
    position.z() = Data->Unknown000.Unknown094;
    float turn = 0.0f;
    if (Data->Unknown190) {
        t4Vector moved(position.Vector.X, position.Vector.Y, position.Vector.Z, 0.0f);
        if (stageAreaToWorld(Data->Unknown190, &moved, &turn)) {
            position = asVector3(moved);
        }
    }
    if (Data->Unknown174) {
        t3Vector offset = position - targets[Data->Unknown154].Position;
        float half = Data->Unknown178 * 0.5f;
        float limit = half;
        if (limit < Data->Unknown150) {
            limit = Data->Unknown150;
        }
        if (!(EA::Math::fAbs(offset.x()) <= limit) || !(EA::Math::fAbs(offset.y()) <= limit) ||
            !(EA::Math::fAbs(offset.z()) <= limit)) {
            return 0;
        }
        float angle = Data->Unknown17C;
        if (Data->Unknown190) {
            angle = angleDifference(angle + turn, 0.0f);
        }
        t3Matrix rotation = t3Matrix::Identity;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), angle);
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), Data->Unknown180);
        t3Vector axis = rotation * t3Vector(half, 0.0f, 0.0f);
        float amount =
            (offset.Vector.X * axis.Vector.X + offset.Vector.Y * axis.Vector.Y + offset.Vector.Z * axis.Vector.Z) /
            (half * half);
        if (!(EA::Math::fAbs(amount) <= 1.0f)) {
            return 0;
        }
        offset = offset - amount * axis;
        if (~offset < Data->Unknown150) {
            return isInState(targets);
        }
    } else {
        t3Vector offset = position - targets[Data->Unknown154].Position;
        if (!(EA::Math::fAbs(offset.x()) <= Data->Unknown150) || !(EA::Math::fAbs(offset.y()) <= Data->Unknown150) ||
            !(EA::Math::fAbs(offset.z()) <= Data->Unknown150)) {
            return 0;
        }
        if (~offset < Data->Unknown150) {
            return isInState(targets);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001714C0", check__9CamRegionP10tCamTargetT1i);
#ifdef SKIP_ASM
// By kind: 0 when the target has come into the region, 1 when it has left it and 2 while it is inside. others are the
// targets a frame ago.
int CamRegion::check(tCamTarget* targets, tCamTarget* others, int kind)
{
    if (kind == 0) {
        if (isInside(targets) && !isInside(others)) {
            return 1;
        }
    } else if (kind == 1) {
        if (isInside(others) && !isInside(targets)) {
            return 1;
        }
    } else if (kind == 2) {
        return isInside(targets);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001714C0", func_00171ED8__9CamRegion);
#ifdef SKIP_ASM
void CamRegion::func_00171ED8()
{
    Data->func_001703B8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001714C0", _GLOBAL_$I$__9CamRegionPCc);

INCLUDE_RODATA("_Unknown/tu_001714C0", D_00381B10);

INCLUDE_RODATA("_Unknown/tu_001714C0", D_00381B20);

INCLUDE_ASM("_Unknown/tu_001714C0", __tf9CamRegion);

INCLUDE_ASM("_Unknown/tu_001714C0", _$_9CamRegion);

INCLUDE_ASM("_Unknown/tu_001714C0", func_00171FB8);

INCLUDE_ASM("_Unknown/tu_001714C0", func_00171FE0);

INCLUDE_ASM("_Unknown/tu_001714C0", func_00172020);

INCLUDE_ASM("_Unknown/tu_001714C0", func_00172050);

INCLUDE_ASM("_Unknown/tu_001714C0", func_00172080);
