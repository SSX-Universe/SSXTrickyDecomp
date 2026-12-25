#include "common.h"
#include "bx/core/hashname.h"

#ifdef SKIP_ASM
// The order of the headers matters, see doc/data_sections.md.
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
#include "sound/ssxSpeech.h"

#include "ui/overlaycolours.h"

// Descriptive name: For each rider, the suffix of its own animations' names, or none.
extern const char* kRiderAnimSuffix[];
// Descriptive name: how many frames the last picture stays on the screen.
extern int gHoldFrames;
// Descriptive name: whether the view's fade runs.
extern bool gFadeRunning;
// Descriptive name: how long the view's fade has run.
extern float gFadeTime;
extern float gUnusedFadeValue; // set with the two above; nothing reads it

// Descriptive name: finds the riders of the two players, and those before and after player 1 in the list.
void findSceneRiders(int* player1, int* player2, int* beforePlayer1, int* afterPlayer1);

// Descriptive name: t3Vector's operator/, in line.
static inline t3Vector divided(const t3Vector& v, float scale)
{
    float inverse = 1.0f / scale;
    return t3Vector(v.Vector.X * inverse, v.Vector.Y * inverse, v.Vector.Z * inverse);
}

// Descriptive name. The match needs it.
static inline eControlState getControlState(const cBoarder* boarder) { return boarder->ControlState; }

// Descriptive name: the point that is amount of the way from a to b. The match needs it.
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

// Descriptive names: how long the last picture fades out, and how much of the view's movement a wipeout holds back at most.
#define FADE_SECONDS 0.6f
#define MAX_WIPEOUT_AMOUNT 0.98f
#endif

INCLUDE_ASM("camera/bxcamera", updatePosition__10tCamTarget);
#ifdef SKIP_ASM
void tCamTarget::updatePosition()
{
    if (Boarder) {
        Position = getRow(Boarder->RiderMatrix, 3);
        Heading = Boarder->Heading;
        Direction = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", update__10tCamTargeti);
#ifdef SKIP_ASM
// The direction is smoothed unless restart is set.
void tCamTarget::update(int restart)
{
    if (Boarder) {
        if ((Direction.x() == 0.0f && Direction.y() == 0.0f) || ~Direction < 0.5f) {
            restart = 1;
        }
        if (getControlState(Boarder) != CS_GetupFromSit && Boarder->getMotionState() == MS_Wipeout) {
            if (!restart) {
                Direction = (0.99f * static_cast<const t3Vector&>(!Direction)) * ~Boarder->Velocity +
                            asVector3(0.01f * Boarder->Velocity);
            } else {
                Direction = Boarder->Velocity;
            }
        } else if (getControlState(Boarder) != CS_GetupFromSit && Boarder->getMotionState() == MS_WipeoutRecover) {
            if (!restart) {
                Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) * ~Boarder->Velocity +
                            asVector3(0.05f * Boarder->Velocity);
            } else {
                Direction = Boarder->Velocity;
            }
        } else {
            Heading = Boarder->Heading;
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
    gHoldFrames = 0;
    gFadeRunning = false;
    gFadeTime = 0.0f;
    gUnusedFadeValue = 0.0f;
    resetToDefault();
}
#endif

INCLUDE_ASM("camera/bxcamera", setAtStart__9cBxCamera);
#ifdef SKIP_ASM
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
    View = kCameraView_ChaseNear;
    reset();
}
#endif

INCLUDE_ASM("camera/bxcamera", reset__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::reset()
{
    applyView();
    WipeoutAmount = 0.0f;
    Restart = 1;
    RestartTwice = 1;
    PreviousMode = kCameraMode_ChaseNear;
    StillFrames = 0;
    HasTargets = 0;
    IgnoresRegions = false;
    HasBlended = 0;
    HasMoved = 0;
    IsScripted = 0;
    KeepsCamera = false;
    IsWaiting = 0;
    IsOnPath = 0;
    HasScene = 0;
    HasUnusedValue = false;
    WaitsForNarrator = false;
    IsBlocked = 0;
    NumCallers = 0;
    LeansFully = false;
    Shot.Position.Vector.X = 0.0f;
    Shot.Position.Vector.Y = 0.0f;
    Shot.Position.Vector.Z = 0.0f;
    Shot.Yaw = 0.0f;
    Shot.Roll = 0.0f;
    Shot.Pitch = 0.0f;
    Shot.FieldOfView = 1.5f;
    Shot.PlaceYaw = 0.0f;
    Shot.PlacePitch = 0.0f;
    WantedShot = Shot;
    SmoothPosition = Shot.Position;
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
// Descriptive name: the target of a rider's character, from 14 on, is that rider. The match needs it.
static inline void setCharacterTarget(cBxCamera* camera, int index)
{
    for (int i = kCamActor_FirstCharacter; i < NUM_CAMERA_TARGETS; i++) {
        if (cAppMan::TheAppMan->Game->getRider(index)->Entry->Rider == i - kCamActor_FirstCharacter) {
            camera->Targets[i].Boarder = cAppMan::TheAppMan->Game->getRider(index);
            return;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", setRider__9cBxCameraP8cBoarder);
#ifdef SKIP_ASM
// Sets the targets up for a rider: themselves first, the others after them, then the ones before and after them in the
// list of riders, and from kCamActor_FirstCharacter on the place of each rider's character.
void cBxCamera::setRider(cBoarder* rider)
{
    if (this != &gReplayCamera) {
        gReplayCamera.setRider(rider);
    }
    Targets[0].Boarder = rider;
    for (int j = kCamActor_FirstCharacter; j < NUM_CAMERA_TARGETS; j++) {
        Targets[j].Boarder = 0;
    }
    Targets[kCamActor_BeforePlayer1].Boarder = 0;
    Targets[kCamActor_AfterPlayer1].Boarder = 0;
    int next = 1;
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (cAppMan::TheAppMan->Game->getRider(i) != Targets[0].Boarder) {
            Targets[next++].Boarder = cAppMan::TheAppMan->Game->getRider(i);
        } else {
            if (i > 0) {
                Targets[kCamActor_BeforePlayer1].Boarder = cAppMan::TheAppMan->Game->getRider(i - 1);
            }
            if (i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated - 1) {
                Targets[kCamActor_AfterPlayer1].Boarder = cAppMan::TheAppMan->Game->getRider(i + 1);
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
    int view = kCameraView_ChaseNear;
    switch (Mode) {
    case kCameraMode_Board:
        view = kCameraView_Board;
        break;
    case kCameraMode_ChaseNear:
        view = kCameraView_ChaseNear;
        break;
    case kCameraMode_ChaseFar:
        view = kCameraView_ChaseFar;
        break;
    case kCameraMode_ChaseOverHead:
        view = kCameraView_ChaseOverHead;
        break;
    }
    return view;
}
#endif

INCLUDE_ASM("camera/bxcamera", changeView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::changeView(int back)
{
    if (back) {
        View--;
        if (View < 0) {
            View = kNumCameraViews - 1;
        }
    } else {
        View++;
        if (View >= kNumCameraViews) {
            View = 0;
        }
    }
    applyView();
}
#endif

INCLUDE_ASM("camera/bxcamera", setView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setView(int view)
{
    View = view;
    applyView();
}
#endif

INCLUDE_ASM("camera/bxcamera", applyView__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::applyView()
{
    switch (View) {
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
    Restart = 1;
}
#endif

INCLUDE_ASM("camera/bxcamera", getTargetRider__9cBxCamerai);
#ifdef SKIP_ASM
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
    for (i = 0; i < NUM_CAMERA_TARGETS; i++) {
        LastTargets[i] = Targets[i];
    }
    HasTargets = 1;
    for (i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        Targets[i].update(Restart);
    }
    if (Targets[0].Boarder) {
        Targets[kCamTarget_Landing].Boarder = Targets[0].Boarder;
        Targets[kCamTarget_Landing].Position = Targets[0].Boarder->AirPredictor.getLandPosition();
    }
    for (i = 0; i < NUM_CAMERA_TARGETS - kCamActor_Player2; i++) {
        Targets[kCamActor_Player2 + i].updatePosition();
    }
    if (StillFrames < MAX_STILL_FRAMES) {
        for (i = 0; i < NUM_CAMERA_TARGETS; i++) {
            ViewTargets[i] = Targets[i];
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", angleDifference__Fff);
#ifdef SKIP_ASM
// Descriptive name: the difference of two angles, within half a turn.
float angleDifference(float angle, float centre) { return minradian(angle - centre); }
#endif

INCLUDE_ASM("camera/bxcamera", moveView__9cBxCamera);
#ifdef SKIP_ASM
// Moves the view (Shot) towards where the camera wants it (WantedShot), or puts it there.
void cBxCamera::moveView()
{
    HasMoved = 1;
    t3Vector target = WantedShot.Position;
    if (StillFrames < MAX_STILL_FRAMES) {
        Shot.Unknown34 = CAMSHOT_UNSET;
    }
    if (!Restart && !WantedShot.Restart) {
        if (!HasBlended || (WantedShot.HasPositionSmoothing && WantedShot.PositionSmoothing > 0)) {
            SmoothPosition = mixed(SmoothPosition, WantedShot.Position, 0.2f);
            target = SmoothPosition;
        } else {
            SmoothPosition = WantedShot.Position;
        }
        // How long the position takes, as frames is for the angles. The match needs the name.
        float positionFrames = 1.0f;
        float frames = WantedShot.TurnFrames;
        if (frames < 50.0f && WipeoutAmount > 0.0f) {
            frames = WipeoutAmount * 20.0f + 10.0f;
        }
        if (StillFrames < MAX_STILL_FRAMES) {
            Shot.Position += divided(target - Shot.Position, positionFrames);
        }
        if (WantedShot.HasTargetDirection) {
            if (WipeoutAmount > 0.0f) {
                pushOffGround(&Shot.Position, &WantedShot.TargetDirection, 50.0f);
            }
            if (angleDifference(WantedShot.Yaw, WantedShot.PlaceYaw) < 0.0f) {
                WantedShot.Yaw = angleDifference(WantedShot.Yaw + EA::Math::kPi, 0.0f);
                WantedShot.Pitch = angleDifference(EA::Math::kPi, WantedShot.Pitch);
            }
        }
        if (StillFrames == MAX_STILL_FRAMES) {
            WantedShot = Shot;
        }
        Shot.Yaw += angleDifference(WantedShot.Yaw, Shot.Yaw) / frames;
        Shot.Pitch += angleDifference(WantedShot.Pitch, Shot.Pitch) / frames;
        Shot.Roll += angleDifference(WantedShot.Roll, Shot.Roll) / 25.0f;
        Shot.FieldOfView += (WantedShot.FieldOfView - Shot.FieldOfView) / frames;
    } else {
        WantedShot.Restart = CAMSHOT_UNSET;
        if (WantedShot.HasTargetDirection) {
            if (angleDifference(WantedShot.Yaw, WantedShot.PlaceYaw) < 0.0f) {
                WantedShot.Yaw = angleDifference(WantedShot.Yaw + EA::Math::kPi, 0.0f);
                WantedShot.Pitch = angleDifference(EA::Math::kPi, WantedShot.Pitch);
            }
        }
        if (StillFrames == MAX_STILL_FRAMES) {
            WantedShot = Shot;
        }
        Shot = WantedShot;
        SmoothPosition = WantedShot.Position;
        if (WantedShot.HasTargetDirection && WipeoutAmount > 0.0f) {
            pushOffGround(&Shot.Position, &WantedShot.TargetDirection, 50.0f);
        }
        SinceLanding = 500.0f; // long enough ago that the view doesn't dip
    }
    if (!RestartTwice) {
        Restart = 0;
    }
    RestartTwice = 0;
    HasBlended = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", updateCamera__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::updateCamera(const char* name)
{
    CamCamera camera(name);
    if (!Restart) {
        if (HasMoved) {
            return;
        }
        tCamShot before = WantedShot;
        IsBlocked = camera.getPosition()->placeShot(&WantedShot, ViewTargets, Restart, 0);
        WantedShot.Position = before.Position + (WantedShot.Position - before.Position) * (1.0f - WipeoutAmount);
    } else {
        camera.getPosition()->placeShot(&WantedShot, ViewTargets, Restart, 0);
    }
    switch (Mode) {
    case kCameraMode_Board:
    case kCameraMode_ChaseEyes:
    case kCameraMode_ChaseNear:
    case kCameraMode_ChaseFar:
    case kCameraMode_ChaseOverHead:
        // The same either way, as in the original.
        if (HasScene) {
            camera.getLook()->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 1,
                                                  0.0f);
        } else {
            camera.getLook()->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 1,
                                                  0.0f);
        }
        break;
    default:
        camera.getLook()->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 0, 0.0f);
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
        Shot.LastPicture = hermite(0.7f, 0.0f, 1.6f, 0.0f, gFadeTime / FADE_SECONDS);
        if (Shot.LastPicture > 0.99f) {
            Shot.LastPicture = 0.99f;
        }
        gFadeTime += 1.0f / 60.0f;
        if (gFadeTime >= FADE_SECONDS) {
            gFadeRunning = false;
        }
    } else {
        Shot.LastPicture = 0.0f;
    }
    if (gHoldFrames > 0) {
        gHoldFrames--;
        Shot.LastPicture = 1.0f;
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

INCLUDE_ASM("camera/bxcamera", holdPicture__Fv);
#ifdef SKIP_ASM
void holdPicture() { gHoldFrames = 10; }
#endif

INCLUDE_ASM("camera/bxcamera", finishShot__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
void cBxCamera::finishShot(CamCamera& camera)
{
    Shot.NearPlane = camera.Data->NearPlane;
    updateFade();
}
#endif

INCLUDE_ASM("camera/bxcamera", useCameraIfFree__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::useCameraIfFree(const char* name)
{
    if (!IsScripted && !IsOnPath) {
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
    if (camera.Data->StandsStill) {
        StillFrames++;
        if (StillFrames > MAX_STILL_FRAMES) {
            StillFrames = MAX_STILL_FRAMES;
        }
    } else {
        StillFrames = 0;
    }
    updateCamera(name);
    finishShot(camera);
}
#endif

#include "camera/bxcamera.h"

extern cBxCamera gManualCamera;
// Descriptive name: points at gManualCamera.
cBxCamera* gpManualCamera = &gManualCamera;
int gHoldFrames = 0;
bool gFadeRunning = false;
float gFadeTime = 0.0f;
float gUnusedFadeValue = 0.0f;
extern const char kNoCameraName[]; // descriptive name: an empty text
tCamModeName kCameraModeNames[8] = {
    { kCameraMode_Reverse, "chase reverse" },
    { kCameraMode_Board, "chase board" },
    { kCameraMode_ChaseEyes, "chase eyes" },
    { kCameraMode_ChaseNear, "chase near" },
    { kCameraMode_ChaseFar, "chase far" },
    { kCameraMode_ChaseOverHead, "chase over" },
    { kCameraMode_Manual, "replay start" },
    { kCameraMode_End, kNoCameraName },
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
    firstCamera.getPosition()->placeShot(&first, ViewTargets, Restart, &time);
    firstCamera.getLook()->aimShot(&first, ViewTargets, Restart, &SinceLanding, LeansFully, 0, time);
    CamCamera secondCamera(to);
    secondCamera.getPosition()->placeShot(&second, ViewTargets, restart, &time);
    secondCamera.getLook()->aimShot(&second, ViewTargets, restart, &SinceLanding, LeansFully, 0, time);
    if (amount >= 1.0f) {
        WantedShot = second;
        WantedShot.HasTargetDirection = CAMSHOT_UNSET;
        moveView();
        finishShot(secondCamera);
        HasBlended = 1;
        return 1;
    }
    WantedShot.Position = (second.Position - first.Position) * amount + first.Position;
    WantedShot.Yaw = first.Yaw + angleDifference(second.Yaw, first.Yaw) * amount;
    WantedShot.Pitch = first.Pitch + angleDifference(second.Pitch, first.Pitch) * amount;
    WantedShot.Roll = first.Roll + angleDifference(second.Roll, first.Roll) * amount;
    WantedShot.FieldOfView = first.FieldOfView + (second.FieldOfView - first.FieldOfView) * amount;
    WantedShot.HasTargetDirection = CAMSHOT_UNSET;
    moveView();
    finishShot(firstCamera);
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", blendValues__9cBxCameraPCcT1if);
#ifdef SKIP_ASM
int cBxCamera::blendValues(const char* from, const char* to, int longWayRound, float amount)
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
    if (longWayRound) {
        if (turn < 0.0f) {
            turn += 2.0f * EA::Math::kPi;
        } else {
            turn += -2.0f * EA::Math::kPi;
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
    data->placeShot(&WantedShot, ViewTargets, Restart, 0);
    look->aimShot(&WantedShot, ViewTargets, Restart, &SinceLanding, LeansFully, 0, 0.0f);
    shot = WantedShot;
    second.getLook()->aimShot(&shot, ViewTargets, Restart, &SinceLanding, LeansFully, 0, 0.0f);
    WantedShot.Yaw += angleDifference(shot.Yaw, WantedShot.Yaw) * amount;
    WantedShot.Pitch += angleDifference(shot.Pitch, WantedShot.Pitch) * amount;
    WantedShot.Roll += angleDifference(shot.Roll, WantedShot.Roll) * amount;
    WantedShot.FieldOfView += (shot.FieldOfView - WantedShot.FieldOfView) * amount;
    moveView();
    finishShot(first);
    if (amount >= 1.0f) {
        HasBlended = 1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", blendTimed__9cBxCameraPCcT1fffiii);
#ifdef SKIP_ASM
int cBxCamera::blendTimed(const char* from, const char* to, float start, float time, float end, int type,
                             int blendsValues, int longWayRound)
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
    if (blendsValues) {
        result = blendValues(from, to, longWayRound, amount);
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
void cBxCamera::startPath(const char* name, float speed, int easeMode)
{
    IsOnPath = 1;
    CamPath path(name);
    Path = path;
    CamPath& current = Path;
    current.start(Targets);
    current.Speed = speed;
    current.EaseMode = easeMode;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopPath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::stopPath()
{
    if (IsOnPath == 1) {
        restartView();
    }
    IsOnPath = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", updatePath__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updatePath()
{
    if (IsOnPath == 1) {
        bool ended = false;
        Restart = 1;
        WantedShot = Path.update(Targets, &ended);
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
void cBxCamera::startScript(const char* name, int enabled)
{
    if (enabled) {
        stopPath();
        stopScene();
        StillFrames = 0;
        WipeoutAmount = 0.0f;
        KeepsCamera = false;
        HasUnusedValue = false;
        WaitsForNarrator = false;
        IsScripted = 1;
        setScript(name);
        NumCallers = 0;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", isScriptPlaying__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::isScriptPlaying()
{
    if (IsScripted == 1 && IsWaiting == 1 && IsHolding == 1) {
        return 0;
    }
    return IsScripted;
}
#endif

INCLUDE_ASM("camera/bxcamera", setScript__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::setScript(const char* name)
{
    Script.Time = 0.0f;
    libc__strcpy_newlib_(Script.Name, name);
    Script.Index = 0;
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScript__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::stopScript(int stopsNarrator)
{
    if (IsScripted == 1) {
        if (stopsNarrator) {
            gpBXAudio->StopNarrator();
        }
        if (libc__strcmp(Name, "chase near") || Mode != kCameraMode_ChaseNear) {
            restartView();
        }
    }
    stopScene();
    stopPath();
    IgnoresRegions = false;
    IsScripted = 0;
    KeepsCamera = false;
    IsWaiting = 0;
    HasUnusedValue = false;
    WaitsForNarrator = false;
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
    float time = Script.Time;
    int& index = Script.Index;
    tCamProgress& current = Script;
    IsWaiting = 0;
    if (IsScripted != 1 || IsOnPath) {
        return;
    }
    current.Time = time + 1.0f / 60.0f;
    CamDirector director(Script.Name);
    if (!director.Data) {
        stopScript(1);
        return;
    }
    // Carries out the cues up to now. The match needs the cue written out each time.
    bool moved = false; // on to another cue in this frame
    while (director.Data->Cues[index].Start < current.Time) {
        int done = 0;
        if (WaitsForNarrator) {
            done = PopPlayedNarratorLines(gpBXAudio) != 0;
            if (done) {
                WaitsForNarrator = false;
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
            case kCue_Blend2:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                    current.Time, director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 0, 0);
                break;
            case kCue_BlendValues:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                    current.Time, director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 1, 0);
                break;
            case kCue_BlendValuesLongWay:
                done = blendTimed(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                    current.Time, director.Data->Cues[index].End, director.Data->Cues[index].EaseMode, 1, 1);
                break;
            case kCue_Path:
                if (moved || (index == 0 && time == 0.0f)) {
                    startPath(director.Data->Cues[index].Name, director.Data->Cues[index].Speed,
                        director.Data->Cues[index].EaseMode);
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
                if (BXrand() % 100 < fabsf(director.Data->Cues[index].Chance)) {
                    setScript(director.Data->Cues[index].Name);
                    updateScript();
                    return;
                }
                break;
            case kCue_CallScript:
                if (NumCallers < 16) {
                    Callers[NumCallers++] = Script;
                    setScript(director.Data->Cues[index].Name);
                    updateScript();
                    return;
                }
                stopScript(1);
                return;
            case kCue_Hold:
                IsWaiting = 1;
                IsHolding = 1;
                useCamera(Name);
                return;
            case kCue_KeepCamera:
                KeepsCamera = true;
                break;
            case kCue_ReleaseCamera:
                KeepsCamera = false;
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
            case kCue_UseCamera:
                if (!KeepsCamera) {
                    useCamera(Name);
                }
                break;
            case kCue_LeanFully:
                LeansFully = true;
                break;
            case kCue_LeanNormally:
                LeansFully = false;
                break;
            case kCue_Stop:
                IsScripted = 0;
                stopScript(1);
                return;
            case kCue_IgnoreRegions:
                IgnoresRegions = true;
                break;
            case kCue_WaitForAnimation:
                if (!ActorAnimations[0].isDone()) {
                    IsHolding = 0;
                    IsWaiting = 1;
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
            case kCue_EndPreraceAmbience:
                gpBXAudio->EndPreraceAmbience();
                break;
            case kCue_StartPreraceAmbience:
                gpBXAudio->StartPreraceAmbience();
                break;
            case kCue_UnusedValue:
                UnusedValue = director.Data->Cues[index].Chance;
                HasUnusedValue = true;
                break;
            case kCue_Fade:
                gFadeRunning = true;
                gFadeTime = 0.0f;
                gUnusedFadeValue = 0.5f;
                break;
            case kCue_Narrate:
                if (!IsNarratorPlaying(gpBXAudio)) {
                    PlayNarratorLines(gpBXAudio, director.Data->Cues[index].Number);
                }
                break;
            case kCue_StopNarrator:
                gpBXAudio->StopNarrator();
                break;
            case kCue_WaitForNarrator:
                WaitsForNarrator = true;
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
                sprintf(name, "CameraScript_%d", director.Data->Cues[index].Number);
                restartScript(name);
                break;
            }
            case kCue_PauseGame:
                cAppMan::TheAppMan->Game->OnlyUpdateCameras = true;
                break;
            case kCue_ResumeGame:
                cAppMan::TheAppMan->Game->OnlyUpdateCameras = false;
                break;
            // These do nothing.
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
        if (StillFrames == MAX_STILL_FRAMES) {
            StillFrames = 0;
        }
        moved = true;
        if (index < director.Data->Count - 1) {
            index++;
        } else {
            // The script has ended: back to the one that called it, behind the call.
            for (;;) {
                if (NumCallers == 0) {
                    stopScript(0);
                    return;
                }
                Script = Callers[NumCallers - 1];
                NumCallers--;
                CamDirector caller(Script.Name);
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

INCLUDE_ASM("camera/bxcamera", findSceneRiders__FPiT0T0T0);
#ifdef SKIP_ASM
void findSceneRiders(int* player1, int* player2, int* beforePlayer1, int* afterPlayer1)
{
    *player1 = -1;
    *player2 = -1;
    *beforePlayer1 = -1;
    *afterPlayer1 = -1;
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        if (cAppMan::TheAppMan->Game->getRider(i)->ViewIndex == 0) {
            *player1 = i;
        }
        if (cAppMan::TheAppMan->Game->getRider(i)->ViewIndex == 1) {
            *player2 = i;
        }
    }
    if (*player1 > 0) {
        *beforePlayer1 = *player1 - 1;
    }
    if (*player1 < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated - 1) {
        *afterPlayer1 = *player1 + 1;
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
// Does not match yet, see doc/problematic_functions.md.
// Starts the scene a cue names: finds the riders for its actors and gives each its animation and its place.
void cBxCamera::startScene(tCamDirectorCue* cue)
{
    stopScene();
    HasScene = 1;
    Scene = CamScene(cue->Name);
    CamScene& scene = Scene;

    int player1 = -1;
    int player2 = -1;
    int beforePlayer1 = -1;
    int afterPlayer1 = -1;
    findSceneRiders(&player1, &player2, &beforePlayer1, &afterPlayer1);

    // The riders the scene names are used; the others are left for its places that any rider can take.
    int others[MAX_CAMERA_ACTORS];
    int used[MAX_CAMERA_ACTORS];
    for (int i = 0; i < MAX_CAMERA_ACTORS; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    for (int i = 0; i < MAX_CAMERA_ACTORS; i++) {
        if (scene.Data->Actors[i].IsUsed) {
            int who = scene.Data->Actors[i].Who;
            if (who == kCamActor_Player1) {
                used[player1] = 1;
            } else if (who == kCamActor_Player2 && player2 != -1) {
                used[player2] = 1;
            } else if (who == kCamActor_BeforePlayer1 && beforePlayer1 != -1) {
                used[beforePlayer1] = 1;
            } else if (who == kCamActor_AfterPlayer1 && afterPlayer1 != -1) {
                used[afterPlayer1] = 1;
            } else if (who < NUM_CAMERA_TARGETS) {
                if (who >= kCamActor_FirstCharacter) {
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

    // Gives each place its rider, and the rider its animation.
    int next = 0;
    for (int i = 0; i < MAX_CAMERA_ACTORS; i++) {
        if (scene.Data->Actors[i].IsUsed) {
            int rider = -1;
            int who = scene.Data->Actors[i].Who;
            switch (who) {
            case kCamActor_Player1:
                if (player1 != -1) {
                    rider = player1;
                }
                break;
            case kCamActor_Player2:
                if (player2 != -1) {
                    rider = player2;
                }
                break;
            case kCamActor_BeforePlayer1:
                if (beforePlayer1 != -1) {
                    rider = beforePlayer1;
                }
                break;
            case kCamActor_AfterPlayer1:
                if (afterPlayer1 != -1) {
                    rider = afterPlayer1;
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
                    ActorAnimations[i] = CamAnimation(scene.Data->Actors[i].Name, suffix);
                } else {
                    ActorAnimations[i] = CamAnimation(scene.Data->Actors[i].Name);
                }
                t4Vector position;
                float angle = scene.Data->Actors[i].Angle;
                if (scene.Data->Actors[i].StageArea == 0) {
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
                if (scene.Data->Actors[i].IsPlaced) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    cAppMan::TheAppMan->Game->getRider(rider)->putAt(position, still, 1, angle, 0.0f);
                }
                ActorAnimations[i].start(rider, scene.Data->Actors[i].IsPlaced != 0, position, angle);
            } else {
                ActorAnimations[i].IsPlaying = 0;
            }
        } else {
            ActorAnimations[i].IsPlaying = 0;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", stopScene__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::stopScene()
{
    if (HasScene) {
        for (int i = 0; i < MAX_CAMERA_ACTORS; i++) {
            if ((ActorAnimations + i)->IsPlaying) {
                // Set before the loop: the match needs it.
                tRaceRoster* roster = gGameData.getRoster();
                for (int j = 0; j < roster->Count; j++) {
                    cAppMan::TheAppMan->Game->getRider(j)->RiderAnim.reset();
                }
                (ActorAnimations + i)->IsPlaying = 0;
            }
        }
        HasScene = 0;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", updateScene__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::updateScene()
{
    if (HasScene) {
        CamAnimation* animation = ActorAnimations;
        for (int i = 0; i < MAX_CAMERA_ACTORS; i++) {
            if (animation->IsPlaying) {
                animation->update();
            }
            animation++;
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", update__9cBxCamera);
#ifdef SKIP_ASM
// Descriptive name: whether the rider has finished (FinishTime is -1 until then). The match needs it.
static inline bool hasFinished(cBoarder* boarder)
{
    return boarder->FinishTime >= 0;
}

// Descriptive name: whether the replay neither stands still nor is at its end. The match needs it.
static inline bool isReplayRunning(cReplay* replay)
{
    return replay->State != kPlaybackInput && !replay->isEndOfPlayback();
}

void cBxCamera::update()
{
    int i = 0;
    updateTargets();
    if (HasTargets == 1 && !IgnoresRegions) {
        // The regions of the three files: the first one that the target has entered or left, or is in, starts its script.
        int inReplay = gReplayCameraOn;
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
            tCamRegionData* data = static_cast<tCamRegionData*>(getFirstRecord(file, kCamFile_Region));
            while (data) {
                CamRegion region(data);
                if ((!inReplay && region.isForRiding() == true) ||
                    (inReplay == 1 && Mode == kCameraMode_Demo && region.isForDemo() == true)) {
                    int skip = 0;
                    cBoarder* boarder = Targets[region.Data->Target].Boarder;
                    if (boarder) {
                        if (region.isAfterFinish() == true && !hasFinished(boarder)) {
                            skip = 1;
                        }
                        if (region.Data->NeedsLapsLeft && !boarder->LapsLeft) {
                            skip = 1;
                        }
                        if (region.Data->NeedsTrick && !boarder->isHoldingTrick()) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        if (region.Data->HasEnterScript && region.check(Targets, LastTargets, kCamRegion_Entered)) {
                            startScript(region.Data->EnterScript, 1);
                            break;
                        }
                        if (region.Data->HasLeaveScript && region.check(Targets, LastTargets, kCamRegion_Left)) {
                            startScript(region.Data->LeaveScript, 1);
                            break;
                        }
                        if (region.Data->HasInsideScript && !isScriptPlaying() &&
                            region.check(Targets, LastTargets, kCamRegion_Inside)) {
                            if (!IsScripted || libc__strcmp(region.Data->InsideScript, Script.Name)) {
                                startScript(region.Data->InsideScript, 1);
                            }
                            break;
                        }
                    }
                }
                data = static_cast<tCamRegionData*>(getNextRecord(file, data, kCamFile_Region));
            }
        }
    }

    SinceLanding += 1.0f / 60.0f;
    int running = IsScripted;
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    HasMoved = 0;
    if (!replay || isReplayRunning(replay) || Restart) {
        updateScript();
        updatePath();
        updateScene();
    } else {
        updateFade();
    }
    if (running && HasMoved) {
        return;
    }

    // The further the wipeout goes on, the higher this rises; afterwards it goes back more slowly.
    int mode = Mode;
    if (mode != kCameraMode_Reverse && !gReplayCameraOn && Targets[0].Boarder &&
        Targets[0].Boarder->ControlState != CS_GetupFromSit) {
        if (!IsBlocked && (Targets[0].Boarder->getMotionState() == MS_Wipeout ||
                           Targets[0].Boarder->getMotionState() == MS_WipeoutRecover)) {
            WipeoutAmount += 1.75f / 60.0f;
            if (WipeoutAmount > MAX_WIPEOUT_AMOUNT) {
                WipeoutAmount = MAX_WIPEOUT_AMOUNT;
            }
        } else if (WipeoutAmount > 0.0f) {
            WipeoutAmount -= 0.003f;
            if (WipeoutAmount < 0.0f) {
                WipeoutAmount = 0.0f;
            }
        }
    }
    if (Targets[0].Boarder->getMotionState() != MS_Wipeout && Targets[0].Boarder->getMotionState() != MS_WipeoutRecover) {
        IsBlocked = 0;
    }

    // The camera of the mode the player has chosen.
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
    case kCameraMode_ManualTarget:
        {
            // Moves the camera of this name to the shared shot.
            const tCamShot* shot = gpManualCamera->getSharedShot();
            CamCamera camera("manual target");
            tCamData* data = camera.getPosition();
            tCamLook* look = camera.getLook();
            data->setPosition(shot->Position.Vector.X, shot->Position.Vector.Y, shot->Position.Vector.Z);
            look->setAngles(0.0f, 0.0f, 0.0f, shot->FieldOfView);
        }
        useCameraIfFree("manual target");
        break;
    case kCameraMode_Manual:
        useCameraIfFree("replay cam");
        break;
    case kCameraMode_Demo:
    case 9: // its name is not known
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
    if (!IsScripted && Mode != kCameraMode_Reverse) {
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
        Restart = 1;
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", setMode__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setMode(int mode)
{
    if (mode != Mode) {
        Restart = 1;
        RestartTwice = 1;
    }
    Mode = mode;
}
#endif

INCLUDE_ASM("camera/bxcamera", setEyesView__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::setEyesView(int on)
{
    if (!IsScripted && !gReplayCameraOn) {
        if (on == 1 && Mode != kCameraMode_ChaseEyes) {
            PreviousMode = Mode;
            WipeoutAmount = 0.0f;
            setMode(kCameraMode_ChaseEyes);
        } else if (on == 0 && Mode == kCameraMode_ChaseEyes) {
            setMode(PreviousMode);
        }
    }
}
#endif

INCLUDE_ASM("camera/bxcamera", startShake__9cBxCameraff);
#ifdef SKIP_ASM
void cBxCamera::startShake(float time, float strength)
{
    CamCamera camera(Name);
    camera.getPosition()->setShake(time, strength * camera.getPosition()->Values->Distance);
}
#endif

INCLUDE_ASM("camera/bxcamera", stageAreaToWorld__FiP8t4VectorPf);
#ifdef SKIP_ASM
// Descriptive name: the hash of the name of the start area's model or the finish area's.
static inline unsigned int getStageAreaModel(int area)
{
    switch (area) {
    case kCamStageArea_None:
        return 0;
    case kCamStageArea_Start:
        return bxStringHash("Mdl_StageArea_Start_0");
    case kCamStageArea_Finish:
        return bxStringHash("Mdl_StageArea_Finish_0");
    }
}

// Descriptive name: takes a position from the frame of the start area's model or the finish area's to the course's, and
// gives the direction the model faces. Whether there is such a model.
int stageAreaToWorld(int area, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(area);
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
// Descriptive name: takes a position from the course's frame to the start or finish area's.
int worldToStageArea(int area, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(area);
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

INCLUDE_ASM("camera/bxcamera", isWaiting__9cBxCamera);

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
