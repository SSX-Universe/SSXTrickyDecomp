#ifndef PATH_PATHSYS_H
#define PATH_PATHSYS_H

#include "common.h"
#include "math/vector.h"

// What happens at a point along a path (SSX 3 name; its values aren't Tricky's: the fork type is 0x1F here).
enum tPathEventType { tPathEventType_0, tPathEventType_31 = 31 };

// An event on a path. Size 0x10.
struct tPathEventNode {
    /* 0x0 */ tPathEventType Type;
    /* 0x4 */ int Arg;
    /* 0x8 */ float ParamStart;
    /* 0xC */ float ParamEnd;
};

// A path through the track. Only the members used by decompiled code are declared. Size 0x38 with the vtable
// pointer (it sits after the members, GCC 2.x layout).
struct tAIUnknown390;

class cPath {
public:
    // One segment of the path: its direction and length. Size 0x10.
    struct tPathNode {
        /* 0x00 */ t3Vector Dir;
        /* 0x0C */ float Len;
    };

    // The vtable order is the retail one (doc/evidence/vtables_ntsc.tsv).
    // Collects the events between two distances along the path into the global list, from index; returns how many.
    // Tricky's takes extra arguments (the list and a mask of the event types it found) and has one fork type.
    virtual int getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index);
    // Whether a fork event lies between two distances along the path.
    virtual bool isForkInPath(float l, float h);
    virtual void populateDataWithDefaults(); // called before the data is read
    virtual void populateData(char* p, int id, int size); // reads one extra block of the data

    /* 0x00 */ int NumEvents;
    /* 0x04 */ tPathEventNode* Events;
    /* 0x08 */ int NumNodes;
    /* 0x0C */ t3Vector Start;
    /* 0x18 */ tPathNode* Nodes;
    /* 0x1C */ t3Vector MinBound;
    /* 0x28 */ t3Vector MaxBound;

    // Reads the path from its data; returns the bytes used (SSX 3 name).
    int initPath(char* data);
    void populateNode(char* data, tPathNode* node); // SSX 3 names
    void populateEvent(char* data, tPathEventNode* node);
    // The position at a distance along the path (SSX 3 name; the flag is cleared past the end).
    t4Vector getPathPos(float distance, bool* onPath) const;

    // The distance along the path of the point nearest to a position, which is stored with its distance from it.
    // The rider's version starts at the segment of the last call.
    float func_00197250(const t4vect& position, t4vect* nearest, float* distance);
    float func_00197478(const t4vect& position, t4vect* nearest, float* distance, tAIUnknown390* last);
    t4Vector func_00197738(float distance); // the direction there
    // Descriptive name: Returns the path's event of a type with an argument.
    tPathEventNode* findEvent(int type, int arg); // its first event of a type with an argument
    // Descriptive name: Returns the path's first event of a type.
    tPathEventNode* findEvent(int type); // its first event of a type
    // How far position is from the path's bounds along the worst axis, 0 inside them (SSX 3 name).
    float getProximity(const t4vect& position) const;
    int getNumEvents() const; // SSX 3 names
    tPathEventNode* getAllEvents();
    t4Vector getStart() const;
    // The sum of the segments' lengths.
    float getLength() const;

    // Whether the path's bounds reach into a box (compared in x and y only).
    bool isPathInBox(const t3Vector& boxMin, const t3Vector& boxMax) const;
};

// An AI rider's path. Size 0x40.
class cAIPath : public cPath {
public:
    virtual void populateDataWithDefaults();
    virtual void populateData(char* p, int id, int size);
    t4Vector getResetPos(float& dist) const; // SSX 3 names
    int getPathAttributes() const;
    int getIsResetPath() const;

    /* 0x38 */ int PathAttributes;
    /* 0x3C */ int IsResetPath;
};

// Event paths measure positions from the other end of the course. Size 0x3C.
class cEventPath : public cPath {
public:
    virtual int getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index);
    virtual bool isForkInPath(float l, float h);
    virtual void populateDataWithDefaults();
    virtual void populateData(char* p, int id, int size);

    float getBaseDistanceLeft() const; // SSX 3's cTrackPath has it

    /* 0x38 */ float BaseDistanceLeft; // the distance left to the end of the course at the path's start
};

// The course's paths (SSX 3's cPathSys, an older layout).
class cPathSys {
public:
    void loadPaths(const char* fileName); // SSX 3 names
    void purgePaths();
    cEventPath* func_001982D0(t4vect* position, float distance);
    int getNearResetPaths(const t4vect& position, cAIPath** paths, int count);
    int getNearAIPaths(const t4vect& position, cAIPath** paths, int maxPaths, int resetOnly);
    int getNearTrackPaths(const t4vect& position, cEventPath** paths, int maxPaths);
    int loadTrackPaths(char* data); // SSX 3 names
    int loadAIPaths(char* data);
    // Replay frames identify the rider's event and AI paths by index.
    // Descriptive name: Returns the main event path.
    cEventPath* getMainPath();
    // Descriptive name: Returns the start path with this index.
    cAIPath* getStartPath(int index);
    int getTrackPathIndex(cEventPath* record);
    int getAIPathIndex(cAIPath* record);
    // Descriptive name; the HUD's loop over the paths only compiles to the retail code through an inline accessor.
    int getNumTrackPaths() const { return NumTrackPaths; }

    /* 0x00 */ int NumAIPaths;
    /* 0x04 */ cAIPath* AIPaths;
    /* 0x08 */ int NumTrackPaths;
    /* 0x0C */ cEventPath* TrackPaths;
    /* 0x10 */ cEventPath* Unknown10; // one of the event paths, by an index in the data
    /* 0x14 */ cAIPath* StartPaths[6]; // by an index in the data
    /* 0x2C */ char* Data;
};
extern cPathSys gPaths;

// Copy a value out of path data (SSX 3 names).
void pathREAD_float(float* dest, const char* src);
void pathREAD_tInt32(int* dest, const char* src);
void pathREAD_t3Vector(t3Vector* dest, const char* src);

#endif /* PATH_PATHSYS_H */
