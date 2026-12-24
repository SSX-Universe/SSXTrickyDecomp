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
int D_003368A0 = 7; // the mode of the replay camera
cBxCamera D_003368B0; // the replay camera
int D_00337770; // the rider the replay camera follows
int D_00337774; // whether the replay camera is on
int D_00337778;
int D_0033777C; // whether the camera files must be loaded again
int D_00337780; // how many cameras are in D_00337788
cBxCamera* D_00337788[4]; // the players' cameras
#else
extern int D_003368A0;
extern cBxCamera D_003368B0;
extern int D_00337770;
extern int D_00337774;
extern int D_00337778;
extern int D_0033777C;
extern int D_00337780;
extern cBxCamera* D_00337788[];
#endif

// A name for each camera mode, ended by mode 13.
struct tCameraModeName {
    int Mode;
    const char* Name;
};
extern tCameraModeName D_00336608[];

float angleDifference(float angle, float centre);

void func_001782D0();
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
    D_003368B0.resetToDefault();
    D_00337778 = 1;
    D_00337780 = 0;
    D_0033777C = 1;
    func_001782D0();
    D_00337774 = 0;
    D_003368A0 = 7;
    D_00337770 = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", _$_11cCamControl);
#ifdef SKIP_ASM
cCamControl::~cCamControl()
{
    freeCameraFile(&D_00336688);
    freeCameraFile(&D_00336690);
    freeCameraFile(&D_00336698);
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001782A8__FPvT0);
#ifdef SKIP_ASM
void func_001782A8(void*, void* object)
{
    int n = D_00337780;
    D_00337780 = n + 1;
    D_00337788[n] = static_cast<cBxCamera*>(object);
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001782D0__Fv);
#ifdef SKIP_ASM
void func_001782D0()
{
    if (D_0033777C == 1) {
        loadCameraFiles();
    }
    D_0033777C = 0;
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
    case 11:
        return "alaska";
    case 1:
        return "snowdrea";
    case 3:
        return "mesablan";
    case 2:
        return "elysium";
    case 8:
        return "tokyo";
    case 5:
        return "aloha";
    case 7:
        return "untracke";
    case 4:
        return "merqury";
    case 6:
    case 9:
        return "pipedrea";
    case 10:
        return "trick";
    case 0:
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
        loadCameraFile(&D_00336688, path);
    }
    sprintf(path, "data/camera/%s", getCommonName());
    loadCameraFile(&D_00336690, path);
    sprintf(path, "data/camera/%s", getScriptsName());
    loadCameraFile(&D_00336698, path);
}
#endif

INCLUDE_ASM("camera/camcontrol", update__11cCamControl);
#ifdef SKIP_ASM
void cCamControl::update()
{
    func_001782D0();
    if (gMenuSystem.isActive() || cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    if (D_00337774) {
        D_003368B0.update();
    } else {
        for (int i = 0; i < D_00337780; i++) {
            D_00337788[i]->update();
        }
    }
    D_0033777C = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", startReplayCamera__Fii);
#ifdef SKIP_ASM
void startReplayCamera(int on, int player)
{
    D_00337774 = on;
    D_003368B0.resetToDefault();
    D_00337770 = 0;
    if (on) {
        cAI* ai = cAppMan::TheAppMan->Game->AI;
        if (player >= ai->getNumPlayers() + ai->Unknown84) {
            player = 0;
        }
        setReplayCamera(0.0f, 0.0f, 10.0f, 1.0f, ai->Players[player]->AIIndex, 0);
        setReplayCameraMode(7);
    }
}
#endif

INCLUDE_ASM("camera/camcontrol", nextReplayCamera__Fi);
#ifdef SKIP_ASM
void nextReplayCamera(int)
{
    D_003368A0++;
    if (D_003368A0 >= 9) {
        D_003368A0 = 1;
    }
    if (D_003368A0 == 3) {
        D_003368A0 = 4;
    }
    setReplayCameraMode(D_003368A0);
}
#endif

INCLUDE_ASM("camera/camcontrol", getReplayCameraMode__Fv);
#ifdef SKIP_ASM
int getReplayCameraMode()
{
    return D_003368A0;
}
#endif

INCLUDE_ASM("camera/camcontrol", setReplayCameraMode__Fi);
#ifdef SKIP_ASM
void setReplayCameraMode(int mode)
{
    if (mode < 1 || mode > 8) {
        mode = 7;
    }
    D_003368A0 = mode;
    D_003368B0.setMode(mode);
    D_003368B0.stopScript(1);
    const char* name = "replay start";
    for (int i = 0; D_00336608[i].Mode != 13; i++) {
        if (D_00336608[i].Mode == mode) {
            name = D_00336608[i].Name;
        }
    }
    CamCamera from(name);
    CamCamera to("replay cam");
    *to.getPosition() = *from.getPosition();
    *to.getLook() = *from.getLook();
    D_003368B0.restartView();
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
    *rider = D_00337770;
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
    D_003368B0.setRider(cAppMan::TheAppMan->Game->getRider(rider));
    D_00337770 = rider;
    if (update) {
        D_003368B0.restartView();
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
    case 0:
        a -= angle;
        break;
    case 1:
        a += angle;
        break;
    case 2:
        b -= angle;
        break;
    case 3:
        b += angle;
        break;
    case 8:
        c -= distance;
        break;
    case 9:
        c += distance;
        break;
    case 6:
        d -= zoom;
        break;
    case 7:
        d += zoom;
        break;
    case 4:
        rider++;
        if (rider >= cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated) {
            rider = 0;
        }
        D_003368B0.restartView();
        D_00337788[0]->restartView();
        break;
    case 5:
        rider--;
        if (rider < 0) {
            rider = cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated - 1;
        }
        D_003368B0.restartView();
        D_00337788[0]->restartView();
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
