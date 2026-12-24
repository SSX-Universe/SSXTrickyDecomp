#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "camera/camdirector.h"
#include "math/eamath.h"
#include "math.h"
#include "ui/overlaycolours.h"

float angleDifference(float angle, float centre); // how far one angle is from another, less than half a turn
#endif

INCLUDE_ASM("_Unknown/tu_00170470", __7CamPathPCc);
#ifdef SKIP_ASM
CamPath::CamPath(const char* name)
{
    Data = static_cast<tCamPathData*>(find(name, 3));
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", hermite__Ffffff);
#ifdef SKIP_ASM
// A cubic between two values with a slope at each.
// Descriptive name: a cubic between two values with a slope at each.
float hermite(float from, float to, float fromSlope, float toSlope, float amount)
{
    float square = amount * amount;
    float cube = square * amount;
    return (2.0f * cube - 3.0f * square) * from + from + (-2.0f * cube + 3.0f * square) * to +
           (cube - 2.0f * square + amount) * fromSlope + (cube - square) * toSlope;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", start__7CamPathP10tCamTarget);
#ifdef SKIP_ASM
// Puts the path at its first camera.
void CamPath::start(tCamTarget* targets)
{
    if (Data->Count > 0) {
        Index = 0;
        Amount = 0.0f;
        LastStep = 0.05f;
        tCamShot shot;
        CamCamera camera(Data->Names[0]);
        camera.getPosition()->placeShot(&shot, targets, 1, 0);
        Position = shot.Position;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", getPosition__7CamPathRC8tCamShotT1T1T1fPfT6);
#ifdef SKIP_ASM
// The position between two cameras of the path. The slopes come from the cameras beside them, scaled by the ratio of the
// distances, which it hands back.
t3Vector CamPath::getPosition(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                                float amount, float* first, float* last)
{
    t3Vector position;
    float fromX;
    float fromY;
    float fromZ;
    float toX;
    float toY;
    float toZ;
    if (Index == 0) {
        fromX = to.Position.Vector.X - from.Position.Vector.X;
        fromY = to.Position.Vector.Y - from.Position.Vector.Y;
        fromZ = to.Position.Vector.Z - from.Position.Vector.Z;
    } else {
        float ratio = ~(to.Position - from.Position) / ~(to.Position - before.Position);
        *first = ratio;
        fromX = (to.Position.Vector.X - before.Position.Vector.X) * ratio;
        fromY = (to.Position.Vector.Y - before.Position.Vector.Y) * ratio;
        fromZ = (to.Position.Vector.Z - before.Position.Vector.Z) * ratio;
    }
    if (Index >= Data->Count - 2) {
        toX = to.Position.Vector.X - from.Position.Vector.X;
        toY = to.Position.Vector.Y - from.Position.Vector.Y;
        toZ = to.Position.Vector.Z - from.Position.Vector.Z;
    } else {
        float ratio = ~(to.Position - from.Position) / ~(after.Position - from.Position);
        *last = ratio;
        toX = (after.Position.Vector.X - from.Position.Vector.X) * ratio;
        toY = (after.Position.Vector.Y - from.Position.Vector.Y) * ratio;
        toZ = (after.Position.Vector.Z - from.Position.Vector.Z) * ratio;
    }
    position.Vector.X = hermite(from.Position.Vector.X, to.Position.Vector.X, fromX, toX, amount);
    position.Vector.Y = hermite(from.Position.Vector.Y, to.Position.Vector.Y, fromY, toY, amount);
    position.Vector.Z = hermite(from.Position.Vector.Z, to.Position.Vector.Z, fromZ, toZ, amount);
    return position;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", getShot__7CamPathRC8tCamShotT1T1T1f);
#ifdef SKIP_ASM
// The shot between two cameras of the path: the position, the three angles and the field of view.
tCamShot CamPath::getShot(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                                float amount)
{
    tCamShot shot;
    float first;
    float last;
    shot.Position = getPosition(before, from, to, after, amount, &first, &last);
    float from0C;
    float from10;
    float from14;
    float from18;
    float to0C;
    float to10;
    float to14;
    float to18;
    if (Index == 0) {
        from0C = angleDifference(to.Yaw, from.Yaw);
        from10 = angleDifference(to.Pitch, from.Pitch);
        from14 = angleDifference(to.Roll, from.Roll);
        from18 = to.Unknown18 - from.Unknown18;
    } else {
        from0C = angleDifference(to.Yaw, before.Yaw) * first;
        from10 = angleDifference(to.Pitch, before.Pitch) * first;
        from14 = angleDifference(to.Roll, before.Roll) * first;
        from18 = to.Unknown18 - before.Unknown18;
    }
    if (Index >= Data->Count - 2) {
        to0C = angleDifference(to.Yaw, from.Yaw);
        to10 = angleDifference(to.Pitch, from.Pitch);
        to14 = angleDifference(to.Roll, from.Roll);
        to18 = to.Unknown18 - from.Unknown18;
    } else {
        to0C = angleDifference(after.Yaw, from.Yaw) * last;
        to10 = angleDifference(after.Pitch, from.Pitch) * last;
        to14 = angleDifference(after.Roll, from.Roll) * last;
        to18 = after.Unknown18 - from.Unknown18;
    }
    shot.Yaw = hermite(from.Yaw, from.Yaw + angleDifference(to.Yaw, from.Yaw), from0C,
                                    to0C, amount);
    shot.Pitch = hermite(from.Pitch, from.Pitch + angleDifference(to.Pitch, from.Pitch), from10,
                                    to10, amount);
    shot.Roll = hermite(from.Roll, from.Roll + angleDifference(to.Roll, from.Roll), from14,
                                    to14, amount);
    shot.Unknown18 = hermite(from.Unknown18, to.Unknown18, from18, to18, amount);
    return shot;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", update__7CamPathP10tCamTargetPb);
#ifdef SKIP_ASM
// Moves along the path by one frame's distance and returns the shot there. Sets *ended after the last camera.
tCamShot CamPath::update(tCamTarget* targets, bool* ended)
{
    int first = 1;
    if (Data->Count < 2) {
        *ended = true;
        return tCamShot();
    }
    *ended = false;
    tCamShot shots[4];
    t3Vector position;
    float ratio;
    int found;
    float amount;
    do {
        for (int i = 0; i < 4; i++) {
            int index = i - 1;
            if (Index + index >= 0 && Index + index < Data->Count) {
                CamCamera camera(Data->Names[Index - 1 + i]);
                camera.getPosition()->placeShot(&shots[i], targets, 1, 0);
                float time = 0.0f;
                camera.getLook()->aimShot(&shots[i], targets, 1, &time, 0, 0, 0.0f);
            }
        }
        if (first) {
            first = 0;
            Position = getPosition(shots[0], shots[1], shots[2], shots[3], Amount, &ratio, &ratio);
        }
        found = 0;
        int back = 0;
        float previous = 0.0f;
        amount = Amount;
        float step = LastStep;
        amount += step;
        // Looks for the point that is one frame's distance from the last one.
        while (true) {
            if (amount > 1.0f) {
                amount = 1.0f;
            } else if (amount < 0.0f) {
                amount = 0.0f;
            }
            if (EA::Math::fAbs(step) < 0.000001f) {
                found = 1;
                break;
            }
            position = getPosition(shots[0], shots[1], shots[2], shots[3], amount, &ratio, &ratio);
            float speed = Speed;
            if (speed == 0.0f) {
                speed = Data->Unknown130;
            }
            float excess = ~(position - Position) - speed / 60.0f;
            if (!(EA::Math::fAbs(excess) > speed / 60.0f / 10.0f)) {
                found = 1;
                break;
            }
            if (excess > 0.0f) {
                back = 1;
                step = -EA::Math::fAbs(step) * 0.5f;
            } else {
                if (!(amount < 1.0f)) {
                    break;
                }
                if (back) {
                    step = EA::Math::fAbs(excess * step / (excess - previous));
                }
            }
            amount += step;
            previous = excess;
        }
        if (!found) {
            if (Index >= Data->Count - 2) {
                found = 1;
                amount = 1.0f;
                *ended = true;
            } else {
                Index++;
                amount = 0.0f;
                LastStep = 0.05f;
                Amount = amount;
            }
        }
    } while (found != 1);
    LastStep = amount - Amount;
    Amount = amount;
    Position = position;
    if (Index == 0) {
        switch (EaseMode) {
        case 0:
            break;
        case 2:
            if (Data->Count < 3) {
                amount = hermite(0.0f, 1.0f, 0.0f, 0.0f, amount);
                break;
            }
            // falls through
        case 1:
            amount = hermite(0.0f, 1.0f, 0.0f, 1.0f, amount);
            break;
        case 3:
            if (Data->Count < 3) {
                amount = hermite(0.0f, 1.0f, 1.0f, 0.0f, amount);
            }
            break;
        }
    } else if (Index >= Data->Count - 2) {
        switch (EaseMode) {
        case 0:
            break;
        case 2:
        case 3:
            amount = hermite(0.0f, 1.0f, 1.0f, 0.0f, amount);
            break;
        }
    }
    return getShot(shots[0], shots[1], shots[2], shots[3], amount);
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", func_00171300__Fv);
#ifdef SKIP_ASM
void func_00171300()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", _GLOBAL_$I$__7CamPathPCc);

INCLUDE_RODATA("_Unknown/tu_00170470", D_003814B0);

INCLUDE_RODATA("_Unknown/tu_00170470", _vt$7CamPath);

INCLUDE_ASM("_Unknown/tu_00170470", __tf7CamPath);

INCLUDE_ASM("_Unknown/tu_00170470", _$_7CamPath);

INCLUDE_ASM("_Unknown/tu_00170470", func_001713E0);

INCLUDE_ASM("_Unknown/tu_00170470", func_001713E8);

INCLUDE_ASM("_Unknown/tu_00170470", func_00171410);

INCLUDE_ASM("_Unknown/tu_00170470", func_00171450);

INCLUDE_ASM("_Unknown/tu_00170470", func_00171480);
