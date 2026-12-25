#ifndef PATHI_H
#define PATHI_H

// EA PathFinder's internals (lib/path/pathdebug and lib/path/pathfinder), an older version of the library in SSX 3's
// src/lib/path. Struct and member names are SSX 3's where the use agrees; the PATHI_ names too.

#include "path.h"
#include "pathxsnd.h"

// The library's sizes. Descriptive names.
#define PATH_MAXPROJECTS 4
#define PATH_MAXTRACKS 24
#define PATH_MAXEVENTS 16

// Track handles and masks: a project's bit, all of the projects' and all of the tracks'. Descriptive names.
#define PROJECTBIT(project) (0x1000000 << (project))
#define PATH_ALLPROJECTS 0x0F000000
#define PATH_ALLTRACKS 0x00FFFFFF

// What the functions return for an error. Descriptive names.
#define PATHERR_NOTRACK -8
#define PATHERR_TRACKEXISTS -13
#define PATHERR_NOTREADY -18 // not started, or busy with a project

// A track with a latency below this is serviced by the timer too, and plays its nodes in parts. In ms; descriptive name.
#define PATH_LOWLATENCY 50

// The path map's Magic ("PFDx") and Version. Descriptive names.
#define PATHMAP_MAGIC 0x50464478
#define PATHMAP_VERSION 0x103

// PATHFINDNODE::Sample of the nodes without one. Descriptive names.
#define PATHSAMPLE_CONTROL 0 // the game is told that the track passes it
#define PATHSAMPLE_LOOP -1   // sets the track's loop count

// PATHFINDNODE::Section: the event table's column, and a flag. Descriptive names.
#define PATHSECTION_COLUMN 0x7F
#define PATHSECTION_NORETURN 0x80 // no event returns from this node

// PATHFINDNODE::Sync, when it isn't a number of beats. Descriptive names.
#define PATHSYNC_NONE 0
#define PATHSYNC_END 0x7F // the next node ends together with the master track's
#define PATHSYNC_PART -1  // the next node goes on at the master track's position, in its next part

// PathLevel::Flags. Descriptive names.
#define PATHLEVEL_PLAY 0x1 // go to Node
#define PATHLEVEL_STOP 0x2 // the same, but the track stops when the event is taken back
#define PATHLEVEL_NORETURN 0x4
#define PATHLEVEL_FADE 0x40
#define PATHLEVEL_IMMEDIATE 0x80

// A branch of a node: the controller range that takes it and the node it leads to.
typedef struct PATHFINDBRANCH {
    /* 0x0 */ signed char Low;
    /* 0x1 */ signed char High;
    /* 0x2 */ short Node;
} PATHFINDBRANCH;

// A node of the path map.
typedef struct PATHFINDNODE {
    /* 0x0 */ short Sample; // the stream record, from 1, or PATHSAMPLE_...
    /* 0x2 */ unsigned char Track;
    /* 0x3 */ unsigned char Section; // PATHSECTION_...
    /* 0x4 */ unsigned char Beats;   // beats in each bar
    /* 0x5 */ unsigned char Bars;    // parts of the node, 0 when it isn't divided
    /* 0x6 */ unsigned char Sync;    // how the next node waits for this one: PATHSYNC_... or beats
    /* 0x7 */ unsigned char SyncStep;
    /* 0x8 */ unsigned char SyncStart; // from 1
    /* 0x9 */ unsigned char LoopCount;
    /* 0xA */ unsigned char Route; // the route list, from 1; 0 for none
    /* 0xB */ unsigned char NumBranches;
    /* 0xC */ PATHFINDBRANCH Branches[1]; // NumBranches of them
} PATHFINDNODE;

// A node's stream record.
typedef struct PathStreamRecord {
    /* 0x0 */ int ByteOffset;
    /* 0x4 */ int Duration;
} PathStreamRecord;

// The head of the path map data; the node offsets follow it.
typedef struct PathMapHeader {
    /* 0x00 */ int Magic; // PATHMAP_MAGIC
    /* 0x04 */ unsigned short Version; // PATHMAP_VERSION
    /* 0x06 */ char Unknown06[6]; // nothing reads it
    /* 0x0C */ unsigned char Project;
    /* 0x0D */ unsigned char NumTracks;
    /* 0x0E */ unsigned char NumSections;
    /* 0x0F */ unsigned char NumEvents;
    /* 0x10 */ unsigned char NumLevels;
    /* 0x11 */ unsigned char NumRoutes;
    /* 0x12 */ unsigned short NumNodes;
    /* 0x14 */ char Unknown14[0x10]; // nothing reads it
    /* 0x24 */ short NodeOffsets[1]; // NumNodes of them, in words
} PathMapHeader;

// What an event does to a track: its level and the node it goes to.
typedef struct PathLevel {
    /* 0x0 */ signed char Level; // negative: unchanged
    /* 0x1 */ signed char Flags; // PATHLEVEL_...
    /* 0x2 */ short Node;          // negative when none
} PathLevel;

// A posted event. Size 0x14. Member names descriptive.
typedef struct PATHEVENT {
    /* 0x00 */ short Id; // the event's number, or ~node for PATH_branchto
    /* 0x02 */ signed char Priority;
    /* 0x03 */ signed char Immediate;
    /* 0x04 */ int Track;           // the track whose end it waits for
    /* 0x08 */ unsigned int Time;   // when it is due; 0 when not known yet
    /* 0x0C */ unsigned int EndTime;
    /* 0x10 */ int Tracks;          // the tracks that are done with it; 0 when the slot is free, -1 when all are
} PATHEVENT;

// A track's queued stream request. Size 0xC.
typedef struct PATHREQUEST {
    /* 0x0 */ int Node;
    /* 0x4 */ int Part;
    /* 0x8 */ int Request;
} PATHREQUEST;

// One track of a project. Size 0xD8. A track lives at the start of the memory PATH_createstream is given, followed by
// its request records and then the stream's own memory.
typedef struct PATHTRACK {
    /* 0x00 */ unsigned char Track; // its number in the project
    /* 0x01 */ unsigned char Controller;
    /* 0x02 */ signed char Paused;
    /* 0x03 */ char Unknown03; // nothing uses it
    /* 0x04 */ signed char Volume; // percent
    /* 0x05 */ signed char LoopCount;
    /* 0x06 */ signed char Part;   // the next part of the node, 0 when it isn't divided
    /* 0x07 */ char Unknown07; // only set to 0
    /* 0x08 */ unsigned char NumRequests;
    /* 0x09 */ unsigned char NextRequest;
    /* 0x0A */ unsigned short Latency; // in ms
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
} PATHTRACK;

// One project's state. Size 0x1D4.
typedef struct PATHPROJECT {
    /* 0x000 */ int MasterTrack;    // the playing track with the largest latency (-1: none)
    /* 0x004 */ int MasterPosition; // and its latency
    /* 0x008 */ int ServiceStep;    // the service period of the task (PATHI_servicetask), in ms
    /* 0x00C */ int ServiceStepB;   // and of the timer callback (PATHI_servicetimer)
    /* 0x010 */ unsigned char DefaultController;
    /* 0x014 */ PathMapHeader* Map; // 0 while the slot is free
    /* 0x018 */ short* NodeOffsets; // each node's offset in the map, in words
    /* 0x01C */ PATHFINDNODE* Nodes;
    /* 0x020 */ unsigned char* EventLevels; // by track, event and section: an index in Levels
    /* 0x024 */ PathLevel* Levels;
    /* 0x028 */ int* RouteOffsets;  // in words
    /* 0x02C */ int* TrackOffsets;  // in words
    /* 0x030 */ PathStreamRecord* StreamRecords;
    /* 0x034 */ PATHEVENT Events[PATH_MAXEVENTS]; // the first is the one being serviced
    /* 0x174 */ PATHTRACK* Tracks[PATH_MAXTRACKS];
} PATHPROJECT;

// Defined in a .c file.
#ifdef __cplusplus
extern "C" {
#endif
extern PATHPROJECT* pfstate; // the selected project
extern void (*songprogress)(int project, int node); // told each control node a track passes
extern signed char inited; // set once the library is up
extern signed char paused; // PATH_pause has paused the whole library
extern signed char volscale; // the volume percent new tracks get
extern signed char pflock; // the selected project's number, -1 when none is
extern PATHPROJECT pfstates[PATH_MAXPROJECTS];
extern char* pathlibauthor; // the author string, "PATHAUTH: ... v11S"; descriptive name
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void PATHI_error(const char* format, ...);
void PATHI_printf(char* format, ...); // these two do nothing in this build
void PATHI_debugprintf(char* format, ...);
int PATHI_init(void);
char* PATH_version(void);
int PATHI_switchproject(int index);
PATHTRACK* PATHI_gettrackptr(unsigned int trackhandle);
int PATHI_sampleoffset(int index);
short PATHI_nextnode(short node, unsigned char selector);
short PATHI_enternode(short current, short target, unsigned char selector);
int PATHI_routenode(int index, int node);
void PATHI_seeknextnode(int index);
int PATHI_queuenode(PATHTRACK* track, signed char purge);
int PATHI_calcwaitbeat(PATHFINDNODE* target, PATHFINDNODE* node, int* wait);
void PATHI_servicetask(void);
void PATHI_servicetimer(void);

int PATHI_serviceevent(int index); // runs the first event on a track
// The names of these four are descriptive.
void PATHI_settrackvolumes(int tracks);
short PATHI_lookupevent(short event, short track, PathLevel* level); // what an event does to a track
short PATHI_eventnode(short event, PATHTRACK* track, PathLevel* level);
void PATHI_undoevent(short event); // takes the tracks back from an event

void libc__exit(int status) __attribute__((noreturn));

// The game's side (sound/musicsys) takes the patch as signed: C names don't show it (SSX 3's two sides differ too).
int pathxSND_play(int index, int priority, const char* name, unsigned int key, signed char volume, unsigned char patch,
                  signed char purge);

#ifdef __cplusplus
}
#endif

#endif // PATHI_H
