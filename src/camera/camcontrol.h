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

// The camera control node.
class cCamControl : public cBxObjNode {
public:
    cCamControl(int bucket);
    virtual ~cCamControl();
    virtual void update();
    virtual void render();
    // Descriptive name: whether the replay camera is on.
    static int isReplayCameraOn() { return gReplayCameraOn; }
    // Descriptive name: the camera of the replay.
    static cBxCamera* getReplayView() { return &gReplayCamera; }
    // Descriptive name: the rider the replay camera follows.
    static int getReplayCameraRider() { return gReplayCameraRider; }
};

// Descriptive name: goes on to the next mode of the replay camera.
void nextReplayCamera(int); // the argument is not read
// Descriptive name: turns the replay camera on for a rider, or off.
void startReplayCamera(int on, int player);
// Descriptive name: starts the view's fade from dark.
void startFade();
// Descriptive name: the mode of the replay camera.
int getReplayCameraMode();
// Descriptive name: the angles, the distance, the zoom and the rider of the replay camera.
void getReplayCamera(float* yaw, float* pitch, float* distance, float* fieldOfView, int* rider);
// Descriptive name: sets the angles, the distance, the zoom and the rider of the replay camera within their limits.
void setReplayCamera(float yaw, float pitch, float distance, float fieldOfView, int rider, int restart);
// The commands of moveReplayCamera (descriptive names).
enum tReplayCameraCommand {
    kReplayCamera_TurnLeft,
    kReplayCamera_TurnRight,
    kReplayCamera_TurnUp,
    kReplayCamera_TurnDown,
    kReplayCamera_NextRider,
    kReplayCamera_PreviousRider,
    kReplayCamera_ZoomIn,
    kReplayCamera_ZoomOut,
    kReplayCamera_Closer,
    kReplayCamera_Farther,
};
// Descriptive name: turns, moves or zooms the replay camera by a command.
void moveReplayCamera(int command, float scale);

// Descriptive name: adds a player's camera to the ones that are updated.
void addPlayerCamera(void* control, void* camera);

void setReplayCameraMode(int value);

#endif /* CAMERA_CAMCONTROL_H */
