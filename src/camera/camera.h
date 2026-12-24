#ifndef CAMERA_CAMERA_H
#define CAMERA_CAMERA_H

#include "math/vector.h"
#include "sound/bxaudio.h"

class cBoarder;
struct tCamDirectorCue;

// The camera's classes. Their names come from the RTTI; the file's name is SSX 3's. The classes that derive from
// cOfflineObject have implicit destructors: retail has a copy of each in several files, all just a jump to the base's.
// The order of the classes is retail's: the type names in the files that include this header stand in the reverse of it.
// CamRegion and CamDirector aren't among them and have headers of their own.
// Only 37 of retail's files have those type names, so ai/ai.h doesn't include this header: the files that use cBxCamera do.

// What the camera code reads from the camera files (RTTI name; type-info function 0x16DCE8, vtable 0x37F350).
class cOfflineObject {
public:
    virtual ~cOfflineObject() {}
    // The record with this name and kind of the first camera file that has it; the second adds a suffix to the name.
    // Descriptive name: finds a record by name in the three camera files.
    void* find(const char* name, int kind);
    // Descriptive name: finds a record by name and node in the three camera files, or by its name alone.
    void* findOfNode(const char* name, const char* suffix, int kind);
};
// Descriptive names. An enum, as retail copies the member out of its order among the ints (it doesn't alias with them)
// and compares it as signed.
enum tCamShotKind {
    CAM_SHOT_KIND_NONE = -1
};
// Descriptive names: whether parts of a shot are set. An enum, as the stores to these move across those to ints in
// retail (placeShot). 0x54 has the same type: its store stays in order with that of 0x30 in blendCameras.
enum tCamShotValue {
    CAMSHOTVALUE_0,
    CAMSHOTVALUE_1
};
// Where and how a camera looks (unnamed, 0x58 bytes).
struct tCamShot {
    /* 0x00 */ t3Vector Unknown00;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ t3Vector Unknown24;
    /* 0x30 */ tCamShotValue Unknown30; // whether 0x24 is set
    /* 0x34 */ tCamShotValue Unknown34;
    /* 0x38 */ tCamShotValue Unknown38; // whether 0x3C is set
    /* 0x3C */ tCamShotKind Unknown3C;
    /* 0x40 */ tCamShotValue Unknown40; // whether 0x44 is set
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ tCamShotValue Unknown54;

    tCamShot()
    {
        Unknown0C = 0.0f;
        Unknown10 = 0.0f;
        Unknown14 = 0.0f;
        Unknown18 = 1.6f;
        Unknown1C = 100.0f;
        Unknown20 = 0.0f;
        Unknown30 = CAMSHOTVALUE_0;
        Unknown54 = CAMSHOTVALUE_0;
        Unknown00 = t3Vector(0.0f, 0.0f, 0.0f);
    }
};
// What a camera can follow (unnamed): a rider and a position.
struct tCamTarget {
    tCamTarget() : Boarder(0), Direction(0.0f, 0.0f, 0.0f) {}

    // Descriptive name: takes the rider's position and speed.
    void updatePosition();
    // Descriptive name: follows the rider: position, speed and the direction he goes in, smoothed.
    void update(int restart);

    /* 0x00 */ cBoarder* Boarder;
    /* 0x04 */ float Speed; // descriptive names
    /* 0x08 */ t3Vector Direction; // of length 1, or 0
    /* 0x14 */ t3Vector Position;
};
// The second part of a camera's data, at 0x120 of it (unnamed).
// Descriptive name: what a camera's look half holds; blendValues copies the whole of it.
struct tCamLookValues {
    /* 0x00 */ int Unknown00; // whether it looks at a target; the three angles below are the camera's own if not
    /* 0x04 */ int Target; // descriptive name: an index into the targets
    /* 0x08 */ t3vect Unknown08; // added to the point it looks at
    /* 0x14 */ float Unknown14; // added to the shot's three angles
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20; // the shot's Unknown18
    /* 0x24 */ float Unknown24; // the shot's Unknown48, at least 1
    /* 0x28 */ float Unknown28; // divides the angle the camera leans by
    /* 0x2C */ int Unknown2C; // whether the camera leans with the rider
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Bone; // descriptive name: the rider's bone it looks at, or -1 for his root, or -2 for his position
    /* 0x38 */ int Unknown38; // whether Unknown20 depends on the distance
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ int Unknown40; // whether it looks the other way
};

// The second part of a camera's data, at 0x120 of it (unnamed).
struct tCamLook {
    // Descriptive name: turns the shot to what the camera looks at.
    void aimShot(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5, float arg6);
    void func_001730C0(float x, float y, float z, float value);
    void func_001730D8();

    /* 0x00 */ tCamLookValues Unknown00;
    /* 0x44 */ tCamLookValues* Unknown44;
};

// Descriptive name: what a camera's position half holds; blendValues copies the whole of it.
struct tCamDataValues {
    /* 0x000 */ int Unknown000; // whether the camera follows a target
    /* 0x004 */ int Unknown004; // which one
    /* 0x008 */ char Unknown008[8];
    /* 0x010 */ int Unknown010; // whether it turns smoothly
    /* 0x014 */ float Unknown014; // the part of the way it turns each frame, as a divisor
    /* 0x018 */ int Unknown018;
    /* 0x01C */ tCamShotKind Unknown01C; // the shot's 0x3C, when 0x18 is set
    /* 0x020 */ int Unknown020;
    /* 0x024 */ float Unknown024; // the shot's 0x44, when 0x20 is set
    /* 0x028 */ int Unknown028; // whether it is the place of the bone it follows
    /* 0x02C */ int Unknown02C; // the bone of the rider; -1 and -2 for other places of him
    /* 0x030 */ int Unknown030; // the stage area the position is relative to (stageAreaToWorld's which), 0 for none
    /* 0x034 */ char Unknown034[8];
    /* 0x03C */ float Unknown03C; // the position: x
    /* 0x040 */ char Unknown040[0x28];
    /* 0x068 */ float Unknown068; // y
    /* 0x06C */ char Unknown06C[0x28];
    /* 0x094 */ float Unknown094; // z
    /* 0x098 */ char Unknown098[0x20];
    /* 0x0B8 */ float Unknown0B8; // the seconds left of a shake
    /* 0x0BC */ char Unknown0BC[8];
    /* 0x0C4 */ float Unknown0C4; // how strong it is
    /* 0x0C8 */ int Unknown0C8; // whether the camera stays behind the position
    /* 0x0CC */ float Unknown0CC; // how far
    /* 0x0D0 */ float Unknown0D0; // how much farther, times the rider's Unknown130
    /* 0x0D4 */ int Unknown0D4; // whether it turns with the target's direction
    /* 0x0D8 */ int Unknown0D8; // whether it turns with the bone
    /* 0x0DC */ float Unknown0DC; // the turn about z
    /* 0x0E0 */ int Unknown0E0;
    /* 0x0E4 */ char Unknown0E4[0x14];
    /* 0x0F8 */ int Unknown0F8; // whether it takes the slope of the target's direction
    /* 0x0FC */ int Unknown0FC; // whether it takes the bone's
    /* 0x100 */ float Unknown100; // the turn about x
    /* 0x104 */ char Unknown104[4];
    /* 0x108 */ int Unknown108; // whether that one has limits
    /* 0x10C */ float Unknown10C;
    /* 0x110 */ float Unknown110;
    /* 0x114 */ float Unknown114; // the divisor of the target's slope when it goes down
    /* 0x118 */ float Unknown118; // and up
};

// The first part of a camera's data (unnamed): it reaches its values through the pointer.
struct tCamData {
    void func_0016E8F0(float first, float second);
    // Descriptive name: sets where the camera stands.
    void setPosition(float x, float y, float z);
    void func_001703B8();
    // Descriptive name: places the shot's camera: behind the target it follows, or where the file says.
    int placeShot(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3);

    /* 0x000 */ tCamDataValues Unknown000;
    /* 0x11C */ tCamDataValues* Unknown11C;
};
// The two parts a CamCamera points to (unnamed): setReplayCameraMode copies them one by one.
struct tCamDataPair : tCamData {
    /* 0x120 */ tCamLook Unknown120;
    /* 0x168 */ float Unknown168;
    /* 0x16C */ char Unknown16C[4];
    /* 0x170 */ int Unknown170;
};
// The camera of a name (RTTI name; vtable 0x37F558).
class CamCamera : public cOfflineObject {
public:
    CamCamera(const char* name);
    // Descriptive name: the part of the camera that says where it stands.
    tCamData* getPosition();
    // Descriptive name: the part of the camera that says what it looks at.
    tCamLook* getLook();
    void func_0016DDD0();

    /* 0x4 */ tCamDataPair* Data;
};
// A camera file's record of kind 1 (unnamed): the numbers of the animations, below zero after the last one.
struct tCamAnimationList {
    int Ids[1];
};

// CamAnimation derives from cOfflineObject (RTTI at 0x16DC68). Its vtable is at 0x37EE70.
class CamAnimation : public cOfflineObject {
public:
    CamAnimation() {}
    CamAnimation(const char* name);
    CamAnimation(const char* name, const char* suffix);
    // Descriptive name: starts the first animation of a rider in the scene, at a place if there is one.
    void start(int rider, bool flag, const t4Vector& position, float value);
    // Descriptive name: goes to the next animation when one has ended, and starts again after the last.
    void update();
    // Descriptive name: whether the rider's animation has ended.
    bool isDone();

    /* 0x04 */ tCamAnimationList* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Unknown30;
};

// A camera path (unnamed): the names of the cameras it goes through.
struct tCamPathData {
    /* 0x000 */ char Names[20][15];
    /* 0x12C */ int Count;
    /* 0x130 */ float Unknown130; // the speed, unless the path has its own
};
// The camera path of a name (RTTI name; type-info function 0x171388, vtable 0x3814C0).
class CamPath : public cOfflineObject {
public:
    CamPath() {}
    CamPath(const char* name);
    // Descriptive name: puts the path at its first camera.
    void start(tCamTarget* targets);
    // Descriptive name: the position between two cameras of the path.
    t3Vector getPosition(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount, float* first, float* last);
    // Descriptive name: the shot between two cameras of the path: position, angles and field of view.
    tCamShot getShot(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount);
    // Descriptive name: moves along the path by a frame's distance and returns the shot there.
    tCamShot update(tCamTarget* targets, bool* ended);

    // Descriptive name: The camera of the path it is at.
    /* 0x04 */ int Index;      // the camera it is at
    // Descriptive name: How far it is to the next camera, 0 to 1.
    /* 0x08 */ float Amount;    // how far it is to the next one, 0 to 1
    // Descriptive name: The last change of the amount.
    /* 0x0C */ float LastStep;    // the last step of that
    // Descriptive name: The position on the path.
    /* 0x10 */ t3Vector Position; // the position
    // Descriptive name: The speed, 0 for the path's own.
    /* 0x1C */ float Speed;    // the speed, 0 for the path's own
    // Descriptive name: Whether it speeds up at the start and slows down at the end, 0 to 3.
    /* 0x20 */ int EaseMode;      // whether it speeds up at the start and slows down at the end (0 to 3)
    /* 0x24 */ tCamPathData* Data;
};
// One of the riders a camera scene places (descriptive name).
struct tCamSceneActor {
    /* 0x00 */ char Name[16]; // of its animation
    /* 0x10 */ int Unknown10; // whether the entry is used
    /* 0x14 */ int Who; // descriptive name: which rider it is
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C; // the stage area its position is relative to (stageAreaToWorld's which), 0 for none
    /* 0x20 */ t3vect Position;
    /* 0x2C */ float Angle;
};

// A camera file's record of kind 5 (unnamed).
struct tCamSceneData {
    tCamSceneActor Actors[8];
};

// The camera scene of a name (RTTI name; type-info function 0x1721E8, vtable 0x382180).
class CamScene : public cOfflineObject {
public:
    CamScene() {}
    CamScene(const char* name);
    // Descriptive name: where one of the scene's riders stands, and which way he faces.
    int getActorPosition(int index, t4Vector* position, float* angle);

    /* 0x4 */ int Unknown4;
    /* 0x8 */ tCamSceneData* Data;
};

// How far the camera has got in a director's list (unnamed).
struct tCamProgress {
    /* 0x00 */ float Time;
    /* 0x04 */ char Name[16];
    /* 0x14 */ int Index;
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
    void setCharacterTarget(int index); // descriptive name; inline in _Unknown/tu_001731F8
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
    int func_00175E50();
    // Descriptive name: puts the view at the start of the course's first path.
    void setAtStart();
    void func_00173A60();
    // Descriptive name: resets the camera, with the second of the player's views.
    void resetToDefault();
    // Descriptive name: resets the camera and keeps the view the player chose.
    void reset();
    // Descriptive name: the shot to draw with, the shared camera's if that is in use.
    const tCamShot* getSharedShot(); // the shot at 0x42C, of the camera at 0x3368B0 when D_00337774 is set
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
    void func_001776F0(int value);
    // Descriptive name: keeps the targets of the last frame and makes the targets follow their riders.
    void updateTargets();
    // Descriptive name: moves the view towards where the camera wants it, or puts it there.
    void moveView();
    // Descriptive name: works out where a camera wants the view, and moves the view.
    void updateCamera(const char* name);
    // Descriptive name: works out how dark the view is during a fade.
    void updateFade();
    void func_00174C58(CamCamera& camera);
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
    void func_00177758(float first, float second);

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
    /* 0x42C */ tCamShot Unknown42C;
    /* 0x484 */ tCamShot Unknown484;
    /* 0x4DC */ t3Vector Unknown4DC;
    /* 0x4E8 */ tCamTarget Unknown4E8[26];
    /* 0x828 */ tCamTarget Unknown828[26];
    /* 0xB68 */ tCamTarget UnknownB68[26];
    /* 0xEA8 */ int UnknownEA8;
    /* 0xEAC */ bool UnknownEAC;
    /* 0xEB0 */ bool UnknownEB0;
    /* 0xEB4 */ int UnknownEB4;
    /* 0xEB8 */ // vtable pointer
};

#endif /* CAMERA_CAMERA_H */
