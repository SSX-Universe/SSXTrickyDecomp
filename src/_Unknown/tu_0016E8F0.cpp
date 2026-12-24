#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "_Unknown/tu_00257DC0.h"
#include "ai/ai.h"
#include "camera/camera.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "object/objunknown346488.h"

// Descriptive name: Where the camera shake is in the offsets for x.
extern int gCameraShakeIndexX;
// Descriptive name: Where the camera shake is in the offsets for z.
extern int gCameraShakeIndexZ;
// Descriptive name: Counts the calls of keepInView.
extern int gKeepInViewCalls;
// Descriptive name: How far a shaking camera is off, frame by frame.
extern float kCameraShakeOffsets[189]; // how far a shaking camera is off, over the frames

int stageAreaToWorld(int which, t4Vector* position, float* angle);
float angleDifference(float angle, float centre); // how far one angle is from another, less than half a turn
// Descriptive name: moves a camera off the ground or wall it is too near to.
int pushOffGround(t3Vector* position, const t3Vector* target, float size);
// Descriptive name: moves a camera so that the course isn't between it and its target.
int keepInView(t3Vector* position, const t3Vector* target, float distance);

// Component i (SSX 3's t4Vector has the same operator[], which adds the index to the base; so does retail here).
static inline float getComponent(const t3Vector& v, int i)
{
    return (&v.Vector.X)[i];
}

// Not equal, component by component (SSX 3's t4Vector has the same operator).
static inline bool operator!=(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X != b.Vector.X || a.Vector.Y != b.Vector.Y || a.Vector.Z != b.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", func_0016E8F0__8tCamDataff);
#ifdef SKIP_ASM
void tCamData::func_0016E8F0(float first, float second)
{
    Unknown11C->Unknown0B8 = first;
    Unknown11C->Unknown0C4 = second;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", placeShot__8tCamDataP8tCamShotP10tCamTargetiPf);
#ifdef SKIP_ASM
// Places the shot's camera: behind the target it follows, or where the file says. snap: at once, not smoothly. Whether the
// course was in the way. The match needs the bones to have their names: 97.3% without.
int tCamData::placeShot(tCamShot* shot, tCamTarget* targets, int snap, float* angle)
{
    float areaAngle = 0.0f;
    t3Vector position(Unknown11C->Unknown03C, Unknown11C->Unknown068, Unknown11C->Unknown094);
    t3Vector offset(0.0f, 0.0f, 0.0f);
    if (Unknown11C->Unknown030) {
        t4Vector moved(position, 1.0f);
        if (stageAreaToWorld(Unknown11C->Unknown030, &moved, &areaAngle)) {
            position = asVector3(moved);
        }
    }
    if (angle) {
        *angle = areaAngle;
    }
    shot->Unknown30 = CAMSHOTVALUE_0;
    if (Unknown11C->Unknown0C8) {
        int follows = 0;
        float distance = Unknown11C->Unknown0CC;
        if (Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder) {
            distance += Unknown11C->Unknown0D0 * targets[Unknown11C->Unknown004].Boarder->Unknown130;
        }
        offset += t3Vector(0.0f, -distance, 0.0f);
        t3Matrix rotation = t3Matrix::Identity;
        float pitch = Unknown11C->Unknown100;
        if (Unknown11C->Unknown0F8 && Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder) {
            shot->Unknown30 = CAMSHOTVALUE_1;
            shot->Unknown24 = targets[Unknown11C->Unknown004].Direction;
            float x = getComponent(targets[Unknown11C->Unknown004].Direction, 0);
            float y = getComponent(targets[Unknown11C->Unknown004].Direction, 1);
            float z = getComponent(targets[Unknown11C->Unknown004].Direction, 2);
            float slope = 3.1415927f / 2.0f - EA::Math::fATan2(EA::Math::fSqrt(x * x + y * y), z);
            slope /= z < 0.0f ? Unknown11C->Unknown114 : Unknown11C->Unknown118;
            pitch += slope;
            if (Unknown11C->Unknown108) {
                if (pitch < Unknown11C->Unknown10C) {
                    pitch = Unknown11C->Unknown10C;
                } else if (pitch > Unknown11C->Unknown110) {
                    pitch = Unknown11C->Unknown110;
                }
            }
            follows = 1;
        }
        if (Unknown11C->Unknown0FC && Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder &&
            Unknown11C->Unknown02C != -1 && Unknown11C->Unknown02C != -2) {
            cUnknown205018* set = targets[Unknown11C->Unknown004].Boarder->Unknown79C.Unknown3CF8[0];
            t4Matrix* bones = set ? set->Unknown04 : 0;
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = bones[Unknown11C->Unknown02C] * direction;
            pitch += EA::Math::fATan2(direction.Vector.Z, EA::Math::fSqrt(direction.Vector.X * direction.Vector.X +
                                                                         direction.Vector.Y * direction.Vector.Y));
            follows = 1;
        }
        if (follows && !snap && Unknown11C->Unknown010 && Unknown11C->Unknown014 != 0.0f) {
            pitch = shot->Unknown50 + (pitch - shot->Unknown50) / Unknown11C->Unknown014;
        }
        shot->Unknown50 = pitch;
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), -pitch);
        offset = rotation * offset;

        follows = 0;
        rotation = t3Matrix::Identity;
        float yaw = Unknown11C->Unknown0DC;
        if (Unknown11C->Unknown0E0 && targets[Unknown11C->Unknown004].Boarder->Unknown464->Unknown40) {
            yaw = angleDifference(3.1415927f, yaw) + 3.1415927f;
        }
        if (Unknown11C->Unknown0D4 && Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder) {
            const tCamTarget& target = targets[Unknown11C->Unknown004];
            float x = target.Direction.Vector.X;
            float turn;
            if (x == 0.0f && target.Direction.Vector.Y == 0.0f) {
                turn = target.Speed;
            } else {
                turn = -EA::Math::fATan2(x, target.Direction.Vector.Y);
            }
            yaw += turn;
            if (yaw < 0.0f) {
                yaw += 6.2831855f;
            }
            follows = 1;
        }
        if (Unknown11C->Unknown0D8 && Unknown11C->Unknown000 && targets[Unknown11C->Unknown004].Boarder &&
            Unknown11C->Unknown02C != -1 && Unknown11C->Unknown02C != -2) {
            cUnknown205018* set = targets[Unknown11C->Unknown004].Boarder->Unknown79C.Unknown3CF8[0];
            t4Matrix* bones = set ? set->Unknown04 : 0;
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = bones[Unknown11C->Unknown02C] * direction;
            yaw -= EA::Math::fATan2(direction.Vector.X, direction.Vector.Y);
            follows = 1;
        }
        if (Unknown11C->Unknown030 && !Unknown11C->Unknown0D4 && !Unknown11C->Unknown0D8) {
            yaw = angleDifference(yaw + areaAngle, 0.0f);
        }
        if (follows == 1 && !snap && Unknown11C->Unknown010 && Unknown11C->Unknown014 != 0.0f) {
            yaw = shot->Unknown4C + angleDifference(yaw, shot->Unknown4C) / Unknown11C->Unknown014;
        }
        shot->Unknown4C = yaw;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -yaw);
        offset = rotation * offset;
    }
    offset += position;

    t3Vector centre(0.0f, 0.0f, 0.0f);
    if (Unknown11C->Unknown000) {
        if (Unknown11C->Unknown02C != -2) {
            centre += targets[Unknown11C->Unknown004].Position;
        } else {
            centre += asVector3(targets[Unknown11C->Unknown004].Boarder->Unknown2D0);
        }
        offset += centre;
        if (Unknown11C->Unknown028 && targets[Unknown11C->Unknown004].Boarder) {
            cBoarder* boarder = targets[Unknown11C->Unknown004].Boarder;
            if (Unknown11C->Unknown02C != -1 && Unknown11C->Unknown02C != -2) {
                cUnknown205018* set = boarder->Unknown79C.Unknown3CF8[0];
                t4Matrix* bones = set ? set->Unknown04 : 0;
                offset += asVector3(bones[Unknown11C->Unknown02C].getOffset());
                offset -= targets[Unknown11C->Unknown004].Position;
            } else if (Unknown11C->Unknown02C == -1) {
                offset += reinterpret_cast<const t3Vector&>(
                              static_cast<const t4Vector&>(boarder->Unknown4A60.getOffset())) -
                          targets[Unknown11C->Unknown004].Position;
            } else {
                cUnknown205018* set = boarder->Unknown79C.Unknown3CF8[1];
                t4Matrix* bones = set ? set->Unknown04 : 0;
                offset += asVector3(bones->getOffset());
                offset -= targets[Unknown11C->Unknown004].Position;
            }
        }
    }
    if (Unknown11C->Unknown018) {
        shot->Unknown38 = CAMSHOTVALUE_1;
        shot->Unknown3C = Unknown11C->Unknown01C;
    } else {
        shot->Unknown38 = CAMSHOTVALUE_0;
    }
    if (Unknown11C->Unknown020) {
        shot->Unknown40 = CAMSHOTVALUE_1;
        shot->Unknown44 = Unknown11C->Unknown024;
    } else {
        shot->Unknown40 = CAMSHOTVALUE_0;
    }
    int moved = 0;
    if (Unknown11C->Unknown0C8) {
        moved = keepInView(&offset, &centre, Unknown11C->Unknown0CC);
    }
    shot->Unknown00 = offset;
    if (Unknown11C->Unknown0B8 > 0.0f) {
        shot->Unknown00 += t3Vector(kCameraShakeOffsets[gCameraShakeIndexX] * Unknown11C->Unknown0C4, 0.0f,
                                    kCameraShakeOffsets[gCameraShakeIndexZ] * Unknown11C->Unknown0C4);
        gCameraShakeIndexX += 3;
        if (gCameraShakeIndexX >= 189) {
            gCameraShakeIndexX = 0;
        }
        gCameraShakeIndexZ += 3;
        if (gCameraShakeIndexZ >= 189) {
            gCameraShakeIndexZ = 0;
        }
        Unknown11C->Unknown0B8 -= 1.0f / 60.0f;
    }
    return moved;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", pushOffGround__FP8t3VectorPC8t3Vectorf);
#ifdef SKIP_ASM
// Puts a camera on the ground or wall that is within size of it, size off the surface: above and below as seen towards the
// target, then to the sides. Whether there is one.
int pushOffGround(t3Vector* position, const t3Vector* target, float size)
{
    t4Vector from(*position, 1.0f);
    tIntersectInfo info;
    t4Vector toTarget = t4Vector(*target, 1.0f) - from; // the match needs the name: 98.4% without
    t4Vector front = !toTarget;
    t4Vector up(0.0f, 0.0f, 1.0f, 0.0f);
    up = !(up - (up * front) * front);
    up *= size;
    cWorldLine line(from + up, from - up, 0.5f, kIntPrecision_Med);
    if (terrainIntersect(&gCourseData, &line, &info, 0) > 0.0f) {
        *position = asVector3(info.Ipos + info.Inorm * size);
        return 1;
    }
    up = up % front;
    line = cWorldLine(from + up, from - up, 0.5f, kIntPrecision_Med);
    if (terrainIntersect(&gCourseData, &line, &info, 0) > 0.0f) {
        *position = asVector3(info.Ipos + info.Inorm * size);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", keepInView__FP8t3VectorPC8t3Vectorf);
#ifdef SKIP_ASM
// Keeps a camera out of the course on its way from the target, distance away. Whether something was in the way.
int keepInView(t3Vector* position, const t3Vector* target, float distance)
{
    int moved = 0;
    t4Vector from(*position, 1.0f);
    t3Vector centre = *target;
    tIntersectInfo info;
    gKeepInViewCalls++;
    if (centre != t3Vector(0.0f, 0.0f, 0.0f)) {
        cWorldLine line(t4Vector(centre, 1.0f), t4Vector(centre, 1.0f) + t4Vector(0.0f, 0.0f, 150.0f, 0.0f), 0.0f,
                        kIntPrecision_High);
        if (terrainIntersect(&gCourseData, &line, &info, 0) > 0.0f && info.Inorm.Vector.Z > 0.0f) {
            centre = asVector3(info.Ipos + 20.0f * info.Inorm);
        }
        line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
        if (func_0025C690(&gCourseData, &line, &info)) {
            t4Vector pastHit = from - info.Ipos; // the match needs the name: 97.9% without
            *position -= asVector3((pastHit * info.Inorm) * info.Inorm);
            from = t4Vector(*position, 1.0f);
            line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
            if (func_0025C690(&gCourseData, &line, &info)) {
                *position = asVector3(info.Ipos);
                from = t4Vector(*position, 1.0f);
            }
            if (distance > 500.0f) {
                *position += asVector3(info.Inorm * 60.0f);
            } else {
                *position += asVector3(info.Inorm * 40.0f);
            }
            moved = 1;
            from = t4Vector(*position, 1.0f);
        }
        if (!moved) {
            if (distance > 500.0f) {
                pushOffGround(position, &centre, 100.0f);
            } else {
                pushOffGround(position, &centre, 40.0f);
            }
        }
    }
    return moved;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", setPosition__8tCamDatafff);
#ifdef SKIP_ASM
void tCamData::setPosition(float x, float y, float z)
{
    Unknown11C->Unknown03C = x;
    Unknown11C->Unknown068 = y;
    Unknown11C->Unknown094 = z;
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", func_001703B8__8tCamData);
#ifdef SKIP_ASM
void tCamData::func_001703B8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E8F0", _GLOBAL_$I$func_0016E8F0__8tCamDataff);

INCLUDE_ASM("_Unknown/tu_0016E8F0", func_00170440);

// The unit's .data, at the end of the file (doc/data_sections.md).
int gCameraShakeIndexX = 1;
int gCameraShakeIndexZ = 1;
int gKeepInViewCalls = 0;
