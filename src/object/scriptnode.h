#ifndef OBJECT_SCRIPTNODE_H
#define OBJECT_SCRIPTNODE_H

#include "common.h"
#include "intersect/intersectinfo.h"
#include "object/counternode.h"
#include "object/objunknown346488.h"
#include "object/nodereplay.h"
#include "realmem.h"
#include "replay/recordheader.h"

// A script of the script table (unnamed): a run of commands, each starting with its type and its size.
struct tScriptCommand {
    /* 0x00 */ int Type;
    /* 0x04 */ int Size;
};
// Descriptive names: what a script's command does (runCommand). 9 signals too, 18 has no known meaning.
enum tScriptCommandType {
    kScript_MakeNode = 0,
    kScript_MakeCamera = 1,
    kScript_MakeEffect = 2,
    kScript_Signal = 3,
    kScript_Wait = 4,
    kScript_Check = 5,
    kScript_AddPoints = 6,
    kScript_RunScriptOnOther = 7,
    kScript_PlaySound = 8,
    kScript_Expire = 10,
    kScript_LoseFocus = 11,
    kScript_ResetRider = 13,
    kScript_TrickMultiplier = 14,
    kScript_BoostPowerUp = 15,
    kScript_TimeBonus = 16,
    kScript_SpeedBoost = 17,
    kScript_RunScript = 21,
    kScript_ShakeCamera = 23,
    kScript_MoveRider = 24,
    kScript_AddRail = 25,
    kScript_RunScriptAlone = 26,
};

// Descriptive names: what kScript_Check asks; the script ends if it isn't so.
enum tScriptCheck {
    kScriptCheck_Speed = 0,
    kScriptCheck_Random = 1,
    kScriptCheck_IsPlayer = 2,
    kScriptCheck_IsIdle = 3,
};

// The effects of kScript_MakeEffect, after the names retail gives their memory.
enum tScriptEffect {
    kScriptEffect_Emitter = 0,
    kScriptEffect_SplinePath = 1,
    kScriptEffect_CollideEmitter = 2,
};

// Descriptive name: a command with numbers after its header. Which of them it reads, and as what, depends on its type.
struct tScriptArgCommand : tScriptCommand {
    union tArg {
        int Integer;
        float Real;
    };
    /* 0x08 */ tArg Args[3];
};
struct tScriptData {
    /* 0x00 */ int NumCommands;
    /* 0x04 */ union {
        int CommandsOffset; // resolved to a pointer
        char* Commands;
    };
};
// A script that is found by its name (descriptive name). Size 0x18.
struct tNamedScript {
    /* 0x00 */ tScriptData Script;
    /* 0x08 */ char Name[0x10];
};
// descriptive name
struct tInstanceScripts {
    /* 0x00 */ float Unknown00; // a mass; 0 for an instance that can't be pushed
    /* 0x04 */ float Unknown04; // how much of a hit's speed it gives back
    /* 0x08 */ int Flags; // the instance's flags; the high half is what it starts with (descriptive name)
    /* 0x0C */ int SurfaceType; // -1 for none
    /* 0x10 */ short Method; // how it is intersected, as in SSX 3: 1 meshes, 2 boxes, 3 sphere trees
    /* 0x12 */ short Unknown12; // an index into cCourseData's SphereTrees or PolyModelMeshes
    /* 0x14 */ short Index;
};

// The packed sphere trees or collision meshes of one list (descriptive name). Size 0xC.
struct tPackedModels {
    /* 0x0 */ union {
        int DataOffset; // resolved to a pointer
        char* Data;
    };
    /* 0x4 */ int Unknown4;
    /* 0x8 */ int Count;
};
// What the file gives a rail (descriptive name). Size 8.
struct tRailScript {
    /* 0x0 */ unsigned int Flags; // the high half is what it starts with
    /* 0x4 */ int Unknown4;
};
// The scripts of an instance, by the index getWScriptHeaderId's callers pass (0 to 4 are used); -1 for none.
// Descriptive name. Size 0x1C.
struct tInstanceScriptRow {
    /* 0x0 */ int Scripts[7];
};
// The course's .ssf file (descriptive name).
struct tCourseScripts {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ union {
        unsigned short Version; // 0x1500
        char Cookie[4];         // SSX 3's name for the same field of its files
    };
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ union {
        int IndicesOffset; // resolved to a pointer
        tInstanceScriptRow* Indices; // tInstanceScripts' Index says which row an instance has
    };
    /* 0x14 */ int NumSphereTreeLists;
    /* 0x18 */ union {
        int SphereTreeListsOffset; // resolved to a pointer
        tPackedModels* SphereTreeLists;
    };
    /* 0x1C */ int NumPolyModelLists;
    /* 0x20 */ union {
        int PolyModelListsOffset; // resolved to a pointer
        tPackedModels* PolyModelLists;
    };
    /* 0x24 */ int NumScripts;
    /* 0x28 */ union {
        int ScriptsOffset; // resolved to a pointer
        tScriptData* Scripts; // the commands follow the table
    };
    /* 0x2C */ int NumNamedScripts;
    /* 0x30 */ union {
        int NamedScriptsOffset; // resolved to a pointer
        tNamedScript* NamedScripts;
    };
    /* 0x34 */ int Unknown34;
    /* 0x38 */ union {
        int InstanceScriptsOffset; // resolved to a pointer
        tInstanceScripts* InstanceScripts;
    };
    /* 0x3C */ int NumInstances;
    /* 0x40 */ union {
        int InstanceIndicesOffset; // resolved to a pointer
        int* InstanceIndices; // for each instance its entry in InstanceScripts
    };
    /* 0x44 */ int NumRails;
    /* 0x48 */ union {
        int RailsOffset; // resolved to a pointer
        tRailScript* Rails;
    };
};

int getWScriptHeaderId(cCourseData* table, tInstanceRecord* inst, int index);
tScriptData* getWScriptScript(cCourseData* table, int script);

// What the script table (gCourseData) hands out for a script (unnamed; 0x0025FEB8 and 0x00260E68).
// Descriptive name: Returns the named script with the index, 0 without scripts or for a negative index.
tScriptData* getNamedScript(cCourseData* table, int script);

// The index of the script with this name in the script table, or -1 (unnamed).
// Descriptive name: Finds a script by its name and returns its index, -1 without one.
int findNamedScript(cCourseData* table, const char* name);
// Deletes the script nodes that play this script (unnamed).
// Descriptive name: ends the node that plays this script.
void stopScript(int script);

// Descriptive name: starts an instance's collision script, or tells the node that drives it of the hit.
void onInstanceCollide(tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
// Descriptive name: starts the script of this name, ending a node that plays it already.
void restartScript(const char* name); // fires a script event by name
// Descriptive name: ends the node that plays the script of this name.
void stopScript(const char* name);

// A script node's saved state (RTTI name), written to the replay as one piece. Size 0xB0.
class cScriptNodeState : public cReplayRecordHeader {
public:
    void write(cBxReplayFrame* data);
    void read(cBxReplayFrame* data);

    // StateSize is 0xB0 and StateMarker 0xDEADBF01 when written.
    /* 0x08 */ int Unknown38;
    /* 0x0C */ int Unknown3C;
    /* 0x10 */ float Unknown40;
    /* 0x20 */ tCollideInfo Start; // set if Flag0D0 is
    /* 0x60 */ tIntersectInfo End;
    /* 0xA0 */ int Flag0D0;
    /* 0xA4 */ int Flag0D4;
};

// A node that plays a camera/object script (RTTI name; the RTTI also lists cScriptNodeState before the sort node, but
// the state starts at 0x30 in retail, after the sort node's own members). Only what decompiled code uses is declared.
class cScriptNode : public cBxSortObjNode, public cScriptNodeState {
public:
    cScriptNode(const int bucket, const char* name, cBoarder* rider, const tCollideInfo* start,
                const tIntersectInfo* end);
    cScriptNode(const int bucket, const int script, void* unknown, cBoarder* rider, const tCollideInfo* start,
                const tIntersectInfo* end);
    cScriptNode(const int bucket, const int script, cBoarder* rider, const tCollideInfo* start,
                const tIntersectInfo* end);
    cScriptNode(const int bucket, cBxReplayFrame* data);
    virtual ~cScriptNode();
    virtual void update();
    // Descriptive name: keeps the rider and copies of the two poses the script gets.
    void setRider(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    void writeToReplayFrame(cBxReplayFrame* data);
    // Descriptive name: counts the delay down, then runs commands until one has to wait or the script ends.
    void runCommands();
    // Descriptive name: runs the current command; 1 to go on, 0 to wait, -1 to end the script.
    int runCommand();
    // Descriptive name: makes the node a command asks for, in place of the one that drives the instance.
    void makeNode(tScriptArgCommand* command);
    // Descriptive name: makes the emitter or the spline path a command asks for.
    void makeEffect(tScriptArgCommand* command);
    // Descriptive name: makes a camera node from a command.
    void makeCamera(struct tMakeCameraData* data);
    // Descriptive name: the rider the script follows.
    cBoarder* getRider() { return Rider; }
    // Descriptive name: starts a script, without a rider. Retail has one copy, behind object/scriptnode's static initialiser, and
    // the string at the start of the .rodata of every file that includes the header. In the build made of retail's asm those
    // strings are in the data already, so the body is left out there.
#ifdef SKIP_ASM
    static void startScript(int script, void* unknown) { new ("Script", 0x40000000) cScriptNode(3, script, unknown, 0, 0, 0); }
#else
    static void startScript(int script, void* unknown);
#endif

    /* 0xE0 */ tScriptData* Script; // from the script table
    // Descriptive name: The instance the script runs on, 0 for none.
    /* 0xE4 */ tInstanceRecord* Instance; // the instance the script runs on, 0 for none
    /* 0xE8 */ cBoarder* Rider;
    /* 0xEC */ int Unknown0EC;
};

#endif /* OBJECT_SCRIPTNODE_H */
