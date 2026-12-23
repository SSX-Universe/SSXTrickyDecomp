#ifndef CAMERA_CAMERA_H
#define CAMERA_CAMERA_H

#include "math/vector.h"

class cBoarder;

// The camera's classes. Their names come from the RTTI; the file's name is SSX 3's. The classes that derive from
// cOfflineObject have implicit destructors: retail has a copy of each in several files, all just a jump to the base's.

// What the camera code reads from the camera files (RTTI name; type-info function 0x16DCE8, vtable 0x37F350).
class cOfflineObject {
public:
    virtual ~cOfflineObject() {}
    // The record with this name and kind of the first camera file that has it; the second adds a suffix to the name.
    void* func_0016E518(const char* name, int kind);
    void* func_0016E588(const char* name, const char* suffix, int kind);
};
// Descriptive names. An enum, as retail copies the member out of its order among the ints (it doesn't alias with them)
// and compares it as signed.
enum tCamShotKind {
    CAM_SHOT_KIND_NONE = -1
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
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ tCamShotKind Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ int Unknown54;

    tCamShot()
    {
        Unknown0C = 0.0f;
        Unknown10 = 0.0f;
        Unknown14 = 0.0f;
        Unknown18 = 1.6f;
        Unknown1C = 100.0f;
        Unknown20 = 0.0f;
        Unknown30 = 0;
        Unknown54 = 0;
        Unknown00 = t3Vector(0.0f, 0.0f, 0.0f);
    }
};
// What a camera can follow (unnamed): a rider and a position.
struct tCamTarget {
    tCamTarget() : Boarder(0), Direction(0.0f, 0.0f, 0.0f) {}

    void func_001731F8();
    void func_00173270(int restart);

    /* 0x00 */ cBoarder* Boarder;
    /* 0x04 */ float Speed; // descriptive names
    /* 0x08 */ t3Vector Direction; // of length 1, or 0
    /* 0x14 */ t3Vector Position;
};
// The second part of a camera's data, at 0x120 of it (unnamed).
// Descriptive name: what a camera's look half holds; func_00175450 copies the whole of it.
struct tCamLookValues {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ float Unknown20;
    /* 0x24 */ char Unknown24[0x1C];
    /* 0x40 */ int Unknown40;
};

// The second part of a camera's data, at 0x120 of it (unnamed).
struct tCamLook {
    void func_001722E8(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5, float arg6);
    void func_001730C0(float x, float y, float z, float value);
    void func_001730D8();

    /* 0x00 */ tCamLookValues Unknown00;
    /* 0x44 */ tCamLookValues* Unknown44;
};

// Descriptive name: what a camera's position half holds; func_00175450 copies the whole of it.
struct tCamDataValues {
    /* 0x000 */ int Unknown000; // whether the camera follows a target
    /* 0x004 */ int Unknown004; // which one
    /* 0x008 */ char Unknown008[8];
    /* 0x010 */ int Unknown010; // whether it turns smoothly
    /* 0x014 */ float Unknown014; // the part of the way it turns each frame, as a divisor
    /* 0x018 */ int Unknown018;
    /* 0x01C */ int Unknown01C; // the shot's 0x3C, when 0x18 is set
    /* 0x020 */ int Unknown020;
    /* 0x024 */ float Unknown024; // the shot's 0x44, when 0x20 is set
    /* 0x028 */ int Unknown028; // whether it is the place of the bone it follows
    /* 0x02C */ int Unknown02C; // the bone of the rider; -1 and -2 for other places of him
    /* 0x030 */ int Unknown030; // the stage area the position is relative to (func_001777D0's which), 0 for none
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
    void func_001703A0(float x, float y, float z);
    void func_001703B8();
    int func_0016E900(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3);

    /* 0x000 */ tCamDataValues Unknown000;
    /* 0x11C */ tCamDataValues* Unknown11C;
};
// The two parts a CamCamera points to (unnamed): func_001786D0 copies them one by one.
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
    tCamData* func_0016DDA8();
    tCamLook* func_0016DDB8();
    void func_0016DDD0();

    /* 0x4 */ tCamDataPair* Data;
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
    void func_00170510(tCamTarget* targets);
    t3Vector func_00170610(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount, float* first, float* last);
    tCamShot func_001708E8(const tCamShot& before, const tCamShot& from, const tCamShot& to, const tCamShot& after,
                           float amount);
    tCamShot func_00170CA8(tCamTarget* targets, int* ended);

    /* 0x04 */ int Unknown04;      // the camera it is at
    /* 0x08 */ float Unknown08;    // how far it is to the next one, 0 to 1
    /* 0x0C */ float Unknown0C;    // the last step of that
    /* 0x10 */ t3Vector Unknown10; // the position
    /* 0x1C */ float Unknown1C;    // the speed, 0 for the path's own
    /* 0x20 */ int Unknown20;      // whether it speeds up at the start and slows down at the end (0 to 3)
    /* 0x24 */ tCamPathData* Data;
};
// One of the riders a camera scene places (descriptive name).
struct tCamSceneActor {
    /* 0x00 */ char Name[16]; // of its animation
    /* 0x10 */ int Unknown10; // whether the entry is used
    /* 0x14 */ int Who; // descriptive name: which rider it is
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C; // the stage area its position is relative to (func_001777D0's which), 0 for none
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
    int func_00172100(int index, t4Vector* position, float* angle);

    /* 0x4 */ int Unknown4;
    /* 0x8 */ tCamSceneData* Data;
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
    void func_0016DA10(int rider, bool flag, const t4Vector& position, float value);
    void func_0016DAA8();
    bool func_0016DB88();

    /* 0x04 */ tCamAnimationList* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Unknown30;
};

// One thing a camera script does at its time (descriptive name): what it is depends on Type.
struct tCamDirectorCue {
    /* 0x00 */ char Name[16];
    /* 0x10 */ int Type;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Start; // in seconds from the start of the script
    /* 0x24 */ float End;
    /* 0x28 */ int Unknown28;
};

// A camera script (descriptive name).
struct tCamDirectorData {
    /* 0x000 */ tCamDirectorCue Cues[20];
    /* 0x370 */ int Count;
};

// The camera script of a name (RTTI name; vtable 0x380200).
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name);

    /* 0x4 */ tCamDirectorData* Data;
};

// How far the camera has got in a director's list (unnamed).
struct tCamProgress {
    /* 0x00 */ float Time;
    /* 0x04 */ char Name[16];
    /* 0x14 */ int Index;
};
// The camera in each player view. Its destructor installs the cBxCamera vtable at 0xEB8.
// A region of the camera file (unnamed): the cameras for its ways in, and which riders it takes.
struct tCamRegionData : tCamData {
    /* 0x120 */ char Unknown120[15];
    /* 0x12F */ char Unknown12F[15];
    /* 0x13E */ char Unknown13E[15];
    /* 0x150 */ float Unknown150; // the radius of the region
    /* 0x154 */ int Unknown154;   // an index into cBxCamera's targets
    /* 0x158 */ int Unknown158;
    /* 0x15C */ int Unknown15C;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ int Unknown164;
    /* 0x168 */ int Unknown168;
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ short Unknown170;
    /* 0x172 */ short Unknown172;
    /* 0x174 */ int Unknown174;   // whether the region is a cylinder; a sphere if not
    /* 0x178 */ float Unknown178; // its length
    /* 0x17C */ float Unknown17C; // its turn about z
    /* 0x180 */ float Unknown180; // and about y
    /* 0x184 */ int Unknown184;   // whether the target has to be in the state func_00171500 looks at first
    /* 0x188 */ float Unknown188; // how far the target has to be from its rider's Unknown57B0.Unknown10 then
    /* 0x18C */ int Unknown18C;   // whether the target's rider has to be in state 5 or 6
    /* 0x190 */ int Unknown190;   // the stage area the position is relative to (func_001777D0's which), 0 for none
};

// The class whose vtable is at 0x00381B20 (RTTI name).
class CamRegion : public cOfflineObject {
public:
    CamRegion(const char* name);
    CamRegion(tCamRegionData* data) { Data = data; }
    int func_00171500(tCamTarget* targets);
    int func_00171610(tCamTarget* targets);
    int func_00171E28(tCamTarget* targets, tCamTarget* others, int kind);
    void func_00171ED8();

    /* 0x4 */ tCamRegionData* Data;
};

class cBxCamera {
public:
    cBxCamera();
    virtual ~cBxCamera();
    virtual void func_00177078();
    void func_00173C50(cBoarder* rider);
    cBoarder* func_00174008(); // the rider func_00173C50 set
    void func_00175C70();
    void func_00175E88(const char* name);
    void func_00175EB8(int arg);
    void func_00174C98(const char* name);
    void func_00175F50();
    void func_00176850(tCamDirectorCue* cue);
    void func_00176F38();
    void func_00177020();
    int func_00177DA8();
    int func_00177DD0();
    void func_00175DE0(const char* name, int arg);
    int func_00175E50();
    void func_001739F0();
    void func_00173A60();
    void func_00173A88();
    void func_00173A98();
    const tCamShot* func_00173C18(); // the shot at 0x42C, of the camera at 0x3368B0 when D_00337774 is set
    const tCamShot* func_00173C48();
    int func_00173E08(); // 0 to 3 from Unknown428
    void func_00173E70(int back);
    void func_00173EB0(int value);
    void func_00173EB8();
    int func_00173F60(int target);
    void func_00177DB0();
    void func_001776D0(int mode);
    void func_001776F0(int value);
    void func_00174010();
    void func_00174238();
    void func_00174888(const char* name);
    void func_00174B38();
    void func_00174C58(CamCamera& camera);
    void func_00174C70(const char* name);
    int func_00174D28(const char* from, const char* to, float amount);
    int func_00175450(const char* from, const char* to, int arg, float amount);
    int func_00175A08(const char* from, const char* to, float start, float time, float end, int type, int flag, int arg);
    void func_00175BA0(const char* name, float value, int arg);
    void func_00175CB0();
    void func_00177640(int back);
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
    /* 0x038 */ int Unknown038;
    /* 0x03C */ int Unknown03C;
    /* 0x040 */ int Unknown040;
    /* 0x044 */ int Unknown044;
    /* 0x048 */ int Unknown048;
    /* 0x04C */ tCamProgress Unknown04C;
    /* 0x064 */ tCamProgress Unknown064[16]; // the ones to return to; Unknown048 is their count
    /* 0x1E4 */ int Unknown1E4;
    /* 0x1E8 */ CamPath Unknown1E8;
    /* 0x210 */ int Unknown210;
    /* 0x214 */ CamScene Unknown214;
    /* 0x220 */ CamAnimation Resources[8];
    /* 0x420 */ int Unknown420;
    /* 0x424 */ float Unknown424;
    /* 0x428 */ int Mode;
    /* 0x42C */ tCamShot Unknown42C;
    /* 0x484 */ tCamShot Unknown484;
    /* 0x4DC */ t3Vector Unknown4DC;
    /* 0x4E8 */ tCamTarget Unknown4E8[26];
    /* 0x828 */ tCamTarget Unknown828[26];
    /* 0xB68 */ tCamTarget UnknownB68[26];
    /* 0xEA8 */ int UnknownEA8;
    /* 0xEAC */ int UnknownEAC;
    /* 0xEB0 */ int UnknownEB0;
    /* 0xEB4 */ int UnknownEB4;
    /* 0xEB8 */ // vtable pointer
};

#endif /* CAMERA_CAMERA_H */
