#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "camera/camera.h"
#include "math/eamath.h"
#include "math.h"
#include "ui/overlaycolours.h"

float func_001741D0(float angle, float centre); // how far one angle is from another, less than half a turn
#endif

INCLUDE_ASM("_Unknown/tu_00170470", __7CamPathPCc);
#ifdef SKIP_ASM
CamPath::CamPath(const char* name)
{
    Data = static_cast<tCamPathData*>(func_0016E518(name, 3));
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", func_001704B0__Ffffff);
#ifdef SKIP_ASM
// A cubic between two values with a slope at each.
float func_001704B0(float from, float to, float fromSlope, float toSlope, float amount)
{
    float square = amount * amount;
    float cube = square * amount;
    return (2.0f * cube - 3.0f * square) * from + from + (-2.0f * cube + 3.0f * square) * to +
           (cube - 2.0f * square + amount) * fromSlope + (cube - square) * toSlope;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", func_00170510__7CamPathP10tCamTarget);
#ifdef SKIP_ASM
// Puts the path at its first camera.
void CamPath::func_00170510(tCamTarget* targets)
{
    if (Data->Count > 0) {
        Unknown04 = 0;
        Unknown08 = 0.0f;
        Unknown0C = 0.05f;
        tCamShot shot;
        CamCamera camera(Data->Names[0]);
        camera.func_0016DDA8()->func_0016E900(&shot, targets, 1, 0);
        Unknown10 = shot.Unknown00;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", func_00170610__7CamPathRC8tCamShotT1T1T1fPfT6);
#ifdef SKIP_ASM
// The position between two cameras of the path. The slopes come from the cameras beside them, scaled by the ratio of the
// distances, which it hands back.
t3Vector CamPath::func_00170610(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                                float amount, float* first, float* last)
{
    t3Vector position;
    float fromX;
    float fromY;
    float fromZ;
    float toX;
    float toY;
    float toZ;
    if (Unknown04 == 0) {
        fromX = to.Unknown00.Vector.X - from.Unknown00.Vector.X;
        fromY = to.Unknown00.Vector.Y - from.Unknown00.Vector.Y;
        fromZ = to.Unknown00.Vector.Z - from.Unknown00.Vector.Z;
    } else {
        float ratio = ~(to.Unknown00 - from.Unknown00) / ~(to.Unknown00 - before.Unknown00);
        *first = ratio;
        fromX = (to.Unknown00.Vector.X - before.Unknown00.Vector.X) * ratio;
        fromY = (to.Unknown00.Vector.Y - before.Unknown00.Vector.Y) * ratio;
        fromZ = (to.Unknown00.Vector.Z - before.Unknown00.Vector.Z) * ratio;
    }
    if (Unknown04 >= Data->Count - 2) {
        toX = to.Unknown00.Vector.X - from.Unknown00.Vector.X;
        toY = to.Unknown00.Vector.Y - from.Unknown00.Vector.Y;
        toZ = to.Unknown00.Vector.Z - from.Unknown00.Vector.Z;
    } else {
        float ratio = ~(to.Unknown00 - from.Unknown00) / ~(after.Unknown00 - from.Unknown00);
        *last = ratio;
        toX = (after.Unknown00.Vector.X - from.Unknown00.Vector.X) * ratio;
        toY = (after.Unknown00.Vector.Y - from.Unknown00.Vector.Y) * ratio;
        toZ = (after.Unknown00.Vector.Z - from.Unknown00.Vector.Z) * ratio;
    }
    position.Vector.X = func_001704B0(from.Unknown00.Vector.X, to.Unknown00.Vector.X, fromX, toX, amount);
    position.Vector.Y = func_001704B0(from.Unknown00.Vector.Y, to.Unknown00.Vector.Y, fromY, toY, amount);
    position.Vector.Z = func_001704B0(from.Unknown00.Vector.Z, to.Unknown00.Vector.Z, fromZ, toZ, amount);
    return position;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", func_001708E8__7CamPathRC8tCamShotT1T1T1f);
#ifdef SKIP_ASM
// The shot between two cameras of the path: the position, the three angles and the field of view.
tCamShot CamPath::func_001708E8(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                                float amount)
{
    tCamShot shot;
    float first;
    float last;
    shot.Unknown00 = func_00170610(before, from, to, after, amount, &first, &last);
    float from0C;
    float from10;
    float from14;
    float from18;
    float to0C;
    float to10;
    float to14;
    float to18;
    if (Unknown04 == 0) {
        from0C = func_001741D0(to.Unknown0C, from.Unknown0C);
        from10 = func_001741D0(to.Unknown10, from.Unknown10);
        from14 = func_001741D0(to.Unknown14, from.Unknown14);
        from18 = to.Unknown18 - from.Unknown18;
    } else {
        from0C = func_001741D0(to.Unknown0C, before.Unknown0C) * first;
        from10 = func_001741D0(to.Unknown10, before.Unknown10) * first;
        from14 = func_001741D0(to.Unknown14, before.Unknown14) * first;
        from18 = to.Unknown18 - before.Unknown18;
    }
    if (Unknown04 >= Data->Count - 2) {
        to0C = func_001741D0(to.Unknown0C, from.Unknown0C);
        to10 = func_001741D0(to.Unknown10, from.Unknown10);
        to14 = func_001741D0(to.Unknown14, from.Unknown14);
        to18 = to.Unknown18 - from.Unknown18;
    } else {
        to0C = func_001741D0(after.Unknown0C, from.Unknown0C) * last;
        to10 = func_001741D0(after.Unknown10, from.Unknown10) * last;
        to14 = func_001741D0(after.Unknown14, from.Unknown14) * last;
        to18 = after.Unknown18 - from.Unknown18;
    }
    shot.Unknown0C = func_001704B0(from.Unknown0C, from.Unknown0C + func_001741D0(to.Unknown0C, from.Unknown0C), from0C,
                                    to0C, amount);
    shot.Unknown10 = func_001704B0(from.Unknown10, from.Unknown10 + func_001741D0(to.Unknown10, from.Unknown10), from10,
                                    to10, amount);
    shot.Unknown14 = func_001704B0(from.Unknown14, from.Unknown14 + func_001741D0(to.Unknown14, from.Unknown14), from14,
                                    to14, amount);
    shot.Unknown18 = func_001704B0(from.Unknown18, to.Unknown18, from18, to18, amount);
    return shot;
}
#endif

INCLUDE_ASM("_Unknown/tu_00170470", func_00170CA8__7CamPathP10tCamTargetPb);
#ifdef SKIP_ASM
// Moves along the path by one frame's distance and returns the shot there. Sets *ended after the last camera.
tCamShot CamPath::func_00170CA8(tCamTarget* targets, bool* ended)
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
            if (Unknown04 + index >= 0 && Unknown04 + index < Data->Count) {
                CamCamera camera(Data->Names[Unknown04 - 1 + i]);
                camera.func_0016DDA8()->func_0016E900(&shots[i], targets, 1, 0);
                float time = 0.0f;
                camera.func_0016DDB8()->func_001722E8(&shots[i], targets, 1, &time, 0, 0, 0.0f);
            }
        }
        if (first) {
            first = 0;
            Unknown10 = func_00170610(shots[0], shots[1], shots[2], shots[3], Unknown08, &ratio, &ratio);
        }
        found = 0;
        int back = 0;
        float previous = 0.0f;
        amount = Unknown08;
        float step = Unknown0C;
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
            position = func_00170610(shots[0], shots[1], shots[2], shots[3], amount, &ratio, &ratio);
            float speed = Unknown1C;
            if (speed == 0.0f) {
                speed = Data->Unknown130;
            }
            float excess = ~(position - Unknown10) - speed / 60.0f;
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
            if (Unknown04 >= Data->Count - 2) {
                found = 1;
                amount = 1.0f;
                *ended = true;
            } else {
                Unknown04++;
                amount = 0.0f;
                Unknown0C = 0.05f;
                Unknown08 = amount;
            }
        }
    } while (found != 1);
    Unknown0C = amount - Unknown08;
    Unknown08 = amount;
    Unknown10 = position;
    if (Unknown04 == 0) {
        switch (Unknown20) {
        case 0:
            break;
        case 2:
            if (Data->Count < 3) {
                amount = func_001704B0(0.0f, 1.0f, 0.0f, 0.0f, amount);
                break;
            }
            // falls through
        case 1:
            amount = func_001704B0(0.0f, 1.0f, 0.0f, 1.0f, amount);
            break;
        case 3:
            if (Data->Count < 3) {
                amount = func_001704B0(0.0f, 1.0f, 1.0f, 0.0f, amount);
            }
            break;
        }
    } else if (Unknown04 >= Data->Count - 2) {
        switch (Unknown20) {
        case 0:
            break;
        case 2:
        case 3:
            amount = func_001704B0(0.0f, 1.0f, 1.0f, 0.0f, amount);
            break;
        }
    }
    return func_001708E8(shots[0], shots[1], shots[2], shots[3], amount);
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

INCLUDE_RODATA("_Unknown/tu_00170470", D_003814C0);

INCLUDE_ASM("_Unknown/tu_00170470", __tf7CamPath);

INCLUDE_ASM("_Unknown/tu_00170470", _$_7CamPath);

INCLUDE_ASM("_Unknown/tu_00170470", func_001713E0);

INCLUDE_ASM("_Unknown/tu_00170470", func_001713E8);

INCLUDE_ASM("_Unknown/tu_00170470", func_00171410);

INCLUDE_ASM("_Unknown/tu_00170470", func_00171450);

INCLUDE_ASM("_Unknown/tu_00170470", func_00171480);
