#ifndef OBJECT_SCRIPTNODE_H
#define OBJECT_SCRIPTNODE_H

#include "common.h"
#include "object/counternode.h"
#include "object/objunknown346488.h"
#include "object/nodereplay.h"
#include "replay/recordheader.h"

// A pose's pointer is saved relative to its table (descriptive names).
inline void makeRelative(tScriptPose& pose)
{
    pose.Unknown30 = reinterpret_cast<void*>(reinterpret_cast<int>(pose.Unknown30) -
                                             reinterpret_cast<int>(D_00346488.SphereTrees));
}
inline void makeAbsolute(tScriptPose& pose)
{
    pose.Unknown30 = reinterpret_cast<void*>(reinterpret_cast<int>(D_00346488.SphereTrees) +
                                             reinterpret_cast<int>(pose.Unknown30));
}

// A script of the script table (unnamed): a run of commands, each starting with its type and its size.
struct tScriptCommand {
    /* 0x00 */ int Type;
    /* 0x04 */ int Size;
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
    /* 0x12 */ short Unknown12; // an index into cObjUnknown346488's SphereTrees or PolyModelMeshes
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
// The scripts of an instance, by the index func_0025FE78's callers pass (0 to 4 are used); -1 for none.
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

int func_0025FE78(cObjUnknown346488* table, tInstanceRecord* inst, int index);
tScriptData* func_0025FEB8(cObjUnknown346488* table, int script);

// What the script table (D_00346488) hands out for a script (unnamed; 0x0025FEB8 and 0x00260E68).
tScriptData* func_00260E68(cObjUnknown346488* table, int script);

// The index of the script with this name in the script table, or -1 (unnamed).
int func_00260DD8(cObjUnknown346488* table, const char* name);
// Deletes the script nodes that play this script (unnamed).
void func_0013BBC0(int script);

void func_0013BD40(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
void func_0013BAD8(const char* name); // fires a script event by name
void func_0013BB88(const char* name);
void func_0013D538(int script, void* unknown);

// A script node's saved state (RTTI name), written to the replay as one piece. Size 0xB0.
class cScriptNodeState : public cReplayRecordHeader {
public:
    void write(cBxReplayFrame* data)
    {
        makeRelative(End);
        StateSize = sizeof(cScriptNodeState);
        StateMarker = 0xDEADBF01;
        data->write(reinterpret_cast<const char*>(this), sizeof(cScriptNodeState));
        makeAbsolute(End);
    }
    void read(cBxReplayFrame* data)
    {
        data->read(reinterpret_cast<char*>(this), sizeof(cScriptNodeState));
        makeAbsolute(End);
    }

    // StateSize is 0xB0 and StateMarker 0xDEADBF01 when written.
    /* 0x08 */ int Unknown38;
    /* 0x0C */ int Unknown3C;
    /* 0x10 */ float Unknown40;
    /* 0x20 */ tScriptPose Start; // set if Flag0D0 is
    /* 0x60 */ tScriptPose End;
    /* 0xA0 */ int Flag0D0;
    /* 0xA4 */ int Flag0D4;
};

// A node that plays a camera/object script (RTTI name; the RTTI also lists cScriptNodeState before the sort node, but
// the state starts at 0x30 in retail, after the sort node's own members). Only what decompiled code uses is declared.
class cScriptNode : public cBxSortObjNode, public cScriptNodeState {
public:
    cScriptNode(const int bucket, const char* name, tScriptRider* rider, const tScriptPose* start,
                const tScriptPose* end);
    cScriptNode(const int bucket, const int script, void* unknown, tScriptRider* rider, const tScriptPose* start,
                const tScriptPose* end);
    cScriptNode(const int bucket, const int script, tScriptRider* rider, const tScriptPose* start,
                const tScriptPose* end);
    cScriptNode(const int bucket, cBxReplayFrame* data);
    virtual ~cScriptNode();
    virtual void update();
    void func_0013BA30(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end);
    void writeToReplayFrame(cBxReplayFrame* data);
    void func_0013BE78();
    int func_0013BFD0();
    void func_0013C5D0(tScriptArgCommand* command);
    void func_0013D130(tScriptArgCommand* command);
    void func_0013D0B8(struct tMakeCameraData* data);
    tScriptRider* func_0013D5C8();

    /* 0xE0 */ tScriptData* Script; // from the script table
    /* 0xE4 */ tInstanceRecord* Unknown0E4; // the instance the script runs on, 0 for none
    /* 0xE8 */ tScriptRider* Rider;
    /* 0xEC */ int Unknown0EC;
};

#endif /* OBJECT_SCRIPTNODE_H */
