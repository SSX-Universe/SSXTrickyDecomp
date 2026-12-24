#include "common.h"
#include "bx/core/hashname.h"

#ifdef SKIP_ASM
// Retail's order: the type names at the end of .rodata and the inline functions at the end of .text stand in the reverse of it.
#include "math/matrix.h"
#include "camera/camera.h"
#include "util/courseresolve.h"
#include "util/menu.h"
#include "ai/boarder.h"
#include "sound/soundsys.h"
#include "ai/boarderhandler.h"
#include "camera/bxcamera.h"
#include "bx/appman.h"
#include "camera/camdirector.h"
#include "camera/camregion.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "main/memcard.h"
#include "main/gamedata.h"
#include "gamedelete.h"
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "bx/bxutil.h"
#include "camera/camcontrol.h"
#include "camera/camfile.h"
#include "object/scriptnode.h"
#include "math/eamath.h"
#include "replay/replay.h"
#include "stdio.h"
#include "string.h"
#include "path/pathsys.h"

#include "ui/overlaycolours.h"

extern int gReplayCameraOn;
// Descriptive name: For each rider, the suffix of its own animations' names, or none.
extern const char* kRiderAnimSuffix[]; // for each rider number, the suffix of the names of its own animations, or none
// The jolt updateFade adds to the view (descriptive names in the comments).
// Descriptive name: how many frames the view stays black.
extern int gBlackFrames;
// Descriptive name: whether the view's fade runs.
extern bool gFadeRunning;
// Descriptive name: how long the view's fade has run.
extern float gFadeTime;
extern float D_00336600;

void PlayNarratorLines(cBXAudio* audio, int id);
int PopPlayedNarratorLines(cBXAudio* audio);
void SayRelations(cBXAudio* audio, cBoarder* rider, int kind);
int IsNarratorPlaying(cBXAudio* audio);

float angleDifference(float angle, float centre);
float hermite(float from, float to, float fromSlope, float toSlope, float amount);
// Descriptive name: finds the riders in the first two places, and those before and after the first in the list.
void findLeaders(int* first, int* second, int* before, int* after);

extern cBxCamera gReplayCamera;

int pushOffGround(t3Vector* position, const t3Vector* target, float size);

// Descriptive name: t3Vector's operator/, which retail has in line here (and copies of from other files, 0x173160).
static inline t3Vector divided(const t3Vector& v, float scale)
{
    float inverse = 1.0f / scale;
    return t3Vector(v.Vector.X * inverse, v.Vector.Y * inverse, v.Vector.Z * inverse);
}

// Descriptive name. An inline function, as update reads the member again for its second comparison.
static inline eControlState riderUnknown428(const cBoarder* boarder) { return boarder->ControlState; }

// Descriptive name: the point that is amount of the way from a to b. An inline function: with the sum written in place
// in moveView, GCC keeps its result in registers, where retail reads it back.
static inline t3Vector mixed(const t3Vector& a, const t3Vector& b, float amount)
{
    return (1.0f - amount) * a + amount * b;
}

static tRGB CameraMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names
static tRGB CameraPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB CameraBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB CameraNavy = tRGB(0.0f, 0.0f, 0.5f);
// Descriptive name: the camera whose place the "manual target" mode takes.
cBxCamera gManualCamera;
#endif

INCLUDE_ASM("camera/bxcamera", updatePosition__10tCamTarget);
#ifdef SKIP_ASM
// Takes the rider's position and speed; the target doesn't move by itself.
void tCamTarget::updatePosition()
{
    if (Boarder) {
        Position = getRow(Boarder->RiderMatrix, 3);
        Speed = Boarder->Heading;
        Direction = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", update__10tCamTargeti);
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
            Speed = Boarder->Heading;
            if (restart) {
                if (~Boarder->Velocity < 10.0f) {
                    Direction = Boarder->Forward;
                } else {
                    Direction = Boarder->Velocity;
                }
            } else {
                if (~Boarder->Velocity < 10.0f) {
                    Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) +
                                asVector3(0.05f * Boarder->Forward);
                } else {
                    Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) +
                                asVector3(0.05f * !Boarder->Velocity);
                }
            }
        }
        Position = getRow(Boarder->RiderMatrix, 3);
    }
    Direction = static_cast<const t3Vector&>(!Direction);
}
#endif

INCLUDE_ASM("camera/bxcamera", __9cBxCamera);
#ifdef SKIP_ASM
cBxCamera::cBxCamera()
{
    gBlackFrames = 0;
    gFadeRunning = false;
    gFadeTime = 0.0f;
    D_00336600 = 0.0f;
    resetToDefault();
}
#endif

INCLUDE_ASM("camera/bxcamera", setAtStart__9cBxCamera);
#ifdef SKIP_ASM
// Puts the view at the start of the course's first path.
void cBxCamera::setAtStart()
{
    Shot.Position = t4Vector(gPaths.getMainPath()->Start, 1.0f);
}
#endif

INCLUDE_ASM("camera/bxcamera", restartActiveView__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::restartActiveView()
{
    if (gReplayCameraOn) {
        gReplayCamera.restartView();
    } else {
        restartView();
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", resetToDefault__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::resetToDefault()
{
    Unknown000 = 1;
    reset();
}
#endif

INCLUDE_ASM("camera/bxcamera", reset__9cBxCamera);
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
    Shot.Position.Vector.X = 0.0f;
    Shot.Position.Vector.Y = 0.0f;
    Shot.Position.Vector.Z = 0.0f;
    Shot.Yaw = 0.0f;
    Shot.Roll = 0.0f;
    Shot.Pitch = 0.0f;
    Shot.Unknown18 = 1.5f;
    Shot.Unknown4C = 0.0f;
    Shot.Unknown50 = 0.0f;
    WantedShot = Shot;
    Unknown4DC = Shot.Position;
}
#endif

INCLUDE_ASM("camera/bxcamera", getSharedShot__9cBxCamera);
#ifdef SKIP_ASM
const tCamShot* cBxCamera::getSharedShot()
{
    cBxCamera* replay = &gReplayCamera;
    if (gReplayCameraOn && this != replay) {
        return replay->getSharedShot();
    }
    return &Shot;
}
#endif

INCLUDE_ASM("camera/bxcamera", getShot__9cBxCamera);
#ifdef SKIP_ASM
const tCamShot* cBxCamera::getShot() { return &Shot; }
#endif

#ifdef SKIP_ASM
// Descriptive name: the target of a rider's character, from 14 on, is that rider. Inlined in retail: with the loop written
// in place in setRider and a break, the function falls to 67.8%.
static inline void setCharacterTarget(cBxCamera* camera, int index)
{
    for (int i = 14; i < 26; i++) {
        if (cAppMan::TheAppMan->Game->getRider(index)->Entry->Rider == i - 14) {
            camera->Targets[i].Boarder = cAppMan::TheAppMan->Game->getRider(index);
            return;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", setRider__9cBxCameraP8cBoarder);
#ifdef SKIP_ASM
// Sets the targets up for a rider: himself first, the others after him, then the ones before and after him in the
// list of riders, and at 14 the place of each rider's character.
void cBxCamera::setRider(cBoarder* rider)
{
    if (this != &gReplayCamera) {
        gReplayCamera.setRider(rider);
    }
    Targets[0].Boarder = rider;
    for (int j = 14; j < 26; j++) {
        Targets[j].Boarder = 0;
    }
    Targets[11].Boarder = 0;
    Targets[12].Boarder = 0;
    int next = 1;
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (cAppMan::TheAppMan->Game->getRider(i) != Targets[0].Boarder) {
            Targets[next++].Boarder = cAppMan::TheAppMan->Game->getRider(i);
        } else {
            if (i > 0) {
                Targets[11].Boarder = cAppMan::TheAppMan->Game->getRider(i - 1);
            }
            if (i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated - 1) {
                Targets[12].Boarder = cAppMan::TheAppMan->Game->getRider(i + 1);
            }
        }
        setCharacterTarget(this, i);
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", getViewNumber__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::getViewNumber()
{
    int value = kCameraView_ChaseNear;
    switch (Mode) {
    case kCameraMode_Board:
        value = kCameraView_Board;
        break;
    case kCameraMode_ChaseNear:
        value = kCameraView_ChaseNear;
        break;
    case kCameraMode_ChaseFar:
        value = kCameraView_ChaseFar;
        break;
    case kCameraMode_ChaseOverHead:
        value = kCameraView_ChaseOverHead;
        break;
    }
    return value;
}
#endif

INCLUDE_ASM("camera/bxcamera", changeView__9cBxCamerai);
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

INCLUDE_ASM("camera/bxcamera", setView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setView(int value)
{
    Unknown000 = value;
    applyView();
}
#endif

INCLUDE_ASM("camera/bxcamera", applyView__9cBxCamera);
#ifdef SKIP_ASM
// Goes to the mode the player chose.
void cBxCamera::applyView()
{
    switch (Unknown000) {
    case kCameraView_Board:
        Mode = kCameraMode_Board;
        stopScript(1);
        break;
    case kCameraView_ChaseNear:
        Mode = kCameraMode_ChaseNear;
        stopScript(1);
        break;
    case kCameraView_ChaseFar:
        Mode = kCameraMode_ChaseFar;
        stopScript(1);
        break;
    case kCameraView_ChaseOverHead:
        Mode = kCameraMode_ChaseOverHead;
        stopScript(1);
        break;
    default:
        Mode = kCameraMode_ChaseNear;
        stopScript(1);
        break;
    }
    Unknown004 = 1;
}
#endif

INCLUDE_ASM("camera/bxcamera", getTargetRider__9cBxCamerai);
#ifdef SKIP_ASM
// The index of a target's rider.
int cBxCamera::getTargetRider(int target)
{
    const tCamTarget& entry = Targets[target]; // looked up once, before the search: the match needs it
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (entry.Boarder == cAppMan::TheAppMan->Game->getRider(i)) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", getRider__9cBxCamera);
#ifdef SKIP_ASM
cBoarder* cBxCamera::getRider() { return Targets[0].Boarder; }
#endif

INCLUDE_ASM("camera/bxcamera", updateTargets__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateTargets()
{
    int i;
    for (i = 0; i < 26; i++) {
        Unknown828[i] = Targets[i];
    }
    UnknownEA8 = 1;
    for (i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        Targets[i].update(Unknown004);
    }
    if (Targets[0].Boarder) {
        Targets[8].Boarder = Targets[0].Boarder;
        Targets[8].Position = Targets[0].Boarder->AirPredictor.getUnknown10();
    }
    for (i = 0; i < 16; i++) {
        Targets[10 + i].updatePosition();
    }
    if (Unknown00C < 3) {
        for (i = 0; i < 26; i++) {
            UnknownB68[i] = Targets[i];
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", angleDifference__Fff);
#ifdef SKIP_ASM
// The difference of two angles, in [-pi, pi).
// Descriptive name: the difference of two angles, within half a turn.
float angleDifference(float angle, float centre) { return minradian(angle - centre); }
#endif

INCLUDE_ASM("camera/bxcamera", moveView__9cBxCamera);
#ifdef SKIP_ASM
// Moves the view (Shot) towards where the camera wants it (WantedShot), or puts it there.
void cBxCamera::moveView()
{
    Unknown01C = 1;
    t3Vector target = WantedShot.Position;
    if (Unknown00C < 3) {
        Shot.Unknown34 = CAMSHOTVALUE_0;
    }
    if (!Unknown004 && !WantedShot.Unknown54) {
        if (!Unknown018 || (WantedShot.Unknown38 && WantedShot.Unknown3C > 0)) {
            Unknown4DC = mixed(Unknown4DC, WantedShot.Position, 0.2f);
            target = Unknown4DC;
        } else {
            Unknown4DC = WantedShot.Position;
        }
        // How long the position takes, as `frames` is for the angles. A local because retail divides 1.0 by it at run time
        // (div.s at 0x001743E4); the compiler folds a literal.
        float positionFrames = 1.0f;
        float frames = WantedShot.Unknown48;
        if (frames < 50.0f && Unknown020 > 0.0f) {
            frames = Unknown020 * 20.0f + 10.0f;
        }
        if (Unknown00C < 3) {
            Shot.Position += divided(target - Shot.Position, positionFrames);
        }
        if (WantedShot.Unknown30) {
            if (Unknown020 > 0.0f) {
                pushOffGround(&Shot.Position, &WantedShot.Unknown24, 50.0f);
            }
            if (angleDifference(WantedShot.Yaw, WantedShot.Unknown4C) < 0.0f) {
                WantedShot.Yaw = angleDifference(WantedShot.Yaw + 3.1415927f, 0.0f);
                WantedShot.Pitch = angleDifference(3.1415927f, WantedShot.Pitch);
            }
        }
        if (Unknown00C == 3) {
            WantedShot = Shot;
        }
        Shot.Yaw += angleDifference(WantedShot.Yaw, Shot.Yaw) / frames;
        Shot.Pitch += angleDifference(WantedShot.Pitch, Shot.Pitch) / frames;
        Shot.Roll += angleDifference(WantedShot.Roll, Shot.Roll) / 25.0f;
        Shot.Unknown18 += (WantedShot.Unknown18 - Shot.Unknown18) / frames;
    } else {
        WantedShot.Unknown54 = CAMSHOTVALUE_0;
        if (WantedShot.Unknown30) {
            if (angleDifference(WantedShot.Yaw, WantedShot.Unknown4C) < 0.0f) {
                WantedShot.Yaw = angleDifference(WantedShot.Yaw + 3.1415927f, 0.0f);
                WantedShot.Pitch = angleDifference(3.1415927f, WantedShot.Pitch);
            }
        }
        if (Unknown00C == 3) {
            WantedShot = Shot;
        }
        Shot = WantedShot;
        Unknown4DC = WantedShot.Position;
        if (WantedShot.Unknown30 && Unknown020 > 0.0f) {
            pushOffGround(&Shot.Position, &WantedShot.Unknown24, 50.0f);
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

INCLUDE_ASM("camera/bxcamera", updateCamera__9cBxCameraPCc);
#ifdef SKIP_ASM
// Works out where a camera wants the view and moves the view.
void cBxCamera::updateCamera(const char* name)
{
    CamCamera camera(name);
    if (!Unknown004) {
        if (Unknown01C) {
            return;
        }
        tCamShot before = WantedShot;
        UnknownEB4 = camera.getPosition()->placeShot(&WantedShot, UnknownB68, Unknown004, 0);
        WantedShot.Position = before.Position + (WantedShot.Position - before.Position) * (1.0f - Unknown020);
    } else {
        camera.getPosition()->placeShot(&WantedShot, UnknownB68, Unknown004, 0);
    }
    switch (Mode) {
    case kCameraMode_Board:
    case kCameraMode_ChaseEyes:
    case kCameraMode_ChaseNear:
    case kCameraMode_ChaseFar:
    case kCameraMode_ChaseOverHead:
        // Retail reads Unknown210 here and does the same either way.
        if (Unknown210) {
            camera.getLook()->aimShot(&WantedShot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1,
                                                  0.0f);
        } else {
            camera.getLook()->aimShot(&WantedShot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1,
                                                  0.0f);
        }
        break;
    default:
        camera.getLook()->aimShot(&WantedShot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
        break;
    }
    moveView();
}
#endif

INCLUDE_ASM("camera/bxcamera", updateFade__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateFade()
{
    if (gFadeRunning) {
        Shot.Brightness = hermite(0.7f, 0.0f, 1.6f, 0.0f, gFadeTime / 0.6f);
        if (Shot.Brightness > 0.99f) {
            Shot.Brightness = 0.99f;
        }
        gFadeTime += 1.0f / 60.0f;
        if (gFadeTime >= 0.6f) {
            gFadeRunning = false;
        }
    } else {
        Shot.Brightness = 0.0f;
    }
    if (gBlackFrames > 0) {
        gBlackFrames--;
        Shot.Brightness = 1.0f;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startFade__Fv);
#ifdef SKIP_ASM
void startFade()
{
    gFadeTime = 0.0f;
    gFadeRunning = true;
}
#endif

INCLUDE_ASM("camera/bxcamera", startBlack__Fv);
#ifdef SKIP_ASM
void startBlack() { gBlackFrames = 10; }
#endif

INCLUDE_ASM("camera/bxcamera", finishShot__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
void cBxCamera::finishShot(CamCamera& camera)
{
    Shot.NearPlane = camera.Data->Unknown168;
    updateFade();
}
#endif

INCLUDE_ASM("camera/bxcamera", useCameraIfFree__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::useCameraIfFree(const char* name)
{
    if (!Unknown034 && !Unknown1E4) {
        useCamera(name);
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", useCamera__9cBxCameraPCc);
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
    finishShot(camera);
}
#endif

// In retail's .data these come before the guards of blendCameras' statics.
#include "camera/bxcamera.h"

extern cBxCamera gManualCamera;
// Descriptive name: points at gManualCamera.
cBxCamera* gpManualCamera = &gManualCamera;
int gBlackFrames = 0;
bool gFadeRunning = false;
float gFadeTime = 0.0f;
float D_00336600 = 0.0f;
extern const char D_00382DE0[]; // empty
tCamModeName kCameraModeNames[8] = {
    { kCameraMode_Reverse, "chase reverse" },
    { kCameraMode_Board, "chase board" },
    { kCameraMode_ChaseEyes, "chase eyes" },
    { kCameraMode_ChaseNear, "chase near" },
    { kCameraMode_ChaseFar, "chase far" },
    { kCameraMode_ChaseOverHead, "chase over" },
    { kCameraMode_Manual, "replay start" },
    { kCameraMode_End, D_00382DE0 },
};

INCLUDE_ASM("camera/bxcamera", blendCameras__9cBxCameraPCcT1f);
#ifdef SKIP_ASM
// Moves the view from one camera to another; amount goes from 0 to 1. Returns whether it is there.
int cBxCamera::blendCameras(const char* from, const char* to, float amount)
{
    static tCamShot first = WantedShot;
    static tCamShot second = WantedShot;
    int restart = 0;
    if (amount <= 0.0f) {
        first = WantedShot;
        second = WantedShot;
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
        WantedShot = second;
        WantedShot.Unknown30 = CAMSHOTVALUE_0;
        moveView();
        finishShot(secondCamera);
        Unknown018 = 1;
        return 1;
    }
    WantedShot.Position = (second.Position - first.Position) * amount + first.Position;
    WantedShot.Yaw = first.Yaw + angleDifference(second.Yaw, first.Yaw) * amount;
    WantedShot.Pitch = first.Pitch + angleDifference(second.Pitch, first.Pitch) * amount;
    WantedShot.Roll = first.Roll + angleDifference(second.Roll, first.Roll) * amount;
    WantedShot.Unknown18 = first.Unknown18 + (second.Unknown18 - first.Unknown18) * amount;
    WantedShot.Unknown30 = CAMSHOTVALUE_0;
    moveView();
    finishShot(firstCamera);
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", blendValues__9cBxCameraPCcT1if);
#ifdef SKIP_ASM
int cBxCamera::blendValues(const char* from, const char* to, int arg, float amount)
{
    CamCamera first(from);
    CamCamera second(to);
    CamCamera blend("replay cam");
    tCamData* firstData = first.getPosition();
    tCamData* secondData = second.getPosition();
    tCamData* data = blend.getPosition();
    tCamLook* look = blend.getLook();

    *data->Values = *firstData->Values;
    *look->Values = *first.getLook()->Values;

    float turn = angleDifference(secondData->Values->Yaw, firstData->Values->Yaw);
    if (arg) {
        if (turn < 0.0f) {
            turn += 6.2831855f;
        } else {
            turn += -6.2831855f;
        }
    }
    turn = firstData->Values->Yaw + turn * amount;
    data->Values->Yaw = turn;
    float angle = firstData->Values->Pitch;
    data->Values->Pitch = angle + angleDifference(secondData->Values->Pitch, angle) * amount;
    data->Values->Distance =
        firstData->Values->Distance +
        (secondData->Values->Distance - firstData->Values->Distance) * amount;

    tCamShot shot;
    data->placeShot(&WantedShot, UnknownB68, Unknown004, 0);
    look->aimShot(&WantedShot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
    shot = WantedShot;
    second.getLook()->aimShot(&shot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
    WantedShot.Yaw += angleDifference(shot.Yaw, WantedShot.Yaw) * amount;
    WantedShot.Pitch += angleDifference(shot.Pitch, WantedShot.Pitch) * amount;
    WantedShot.Roll += angleDifference(shot.Roll, WantedShot.Roll) * amount;
    WantedShot.Unknown18 += (shot.Unknown18 - WantedShot.Unknown18) * amount;
    moveView();
    finishShot(first);
    if (amount >= 1.0f) {
        Unknown018 = 1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", blendTimed__9cBxCameraPCcT1fffiii);
#ifdef SKIP_ASM
int cBxCamera::blendTimed(const char* from, const char* to, float start, float time, float end, int type,
                             int flag, int arg)
{
    if (time < start) {
        time = start;
    } else if (end < time) {
        time = end;
    }
    float amount = (time - start) / (end - start);
    if (0.0f < amount && amount < 1.0f) {
        switch (type) {
        case kCamEase_None:
            break;
        case kCamEase_In:
            amount = hermite(0.0f, 1.0f, 0.0f, 1.0f, amount);
            break;
        case kCamEase_InOut:
            amount = hermite(0.0f, 1.0f, 0.0f, 0.0f, amount);
            break;
        case kCamEase_Out:
            amount = hermite(0.0f, 1.0f, 1.0f, 0.0f, amount);
            break;
        }
    }
    if (1.0f < amount) {
        amount = 1.0f;
    }
    int result;
    if (flag) {
        result = blendValues(from, to, arg, amount);
    } else {
        result = blendCameras(from, to, amount);
    }
    if (amount >= 1.0f) {
        libc__strcpy_newlib_(Name, to);
    }
    return result;
}
#endif

INCLUDE_ASM("camera/bxcamera", startPath__9cBxCameraPCcfi);
#ifdef SKIP_ASM
void cBxCamera::startPath(const char* name, float value, int arg)
{
    Unknown1E4 = 1;
    CamPath path(name);
    Unknown1E8 = path;
    CamPath& current = Unknown1E8;
    current.start(Targets);
    current.Speed = value;
    current.EaseMode = arg;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopPath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::stopPath()
{
    if (Unknown1E4 == 1) {
        restartView();
    }
    Unknown1E4 = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", updatePath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updatePath()
{
    if (Unknown1E4 == 1) {
        bool ended = false;
        Unknown004 = 1;
        WantedShot = Unknown1E8.update(Targets, &ended);
        moveView();
        updateFade();
        if (ended) {
            stopPath();
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startScript__9cBxCameraPCci);
#ifdef SKIP_ASM
void cBxCamera::startScript(const char* name, int arg)
{
    if (arg) {
        stopPath();
        stopScene();
        Unknown00C = 0;
        Unknown020 = 0.0f;
        Unknown038 = false;
        Unknown420 = false;
        Unknown044 = false;
        Unknown034 = 1;
        setScript(name);
        Unknown048 = 0;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", isScriptPlaying__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::isScriptPlaying()
{
    if (Unknown034 == 1 && Unknown03C == 1 && Unknown040 == 1) {
        return 0;
    }
    return Unknown034;
}
#endif

INCLUDE_ASM("camera/bxcamera", setScript__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::setScript(const char* name)
{
    Unknown04C.Time = 0.0f;
    libc__strcpy_newlib_(Unknown04C.Name, name);
    Unknown04C.Index = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScript__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::stopScript(int arg)
{
    if (Unknown034 == 1) {
        if (arg) {
            gpBXAudio->StopNarrator();
        }
        if (libc__strcmp(Name, "chase near") || Mode != kCameraMode_ChaseNear) {
            restartView();
        }
    }
    stopScene();
    stopPath();
    UnknownEB0 = false;
    Unknown034 = 0;
    Unknown038 = false;
    Unknown03C = 0;
    Unknown420 = false;
    Unknown044 = false;
}
#endif

INCLUDE_RODATA("camera/bxcamera", D_00382DF0);

INCLUDE_RODATA("camera/bxcamera", D_00382E08);

INCLUDE_RODATA("camera/bxcamera", D_00382E18);

INCLUDE_RODATA("camera/bxcamera", D_00382E28);

INCLUDE_RODATA("camera/bxcamera", D_00382E38);

INCLUDE_RODATA("camera/bxcamera", D_00382E48);

INCLUDE_RODATA("camera/bxcamera", D_00382E58);

INCLUDE_RODATA("camera/bxcamera", D_00382E68);

INCLUDE_RODATA("camera/bxcamera", D_00382E78);

INCLUDE_ASM("camera/bxcamera", updateScript__9cBxCamera);
#ifdef SKIP_ASM
// Moves the camera's script on by a frame and does what its cues say. A script that has ended goes back to the one that
// called it.
void cBxCamera::updateScript()
{
    float time = Unknown04C.Time;
    int& index = Unknown04C.Index;
    tCamProgress& current = Unknown04C;
    Unknown03C = 0;
    if (Unknown034 != 1 || Unknown1E4) {
        return;
    }
    current.Time = time + 1.0f / 60.0f;
    CamDirector director(Unknown04C.Name);
    if (!director.Data) {
        stopScript(1);
        return;
    }
    bool moved = false;
    while (director.Data->Cues[index].Start < current.Time) {
        int done = 0;
        if (Unknown044) {
            done = PopPlayedNarratorLines(gpBXAudio) != 0;
            if (done) {
                Unknown044 = false;
            }
        }
        if (!done) {
            switch (director.Data->Cues[index].Type) {
            case kCue_Camera:
                if (moved || (index == 0 && time == 0.0f)) {
                    if (libc__strcmp(Name, director.Data->Cues[index].Name) != 0) {
                        restartView();
                    }
                }
                useCamera(director.Data->Cues[index].Name);
                break;
            case kCue_Blend:
            case 0x1C:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 0, 0);
                break;
            case kCue_BlendValues:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 0);
                break;
            case kCue_BlendValuesLongWay:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 1);
                break;
            case kCue_Path:
                if (moved || (index == 0 && time == 0.0f)) {
                    startPath(director.Data->Cues[index].Name, director.Data->Cues[index].Unknown18,
                                  director.Data->Cues[index].Unknown14);
                    return;
                }
                break;
            case kCue_ChaseNear:
                setMode(kCameraMode_ChaseNear);
                break;
            case kCue_ChaseFar:
                setMode(kCameraMode_ChaseFar);
                break;
            case kCue_RandomScript:
                if (BXrand() % 100 < fabsf(director.Data->Cues[index].Unknown1C)) {
                    setScript(director.Data->Cues[index].Name);
                    updateScript();
                    return;
                }
                break;
            case kCue_CallScript:
                if (Unknown048 < 16) {
                    Unknown064[Unknown048++] = Unknown04C;
                    setScript(director.Data->Cues[index].Name);
                    updateScript();
                    return;
                }
                stopScript(1);
                return;
            case 7:
                Unknown03C = 1;
                Unknown040 = 1;
                useCamera(Name);
                return;
            case 8:
                Unknown038 = true;
                break;
            case 9:
                Unknown038 = false;
                break;
            case kCue_Restart:
                restartView();
                break;
            case kCue_StartScene:
                startScene(&director.Data->Cues[index]);
                break;
            case kCue_StopScene:
                stopScene();
                break;
            case 0xC:
                if (!Unknown038) {
                    useCamera(Name);
                }
                break;
            case 0x18:
                UnknownEAC = true;
                break;
            case 0x19:
                UnknownEAC = false;
                break;
            case kCue_Stop:
                Unknown034 = 0;
                stopScript(1);
                return;
            case 0x1E:
                UnknownEB0 = true;
                break;
            case 0x1F:
                if (!Resources[0].isDone()) {
                    Unknown040 = 0;
                    Unknown03C = 1;
                    useCamera(Name);
                    return;
                }
                break;
            case kCue_StopAfterFinish:
                if (Targets[0].Boarder && !Targets[0].Boarder->LapsLeft) {
                    stopScript(1);
                    return;
                }
                break;
            case 0x11:
                gpBXAudio->EndPreraceAmbience();
                break;
            case 0x12:
                gpBXAudio->StartPreraceAmbience();
                break;
            case 0x16:
                Unknown424 = director.Data->Cues[index].Unknown1C;
                Unknown420 = true;
                break;
            case kCue_Fade:
                gFadeRunning = true;
                gFadeTime = 0.0f;
                D_00336600 = 0.5f;
                break;
            case kCue_Narrate:
                if (!IsNarratorPlaying(gpBXAudio)) {
                    PlayNarratorLines(gpBXAudio, director.Data->Cues[index].Unknown28);
                }
                break;
            case kCue_StopNarrator:
                gpBXAudio->StopNarrator();
                break;
            case kCue_WaitForNarrator:
                Unknown044 = true;
                break;
            case kCue_SayNoRelations:
                SayRelations(gpBXAudio, Targets[0].Boarder, kSayRelations_None);
                break;
            case kCue_SayFriends:
                SayRelations(gpBXAudio, Targets[0].Boarder, kSayRelations_Friends);
                break;
            case kCue_SayRivals:
                SayRelations(gpBXAudio, Targets[0].Boarder, kSayRelations_Rivals);
                break;
            case kCue_ScriptByNumber: {
                char name[32];
                sprintf(name, "CameraScript_%d", director.Data->Cues[index].Unknown28);
                restartScript(name);
                break;
            }
            case 0x26:
                cAppMan::TheAppMan->Game->Unknown4C = true;
                break;
            case 0x27:
                cAppMan::TheAppMan->Game->Unknown4C = false;
                break;
            case 0x10:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x1A:
            case 0x1D:
            case 0x23:
            case 0x24:
            case 0x2C:
                break;
            }
        }
        if (director.Data->Cues[index].End <= current.Time) {
            done = 1;
        }
        if (!done) {
            break;
        }
        if (Unknown00C == 3) {
            Unknown00C = 0;
        }
        moved = true;
        if (index < director.Data->Count - 1) {
            index++;
        } else {
            for (;;) {
                if (Unknown048 == 0) {
                    stopScript(0);
                    return;
                }
                Unknown04C = Unknown064[Unknown048 - 1];
                Unknown048--;
                CamDirector caller(Unknown04C.Name);
                int last = index++;
                if (last < caller.Data->Count - 1) {
                    updateScript();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", findLeaders__FPiT0T0T0);
#ifdef SKIP_ASM
void findLeaders(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (cAppMan::TheAppMan->Game->getRider(i)->ViewIndex == 0) {
            *first = i;
        }
        if (cAppMan::TheAppMan->Game->getRider(i)->ViewIndex == 1) {
            *second = i;
        }
    }
    if (*first > 0) {
        *before = *first - 1;
    }
    if (*first < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated - 1) {
        *after = *first + 1;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the index of the rider who is this character, or -1.
static inline int riderOfCharacter(int character)
{
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (cAppMan::TheAppMan->Game->getRider(i)->Entry->Rider == character) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_RODATA("camera/bxcamera", D_00382F58);

INCLUDE_RODATA("camera/bxcamera", D_00382F60);

INCLUDE_RODATA("camera/bxcamera", D_00382F68);

INCLUDE_RODATA("camera/bxcamera", D_00382F70);

INCLUDE_RODATA("camera/bxcamera", D_00382F78);

INCLUDE_RODATA("camera/bxcamera", D_00382F80);

INCLUDE_RODATA("camera/bxcamera", D_00382F88);

INCLUDE_RODATA("camera/bxcamera", D_00382F90);

INCLUDE_RODATA("camera/bxcamera", D_00382F98);

INCLUDE_RODATA("camera/bxcamera", D_00382FA0);

INCLUDE_RODATA("camera/bxcamera", D_00382FA8);

INCLUDE_RODATA("camera/bxcamera", D_00382FB0);

const char* kRiderAnimSuffix[14] = {
    "eddie", "kaori", "luther", "mac", "moby", "zoe", "jp", "elise", "psymon", "seeiah", "brodi", "marisol", 0, 0,
};

INCLUDE_ASM("camera/bxcamera", startScene__9cBxCameraP15tCamDirectorCue);
#ifdef SKIP_ASM
// 79.7%, see doc/problematic_functions.md
// Starts the scene a cue names: finds the riders for its actors and gives each its animation and its place.
void cBxCamera::startScene(tCamDirectorCue* cue)
{
    stopScene();
    Unknown210 = 1;
    Unknown214 = CamScene(cue->Name);
    CamScene& scene = Unknown214;

    int first = -1;
    int second = -1;
    int before = -1;
    int after = -1;
    findLeaders(&first, &second, &before, &after);

    int others[8];
    int used[8];
    for (int i = 0; i < 8; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (scene.Data->Actors[i].Unknown10) {
            int who = scene.Data->Actors[i].Who;
            if (who == 0) {
                used[first] = 1;
            } else if (who == 10 && second != -1) {
                used[second] = 1;
            } else if (who == 11 && before != -1) {
                used[before] = 1;
            } else if (who == 12 && after != -1) {
                used[after] = 1;
            } else if (who < 26) {
                if (who >= 14) {
                    int found = riderOfCharacter(who - kCamActor_FirstCharacter);
                    if (found != -1) {
                        used[found] = 1;
                    }
                }
            }
        }
    }
    int count = 0;
    cAI* ai = cAppMan::TheAppMan->Game->AI;
    for (int i = 0; i < ai->NumberOfRidersAllocated; i++) {
        if (!used[i]) {
            others[count++] = i;
        }
    }

    int next = 0;
    for (int i = 0; i < 8; i++) {
        if (scene.Data->Actors[i].Unknown10) {
            int rider = -1;
            int who = scene.Data->Actors[i].Who;
            switch (who) {
            case kCamActor_Player1:
                if (first != -1) {
                    rider = first;
                }
                break;
            case kCamActor_Player2:
                if (second != -1) {
                    rider = second;
                }
                break;
            case kCamActor_BeforePlayer1:
                if (before != -1) {
                    rider = before;
                }
                break;
            case kCamActor_AfterPlayer1:
                if (after != -1) {
                    rider = after;
                }
                break;
            case kCamActor_OtherRider:
                if (others[next] != -1) {
                    rider = others[next++];
                }
                break;
            case kCamActor_FirstCharacter:
            case kCamActor_FirstCharacter + RIDER_KAORI:
            case kCamActor_FirstCharacter + RIDER_LUTHER:
            case kCamActor_FirstCharacter + RIDER_MAC:
            case kCamActor_FirstCharacter + RIDER_MOBY:
            case kCamActor_FirstCharacter + RIDER_ZOE:
            case kCamActor_FirstCharacter + RIDER_JP:
            case kCamActor_FirstCharacter + RIDER_ELISE:
            case kCamActor_FirstCharacter + RIDER_PSYMON:
            case kCamActor_FirstCharacter + RIDER_SEEIAH:
            case kCamActor_FirstCharacter + RIDER_BRODI:
            case kCamActor_FirstCharacter + RIDER_MARISOL:
                rider = riderOfCharacter(who - kCamActor_FirstCharacter);
                break;
            }
            if (rider != -1) {
                const char* suffix =
                    kRiderAnimSuffix[cAppMan::TheAppMan->Game->getRider(rider)->Entry->Rider];
                if (suffix) {
                    Resources[i] = CamAnimation(scene.Data->Actors[i].Name, suffix);
                } else {
                    Resources[i] = CamAnimation(scene.Data->Actors[i].Name);
                }
                t4Vector position;
                float angle = scene.Data->Actors[i].Angle;
                if (scene.Data->Actors[i].Unknown1C == 0) {
                    position = t4Vector(t3Vector(scene.Data->Actors[i].Position.Vector.X,
                                                 scene.Data->Actors[i].Position.Vector.Y,
                                                 scene.Data->Actors[i].Position.Vector.Z), 1.0f);
                } else {
                    float turn = 0.0f;
                    if (!scene.getActorPosition(i, &position, &turn)) {
                        position = t4Vector(t3Vector(scene.Data->Actors[i].Position.Vector.X,
                                                     scene.Data->Actors[i].Position.Vector.Y,
                                                     scene.Data->Actors[i].Position.Vector.Z), 1.0f);
                    }
                    angle = angleDifference(angle + turn, 0.0f);
                }
                if (scene.Data->Actors[i].Unknown18) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    cAppMan::TheAppMan->Game->getRider(rider)->putAt(position, still, 1, angle, 0.0f);
                }
                Resources[i].start(rider, scene.Data->Actors[i].Unknown18 != 0, position, angle);
            } else {
                Resources[i].Unknown10 = 0;
            }
        } else {
            Resources[i].Unknown10 = 0;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScene__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::stopScene()
{
    if (Unknown210) {
        for (int i = 0; i < 8; i++) {
            if ((Resources + i)->Unknown10) {
                // Set before the loop: retail keeps the roster's address in a register of its own.
                tRaceRoster* roster = gGameData.getRoster();
                for (int j = 0; j < roster->Count; j++) {
                    cAppMan::TheAppMan->Game->getRider(j)->RiderAnim.reset();
                }
                (Resources + i)->Unknown10 = 0;
            }
        }
        Unknown210 = 0;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", updateScene__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateScene()
{
    if (Unknown210) {
        CamAnimation* resource = Resources;
        for (int i = 0; i < 8; i++) {
            if (resource->Unknown10) {
                resource->update();
            }
            resource++;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", update__9cBxCamera);
#ifdef SKIP_ASM
// Descriptive name: whether the rider has finished (FinishTime is -1 until then). Inlined in retail: with the test
// written in place, update drops to 98%.
static inline bool hasFinished(cBoarder* boarder)
{
    return boarder->FinishTime >= 0;
}

// Descriptive name: whether the replay neither runs from the pad's input nor stands at its end. Inlined in retail:
// written in place, update drops to 99%.
static inline bool isReplayIdle(cReplay* replay)
{
    return replay->State != kPlaybackInput && !replay->isEndOfPlayback();
}

void* getFirstRecord(void** file, int kind);              // the file's first record of the kind
void* getNextRecord(void** file, void* record, int kind); // the one after it

void cBxCamera::update()
{
    int i = 0;
    updateTargets();
    if (UnknownEA8 == 1 && !UnknownEB0) {
        int single = gReplayCameraOn;
        while (i < 3) {
            void** file;
            if (i == 0) {
                file = &gpTrackCameraFile;
            } else if (i == 1) {
                file = &gpCommonCameraFile;
            } else {
                file = &gpCameraScriptsFile;
            }
            i++;
            tCamRegionData* data = static_cast<tCamRegionData*>(getFirstRecord(file, 4));
            while (data) {
                CamRegion region(data);
                if ((!single && region.isUnknown164() == true) ||
                    (single == 1 && Mode == kCameraMode_Demo && region.isUnknown168() == true)) {
                    int skip = 0;
                    cBoarder* boarder = Targets[region.Data->Unknown154].Boarder;
                    if (boarder) {
                        if (region.isUnknown16C() == true && !hasFinished(boarder)) {
                            skip = 1;
                        }
                        if (region.Data->Unknown170 && !boarder->LapsLeft) {
                            skip = 1;
                        }
                        if (region.Data->Unknown172 && !boarder->func_0011F488()) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        if (region.Data->Unknown15C && region.check(Targets, Unknown828, 0)) {
                            startScript(region.Data->Unknown120, 1);
                            break;
                        }
                        if (region.Data->Unknown158 && region.check(Targets, Unknown828, 1)) {
                            startScript(region.Data->Unknown12F, 1);
                            break;
                        }
                        if (region.Data->Unknown160 && !isScriptPlaying() &&
                            region.check(Targets, Unknown828, 2)) {
                            if (!Unknown034 || libc__strcmp(region.Data->Unknown13E, Unknown04C.Name)) {
                                startScript(region.Data->Unknown13E, 1);
                            }
                            break;
                        }
                    }
                }
                data = static_cast<tCamRegionData*>(getNextRecord(file, data, 4));
            }
        }
    }

    Unknown010 += 1.0f / 60.0f;
    int running = Unknown034;
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    Unknown01C = 0;
    if (!replay || isReplayIdle(replay) || Unknown004) {
        updateScript();
        updatePath();
        updateScene();
    } else {
        updateFade();
    }
    if (running && Unknown01C) {
        return;
    }

    int mode = Mode;
    if (mode != kCameraMode_Reverse && !gReplayCameraOn && Targets[0].Boarder &&
        Targets[0].Boarder->ControlState != CS_GetupFromSit) {
        if (!UnknownEB4 && (Targets[0].Boarder->getUnknown424() == 5 ||
                            Targets[0].Boarder->getUnknown424() == 6)) {
            Unknown020 += 0.029166667f;
            if (Unknown020 > 0.98f) {
                Unknown020 = 0.98f;
            }
        } else if (Unknown020 > 0.0f) {
            Unknown020 -= 0.003f;
            if (Unknown020 < 0.0f) {
                Unknown020 = 0.0f;
            }
        }
    }
    if (Targets[0].Boarder->getUnknown424() != 5 && Targets[0].Boarder->getUnknown424() != 6) {
        UnknownEB4 = 0;
    }

    const char* name = "replay cam";
    if (!gReplayCameraOn) {
        for (int i = 0; kCameraModeNames[i].Mode != kCameraMode_End; i++) {
            if (kCameraModeNames[i].Mode == mode) {
                name = kCameraModeNames[i].Name;
            }
        }
    }
    switch (mode) {
    case kCameraMode_Reverse:
    case kCameraMode_Board:
    case kCameraMode_ChaseEyes:
    case kCameraMode_ChaseNear:
    case kCameraMode_ChaseFar:
    case kCameraMode_ChaseOverHead:
        useCameraIfFree(name);
        break;
    case kCameraMode_ManualTarget: {
        {
        const tCamShot* shot = gpManualCamera->getSharedShot();
        CamCamera camera("manual target");
        tCamData* data = camera.getPosition();
        tCamLook* look = camera.getLook();
        data->setPosition(shot->Position.Vector.X, shot->Position.Vector.Y, shot->Position.Vector.Z);
        look->func_001730C0(0.0f, 0.0f, 0.0f, shot->Unknown18);
        }
        useCameraIfFree("manual target");
        break;
    }
    case kCameraMode_Manual:
        useCameraIfFree("replay cam");
        break;
    case kCameraMode_Demo:
    case 9:
    default:
        useCameraIfFree("chase far");
        break;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", changeMode__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::changeMode(int back)
{
    if (!Unknown034 && Mode != kCameraMode_Reverse) {
        if (back) {
            Mode--;
            if (Mode == kCameraMode_ChaseEyes) {
                Mode--;
            }
            if (Mode < kCameraMode_Board) {
                Mode = kCameraMode_ChaseOverHead;
            }
        } else {
            Mode++;
            if (Mode == kCameraMode_ChaseEyes) {
                Mode++;
            }
            if (Mode > kCameraMode_ChaseOverHead) {
                Mode = kCameraMode_Board;
            }
        }
        Unknown004 = 1;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", setMode__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setMode(int mode)
{
    if (mode != Mode) {
        Unknown004 = 1;
        Unknown008 = 1;
    }
    Mode = mode;
}
#endif

INCLUDE_ASM("camera/bxcamera", setEyesView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setEyesView(int value)
{
    if (!Unknown034 && !gReplayCameraOn) {
        if (value == 1 && Mode != kCameraMode_ChaseEyes) {
            PreviousMode = Mode;
            Unknown020 = 0.0f;
            setMode(kCameraMode_ChaseEyes);
        } else if (value == 0 && Mode == kCameraMode_ChaseEyes) {
            setMode(PreviousMode);
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startShake__9cBxCameraff);
#ifdef SKIP_ASM
void cBxCamera::startShake(float first, float second)
{
    CamCamera camera(Name);
    camera.getPosition()->setShake(first, second * camera.getPosition()->Values->Distance);
}
#endif

INCLUDE_ASM("camera/bxcamera", stageAreaToWorld__FiP8t4VectorPf);
#ifdef SKIP_ASM
// Descriptive name: the hash of the name of the start area's model (which: 1) or the finish area's (2).
static inline unsigned int getStageAreaModel(int which)
{
    switch (which) {
    case 0:
        return 0;
    case 1:
        return bxStringHash("Mdl_StageArea_Start_0");
    case 2:
        return bxStringHash("Mdl_StageArea_Finish_0");
    }
}

// Takes a position from the frame of the start area's model (which: 1) or the finish area's (2) to the course's, and
// gives the direction the model faces. Whether there is such a model.
// Descriptive name: takes a position from the start or finish area's frame to the course's.
int stageAreaToWorld(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
        if (matrix) {
            position->Vector.W = 1.0f;
            *position = *matrix * *position;
            t4Vector direction = *matrix * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            *angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", worldToStageArea__FiP8t4VectorPf);
#ifdef SKIP_ASM
// The other way round: takes a position from the course's frame to the model's.
// Descriptive name: takes a position from the course's frame to the start or finish area's.
int worldToStageArea(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
        if (matrix) {
            t4Matrix inverse = *matrix;
            inverse.transposeInverse();
            *position = inverse * *position;
            t4Vector direction = *matrix * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            position->Vector.W = 0.0f;
            *angle = -EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", _GLOBAL_$D$gManualCamera);

INCLUDE_ASM("camera/bxcamera", _GLOBAL_$I$gManualCamera);

INCLUDE_RODATA("camera/bxcamera", D_00383068);

INCLUDE_RODATA("camera/bxcamera", D_00383080);

INCLUDE_RODATA("camera/bxcamera", _vt$9cBxCamera);

INCLUDE_ASM("camera/bxcamera", func_00177D48);

INCLUDE_ASM("camera/bxcamera", func_00177D98);

INCLUDE_ASM("camera/bxcamera", func_00177DA0);

INCLUDE_ASM("camera/bxcamera", func_00177DA8__9cBxCamera);

INCLUDE_ASM("camera/bxcamera", restartView__9cBxCamera);

INCLUDE_ASM("camera/bxcamera", getMode__9cBxCamera);

INCLUDE_ASM("camera/bxcamera", _$_9cBxCamera);

INCLUDE_ASM("camera/bxcamera", __tf9cBxCamera);

INCLUDE_ASM("camera/bxcamera", func_00177F00);

INCLUDE_ASM("camera/bxcamera", func_00177F50);

INCLUDE_ASM("camera/bxcamera", func_00177F58);

INCLUDE_ASM("camera/bxcamera", func_00177FA8);

INCLUDE_ASM("camera/bxcamera", func_00177FB0);

INCLUDE_ASM("camera/bxcamera", func_00178000);

INCLUDE_ASM("camera/bxcamera", func_00178008);

INCLUDE_ASM("camera/bxcamera", func_00178010);

INCLUDE_ASM("camera/bxcamera", func_00178038);

INCLUDE_ASM("camera/bxcamera", __ml__FRC8t4MatrixRC8t4Vector);

INCLUDE_ASM("camera/bxcamera", func_001780B8);

INCLUDE_ASM("camera/bxcamera", func_001780E8);

INCLUDE_ASM("camera/bxcamera", func_00178120);

INCLUDE_ASM("camera/bxcamera", func_00178150);

INCLUDE_ASM("camera/bxcamera", func_00178180);

// The rest of the unit's .data, at the end of the file.
void* gpTrackCameraFile = 0;
int D_0033668C = 0; // nothing refers to it, as 0x336694 and 0x33669C
void* gpCommonCameraFile = 0;
int D_00336694 = 0;
void* gpCameraScriptsFile = 0;
int D_0033669C = 0;
