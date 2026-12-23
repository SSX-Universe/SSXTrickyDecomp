#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "camera/camera.h"
#include "math/eamath.h"

t3Vector scaled(const t3Vector& v, float scale); // v times scale

// The unit vector, or the vector itself when its length is 0 (SSX 3's t3Vector::operator!, t3vect's in the PSP build).
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// The component of v along the unit vector onto (after SSX 3's t4Vector::projectedOnto).
static inline t3Vector projectedOnto(const t3vect& v, const t3vect& onto)
{
    return scaled(static_cast<const t3Vector&>(onto),
                         v.Vector.X * onto.Vector.X + v.Vector.Y * onto.Vector.Y + v.Vector.Z * onto.Vector.Z);
}

// Descriptive name.
static inline t4Matrix* getMatrices(cUnknown205018* part)
{
    if (part) {
        return part->Unknown04;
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

INCLUDE_ASM("_Unknown/tu_001722E8", aimShot__8tCamLookP8tCamShotP10tCamTargetiPfiif);
#ifdef SKIP_ASM
float D_00335724; // the last direction to the target in the ground plane
float D_00335728;

// Turns the shot to what the camera looks at.
void tCamLook::aimShot(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5, float arg6)
{
    t3Vector target(0.0f, 0.0f, 0.0f);
    t3Vector position = shot->Unknown00;
    target += t3Vector(Unknown44->Unknown08.Vector.X, Unknown44->Unknown08.Vector.Y, Unknown44->Unknown08.Vector.Z);
    if (Unknown44->Unknown00) {
        if (Unknown44->Bone != -2) {
            target += targets[Unknown44->Target].Position;
        } else {
            target += asVector3(targets[Unknown44->Target].Boarder->Unknown2D0);
        }
        if (Unknown44->Unknown30 && targets[Unknown44->Target].Boarder) {
            if (Unknown44->Bone != -1 && Unknown44->Bone != -2) {
                t4Matrix* bones = getMatrices(targets[Unknown44->Target].Boarder->Unknown79C.Unknown3CF8[0]);
                target += asVector3(bones[Unknown44->Bone].getOffset());
                target -= targets[Unknown44->Target].Position;
            } else if (Unknown44->Bone == -1) {
                // The inline asVector3 keeps the row's address in a register here, which retail doesn't.
                t4Matrix* root = getMatrices(targets[Unknown44->Target].Boarder->Unknown79C.Unknown3CF8[1]);
                target += reinterpret_cast<const t3Vector&>(static_cast<const t4Vector&>(root[0].getOffset())) -
                          targets[Unknown44->Target].Position;
            } else {
                target += t3Vector(targets[Unknown44->Target].Boarder->Unknown4A60.getOffset().Vector.X,
                                   targets[Unknown44->Target].Boarder->Unknown4A60.getOffset().Vector.Y,
                                   targets[Unknown44->Target].Boarder->Unknown2D0.Vector.Z -
                                       targets[Unknown44->Target].Boarder->Unknown464->Unknown60 * 195.0f * -0.4f);
                target -= asVector3(targets[Unknown44->Target].Boarder->Unknown2D0);
            }
        }

        float x = target.Vector.X - position.Vector.X;
        float y = target.Vector.Y - position.Vector.Y;
        float distance = EA::Math::fSqrt(x * x + y * y);
        if (distance >= 0.01f) {
            D_00335724 = x;
            D_00335728 = y;
        } else {
            distance = EA::Math::fSqrt(D_00335724 * D_00335724 + D_00335728 * D_00335728);
        }
        shot->Unknown0C = 3.1415927f / 2.0f - EA::Math::fATan2(D_00335724, D_00335728);
        shot->Unknown0C += Unknown44->Unknown14;

        if (targets[Unknown44->Target].Boarder) {
            int motion = targets[Unknown44->Target].Boarder->Unknown424;
            if (motion == 1 && targets[Unknown44->Target].Boarder->AirPredictor.Unknown08 < 0.033333335f) {
                t3Vector velocity = asVector3(targets[Unknown44->Target].Boarder->AirPredictor.Unknown20);
                t3Vector normal = asVector3(!targets[Unknown44->Target].Boarder->AirPredictor.Unknown30);
                if (dot(-velocity, normal) > 1000.0f) {
                    *arg3 = 0.0f;
                }
            } else if (arg5 == 1 && motion == 2 && *arg3 < 0.083333336f) {
                t3Vector velocity = asVector3(targets[Unknown44->Target].Boarder->AirPredictor.Unknown20);
                t3Vector normal = asVector3(!targets[Unknown44->Target].Boarder->AirPredictor.Unknown30);
                float amount = dot(-velocity, normal);
                amount = (amount - 1000.0f) / 3000.0f;
                if (amount > 1.0f) {
                    amount = 1.0f;
                }
                float height = 200.0f;
                switch (targets[Unknown44->Target].Boarder->SurfaceType) {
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

        shot->Unknown10 = EA::Math::fATan2(target.Vector.Z - position.Vector.Z, distance);
        shot->Unknown10 += Unknown44->Unknown18;
        shot->Unknown14 = 0.0f;

        cBoarder* rider = targets[Unknown44->Target].Boarder;
        if (rider) {
            int motion = rider->Unknown424;
            if ((Unknown44->Unknown2C || arg4 == 1) && motion != 1 && motion != 3 && motion != 5 && motion != 6) {
                t3Vector up = asVector3(rider->GroundNormal);
                t3vect direction = !(target - position);
                t3vect tipped = !(up - projectedOnto(up, direction));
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
                float lean = dot(up, asVector3(targets[Unknown44->Target].Boarder->Unknown1A0)) /
                             (~up * ~targets[Unknown44->Target].Boarder->Unknown1A0);
                if (lean > 1.0f) {
                    lean = 1.0f;
                }
                if (lean < -1.0f) {
                    lean = -1.0f;
                }
                float divisor = arg4 ? 1.0f : Unknown44->Unknown28;
                shot->Unknown14 = angle / divisor;
            }
        }
        shot->Unknown14 += Unknown44->Unknown1C;
    } else {
        shot->Unknown0C = Unknown44->Unknown14;
        shot->Unknown10 = Unknown44->Unknown18;
        shot->Unknown14 = Unknown44->Unknown1C;
    }

    if (Unknown44->Unknown40) {
        shot->Unknown0C += 3.1415927f;
        shot->Unknown10 = -shot->Unknown10;
    }
    if (Unknown44->Unknown00 && Unknown44->Unknown38) {
        float value = Unknown44->Unknown3C / (~(target - position) * Unknown44->Unknown20);
        if (value < 0.25f) {
            value = 0.25f;
        } else if (value > 2.0f) {
            value = 2.0f;
        }
        shot->Unknown18 = value;
    } else {
        shot->Unknown18 = Unknown44->Unknown20;
    }
    shot->Unknown0C += arg6;
    shot->Unknown48 = Unknown44->Unknown24;
    if (shot->Unknown48 < 1.0f) {
        shot->Unknown48 = 1.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001722E8", func_001730C0__8tCamLookffff);
#ifdef SKIP_ASM
void tCamLook::func_001730C0(float x, float y, float z, float value)
{
    Unknown44->Unknown14 = x;
    Unknown44->Unknown18 = y;
    Unknown44->Unknown1C = z;
    Unknown44->Unknown20 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001722E8", func_001730D8__8tCamLook);
#ifdef SKIP_ASM
void tCamLook::func_001730D8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001722E8", _GLOBAL_$I$aimShot__8tCamLookP8tCamShotP10tCamTargetiPfiif);

INCLUDE_ASM("_Unknown/tu_001722E8", divided__FRC8t3Vectorf);
#ifdef SKIP_ASM
// v divided by scale (the same code as t3Vector's operator/ in render/lightman).
// Descriptive name: a vector divided by a number.
t3Vector divided(const t3Vector& v, float scale)
{
    float inverse = 1.0f / scale;
    return t3Vector(v.Vector.X * inverse, v.Vector.Y * inverse, v.Vector.Z * inverse);
}
#endif

INCLUDE_ASM("_Unknown/tu_001722E8", dotProduct__FRC8t3VectorT0);
#ifdef SKIP_ASM
// The dot product (the same code as t3Vector's operator* there).
// Descriptive name: the dot product of two vectors.
float dotProduct(const t3Vector& a, const t3Vector& b)
{
    return a.Vector.X * b.Vector.X + a.Vector.Y * b.Vector.Y + a.Vector.Z * b.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_001722E8", multiplied__FRC8t3Vectorf);
#ifdef SKIP_ASM
// v times scale.
// Descriptive name: a vector times a number.
t3Vector multiplied(const t3Vector& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#ifndef SKIP_ASM
// The C++ build defines them above the functions.
float D_00335724 = 0.0f;
float D_00335728 = 0.0f;
#endif
