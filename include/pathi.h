#ifndef PATHI_H
#define PATHI_H

// EA PathFinder's internals (lib/path/pathdebug and _Unknown/tu_002BECA0), an older version of the library in SSX 3's
// src/lib/path. Struct and member names are SSX 3's where the use agrees; the PATHI_ names too.

#include "path.h"

struct SNDPLAYOPTS;

// A branch of a node: the controller range that takes it and the node it leads to.
struct PATHFINDBRANCH {
    /* 0x0 */ signed char Low;
    /* 0x1 */ signed char High;
    /* 0x2 */ short Node;
};

// A node of the path map.
struct PATHFINDNODE {
    /* 0x0 */ short Sample; // the stream record, from 1; 0 or less for control nodes
    /* 0x2 */ unsigned char Track;
    /* 0x3 */ unsigned char Section; // the low 7 bits pick the event table's column; bit 7 is a flag
    /* 0x4 */ unsigned char Beats;   // beats in each bar
    /* 0x5 */ unsigned char Bars;    // parts of the node, 0 when it isn't divided
    /* 0x6 */ unsigned char Sync;    // how the next node waits for this one: 0 not at all, 0xFF and 0x7F are special
    /* 0x7 */ unsigned char SyncStep;
    /* 0x8 */ unsigned char SyncStart; // from 1
    /* 0x9 */ unsigned char LoopCount;
    /* 0xA */ unsigned char Route; // the route list, from 1; 0 for none
    /* 0xB */ unsigned char NumBranches;
    /* 0xC */ PATHFINDBRANCH Branches[1]; // NumBranches of them
};

// A node's stream record.
struct PathStreamRecord {
    /* 0x0 */ int ByteOffset;
    /* 0x4 */ int Duration;
};

// The head of the path map data; the node offsets follow it.
struct PathMapHeader {
    /* 0x00 */ int Magic; // 0x50464478
    /* 0x04 */ unsigned short Version; // 0x103
    /* 0x06 */ char Unknown06[6];
    /* 0x0C */ unsigned char Project;
    /* 0x0D */ unsigned char NumTracks;
    /* 0x0E */ unsigned char NumSections;
    /* 0x0F */ unsigned char NumEvents;
    /* 0x10 */ unsigned char NumLevels;
    /* 0x11 */ unsigned char NumRoutes;
    /* 0x12 */ unsigned short NumNodes;
    /* 0x14 */ char Unknown14[0x10];
    /* 0x24 */ short NodeOffsets[1]; // NumNodes of them, in words
};

// What an event does to a track: its level and the node it goes to.
struct PathLevel {
    /* 0x0 */ signed char Level; // negative: unchanged
    /* 0x1 */ signed char Flags; // 1 and 2: go to Node (2 stops afterwards), 4, 0x40: fade, 0x80
    /* 0x2 */ short Node;          // negative when none
};

// A posted event. Size 0x14. Member names descriptive.
struct PATHEVENT {
    /* 0x00 */ short Id; // the event's number, or ~node for PATH_branchto
    /* 0x02 */ signed char Priority;
    /* 0x03 */ signed char Immediate;
    /* 0x04 */ int Track;           // the track whose end it waits for
    /* 0x08 */ unsigned int Time;   // when it is due; 0 when not known yet
    /* 0x0C */ unsigned int EndTime;
    /* 0x10 */ int Tracks;          // the tracks that are done with it; 0 when the slot is free, -1 when all are
};

// A track's queued stream request. Size 0xC.
struct PATHREQUEST {
    /* 0x0 */ int Node;
    /* 0x4 */ int Part;
    /* 0x8 */ int Request;
};

// One track of a project. Size 0xD8. A track lives at the start of the memory PATH_createstream is given, followed by
// its request records and then the stream's own memory.
struct PATHTRACK {
    /* 0x00 */ unsigned char Track; // its number in the project
    /* 0x01 */ unsigned char Controller;
    /* 0x02 */ signed char Paused;
    /* 0x03 */ char Unknown03;
    /* 0x04 */ signed char Volume; // percent
    /* 0x05 */ signed char LoopCount;
    /* 0x06 */ signed char Part;   // the next part of the node, 0 when it isn't divided
    /* 0x07 */ char Unknown07;
    /* 0x08 */ unsigned char NumRequests;
    /* 0x09 */ unsigned char NextRequest;
    /* 0x0A */ unsigned short Latency; // in ms; under 50 the timer callback services the track
    /* 0x0C */ short LoopNode;         // the node being looped, -1 when none
    /* 0x0E */ short Event;            // the event to return from, -1 when none
    /* 0x10 */ PATHFINDNODE* NextNode;
    /* 0x14 */ PathLevel Levels[3];    // the current one, the one to return to, and one unused here
    /* 0x20 */ int PartLength;
    /* 0x24 */ int EndTime;   // when to queue the next node; 0 when not known
    /* 0x28 */ int StartTime; // when to release the queued node's hold; 0 when none
    /* 0x2C */ int Sound;     // the slot in the game's player table
    /* 0x30 */ int Request;   // the last stream request
    /* 0x34 */ char Path[0x80];
    /* 0xB4 */ char Name[0x20];
    /* 0xD4 */ PATHREQUEST* Requests;
};

// One project's state. Size 0x1D4.
struct PATHPROJECT {
    /* 0x000 */ int MasterTrack;    // the playing track with the largest latency (-1: none)
    /* 0x004 */ int MasterPosition; // and its latency
    /* 0x008 */ int ServiceStep;    // the service period of the task (PATHI_servicetask), in ms
    /* 0x00C */ int ServiceStepB;   // and of the timer callback (PATHI_servicetimer)
    /* 0x010 */ unsigned char DefaultController;
    /* 0x011 */ char Unknown011[3];
    /* 0x014 */ PathMapHeader* Map; // 0 while the slot is free
    /* 0x018 */ short* NodeOffsets; // each node's offset in the map, in words
    /* 0x01C */ PATHFINDNODE* Nodes;
    /* 0x020 */ unsigned char* EventLevels; // by track, event and section: an index in Levels
    /* 0x024 */ PathLevel* Levels;
    /* 0x028 */ int* RouteOffsets;  // in words
    /* 0x02C */ int* TrackOffsets;  // in words
    /* 0x030 */ PathStreamRecord* StreamRecords;
    /* 0x034 */ PATHEVENT Events[16];
    /* 0x174 */ PATHTRACK* Tracks[24];
};

extern PATHPROJECT* D_003495C8;             // the selected project (SSX 3's pfstate)
extern void (*D_003495CC)(int project, int node); // told each control node a track passes (songprogress)
extern signed char D_003495D0;              // set once the library is up (inited)
extern signed char D_003495D1;              // paused
extern signed char D_003495D2;              // the volume percent new tracks get (volscale)
extern signed char D_003495D3;              // the selected project's number, -1 when none is (pflock)
extern PATHPROJECT D_003495E0[4];           // pfstates
extern char* D_00349D30;                    // the author string, "PATHAUTH: ... v11S" (SSX 3's pathlibauthor)

void PATHI_error(const char* format, ...);
int PATHI_init(void);
char* PATH_version(void);
int PATHI_switchproject(int index);
PATHTRACK* PATHI_gettrackptr(unsigned int trackhandle);
int PATHI_sampleoffset(int index);
short PATHI_nextnode(short node, unsigned char selector);
short PATHI_enternode(short current, short target, unsigned char selector);
int PATHI_routenode(int index, int value);
void PATHI_seeknextnode(int index);
int PATHI_queuenode(PATHTRACK* track, signed char purge);
int PATHI_calcwaitbeat(PATHFINDNODE* target, PATHFINDNODE* node, int* wait);
void PATHI_servicetask(void);
void PATHI_servicetimer(void);

extern "C" {
void func_002BEF08(int tracks); // sets the volume of the tracks a mask selects
short func_002BF320(short event, short track, PathLevel* level); // what an event does to a track
short func_002BF490(short event, PATHTRACK* track, PathLevel* level);
int func_002BF508(int index); // runs the first event on a track
void func_002BFA78(short event); // takes the tracks back from an event
void func_002F5450(int status) __attribute__((noreturn)); // the C library's exit

// The game's side (sound/musicsys) takes the patch as signed: C names don't show it (SSX 3's two sides differ too).
int pathxSND_play(int index, int priority, const char* name, unsigned int key, signed char volume, unsigned char patch,
                  signed char purge);
}

// The game's side (sound/musicsys).
int func_00223158();                         // the time in ms
int func_002231A8(int requests, int priority); // the memory a stream needs
void func_00223450(int index);               // closes a player
int func_002234E0(int index);                // whether it can take a request
int func_002235A0(int index);                // the time left in its queue
void func_00223648(int (*timerCallback)(), void (*callback)(), void (*shutdown)());
void func_00223710();
void func_00223A90(int index, int hold);
int func_00223AC0(int index, int value, int time); // fades a player's volume
int func_00223B70(int index, int value);           // sets it
int func_00223B78(int index, signed char pause);
int func_00223C40(int index); // stops a player
int func_002231D8(const char* path, SNDPLAYOPTS* opts, int requests, int maxchunks, void* mem, int size); // opens a player
int func_00223780(int index, int* played, int* left);

#endif // PATHI_H
