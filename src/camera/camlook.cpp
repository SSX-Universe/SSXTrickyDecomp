#include "common.h"
#ifdef SKIP_ASM
// The order of the headers is the one that retail's .rodata shows.
#include "ai/motionstates.h"
#include "camera/camanimation.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "math/eamath.h"
// The component of v along the unit vector onto (after SSX 3's t4Vector::projectedOnto).
static inline t3Vector projectedOnto(const t3vect& v, const t3vect& onto)
{
    return (v.Vector.X * onto.Vector.X + v.Vector.Y * onto.Vector.Y + v.Vector.Z * onto.Vector.Z) *
           static_cast<const t3Vector&>(onto);
}

// Descriptive name.
static inline t4Matrix* getMatrices(cBoarderModelPart* part)
{
    if (part) {
        return part->Matrices;
    }
    return 0;
}

static inline t3Vector operator-(const t3Vector& v) { return t3Vector(-v.Vector.X, -v.Vector.Y, -v.Vector.Z); }

// The cross product (t3vect::operator% in the PSP build).
static inline t3Vector operator%(const t3vect& a, const t3vect& b)
{
    return t3Vector(a.Vector.Y * b.Vector.Z - a.Vector.Z * b.Vector.Y, a.Vector.Z * b.Vector.X - a.Vector.X * b.Vector.Z,
                    a.Vector.X * b.Vector.Y - a.Vector.Y * b.Vector.X);
}

// Descriptive name: the dot product in line (the operator is a call).
static inline float dot(const t3vect& a, const t3vect& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("camera/camlook", aimShot__8tCamLookP8tCamShotP10tCamTargetiPfiif);
#ifdef SKIP_ASM
// Descriptive name: The x of the last direction to the camera's target.
float gLastTargetX; // the last direction to the target in the ground plane
// Descriptive name: The y of the last direction to the camera's target.
float gLastTargetY;

// Turns the shot to what the camera looks at.
void tCamLook::aimShot(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5, float arg6)
{
    t3Vector target(0.0f, 0.0f, 0.0f);
    t3Vector position = shot->Position;
    target += t3Vector(Values->Unknown08.Vector.X, Values->Unknown08.Vector.Y, Values->Unknown08.Vector.Z);
    if (Values->Unknown00) {
        if (Values->Bone != -2) {
            target += targets[Values->Target].Position;
        } else {
            target += asVector3(targets[Values->Target].Boarder->SurfacePos);
        }
        if (Values->Unknown30 && targets[Values->Target].Boarder) {
            if (Values->Bone != -1 && Values->Bone != -2) {
                t4Matrix* bones = getMatrices(targets[Values->Target].Boarder->Model.Parts[0]);
                target += asVector3(bones[Values->Bone].getOffset());
                target -= targets[Values->Target].Position;
            } else if (Values->Bone == -1) {
                // The inline asVector3 keeps the row's address in a register here, which retail doesn't.
                t4Matrix* root = getMatrices(targets[Values->Target].Boarder->Model.Parts[1]);
                target += reinterpret_cast<const t3Vector&>(static_cast<const t4Vector&>(root[0].getOffset())) -
                          targets[Values->Target].Position;
            } else {
                target += t3Vector(targets[Values->Target].Boarder->BoardMatrix.getOffset().Vector.X,
                                   targets[Values->Target].Boarder->BoardMatrix.getOffset().Vector.Y,
                                   targets[Values->Target].Boarder->SurfacePos.Vector.Z -
                                       targets[Values->Target].Boarder->Entry->Scale * 195.0f * -0.4f);
                target -= asVector3(targets[Values->Target].Boarder->SurfacePos);
            }
        }

        float x = target.Vector.X - position.Vector.X;
        float y = target.Vector.Y - position.Vector.Y;
        float distance = EA::Math::fSqrt(x * x + y * y);
        if (distance >= 0.01f) {
            gLastTargetX = x;
            gLastTargetY = y;
        } else {
            distance = EA::Math::fSqrt(gLastTargetX * gLastTargetX + gLastTargetY * gLastTargetY);
        }
        shot->Yaw = 3.1415927f / 2.0f - EA::Math::fATan2(gLastTargetX, gLastTargetY);
        shot->Yaw += Values->Unknown14;

        if (targets[Values->Target].Boarder) {
            int motion = targets[Values->Target].Boarder->MotionState;
            if (motion == 1 && targets[Values->Target].Boarder->AirPredictor.AirTimeLeft < 0.033333335f) {
                t3Vector velocity = asVector3(targets[Values->Target].Boarder->AirPredictor.GuessLandVelocity);
                t3Vector normal = asVector3(!targets[Values->Target].Boarder->AirPredictor.GuessLandNormal);
                if (dot(-velocity, normal) > 1000.0f) {
                    *arg3 = 0.0f;
                }
            } else if (arg5 == 1 && motion == 2 && *arg3 < 0.083333336f) {
                t3Vector velocity = asVector3(targets[Values->Target].Boarder->AirPredictor.GuessLandVelocity);
                t3Vector normal = asVector3(!targets[Values->Target].Boarder->AirPredictor.GuessLandNormal);
                float amount = dot(-velocity, normal);
                amount = (amount - 1000.0f) / 3000.0f;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                float height = 200.0f;
                switch (targets[Values->Target].Boarder->SurfaceType) {
                case 3:
                    height = 166.0f;
                    break;
                case 4:
                    height = 125.0f;
                    break;
                case 12:
                case 13:
                case 14:
                    height = 250.0f;
                    break;
                }
                target.Vector.Z -= height * amount;
            }
        }

        shot->Pitch = EA::Math::fATan2(target.Vector.Z - position.Vector.Z, distance);
        shot->Pitch += Values->Unknown18;
        shot->Roll = 0.0f;

        cBoarder* rider = targets[Values->Target].Boarder;
        if (rider) {
            int motion = rider->MotionState;
            if ((Values->Unknown2C || arg4 == 1) && motion != 1 && motion != 3 && motion != 5 && motion != 6) {
                t3Vector up = asVector3(rider->GroundNormal);
                t3Vector direction = !(target - position);
                t3Vector tipped = !(up - projectedOnto(up, direction));
                t3Vector level(0.0f, 0.0f, 1.0f);
                level = !(level - projectedOnto(level, direction));
                float cosine = dot(level, tipped);
                if (cosine < -1.0f || cosine > 1.0f) {
                    cosine = 1.0f;
                }
                float angle = EA::Math::fACos(cosine);
                if (dot(direction % level, tipped) < 0.0f) {
                    angle = -angle;
                }
                // Never used, but retail computes it, too.
                float lean = dot(up, asVector3(targets[Values->Target].Boarder->Up)) /
                             (~up * ~targets[Values->Target].Boarder->Up);
                if (lean > 1.0f) {
                    lean = 1.0f;
                }
                if (lean < -1.0f) {
                    lean = -1.0f;
                }
                float divisor = arg4 ? 1.0f : Values->Unknown28;
                shot->Roll = angle / divisor;
            }
        }
        shot->Roll += Values->Unknown1C;
    } else {
        shot->Yaw = Values->Unknown14;
        shot->Pitch = Values->Unknown18;
        shot->Roll = Values->Unknown1C;
    }

    if (Values->Unknown40) {
        shot->Yaw += 3.1415927f;
        shot->Pitch = -shot->Pitch;
    }
    if (Values->Unknown00 && Values->Unknown38) {
        float value = Values->Unknown3C / (~(target - position) * Values->Unknown20);
        if (value < 0.25f) {
            value = 0.25f;
        } else if (value > 2.0f) {
            value = 2.0f;
        }
        shot->Unknown18 = value;
    } else {
        shot->Unknown18 = Values->Unknown20;
    }
    shot->Yaw += arg6;
    shot->Unknown48 = Values->Unknown24;
    if (shot->Unknown48 < 1.0f) {
        shot->Unknown48 = 1.0f;
    }
}
#endif

INCLUDE_ASM("camera/camlook", func_001730C0__8tCamLookffff);
#ifdef SKIP_ASM
void tCamLook::func_001730C0(float x, float y, float z, float value)
{
    Values->Unknown14 = x;
    Values->Unknown18 = y;
    Values->Unknown1C = z;
    Values->Unknown20 = value;
}
#endif

INCLUDE_ASM("camera/camlook", func_001730D8__8tCamLook);
#ifdef SKIP_ASM
void tCamLook::func_001730D8()
{
}
#endif

INCLUDE_ASM("camera/camlook", _GLOBAL_$I$aimShot__8tCamLookP8tCamShotP10tCamTargetiPfiif);

INCLUDE_ASM("camera/camlook", func_00173160);

INCLUDE_ASM("camera/camlook", func_00173198);

INCLUDE_ASM("camera/camlook", func_001731C8);

// The unit's .data, at the end of the file (doc/data_sections.md).
#ifndef SKIP_ASM
// The C++ build defines them above the functions.
float gLastTargetX = 0.0f;
float gLastTargetY = 0.0f;
#endif

INCLUDE_RODATA("camera/camlook", D_003827C0);
