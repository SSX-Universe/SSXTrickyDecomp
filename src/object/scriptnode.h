#ifndef OBJECT_SCRIPTNODE_H
#define OBJECT_SCRIPTNODE_H

#include "common.h"
#include "object/counternode.h"
#include "object/objunknown346488.h"
#include "object/nodereplay.h"

// A rider the script follows (unnamed; the game's rider list holds them).
struct tScriptRider {
    /* 0x000 */ char Unknown000[0x460];
    /* 0x460 */ int Index; // written to the replay in place of the pointer
};
// The pose a script starts from or ends at (unnamed, 0x40 bytes); one pointer in it is made relative when saved.
struct tScriptPose {
    // The pointer is saved relative to its table (descriptive names).
    void makeRelative() { Unknown30 = reinterpret_cast<void*>(reinterpret_cast<int>(Unknown30) - D_00346488.PoseBase); }
    void makeAbsolute() { Unknown30 = reinterpret_cast<void*>(D_00346488.PoseBase + reinterpret_cast<int>(Unknown30)); }

    /* 0x00 */ t4Vector Unknown00; // where a collide emitter starts
    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ t4Vector Unknown20; // its direction
    /* 0x30 */ void* Unknown30; // into the table at PoseBase
    /* 0x34 */ char Unknown34[0xC];
};

// A script of the script table (unnamed): a run of commands, each starting with its type and its size.
struct tScriptCommand {
    /* 0x00 */ int Type;
    /* 0x04 */ int Size;
};
struct tScriptData {
    /* 0x00 */ int NumCommands;
    /* 0x04 */ char* Commands;
};
// descriptive name
struct tInstanceScripts {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ short Index;
};

// descriptive name
struct tCourseScripts {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int (*Indices)[7];
    /* 0x14 */ char Unknown14[0x14];
    /* 0x28 */ tScriptData* Scripts;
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
void func_0013BAD8(const char* name);
void func_0013BB88(const char* name);
void func_0013D538(int script, void* unknown);

// A script node's saved state (RTTI name), written to the replay as one piece. Size 0xB0.
class cScriptNodeState {
public:
    void write(cBxReplayFrame* data)
    {
        End.makeRelative();
        StateSize = sizeof(cScriptNodeState);
        StateMarker = 0xDEADBF01;
        data->write(reinterpret_cast<const char*>(this), sizeof(cScriptNodeState));
        End.makeAbsolute();
    }
    void read(cBxReplayFrame* data)
    {
        data->read(reinterpret_cast<char*>(this), sizeof(cScriptNodeState));
        End.makeAbsolute();
    }

    /* 0x00 */ int StateSize; // 0xB0 when written
    /* 0x04 */ int StateMarker; // 0xDEADBF01 when written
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
    void func_0013D0B8(struct tMakeCameraData* data);

    /* 0xE0 */ tScriptData* Script; // from the script table
    /* 0xE4 */ cAIUnknownRefItem* Unknown0E4;
    /* 0xE8 */ tScriptRider* Rider;
    /* 0xEC */ int Unknown0EC;
};

#endif /* OBJECT_SCRIPTNODE_H */
