#ifndef CAMERA_CAMCONTROL_H
#define CAMERA_CAMCONTROL_H

#include "ai/ai.h"
#include "bx/appman.h"

// The camera control node (RTTI name). Only what decompiled code uses is declared.
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
    virtual void update();
    virtual void render();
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

void func_00179068(void** file);
// Descriptive name: loads a camera file (.cml) if there is one.
void loadCameraFile(void** dest, const char* path);

#endif /* CAMERA_CAMCONTROL_H */
