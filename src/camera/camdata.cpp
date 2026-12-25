#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "intersect/intersect.h"
#include "intersect/worldline.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "object/objunknown346488.h"
#include "ui/overlaycolours.h"

// Descriptive names: where the shake is in the offsets, for x and for z.
extern int gCameraShakeIndexX;
extern int gCameraShakeIndexZ;
// Descriptive name: Counts the calls of keepInView.
extern int gKeepInViewCalls;
// Descriptive name: How far a shaking camera is off, frame by frame.
#define NUM_SHAKE_OFFSETS 189 // descriptive name
extern float kCameraShakeOffsets[NUM_SHAKE_OFFSETS];

// Descriptive name: moves a camera so that the course isn't between it and its target.
int keepInView(t3Vector* position, const t3Vector* target, float distance);

// Descriptive name.
static inline float getComponent(const t3Vector& v, int i)
{
    return (&v.Vector.X)[i];
}

// Not equal, component by component.
static inline bool operator!=(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X != b.Vector.X || a.Vector.Y != b.Vector.Y || a.Vector.Z != b.Vector.Z;
}
#endif

INCLUDE_ASM("camera/camdata", setShake__8tCamDataff);
#ifdef SKIP_ASM
void tCamData::setShake(float time, float strength)
{
    Values->ShakeTime = time;
    Values->ShakeStrength = strength;
}
#endif

INCLUDE_ASM("camera/camdata", placeShot__8tCamDataP8tCamShotP10tCamTargetiPf);
#ifdef SKIP_ASM
// Places the shot's camera: behind the target it follows, or where the file says. snap: at once, not smoothly. Whether the
// course was in the way. The match needs the name bones.
int tCamData::placeShot(tCamShot* shot, tCamTarget* targets, int snap, float* angle)
{
    float areaAngle = 0.0f;
    t3Vector position(Values->X, Values->Y, Values->Z);
    t3Vector offset(0.0f, 0.0f, 0.0f);
    if (Values->StageArea) {
        t4Vector moved(position, 1.0f);
        if (stageAreaToWorld(Values->StageArea, &moved, &areaAngle)) {
            position = asVector3(moved);
        }
    }
    if (angle) {
        *angle = areaAngle;
    }
    shot->HasTargetDirection = CAMSHOT_UNSET;
    if (Values->StaysBehind) {
        int follows = 0;
        float distance = Values->Distance;
        if (Values->FollowsTarget && targets[Values->Target].Boarder) {
            distance += Values->BoostDistance * targets[Values->Target].Boarder->BoostWarp;
        }
        offset += t3Vector(0.0f, -distance, 0.0f);
        t3Matrix rotation = t3Matrix::Identity;
        float pitch = Values->Pitch;
        if (Values->TipsWithTarget && Values->FollowsTarget && targets[Values->Target].Boarder) {
            shot->HasTargetDirection = CAMSHOT_SET;
            shot->TargetDirection = targets[Values->Target].Direction;
            float x = getComponent(targets[Values->Target].Direction, 0);
            float y = getComponent(targets[Values->Target].Direction, 1);
            float z = getComponent(targets[Values->Target].Direction, 2);
            float slope = EA::Math::kPi / 2.0f - EA::Math::fATan2(EA::Math::fSqrt(x * x + y * y), z);
            slope /= z < 0.0f ? Values->DownhillDivisor : Values->UphillDivisor;
            pitch += slope;
            if (Values->LimitsPitch) {
                if (pitch < Values->MinPitch) {
                    pitch = Values->MinPitch;
                } else if (pitch > Values->MaxPitch) {
                    pitch = Values->MaxPitch;
                }
            }
            follows = 1;
        }
        if (Values->TipsWithBone && Values->FollowsTarget && targets[Values->Target].Boarder &&
            Values->Bone != kCamFollow_Board && Values->Bone != kCamFollow_Root) {
            cBoarderModelPart* part = targets[Values->Target].Boarder->Model.Parts[0];
            t4Matrix* bones = part ? part->Matrices : 0;
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = bones[Values->Bone] * direction;
            pitch += EA::Math::fATan2(direction.Vector.Z, EA::Math::fSqrt(direction.Vector.X * direction.Vector.X +
                                                                         direction.Vector.Y * direction.Vector.Y));
            follows = 1;
        }
        if (follows && !snap && Values->IsSmooth && Values->SmoothFrames != 0.0f) {
            pitch = shot->PlacePitch + (pitch - shot->PlacePitch) / Values->SmoothFrames;
        }
        shot->PlacePitch = pitch;
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), -pitch);
        offset = rotation * offset;

        follows = 0;
        rotation = t3Matrix::Identity;
        float yaw = Values->Yaw;
        if (Values->MirrorsForGoofy && targets[Values->Target].Boarder->Entry->IsGoofy) {
            yaw = angleDifference(EA::Math::kPi, yaw) + EA::Math::kPi;
        }
        if (Values->TurnsWithTarget && Values->FollowsTarget && targets[Values->Target].Boarder) {
            const tCamTarget& target = targets[Values->Target];
            float x = target.Direction.Vector.X;
            float turn;
            if (x == 0.0f && target.Direction.Vector.Y == 0.0f) {
                turn = target.Heading;
            } else {
                turn = -EA::Math::fATan2(x, target.Direction.Vector.Y);
            }
            yaw += turn;
            if (yaw < 0.0f) {
                yaw += 2.0f * EA::Math::kPi;
            }
            follows = 1;
        }
        if (Values->TurnsWithBone && Values->FollowsTarget && targets[Values->Target].Boarder &&
            Values->Bone != kCamFollow_Board && Values->Bone != kCamFollow_Root) {
            cBoarderModelPart* part = targets[Values->Target].Boarder->Model.Parts[0];
            t4Matrix* bones = part ? part->Matrices : 0;
            t4Vector direction(0.0f, 100.0f, 0.0f, 0.0f);
            direction = bones[Values->Bone] * direction;
            yaw -= EA::Math::fATan2(direction.Vector.X, direction.Vector.Y);
            follows = 1;
        }
        if (Values->StageArea && !Values->TurnsWithTarget && !Values->TurnsWithBone) {
            yaw = angleDifference(yaw + areaAngle, 0.0f);
        }
        if (follows == 1 && !snap && Values->IsSmooth && Values->SmoothFrames != 0.0f) {
            yaw = shot->PlaceYaw + angleDifference(yaw, shot->PlaceYaw) / Values->SmoothFrames;
        }
        shot->PlaceYaw = yaw;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -yaw);
        offset = rotation * offset;
    }
    offset += position;

    t3Vector centre(0.0f, 0.0f, 0.0f);
    if (Values->FollowsTarget) {
        if (Values->Bone != kCamFollow_Root) {
            centre += targets[Values->Target].Position;
        } else {
            centre += asVector3(targets[Values->Target].Boarder->SurfacePos);
        }
        offset += centre;
        if (Values->FollowsBone && targets[Values->Target].Boarder) {
            cBoarder* boarder = targets[Values->Target].Boarder;
            if (Values->Bone != kCamFollow_Board && Values->Bone != kCamFollow_Root) {
                cBoarderModelPart* part = boarder->Model.Parts[0];
                t4Matrix* bones = part ? part->Matrices : 0;
                offset += asVector3(bones[Values->Bone].getOffset());
                offset -= targets[Values->Target].Position;
            } else if (Values->Bone == kCamFollow_Board) {
                offset += reinterpret_cast<const t3Vector&>(
                              static_cast<const t4Vector&>(boarder->BoardMatrix.getOffset())) -
                          targets[Values->Target].Position;
            } else {
                cBoarderModelPart* part = boarder->Model.Parts[1];
                t4Matrix* bones = part ? part->Matrices : 0;
                offset += asVector3(bones->getOffset());
                offset -= targets[Values->Target].Position;
            }
        }
    }
    if (Values->HasPositionSmoothing) {
        shot->HasPositionSmoothing = CAMSHOT_SET;
        shot->PositionSmoothing = Values->PositionSmoothing;
    } else {
        shot->HasPositionSmoothing = CAMSHOT_UNSET;
    }
    if (Values->Unknown020) {
        shot->Unknown40 = CAMSHOT_SET;
        shot->Unknown44 = Values->Unknown024;
    } else {
        shot->Unknown40 = CAMSHOT_UNSET;
    }
    int moved = 0;
    if (Values->StaysBehind) {
        moved = keepInView(&offset, &centre, Values->Distance);
    }
    shot->Position = offset;
    if (Values->ShakeTime > 0.0f) {
        shot->Position += t3Vector(kCameraShakeOffsets[gCameraShakeIndexX] * Values->ShakeStrength, 0.0f,
                                    kCameraShakeOffsets[gCameraShakeIndexZ] * Values->ShakeStrength);
        gCameraShakeIndexX += 3;
        if (gCameraShakeIndexX >= NUM_SHAKE_OFFSETS) {
            gCameraShakeIndexX = 0;
        }
        gCameraShakeIndexZ += 3;
        if (gCameraShakeIndexZ >= NUM_SHAKE_OFFSETS) {
            gCameraShakeIndexZ = 0;
        }
        Values->ShakeTime -= 1.0f / 60.0f;
    }
    return moved;
}
#endif

INCLUDE_ASM("camera/camdata", pushOffGround__FP8t3VectorPC8t3Vectorf);
#ifdef SKIP_ASM
// Puts a camera on the ground or wall that is within size of it, size off the surface: above and below as seen towards the
// target, then to the sides. Whether there is one.
int pushOffGround(t3Vector* position, const t3Vector* target, float size)
{
    t4Vector from(*position, 1.0f);
    tIntersectInfo info;
    t4Vector toTarget = t4Vector(*target, 1.0f) - from; // the match needs the name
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

INCLUDE_ASM("camera/camdata", keepInView__FP8t3VectorPC8t3Vectorf);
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
        if (hitsSolid(&gCourseData, &line, &info)) {
            t4Vector pastHit = from - info.Ipos; // the match needs the name
            *position -= asVector3((pastHit * info.Inorm) * info.Inorm);
            from = t4Vector(*position, 1.0f);
            line = cWorldLine(t4Vector(centre, 1.0f), from, 0.0f, kIntPrecision_High);
            if (hitsSolid(&gCourseData, &line, &info)) {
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

INCLUDE_ASM("camera/camdata", setPosition__8tCamDatafff);
#ifdef SKIP_ASM
void tCamData::setPosition(float x, float y, float z)
{
    Values->X = x;
    Values->Y = y;
    Values->Z = z;
}
#endif

INCLUDE_ASM("camera/camdata", func_001703B8__8tCamData);
#ifdef SKIP_ASM
void tCamData::func_001703B8()
{
}
#endif

INCLUDE_ASM("camera/camdata", _GLOBAL_$I$setShake__8tCamDataff);

INCLUDE_ASM("camera/camdata", func_00170440);

// The unit's .data, at the end of the file (doc/data_sections.md).
int gCameraShakeIndexX = 1;
int gCameraShakeIndexZ = 1;
int gKeepInViewCalls = 0;
