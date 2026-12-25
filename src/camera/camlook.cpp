#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "camera/camanimation.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "ui/overlaycolours.h"
#include "math/eamath.h"
#include "util/surfprop.h"

// Descriptive names: the speed into the ground from which on a landing makes the view dip, and how much more dips it fully.
#define DIP_LANDING_SPEED 1000.0f
#define DIP_SPEED_RANGE 3000.0f

// The component of v along the unit vector onto.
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

// The cross product.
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
// Descriptive names: the last direction to the target in the ground plane.
extern float gLastTargetX;
extern float gLastTargetY;

void tCamLook::aimShot(tCamShot* shot, tCamTarget* targets, int snap, float* sinceLanding, int leansFully,
                       int dipsOnLanding, float yaw)
{
    t3Vector target(0.0f, 0.0f, 0.0f);
    t3Vector position = shot->Position;
    target += t3Vector(Values->Offset.Vector.X, Values->Offset.Vector.Y, Values->Offset.Vector.Z);
    if (Values->LooksAtTarget) {
        if (Values->Bone != kCamLook_AboveBoard) {
            target += targets[Values->Target].Position;
        } else {
            target += asVector3(targets[Values->Target].Boarder->SurfacePos);
        }
        if (Values->LooksAtBone && targets[Values->Target].Boarder) {
            if (Values->Bone != kCamLook_Root && Values->Bone != kCamLook_AboveBoard) {
                t4Matrix* bones = getMatrices(targets[Values->Target].Boarder->Model.Parts[0]);
                target += asVector3(bones[Values->Bone].getOffset());
                target -= targets[Values->Target].Position;
            } else if (Values->Bone == kCamLook_Root) {
                // Written out: the match needs it.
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
        shot->Yaw = EA::Math::kPi / 2.0f - EA::Math::fATan2(gLastTargetX, gLastTargetY);
        shot->Yaw += Values->Yaw;

        if (targets[Values->Target].Boarder) {
            int motion = targets[Values->Target].Boarder->MotionState;
            if (motion == MS_Air && targets[Values->Target].Boarder->AirPredictor.AirTimeLeft < 2.0f / 60.0f) {
                t3Vector velocity = asVector3(targets[Values->Target].Boarder->AirPredictor.GuessLandVelocity);
                t3Vector normal = asVector3(!targets[Values->Target].Boarder->AirPredictor.GuessLandNormal);
                if (dot(-velocity, normal) > DIP_LANDING_SPEED) {
                    *sinceLanding = 0.0f;
                }
            } else if (dipsOnLanding == 1 && motion == MS_Ground && *sinceLanding < 5.0f / 60.0f) {
                t3Vector velocity = asVector3(targets[Values->Target].Boarder->AirPredictor.GuessLandVelocity);
                t3Vector normal = asVector3(!targets[Values->Target].Boarder->AirPredictor.GuessLandNormal);
                float amount = dot(-velocity, normal);
                amount = (amount - DIP_LANDING_SPEED) / DIP_SPEED_RANGE;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                // How far the view dips: less far on soft snow, and further on a hard surface.
                float height = 200.0f;
                switch (targets[Values->Target].Boarder->SurfaceType) {
                case eST_Snow_Powder:
                    height = 166.0f;
                    break;
                case eST_Snow_DeepPowder:
                    height = 125.0f;
                    break;
                case eST_Wood_Surface:
                case eST_Metal_Surface:
                case eST_Glass_Surface:
                    height = 250.0f;
                    break;
                }
                target.Vector.Z -= height * amount;
            }
        }

        shot->Pitch = EA::Math::fATan2(target.Vector.Z - position.Vector.Z, distance);
        shot->Pitch += Values->Pitch;
        shot->Roll = 0.0f;

        cBoarder* rider = targets[Values->Target].Boarder;
        if (rider) {
            int motion = rider->MotionState;
            if ((Values->LeansWithRider || leansFully == 1) && motion != MS_Air && motion != MS_Railslide &&
                motion != MS_Wipeout && motion != MS_WipeoutRecover) {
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
                // Nothing uses it: the original works it out, too.
                float lean = dot(up, asVector3(targets[Values->Target].Boarder->Up)) /
                             (~up * ~targets[Values->Target].Boarder->Up);
                if (lean > 1.0f) {
                    lean = 1.0f;
                }
                if (lean < -1.0f) {
                    lean = -1.0f;
                }
                float divisor = leansFully ? 1.0f : Values->LeanDivisor;
                shot->Roll = angle / divisor;
            }
        }
        shot->Roll += Values->Roll;
    } else {
        shot->Yaw = Values->Yaw;
        shot->Pitch = Values->Pitch;
        shot->Roll = Values->Roll;
    }

    if (Values->LooksBack) {
        shot->Yaw += EA::Math::kPi;
        shot->Pitch = -shot->Pitch;
    }
    if (Values->LooksAtTarget && Values->ZoomsWithDistance) {
        float fieldOfView = Values->ZoomDistance / (~(target - position) * Values->FieldOfView);
        if (fieldOfView < 0.25f) {
            fieldOfView = 0.25f;
        } else if (fieldOfView > 2.0f) {
            fieldOfView = 2.0f;
        }
        shot->FieldOfView = fieldOfView;
    } else {
        shot->FieldOfView = Values->FieldOfView;
    }
    shot->Yaw += yaw;
    shot->TurnFrames = Values->TurnFrames;
    if (shot->TurnFrames < 1.0f) {
        shot->TurnFrames = 1.0f;
    }
}
#endif

INCLUDE_ASM("camera/camlook", setAngles__8tCamLookffff);
#ifdef SKIP_ASM
void tCamLook::setAngles(float yaw, float pitch, float roll, float fieldOfView)
{
    Values->Yaw = yaw;
    Values->Pitch = pitch;
    Values->Roll = roll;
    Values->FieldOfView = fieldOfView;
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
float gLastTargetX = 0.0f;
float gLastTargetY = 0.0f;

INCLUDE_RODATA("camera/camlook", D_003827C0);
