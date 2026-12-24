#ifndef CAMERA_CAMCONTROL_H
#define CAMERA_CAMCONTROL_H

#include "bx/appman.h"

class cBxCamera;

extern int D_00337770; // the rider the replay camera follows
extern int D_00337774; // whether the replay camera is on
extern cBxCamera D_003368B0; // the replay camera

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
    static int isReplayCameraOn() { return D_00337774; }
    // Descriptive name: the camera of the replay.
    static cBxCamera* getReplayView() { return &D_003368B0; }
    // Descriptive name: the rider the replay camera follows.
    static int getReplayCameraRider() { return D_00337770; }
};

// The camera data files cCamControl loads (the three globals D_00336688/90/98 each hold a loaded file).
extern void* D_00336688;
extern void* D_00336690;
extern void* D_00336698;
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

void func_001782A8(void* control, void* camera);

void setReplayCameraMode(int value);

#endif /* CAMERA_CAMCONTROL_H */
