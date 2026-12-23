#include "common.h"
#include "ai/boarderhandler.h"
#include "math/eamath.h"
#include "sound/bxaudio.h"

extern float D_0031D304;
void fSinCos(float angle, float* sine, float* cosine);
float fCos(float angle); // the cosine (fCos in SSX 3)
#ifdef SKIP_ASM
float D_0031D308 = D_0031D304 / 30.0f;
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00109858", gainFocus__13cGroundMotioni);
#ifdef SKIP_ASM
void cGroundMotion::gainFocus(int previous)
{
    Unknown1DC = 0;
    Unknown08 = 0.0f;
    D_00343050->func_00218B68(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", getSnowForce__13cGroundMotionPC12tAIUnknown24fff);
#ifdef SKIP_ASM
// The snow's push at a depth (negative is under the surface): spring and damping.
float cGroundMotion::getSnowForce(const tAIUnknown24* surface, float depth, float depthSpeed, float time)
{
    float force;
    if (depth > 0.0f) {
        force = -(surface->Unknown00 / D_0031D304) * depth;
        if (depthSpeed > 0.0f) {
            force += -surface->Unknown24 * depthSpeed;
        }
    } else if (depth > -Unknown294) {
        force = -surface->Unknown00 * depth / Unknown294;
        force += -surface->Unknown24 * depthSpeed;
    } else {
        float lowest = -Unknown298;
        lowest = lowest < depth ? depth : lowest;
        force = surface->Unknown00 * (1.0f - (lowest + Unknown294) * 2.0f / (Unknown298 - Unknown294));
        force += -surface->Unknown24 * depthSpeed;
    }
    return force;
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the smaller of the two, taken to be a min helper of the original. With the comparison written in
// getBoostForce it matches less (99.2% as an if, 96.5% as a conditional); by value, one load takes another register.
static inline float least(const float& a, const float& b)
{
    return !(a < b) ? b : a;
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", getBoostForce__13cGroundMotionPC12tAIUnknown24);
#ifdef SKIP_ASM
// The forward push from boosting and from the surface's own boost, weaker when the rider faces away from the path.
float cGroundMotion::getBoostForce(const tAIUnknown24* surface)
{
    if (Unknown1FC.X > 0.0f) {
        return 0.0f;
    }
    float force = 0.0f;
    float angle = EA::Math::fAbs(minradian(Unknown1B0 - Unknown370));
    float pathFactor = (1.0471976f - angle) / 0.5235988f;
    pathFactor = least(pathFactor, 1.0f);
    float boost = Unknown130;
    if (Unknown134 > 0.0f) {
        float minimum = pathFactor * 5.5f;
        if (boost < minimum) {
            boost = minimum;
        }
    }
    if (boost > 0.0f) {
        float edge = 0.07983315f - EA::Math::fAbs(Unknown214.X);
        if (edge > 0.0f) {
            force += boost * edge *
                     (Unknown320.Vector.Z < 0.0f ? 2350.3096f : Unknown320.Vector.Z * 1053.4484f + 2350.3096f);
        }
    }
    float accel = surface->Unknown2C * 27.777777f - ~Unknown150;
    accel = least(accel, 1111.1111f);
    if (accel > 0.0f) {
        float attribute = Unknown420 == 2 ? Unknown464->Unknown0E[0] * 0.3049984f * (1.0f / 255.0f) + 1.2049915f
                                          : Unknown464->Unknown0E[0] * 0.27690744f * (1.0f / 255.0f) + 0.7380923f;
        float along = 0.0f;
        float start = 0.0f;
        if (pathFactor >= 0.0f) {
            along += pathFactor * attribute * accel;
        }
        if (Unknown46C0.getCurrentAnimID(0) == 0x221) {
            start += attribute * 0.2f * accel;
        }
        force += start < along ? along : start;
    }
    return surface->Unknown30 * force;
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", getSlipForce__13cGroundMotionPC12tAIUnknown24ff);
#ifdef SKIP_ASM
// The friction against slipping at slipSpeed.
float cGroundMotion::getSlipForce(const tAIUnknown24* surface, float slipSpeed, float grip)
{
    grip = grip < 1.0f ? 1.0f : grip;
    float speed = EA::Math::fAbs(slipSpeed) * 0.001f;
    float fast = Unknown464->Unknown0E[11] * -0.29035342f * (1.0f / 255.0f) + 1.2848105f;
    float brake = Unknown464->Unknown0E[3] * 0.9181778f * (1.0f / 255.0f) + 0.6150995f;
    float slow = Unknown420 == 2 ? Unknown464->Unknown0E[0] * -0.30197912f * (1.0f / 255.0f) + 0.70764244f
                                 : Unknown464->Unknown0E[0] * -0.30845523f * (1.0f / 255.0f) + 1.0649822f;
    if (Unknown1B4 != Unknown464->Unknown40 && Unknown420 != 1) {
        float scale = Unknown420 == 0 ? 0.84998363f : 0.69987833f;
        fast *= scale;
        slow *= scale;
        brake *= scale;
    }
    float c = grip * surface->Unknown0C * fast;
    float b = grip * surface->Unknown08;
    float a = grip * surface->Unknown04 * slow;
    float braking = (Unknown130 * 1.2153687f + 1.0f) * 1.7513076f * Unknown1FC.X * Unknown1FC.X * brake;
    float crouch = (1.0f - Unknown208.X) * 0.10572864f;
    float powder = 1.0f;
    if (Unknown290 == 3 || Unknown290 == 4) {
        powder = 0.5f - Unknown1BC / Unknown298;
    }
    return -slipSpeed * powder * (a + crouch + braking + speed * (b + speed * c));
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", getDigForce__13cGroundMotionPC12tAIUnknown24fff);
#ifdef SKIP_ASM
// The sideways push of a dug-in edge, by the forward speed and the lean.
float cGroundMotion::getDigForce(const tAIUnknown24* surface, float speed, float slipSpeed, float lean)
{
    float size = EA::Math::fAbs(slipSpeed);
    if (size < 555.55554f) {
        speed *= (size - 0.0f) * 0.0008899726f + 0.20103703f;
    } else if (size < 1388.8888f) {
        speed *= (size - 555.55554f) * 0.00036129795f + 0.6954663f;
    } else {
        speed *= (size - 1388.8888f) * -0.00010441317f + 0.9965479f;
    }
    float edge = EA::Math::fAbs(lean) * 1.0001484f + 0.0f;
    speed *= edge < 1.0f ? 1.0f : edge;
    float attribute = Unknown464->Unknown0E[5] * 1.1412175f * (1.0f / 255.0f) + 0.001f;
    speed *= -surface->Unknown10;
    if (Unknown1B4 != Unknown464->Unknown40 && Unknown420 != 1) {
        attribute *= Unknown420 == 0 ? 0.84998363f : 0.69987833f;
    }
    speed *= attribute;
    if (Unknown130 > 0.0f) {
        speed *= 1.0f / (Unknown130 * 3.4999945f + 1.0f);
    }
    return speed;
}
#endif

// Descriptive name: The rider's collision spheres tested while on the ground.
extern unsigned int kGroundSphereMask; // the spheres to test on the ground

#ifdef SKIP_ASM
#endif

INCLUDE_ASM("_Unknown/tu_00109858", resolve__13cGroundMotion);
#ifdef SKIP_ASM
// Moves the rider one frame over the ground: the forces along the normal, the slide and the edge, the turn of the board
// by the lean, and what the board does close to the surface.
void cGroundMotion::resolve()
{
    float normalSpeed = Unknown150 * Unknown2A0;
    float slipSpeed = Unknown150 * Unknown320;
    float digSpeed = Unknown150 * Unknown330;
    float lean = Unknown214.X;
    float time = Unknown12C * (1.0f / 60.0f);
    const tAIUnknown24* surface = &cAppMan::TheAppMan->Unknown730->Unknown24->Unknown000[Unknown290];
    float snowForce = getSnowForce(surface, Unknown1BC, normalSpeed, time);
    float boostForce = getBoostForce(surface);
    float slipForce = getSlipForce(surface, slipSpeed, D_0031D308 * snowForce / surface->Unknown00);
    float digForce = getDigForce(surface, digSpeed, slipSpeed, lean);
    if (Unknown2A0.Vector.Z < 0.0f && snowForce < 0.0f) {
        snowForce = 0.0f;
    }
    Unknown160 = slipForce;
    float sine;
    float cosine;
    Unknown1D8 = surface->Unknown14 * 0.017453292f * Unknown214.X;
    fSinCos(Unknown1D8, &sine, &cosine);
    float leanForce;
    if (surface->Unknown00 * 2.0f < snowForce) {
        leanForce = surface->Unknown00 * 2.0f / cosine;
    } else {
        leanForce = snowForce / cosine;
    }
    snowForce -= leanForce;
    t4Vector leanDirection = scaled(Unknown2A0, cosine) + scaled(Unknown330, sine);
    if (Unknown1FC.X == 0.0f && slipSpeed < -111.11111f &&
        (Unknown428 == 3 || Unknown428 == 5 || Unknown428 == 0xC)) {
        setControlState(4);
    }
    t4Vector accel = scaled(Unknown2A0, snowForce) + scaled(leanDirection, leanForce) +
                     scaled(Unknown320, slipForce + boostForce) + scaled(Unknown330, digForce) +
                     t4Vector(0.0f, 0.0f, -surface->Unknown00, 0.0f);

    // Keep the board out of the packed snow under the powder.
    float depth = Unknown298 + Unknown1BC;
    depth = depth < -10.0f ? -10.0f : depth;
    if (depth < 0.0f) {
        Unknown140 -= scaled(Unknown2A0, depth);
        Unknown1BC -= depth;
        Unknown150 -= scaled(Unknown2A0, normalSpeed);
        float into = accel * Unknown2A0;
        if (into < 0.0f) {
            accel -= scaled(Unknown2A0, into);
        }
    }
    float height = Unknown140 * Unknown2C0;
    Unknown140 += scaled(Unknown150, time);
    Unknown150 += scaled(accel, time);

    // The knees soak up the change in height.
    float change = height - Unknown140 * Unknown2C0;
    Unknown1C0 = (Unknown1C0 + change) * (1.0f - time * 4.6840196f);
    float low;
    float high;
    if (Unknown420 == 2) {
        low = -10.0f * (1.0f - Unknown208.X);
        high = 15.0f * Unknown208.X;
    } else {
        low = -20.0f * (1.0f - Unknown208.X);
        high = 10.0f * Unknown208.X;
    }
    float knee = bracket(low, Unknown1C0, high);
    if (Unknown428 == 0xB || Unknown428 == 0xC) {
        knee = 0.0f;
    }
    Unknown1C0 = rateslide(Unknown1C0, knee, 1.6666666f);

    // Turning: the lean kicks the board round, more slowly the further it faces downhill.
    if (Unknown428 != 0xE || Unknown214.X != 0.0f) {
        float speed = ~Unknown150;
        t4Vector up = Unknown150 % Unknown320 / speed;
        float side = bracket(-0.99999f, up * Unknown2A0, 0.99999f);
        float angle = -EA::Math::fASin(side);
        float flare;
        float kickAngle;
        if (Unknown420 == 2) {
            flare = 0.20833896f;
            kickAngle = 0.2622103f;
        } else if (Unknown420 == 0) {
            flare = 0.3001892f;
            kickAngle = 0.34918553f;
        } else {
            flare = 0.4f;
            kickAngle = 0.5239824f;
        }
        angle += (flare * 0.5f * (1.0f - lean * lean) + 1.0f) * lean * kickAngle /
                 (Unknown208.X * 0.01f + 1.0f);
        if (Unknown150 * Unknown320 < 0.0f) {
            angle = -angle;
        }
        float turn = speed * 2.0029847e-05f * speed * time;
        float rate = 1.0f < turn ? 1.0f : turn;
        float across = EA::Math::fAbs(Unknown150 * Unknown2B0) / speed;
        float headSpeed = speed / 555.55554f;
        headSpeed = 1.0f < headSpeed ? 1.0f : headSpeed;
        float head = headSpeed * (0.5f - across) * 40.0f;
        head = head < 0.0f ? 0.0f : head;
        head += 0.01004205f;
        head = 1.0f < head ? 1.0f : head;
        if (!(angle > 0.0f ? lean < head : -lean < head)) {
            if (angle > 0.0f) {
                rate *= lean;
            } else {
                rate *= -lean;
            }
        } else {
            rate *= head;
        }
        rate = bracket(-0.10471976f, angle * rate, 0.10471976f);
        rotateOrientation(Unknown2A0, rate);
    }
    Unknown470.sphMask = kGroundSphereMask;
    int hit = checkTerrainCollision();
    Unknown470.sphMask = 0xFFFFFFFF;
    int onGround = updateGround();

    // Hard surfaces take some of the speed into the ground away, keeping the speed.
    if (Unknown290 != 3 && Unknown290 != 4) {
        float into = Unknown150 * Unknown2A0;
        float oldSpeed = ~Unknown150;
        Unknown150 -= scaled(Unknown2A0, into * 0.4f);
        float newSpeed = ~Unknown150;
        if (newSpeed != 0.0f) {
            Unknown150 *= oldSpeed / newSpeed;
        }
    }
    if (!hit && (!onGround || surface->Unknown18 < Unknown1BC)) {
        func_00128470();
        return;
    }
    bool safe = Unknown290 != 6 && Unknown290 != 0xA;
    if (!safe) {
        tAIUnknownWipeOut wipeOut;
        wipeOut.Unknown00 = Unknown140;
        wipeOut.Unknown10 = !Unknown150;
        wipeOut.Velocity = Unknown2A0;
        wipeOut.Unknown30 = Unknown2A0 * Unknown150;
        rumbleOnHit(Unknown140, Unknown150, Unknown2A0);
        flagEventWipeout(wipeOut);
        flagEventBoostPowerUp(Unknown5820.evWipeout(0));
        return;
    }

    // Close to the surface the board turns to lie along it.
    t4Vector target = !(Unknown2A0 + t4Vector(0.0f, 0.0f, Unknown2A0.Vector.Z * 0.5f, 0.0f));
    t4Vector axis = target % Unknown1A0;
    float tilt = ~axis;
    if (tilt > 1e-05f) {
        axis /= tilt;
        if (0.99999f < tilt) {
            tilt = 0.99999f;
        }
        float angle = -EA::Math::fASin(tilt) * 0.23333861f;
        rotateOrientation(axis, angle);
    }

    // The board chatters with speed, lean and braking.
    float shake = EA::Math::fAbs(lean) + EA::Math::fAbs(Unknown1FC.X) + 0.1f;
    float chatter = ~Unknown150 * 0.00036000003f;
    if (chatter > 1.0f) {
        chatter = 1.0f;
    }
    float amount = chatter * shake;
    Unknown08 += amount * 2.65f;
    if (Unknown08 >= 6.2831855f) {
        Unknown08 -= 6.2831855f;
    }
    Unknown1CC = amount * 7.5f * fCos(Unknown08);
    checkRailBoardCollisions();
    checkObjectCollisions();
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", loseFocus__13cGroundMotioni);
#ifdef SKIP_ASM
void cGroundMotion::loseFocus(int next)
{
    Unknown1CC = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", writeToReplayFrame__13cGroundMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGroundMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cGroundMotionState* state = this;
    state->StateSize = sizeof(cGroundMotionState);
    state->StateMarker = 0xDEADBF09;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cGroundMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", readFromReplayFrame__13cGroundMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cGroundMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cGroundMotionState*>(this)), sizeof(cGroundMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00109858", _GLOBAL_$I$D_0031D308);

INCLUDE_ASM("_Unknown/tu_00109858", func_0010AFB0);
