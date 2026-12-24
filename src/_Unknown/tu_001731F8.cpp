#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "camera/camera.h"
#include "ai/aiworld.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "path/pathsys.h"
#include "string.h"

extern int D_00337774;
extern cBxCamera D_003368B0;
// The jolt updateFade adds to the view (descriptive names in the comments).
extern int D_003365F4;   // the frames the short one has left
extern bool D_003365F8;   // whether the long one runs
extern float D_003365FC; // its time
extern float D_00336600;

int pushOffGround(t3Vector* position, const t3Vector* target, float size);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);

// The unit vector, or the vector itself when its length is 0 (SSX 3's t3Vector::operator!, t3vect's in the PSP build).
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Descriptive name: t3Vector's operator/, which retail has in line here (and copies of from other files, 0x173160).
static inline t3Vector divided(const t3Vector& v, float scale)
{
    float inverse = 1.0f / scale;
    return t3Vector(v.Vector.X * inverse, v.Vector.Y * inverse, v.Vector.Z * inverse);
}

// Every component times scale, a real function in retail.
t3Vector scaled(const t3Vector& v, float scale);

static inline t3Vector operator*(float scale, const t3Vector& v) { return scaled(v, scale); }

// Descriptive name. An inline function, as update reads the member again for its second comparison.
static inline eControlState riderUnknown428(const cBoarder* boarder) { return boarder->Unknown428; }

// Descriptive name: the point that is amount of the way from a to b. An inline function: with the sum written in place
// in moveView, GCC keeps its result in registers, where retail reads it back.
static inline t3Vector mixed(const t3Vector& a, const t3Vector& b, float amount)
{
    return scaled(a, 1.0f - amount) + scaled(b, amount);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", updatePosition__10tCamTarget);
#ifdef SKIP_ASM
// Takes the rider's position and speed; the target doesn't move by itself.
void tCamTarget::updatePosition()
{
    if (Boarder) {
        Position = getRow(Boarder->Unknown4AA0, 3);
        Speed = Boarder->Unknown1B0;
        Direction = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", update__10tCamTargeti);
#ifdef SKIP_ASM
// Follows the rider: his position and speed, and the direction he goes in, smoothed unless restart is set.
void tCamTarget::update(int restart)
{
    if (Boarder) {
        if ((Direction.x() == 0.0f && Direction.y() == 0.0f) || ~Direction < 0.5f) {
            restart = 1;
        }
        if (riderUnknown428(Boarder) != CS_GetupFromSit && Boarder->getUnknown424() == 5) {
            if (!restart) {
                Direction = (0.99f * static_cast<const t3Vector&>(!Direction)) * ~Boarder->Velocity +
                            asVector3(0.01f * Boarder->Velocity);
            } else {
                Direction = Boarder->Velocity;
            }
        } else if (riderUnknown428(Boarder) != CS_GetupFromSit && Boarder->getUnknown424() == 6) {
            if (!restart) {
                Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) * ~Boarder->Velocity +
                            asVector3(0.05f * Boarder->Velocity);
            } else {
                Direction = Boarder->Velocity;
            }
        } else {
            Speed = Boarder->Unknown1B0;
            if (restart) {
                if (~Boarder->Velocity < 10.0f) {
                    Direction = Boarder->Unknown180;
                } else {
                    Direction = Boarder->Velocity;
                }
            } else {
                if (~Boarder->Velocity < 10.0f) {
                    Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) +
                                asVector3(0.05f * Boarder->Unknown180);
                } else {
                    Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) +
                                asVector3(0.05f * !Boarder->Velocity);
                }
            }
        }
        Position = getRow(Boarder->Unknown4AA0, 3);
    }
    Direction = static_cast<const t3Vector&>(!Direction);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", __9cBxCamera);
#ifdef SKIP_ASM
cBxCamera::cBxCamera()
{
    D_003365F4 = 0;
    D_003365F8 = false;
    D_003365FC = 0.0f;
    D_00336600 = 0.0f;
    resetToDefault();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", setAtStart__9cBxCamera);
#ifdef SKIP_ASM
// Puts the view at the start of the course's first path.
void cBxCamera::setAtStart()
{
    Unknown42C.Unknown00 = t4Vector(gPaths.getMainPath()->Start, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173A60__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00173A60()
{
    if (D_00337774) {
        D_003368B0.restartView();
    } else {
        restartView();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", resetToDefault__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::resetToDefault()
{
    Unknown000 = 1;
    reset();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", reset__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::reset()
{
    applyView();
    Unknown020 = 0.0f;
    Unknown004 = 1;
    Unknown008 = 1;
    PreviousMode = 4;
    Unknown00C = 0;
    UnknownEA8 = 0;
    UnknownEB0 = false;
    Unknown018 = 0;
    Unknown01C = 0;
    Unknown034 = 0;
    Unknown038 = false;
    Unknown03C = 0;
    Unknown1E4 = 0;
    Unknown210 = 0;
    Unknown420 = false;
    Unknown044 = false;
    UnknownEB4 = 0;
    Unknown048 = 0;
    UnknownEAC = false;
    Unknown42C.Unknown00.Vector.X = 0.0f;
    Unknown42C.Unknown00.Vector.Y = 0.0f;
    Unknown42C.Unknown00.Vector.Z = 0.0f;
    Unknown42C.Unknown0C = 0.0f;
    Unknown42C.Unknown14 = 0.0f;
    Unknown42C.Unknown10 = 0.0f;
    Unknown42C.Unknown18 = 1.5f;
    Unknown42C.Unknown4C = 0.0f;
    Unknown42C.Unknown50 = 0.0f;
    Unknown484 = Unknown42C;
    Unknown4DC = Unknown42C.Unknown00;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", getSharedShot__9cBxCamera);
#ifdef SKIP_ASM
// 71.7%, see doc/problematic_functions.md
const tCamShot* cBxCamera::getSharedShot()
{
    if (D_00337774 && this != &D_003368B0) {
        return D_003368B0.getSharedShot();
    }
    return &Unknown42C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", getShot__9cBxCamera);
#ifdef SKIP_ASM
const tCamShot* cBxCamera::getShot() { return &Unknown42C; }
#endif

#ifdef SKIP_ASM
// Descriptive name: the target of a rider's character, from 14 on, is that rider. Inlined in retail: with the loop written
// in place in setRider and a break, the function falls to 67.8%.
inline void cBxCamera::setCharacterTarget(int index)
{
    for (int i = 14; i < 26; i++) {
        if (cAppMan::TheAppMan->Unknown730->getRider(index)->Unknown464->Unknown38 == i - 14) {
            Unknown4E8[i].Boarder = cAppMan::TheAppMan->Unknown730->getRider(index);
            return;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", setRider__9cBxCameraP8cBoarder);
#ifdef SKIP_ASM
// Sets the targets up for a rider: himself first, the others after him, then the ones before and after him in the
// list of riders, and at 14 the place of each rider's character.
void cBxCamera::setRider(cBoarder* rider)
{
    if (this != &D_003368B0) {
        D_003368B0.setRider(rider);
    }
    Unknown4E8[0].Boarder = rider;
    for (int j = 14; j < 26; j++) {
        Unknown4E8[j].Boarder = 0;
    }
    Unknown4E8[11].Boarder = 0;
    Unknown4E8[12].Boarder = 0;
    int next = 1;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (cAppMan::TheAppMan->Unknown730->getRider(i) != Unknown4E8[0].Boarder) {
            Unknown4E8[next++].Boarder = cAppMan::TheAppMan->Unknown730->getRider(i);
        } else {
            if (i > 0) {
                Unknown4E8[11].Boarder = cAppMan::TheAppMan->Unknown730->getRider(i - 1);
            }
            if (i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders() - 1) {
                Unknown4E8[12].Boarder = cAppMan::TheAppMan->Unknown730->getRider(i + 1);
            }
        }
        setCharacterTarget(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", getViewNumber__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::getViewNumber()
{
    int value = 1;
    switch (Mode) {
    case 2:
        value = 0;
        break;
    case 4:
        value = 1;
        break;
    case 5:
        value = 2;
        break;
    case 6:
        value = 3;
        break;
    }
    return value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", changeView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::changeView(int back)
{
    if (back) {
        Unknown000--;
        if (Unknown000 < 0) {
            Unknown000 = 3;
        }
    } else {
        Unknown000++;
        if (Unknown000 >= 4) {
            Unknown000 = 0;
        }
    }
    applyView();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", setView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setView(int value)
{
    Unknown000 = value;
    applyView();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", applyView__9cBxCamera);
#ifdef SKIP_ASM
// Goes to the mode the player chose.
void cBxCamera::applyView()
{
    switch (Unknown000) {
    case 0:
        Mode = 2;
        stopScript(1);
        break;
    case 1:
        Mode = 4;
        stopScript(1);
        break;
    case 2:
        Mode = 5;
        stopScript(1);
        break;
    case 3:
        Mode = 6;
        stopScript(1);
        break;
    default:
        Mode = 4;
        stopScript(1);
        break;
    }
    Unknown004 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", getTargetRider__9cBxCamerai);
#ifdef SKIP_ASM
// The index of a target's rider.
int cBxCamera::getTargetRider(int target)
{
    const tCamTarget& entry = Unknown4E8[target]; // looked up once, before the search: the match needs it
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (entry.Boarder == cAppMan::TheAppMan->Unknown730->getRider(i)) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", getRider__9cBxCamera);
#ifdef SKIP_ASM
cBoarder* cBxCamera::getRider() { return Unknown4E8[0].Boarder; }
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", updateTargets__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateTargets()
{
    int i;
    for (i = 0; i < 26; i++) {
        Unknown828[i] = Unknown4E8[i];
    }
    UnknownEA8 = 1;
    for (i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        Unknown4E8[i].update(Unknown004);
    }
    if (Unknown4E8[0].Boarder) {
        Unknown4E8[8].Boarder = Unknown4E8[0].Boarder;
        Unknown4E8[8].Position = Unknown4E8[0].Boarder->AirPredictor.getUnknown10();
    }
    for (i = 0; i < 16; i++) {
        Unknown4E8[10 + i].updatePosition();
    }
    if (Unknown00C < 3) {
        for (i = 0; i < 26; i++) {
            UnknownB68[i] = Unknown4E8[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", angleDifference__Fff);
#ifdef SKIP_ASM
// The difference of two angles, in [-pi, pi).
// Descriptive name: the difference of two angles, within half a turn.
float angleDifference(float angle, float centre) { return minradian(angle - centre); }
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", moveView__9cBxCamera);
#ifdef SKIP_ASM
// Moves the view (Unknown42C) towards where the camera wants it (Unknown484), or puts it there.
void cBxCamera::moveView()
{
    Unknown01C = 1;
    t3Vector target = Unknown484.Unknown00;
    if (Unknown00C < 3) {
        Unknown42C.Unknown34 = CAMSHOTVALUE_0;
    }
    if (!Unknown004 && !Unknown484.Unknown54) {
        if (!Unknown018 || (Unknown484.Unknown38 && Unknown484.Unknown3C > 0)) {
            Unknown4DC = mixed(Unknown4DC, Unknown484.Unknown00, 0.2f);
            target = Unknown4DC;
        } else {
            Unknown4DC = Unknown484.Unknown00;
        }
        // How long the position takes, as `frames` is for the angles. A local because retail divides 1.0 by it at run time
        // (div.s at 0x001743E4); the compiler folds a literal.
        float positionFrames = 1.0f;
        float frames = Unknown484.Unknown48;
        if (frames < 50.0f && Unknown020 > 0.0f) {
            frames = Unknown020 * 20.0f + 10.0f;
        }
        if (Unknown00C < 3) {
            Unknown42C.Unknown00 += divided(target - Unknown42C.Unknown00, positionFrames);
        }
        if (Unknown484.Unknown30) {
            if (Unknown020 > 0.0f) {
                pushOffGround(&Unknown42C.Unknown00, &Unknown484.Unknown24, 50.0f);
            }
            if (angleDifference(Unknown484.Unknown0C, Unknown484.Unknown4C) < 0.0f) {
                Unknown484.Unknown0C = angleDifference(Unknown484.Unknown0C + 3.1415927f, 0.0f);
                Unknown484.Unknown10 = angleDifference(3.1415927f, Unknown484.Unknown10);
            }
        }
        if (Unknown00C == 3) {
            Unknown484 = Unknown42C;
        }
        Unknown42C.Unknown0C += angleDifference(Unknown484.Unknown0C, Unknown42C.Unknown0C) / frames;
        Unknown42C.Unknown10 += angleDifference(Unknown484.Unknown10, Unknown42C.Unknown10) / frames;
        Unknown42C.Unknown14 += angleDifference(Unknown484.Unknown14, Unknown42C.Unknown14) / 25.0f;
        Unknown42C.Unknown18 += (Unknown484.Unknown18 - Unknown42C.Unknown18) / frames;
    } else {
        Unknown484.Unknown54 = CAMSHOTVALUE_0;
        if (Unknown484.Unknown30) {
            if (angleDifference(Unknown484.Unknown0C, Unknown484.Unknown4C) < 0.0f) {
                Unknown484.Unknown0C = angleDifference(Unknown484.Unknown0C + 3.1415927f, 0.0f);
                Unknown484.Unknown10 = angleDifference(3.1415927f, Unknown484.Unknown10);
            }
        }
        if (Unknown00C == 3) {
            Unknown484 = Unknown42C;
        }
        Unknown42C = Unknown484;
        Unknown4DC = Unknown484.Unknown00;
        if (Unknown484.Unknown30 && Unknown020 > 0.0f) {
            pushOffGround(&Unknown42C.Unknown00, &Unknown484.Unknown24, 50.0f);
        }
        Unknown010 = 500.0f;
    }
    if (!Unknown008) {
        Unknown004 = 0;
    }
    Unknown008 = 0;
    Unknown018 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", updateCamera__9cBxCameraPCc);
#ifdef SKIP_ASM
// Works out where a camera wants the view and moves the view.
void cBxCamera::updateCamera(const char* name)
{
    CamCamera camera(name);
    if (!Unknown004) {
        if (Unknown01C) {
            return;
        }
        tCamShot before = Unknown484;
        UnknownEB4 = camera.getPosition()->placeShot(&Unknown484, UnknownB68, Unknown004, 0);
        Unknown484.Unknown00 = before.Unknown00 + (Unknown484.Unknown00 - before.Unknown00) * (1.0f - Unknown020);
    } else {
        camera.getPosition()->placeShot(&Unknown484, UnknownB68, Unknown004, 0);
    }
    switch (Mode) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        // Retail reads Unknown210 here and does the same either way.
        if (Unknown210) {
            camera.getLook()->aimShot(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1,
                                                  0.0f);
        } else {
            camera.getLook()->aimShot(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1,
                                                  0.0f);
        }
        break;
    default:
        camera.getLook()->aimShot(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
        break;
    }
    moveView();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", updateFade__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateFade()
{
    if (D_003365F8) {
        Unknown42C.Unknown20 = hermite(0.7f, 0.0f, 1.6f, 0.0f, D_003365FC / 0.6f);
        if (Unknown42C.Unknown20 > 0.99f) {
            Unknown42C.Unknown20 = 0.99f;
        }
        D_003365FC += 1.0f / 60.0f;
        if (D_003365FC >= 0.6f) {
            D_003365F8 = false;
        }
    } else {
        Unknown42C.Unknown20 = 0.0f;
    }
    if (D_003365F4 > 0) {
        D_003365F4--;
        Unknown42C.Unknown20 = 1.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", startFade__Fv);
#ifdef SKIP_ASM
void startFade()
{
    D_003365FC = 0.0f;
    D_003365F8 = true;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", startBlack__Fv);
#ifdef SKIP_ASM
void startBlack() { D_003365F4 = 10; }
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174C58__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00174C58(CamCamera& camera)
{
    Unknown42C.Unknown1C = camera.Data->Unknown168;
    updateFade();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", useCameraIfFree__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::useCameraIfFree(const char* name)
{
    if (!Unknown034 && !Unknown1E4) {
        useCamera(name);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", useCamera__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::useCamera(const char* name)
{
    libc__strcpy_newlib_(Name, name);
    CamCamera camera(name);
    if (camera.Data->Unknown170) {
        Unknown00C++;
        if (Unknown00C > 3) {
            Unknown00C = 3;
        }
    } else {
        Unknown00C = 0;
    }
    updateCamera(name);
    func_00174C58(camera);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", blendCameras__9cBxCameraPCcT1f);
#ifdef SKIP_ASM
// Moves the view from one camera to another; amount goes from 0 to 1. Returns whether it is there.
int cBxCamera::blendCameras(const char* from, const char* to, float amount)
{
    static tCamShot first = Unknown484;
    static tCamShot second = Unknown484;
    int restart = 0;
    if (amount <= 0.0f) {
        first = Unknown484;
        second = Unknown484;
        restart = 1;
    }
    float time = 0.0f;
    CamCamera firstCamera(from);
    firstCamera.getPosition()->placeShot(&first, UnknownB68, Unknown004, &time);
    firstCamera.getLook()->aimShot(&first, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, time);
    CamCamera secondCamera(to);
    secondCamera.getPosition()->placeShot(&second, UnknownB68, restart, &time);
    secondCamera.getLook()->aimShot(&second, UnknownB68, restart, &Unknown010, UnknownEAC, 0, time);
    if (amount >= 1.0f) {
        Unknown484 = second;
        Unknown484.Unknown30 = CAMSHOTVALUE_0;
        moveView();
        func_00174C58(secondCamera);
        Unknown018 = 1;
        return 1;
    }
    Unknown484.Unknown00 = (second.Unknown00 - first.Unknown00) * amount + first.Unknown00;
    Unknown484.Unknown0C = first.Unknown0C + angleDifference(second.Unknown0C, first.Unknown0C) * amount;
    Unknown484.Unknown10 = first.Unknown10 + angleDifference(second.Unknown10, first.Unknown10) * amount;
    Unknown484.Unknown14 = first.Unknown14 + angleDifference(second.Unknown14, first.Unknown14) * amount;
    Unknown484.Unknown18 = first.Unknown18 + (second.Unknown18 - first.Unknown18) * amount;
    Unknown484.Unknown30 = CAMSHOTVALUE_0;
    moveView();
    func_00174C58(firstCamera);
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "camera/camera.h"

extern cBxCamera D_00335730;
cBxCamera* D_003365F0 = &D_00335730;
int D_003365F4 = 0;
bool D_003365F8 = false;
float D_003365FC = 0.0f;
float D_00336600 = 0.0f;
