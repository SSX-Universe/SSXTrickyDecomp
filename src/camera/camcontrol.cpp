// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "camera/camfile.h"
#include "camera/camera.h"
#include "util/courseresolve.h"
#include "util/menu.h"
#include "ai/boarder.h"
#include "sound/soundsys.h"
#include "ai/boarderhandler.h"
#include "camera/bxcamera.h"
#include "ui/resultsoverlay.h"
#include "ai/player.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "camera/camdirector.h"
#include "camera/camcontrol.h"
#include <stdio.h>
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif


#ifdef SKIP_ASM
CamAnimation D_003366A0[8]; // of the riders a camera scene places
// Descriptive name: the mode of the replay camera.
int gReplayCameraMode = kCameraMode_Demo;
cBxCamera gReplayCamera; // the replay camera
int gReplayCameraRider; // the rider the replay camera follows
int gReplayCameraOn; // whether the replay camera is on
int D_00337778;
// Descriptive name: whether the camera files must be loaded.
int gCameraFilesPending;
// Descriptive name: how many cameras gPlayerCameras has.
int gNumPlayerCameras;
// Descriptive name: the players' cameras.
cBxCamera* gPlayerCameras[4];
#else
extern int gReplayCameraMode;
extern cBxCamera gReplayCamera;
extern int gReplayCameraRider;
extern int gReplayCameraOn;
extern int D_00337778;
extern int gCameraFilesPending;
extern int gNumPlayerCameras;
extern cBxCamera* gPlayerCameras[];
#endif


float angleDifference(float angle, float centre);

// Descriptive name: loads the camera files if they are still to be loaded.
void loadPendingCameraFiles();
// Descriptive name: loads the camera data of the track, the common one and the scripts.
void loadCameraFiles();
// Descriptive name: the name of the current track's camera data.
const char* getTrackName();
// Descriptive name: the name of the camera data file for all tracks.
const char* getCommonName();
// Descriptive name: the name of the camera scripts file.
const char* getScriptsName();
// Descriptive name: sets the mode of the replay camera and starts from that mode's place.
void setReplayCameraMode(int value);

INCLUDE_ASM("camera/camcontrol", __11cCamControli);
#ifdef SKIP_ASM
cCamControl::cCamControl(int bucket) : cBxObjNode(bucket)
{
    gReplayCamera.resetToDefault();
    D_00337778 = 1;
    gNumPlayerCameras = 0;
    gCameraFilesPending = 1;
    loadPendingCameraFiles();
    gReplayCameraOn = 0;
    gReplayCameraMode = kCameraMode_Demo;
    gReplayCameraRider = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", _$_11cCamControl);
#ifdef SKIP_ASM
cCamControl::~cCamControl()
{
    freeCameraFile(&gpTrackCameraFile);
    freeCameraFile(&gpCommonCameraFile);
    freeCameraFile(&gpCameraScriptsFile);
}
#endif

INCLUDE_ASM("camera/camcontrol", addPlayerCamera__FPvT0);
#ifdef SKIP_ASM
// Descriptive name: adds a player's camera to the ones that are updated.
void addPlayerCamera(void*, void* object)
{
    int n = gNumPlayerCameras;
    gNumPlayerCameras = n + 1;
    gPlayerCameras[n] = static_cast<cBxCamera*>(object);
}
#endif

INCLUDE_ASM("camera/camcontrol", loadPendingCameraFiles__Fv);
#ifdef SKIP_ASM
void loadPendingCameraFiles()
{
    if (gCameraFilesPending == 1) {
        loadCameraFiles();
    }
    gCameraFilesPending = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", getCommonName__Fv);
#ifdef SKIP_ASM
const char* getCommonName()
{
    return "commonob";
}
#endif

INCLUDE_ASM("camera/camcontrol", getScriptsName__Fv);
#ifdef SKIP_ASM
const char* getScriptsName()
{
    return "scripts";
}
#endif

INCLUDE_ASM("camera/camcontrol", getTrackName__Fv);
#ifdef SKIP_ASM
// The name of the current track's data (the track number is gGameData.Roster.Course).
const char* getTrackName()
{
    switch (gGameData.Roster.Course) {
    case kVenueAlaska:
        return "alaska";
    case kVenueSnowdream:
        return "snowdrea";
    case kVenueMesablanca:
        return "mesablan";
    case kVenueElysiumAlps:
        return "elysium";
    case kVenueTokyoMegaplex:
        return "tokyo";
    case kVenueAlohaIceJam:
        return "aloha";
    case kVenueUntracked:
        return "untracke";
    case kVenueMerquryCity:
        return "merqury";
    case kVenuePipedream:
    case kVenueBigAirDome:
        return "pipedrea";
    case kVenueTrickTutorial:
        return "trick";
    case kVenueGaribaldi:
        return "garibald";
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", loadCameraFiles__Fv);
#ifdef SKIP_ASM
// Loads the camera data files for the current track, the common ones and the scripts.
void loadCameraFiles()
{
    // Nothing reads it: retail copies the string to the stack and hands the string itself to sprintf.
    const char format[] = "data/camera/%s";
    char path[0x80];
    const char* name = getTrackName();
    if (name) {
        sprintf(path, "data/camera/%s", name);
        loadCameraFile(&gpTrackCameraFile, path);
    }
    sprintf(path, "data/camera/%s", getCommonName());
    loadCameraFile(&gpCommonCameraFile, path);
    sprintf(path, "data/camera/%s", getScriptsName());
    loadCameraFile(&gpCameraScriptsFile, path);
}
#endif

INCLUDE_ASM("camera/camcontrol", update__11cCamControl);
#ifdef SKIP_ASM
void cCamControl::update()
{
    loadPendingCameraFiles();
    if (gMenuSystem.isActive() || cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    if (gReplayCameraOn) {
        gReplayCamera.update();
    } else {
        for (int i = 0; i < gNumPlayerCameras; i++) {
            gPlayerCameras[i]->update();
        }
    }
    gCameraFilesPending = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", startReplayCamera__Fii);
#ifdef SKIP_ASM
void startReplayCamera(int on, int player)
{
    gReplayCameraOn = on;
    gReplayCamera.resetToDefault();
    gReplayCameraRider = 0;
    if (on) {
        cAI* ai = cAppMan::TheAppMan->Game->AI;
        if (player >= ai->NumberOfPlayersAllocated + ai->Unknown84) {
            player = 0;
        }
        setReplayCamera(0.0f, 0.0f, 10.0f, 1.0f, ai->Players[player]->AIIndex, 0);
        setReplayCameraMode(kCameraMode_Demo);
    }
}
#endif

INCLUDE_ASM("camera/camcontrol", nextReplayCamera__Fi);
#ifdef SKIP_ASM
void nextReplayCamera(int)
{
    gReplayCameraMode++;
    if (gReplayCameraMode >= 9) {
        gReplayCameraMode = kCameraMode_Reverse;
    }
    if (gReplayCameraMode == kCameraMode_ChaseEyes) {
        gReplayCameraMode = kCameraMode_ChaseNear;
    }
    setReplayCameraMode(gReplayCameraMode);
}
#endif

INCLUDE_ASM("camera/camcontrol", getReplayCameraMode__Fv);
#ifdef SKIP_ASM
int getReplayCameraMode()
{
    return gReplayCameraMode;
}
#endif

INCLUDE_ASM("camera/camcontrol", setReplayCameraMode__Fi);
#ifdef SKIP_ASM
void setReplayCameraMode(int mode)
{
    if (mode < kCameraMode_Reverse || mode > kCameraMode_Manual) {
        mode = kCameraMode_Demo;
    }
    gReplayCameraMode = mode;
    gReplayCamera.setMode(mode);
    gReplayCamera.stopScript(1);
    const char* name = "replay start";
    for (int i = 0; kCameraModeNames[i].Mode != kCameraMode_End; i++) {
        if (kCameraModeNames[i].Mode == mode) {
            name = kCameraModeNames[i].Name;
        }
    }
    CamCamera from(name);
    CamCamera to("replay cam");
    *to.getPosition() = *from.getPosition();
    *to.getLook() = *from.getLook();
    gReplayCamera.restartView();
}
#endif

INCLUDE_ASM("camera/camcontrol", getReplayCamera__FPfT0T0T0Pi);
#ifdef SKIP_ASM
void getReplayCamera(float* a, float* b, float* c, float* d, int* rider)
{
    CamCamera camera("replay cam");
    tCamData* data = camera.getPosition();
    tCamLook* look = camera.getLook();
    *a = data->Values->Yaw;
    *b = data->Values->Pitch;
    *c = data->Values->Distance;
    *d = look->Values->Unknown20;
    *rider = gReplayCameraRider;
}
#endif

INCLUDE_ASM("camera/camcontrol", setReplayCamera__Fffffii);
#ifdef SKIP_ASM
void setReplayCamera(float a, float b, float c, float d, int rider, int update)
{
    CamCamera camera("replay cam");
    tCamData* data = camera.getPosition();
    tCamLook* look = camera.getLook();
    if (b > 1.0f) {
        b = 1.0f;
    } else if (b < -1.0f) {
        b = -1.0f;
    }
    if (c < 200.0f) {
        c = 200.0f;
    } else if (c > 1200.0f) {
        c = 1200.0f;
    }
    if (d * c < 300.0f) {
        d = 300.0f / c;
    }
    if (d < 0.5f) {
        d = 0.5f;
    } else if (d > 1.9f) {
        d = 1.9f;
    }
    data->Values->Yaw = a;
    data->Values->Pitch = b;
    data->Values->Distance = c;
    look->Values->Unknown20 = d;
    gReplayCamera.setRider(cAppMan::TheAppMan->Game->getRider(rider));
    gReplayCameraRider = rider;
    if (update) {
        gReplayCamera.restartView();
    }
}
#endif

INCLUDE_RODATA("camera/camcontrol", D_00383920);

INCLUDE_ASM("camera/camcontrol", moveReplayCamera__Fif);
#ifdef SKIP_ASM
void moveReplayCamera(int command, float scale)
{
    float angle = scale * 0.034906585f;
    float distance = scale * 5.0f;
    float zoom = scale * 0.0055555557f;
    float a;
    float b;
    float c;
    float d;
    int rider;
    getReplayCamera(&a, &b, &c, &d, &rider);
    switch (command) {
    case kReplayCamera_TurnLeft:
        a -= angle;
        break;
    case kReplayCamera_TurnRight:
        a += angle;
        break;
    case kReplayCamera_TurnUp:
        b -= angle;
        break;
    case kReplayCamera_TurnDown:
        b += angle;
        break;
    case kReplayCamera_Closer:
        c -= distance;
        break;
    case kReplayCamera_Farther:
        c += distance;
        break;
    case kReplayCamera_ZoomIn:
        d -= zoom;
        break;
    case kReplayCamera_ZoomOut:
        d += zoom;
        break;
    case kReplayCamera_NextRider:
        rider++;
        if (rider >= cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated) {
            rider = 0;
        }
        gReplayCamera.restartView();
        gPlayerCameras[0]->restartView();
        break;
    case kReplayCamera_PreviousRider:
        rider--;
        if (rider < 0) {
            rider = cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated - 1;
        }
        gReplayCamera.restartView();
        gPlayerCameras[0]->restartView();
        break;
    }
    angleDifference(a, 0.0f);
    setReplayCamera(a, b, c, d, rider, 0);
}
#endif

// Empty, but retail's vtable has it in place of the base's.
void cCamControl::render()
{
}

INCLUDE_ASM("camera/camcontrol", _GLOBAL_$D$D_003366A0);

INCLUDE_ASM("camera/camcontrol", _GLOBAL_$I$D_003366A0);

INCLUDE_ASM("camera/camcontrol", getReplayCameraRider__11cCamControl);

INCLUDE_ASM("camera/camcontrol", getReplayView__11cCamControl);

INCLUDE_ASM("camera/camcontrol", isReplayCameraOn__11cCamControl);

INCLUDE_RODATA("camera/camcontrol", _vt$11cCamControl);

INCLUDE_ASM("camera/camcontrol", __tf11cCamControl);

INCLUDE_ASM("camera/camcontrol", func_00178FA0);

INCLUDE_ASM("camera/camcontrol", func_00178FF0);

INCLUDE_ASM("camera/camcontrol", func_00178FF8);

INCLUDE_ASM("camera/camcontrol", func_00179000);

INCLUDE_ASM("camera/camcontrol", func_00179028);

INCLUDE_ASM("camera/camcontrol", freeCameraFile__FPPv);

INCLUDE_ASM("camera/camcontrol", func_00179070);
