#ifndef CAMERA_CAMCONTROL_H
#define CAMERA_CAMCONTROL_H

#include "bx/appman.h"

class cBxCamera;

// Descriptive name: the rider that the replay camera follows.
extern int gReplayCameraRider;
// Descriptive name: whether the replay camera is on.
extern int gReplayCameraOn;
// Descriptive name: the replay camera.
extern cBxCamera gReplayCamera;

// The camera control node (RTTI name). Only what decompiled code uses is declared.
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
    virtual void update();
    virtual void render();
    // The next three have a copy only behind this unit's static initialiser, so they were inline here; in other files retail
    // reads the variables themselves.
    // Descriptive name: whether the replay camera is on.
    static int isReplayCameraOn() { return gReplayCameraOn; }
    // Descriptive name: the camera of the replay.
    static cBxCamera* getReplayView() { return &gReplayCamera; }
    // Descriptive name: the rider the replay camera follows.
    static int getReplayCameraRider() { return gReplayCameraRider; }
};

// The camera data files cCamControl loads (the three globals gpTrackCameraFile/90/98 each hold a loaded file).
// Descriptive name: the camera data of the current track.
extern void* gpTrackCameraFile;
// Descriptive name: the camera data that all tracks share.
extern void* gpCommonCameraFile;
// Descriptive name: the camera scripts.
extern void* gpCameraScriptsFile;
// The four values and the rider of the replay camera (unnamed): read them, set them, and step one of them.
// Descriptive name: goes on to the next mode of the replay camera.
void nextReplayCamera(int); // the argument is not read; both calls (in func_001EB6D0) pass 1
// Descriptive name: turns the replay camera on for a rider, or off.
void startReplayCamera(int a, int b);
// Descriptive name: starts the view's fade from dark.
void startFade();
// Descriptive name: the mode of the replay camera.
int getReplayCameraMode(); // the kind of view the camera shows
// Descriptive name: the angles, the distance, the zoom and the rider of the replay camera.
void getReplayCamera(float* a, float* b, float* c, float* d, int* rider);
// Descriptive name: sets the angles, the distance, the zoom and the rider of the replay camera within their limits.
void setReplayCamera(float a, float b, float c, float d, int rider, int update);
// Descriptive name: turns, moves or zooms the replay camera by a command.
void moveReplayCamera(int command, float scale);

#endif /* CAMERA_CAMCONTROL_H */
