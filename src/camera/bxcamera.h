#ifndef CAMERA_BXCAMERA_H
#define CAMERA_BXCAMERA_H
// Descriptive file name.

#include "camera/camera.h"
#include "sound/bxaudio.h"

// How far the camera has got in a director's list (unnamed).
struct tCamProgress {
    /* 0x00 */ float Time;
    /* 0x04 */ char Name[16];
    /* 0x14 */ int Index;
};
// What a camera shows. The names are EA's texts for them (kOVCameraReverse and so on); ManualTarget, the camera "manual target",
// and the end mark of kCameraModeNames are descriptive.
enum tCameraMode {
    kCameraMode_Reverse = 1,
    kCameraMode_Board = 2,
    kCameraMode_ChaseEyes = 3,
    kCameraMode_ChaseNear = 4,
    kCameraMode_ChaseFar = 5,
    kCameraMode_ChaseOverHead = 6,
    kCameraMode_Demo = 7,
    kCameraMode_Manual = 8,
    kCameraMode_ManualTarget = 10,
    kCameraMode_End = 13,
};

// The view a player chooses in the menu, with the names of the modes it stands for.
enum tCameraView {
    kCameraView_Board = 0,
    kCameraView_ChaseNear = 1,
    kCameraView_ChaseFar = 2,
    kCameraView_ChaseOverHead = 3,
};

// The camera in each player view. Its destructor installs the cBxCamera vtable at 0xEB8.
class cBxCamera {
public:
    cBxCamera();
    virtual ~cBxCamera() {}
    // Descriptive name: the present mode.
    int getMode() { return Mode; }
    // Descriptive name: makes the view start anew instead of moving smoothly.
    void restartView()
    {
        Unknown004 = 1;
        Unknown008 = 1;
        gpBXAudio->BANKMONITOR_CameraChange();
    }
    int func_00177DA8() { return Unknown03C; }
    // Descriptive name: moves the camera on by a frame: its targets, regions, script and view.
    virtual void update();
    // Descriptive name: sets the targets up for a rider: himself, the others and those before and after him.
    void setRider(cBoarder* rider);
    // Descriptive name: the rider the camera follows.
    cBoarder* getRider(); // the rider setRider set
    // Descriptive name: stops the path of cameras.
    void stopPath();
    // Descriptive name: puts a script at its first cue.
    void setScript(const char* name);
    // Descriptive name: stops the script, its scene and its path.
    void stopScript(int arg);
    // Descriptive name: uses a camera for this frame.
    void useCamera(const char* name);
    // Descriptive name: moves the script on by a frame and does what its cues say.
    void updateScript();
    // Descriptive name: starts a scene: finds the riders for its actors and gives each an animation and a place.
    void startScene(tCamDirectorCue* cue);
    // Descriptive name: stops the scene and its riders' animations.
    void stopScene();
    // Descriptive name: moves the animations of the scene's riders on.
    void updateScene();
    // Descriptive name: starts a script of the camera.
    void startScript(const char* name, int arg);
    // Descriptive name: whether a script holds the camera.
    int isScriptPlaying();
    // Descriptive name: puts the view at the start of the course's first path.
    void setAtStart();
    // Descriptive name: starts the view anew, of the replay camera when it is on.
    void restartActiveView();
    // Descriptive name: resets the camera, with the second of the player's views.
    void resetToDefault();
    // Descriptive name: resets the camera and keeps the view the player chose.
    void reset();
    // Descriptive name: the shot to draw with, the shared camera's if that is in use.
    const tCamShot* getSharedShot(); // the shot at 0x42C, of the camera at 0x3368B0 when gReplayCameraOn is set
    // Descriptive name: this camera's own shot.
    const tCamShot* getShot();
    // Descriptive name: the number of the present view among the player's four.
    int getViewNumber(); // 0 to 3 from Unknown428
    // Descriptive name: goes to the next or the previous of the player's four views.
    void changeView(int back);
    // Descriptive name: goes to one of the player's four views.
    void setView(int value);
    // Descriptive name: goes to the mode of the view the player chose.
    void applyView();
    // Descriptive name: the number of a target's rider.
    int getTargetRider(int target);
    // Descriptive name: sets the mode.
    void setMode(int mode);
    // Descriptive name: goes to the view through the rider's eyes, or back to the mode before it.
    void setEyesView(int value);
    // Descriptive name: keeps the targets of the last frame and makes the targets follow their riders.
    void updateTargets();
    // Descriptive name: moves the view towards where the camera wants it, or puts it there.
    void moveView();
    // Descriptive name: works out where a camera wants the view, and moves the view.
    void updateCamera(const char* name);
    // Descriptive name: works out how dark the view is during a fade.
    void updateFade();
    // Descriptive name: takes the near plane of the camera and moves the fade on.
    void finishShot(CamCamera& camera);
    // Descriptive name: uses a camera unless a script or a path has the view.
    void useCameraIfFree(const char* name);
    // Descriptive name: moves the view from one camera to another.
    int blendCameras(const char* from, const char* to, float amount);
    // Descriptive name: moves the view between two cameras by blending their values, round either side.
    int blendValues(const char* from, const char* to, int arg, float amount);
    // Descriptive name: moves the view from one camera to another between two times, with one of four curves.
    int blendTimed(const char* from, const char* to, float start, float time, float end, int type, int flag, int arg);
    // Descriptive name: starts a path of cameras.
    void startPath(const char* name, float value, int arg);
    // Descriptive name: moves the view along the path of cameras, and stops at its end.
    void updatePath();
    // Descriptive name: goes to the next or the previous mode the player can choose.
    void changeMode(int back);
    // Descriptive name: shakes the camera for a time, by a part of its distance.
    void startShake(float first, float second);

    /* 0x000 */ int Unknown000; // the player's choice, 0 to 3
    /* 0x004 */ int Unknown004;
    /* 0x008 */ int Unknown008;
    /* 0x00C */ int Unknown00C;
    /* 0x010 */ float Unknown010;
    /* 0x014 */ int PreviousMode;
    /* 0x018 */ int Unknown018;
    /* 0x01C */ int Unknown01C;
    /* 0x020 */ float Unknown020;
    /* 0x024 */ char Name[16];
    /* 0x034 */ int Unknown034;
    /* 0x038 */ bool Unknown038;
    /* 0x03C */ int Unknown03C;
    /* 0x040 */ int Unknown040;
    /* 0x044 */ bool Unknown044;
    /* 0x048 */ int Unknown048;
    /* 0x04C */ tCamProgress Unknown04C;
    /* 0x064 */ tCamProgress Unknown064[16]; // the ones to return to; Unknown048 is their count
    /* 0x1E4 */ int Unknown1E4;
    /* 0x1E8 */ CamPath Unknown1E8;
    /* 0x210 */ int Unknown210;
    /* 0x214 */ CamScene Unknown214;
    /* 0x220 */ CamAnimation Resources[8];
    /* 0x420 */ bool Unknown420;
    /* 0x424 */ float Unknown424;
    /* 0x428 */ int Mode;
    // Descriptive name: The shot the camera shows, moved a little to the wanted one each frame.
    /* 0x42C */ tCamShot Shot;
    // Descriptive name: The shot the camera moves to.
    /* 0x484 */ tCamShot WantedShot;
    /* 0x4DC */ t3Vector Unknown4DC;
    // Descriptive name: What the camera can follow: the riders first.
    /* 0x4E8 */ tCamTarget Targets[26];
    /* 0x828 */ tCamTarget Unknown828[26];
    /* 0xB68 */ tCamTarget UnknownB68[26];
    /* 0xEA8 */ int UnknownEA8;
    /* 0xEAC */ bool UnknownEAC;
    /* 0xEB0 */ bool UnknownEB0;
    /* 0xEB4 */ int UnknownEB4;
    /* 0xEB8 */ // vtable pointer
};

// The name of a camera mode. The table ends with mode 13.
struct tCamModeName {
    int Mode;
    const char* Name;
};
// Descriptive name: the camera of each camera mode.
extern tCamModeName kCameraModeNames[8];

#endif /* CAMERA_BXCAMERA_H */
