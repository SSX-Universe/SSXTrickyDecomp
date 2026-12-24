// Descriptive file name. A header of its own: retail has the inline members of this class only in path/basepath.
#ifndef PATH_BASEPATH_H
#define PATH_BASEPATH_H

#ifdef SKIP_ASM
#pragma interface
#endif

#include "common.h"
#include "math/vector.h"

// What happens at a point along a path. The type's name and most names are SSX 3's, matched by what the same functions do
// with them; the values are Tricky's own. The music sections, Checkpoint, FinishCheer and SmallRiver are descriptive names.
// The numbers left out have no known meaning.
enum tPathEventType {
    PE_Null = 0,
    PE_MusicSection1 = 2,
    PE_MusicInnerSection1 = 3,
    PE_MusicSection2 = 4,
    PE_MusicInnerSection2 = 5,
    PE_MusicSection3 = 6,
    PE_MusicInnerSection3 = 7,
    PE_FinishLine = 10,
    PE_Checkpoint = 12,
    PE_Lap = 13,
    PE_Tunnel = 14,
    PE_FinishCheer = 18,
    PE_SmallRiver = 23,
    PE_Jump = 25,
    PE_SpeedZone = 26,
    PE_Railslide = 27,
    PE_ResetZoneStart = 28,
    PE_DisableReset = 29,
    PE_ResetZoneEnd = 30,
    PE_Fork = 31,
};

// An event on a path. Size 0x10.
struct tPathEventNode {
    /* 0x0 */ tPathEventType Type;
    /* 0x4 */ int Arg;
    /* 0x8 */ float ParamStart;
    /* 0xC */ float ParamEnd;
};

// A path through the track. Only the members used by decompiled code are declared. Size 0x38 with the vtable
// pointer (it sits after the members, GCC 2.x layout).
struct tPathIntersectInfo;

class cPath {
public:
    // One segment of the path: its direction and length. Size 0x10.
    struct tPathNode {
        /* 0x00 */ t3Vector Dir;
        /* 0x0C */ float Len;
    };

    // SSX 3 names. Declared before the virtual functions: GCC writes a header's inline functions in the reverse order, and
    // retail has these three after the two empty virtual ones, getNumEvents first.
    t4Vector getStart() const { return t4Vector(Start, 1.0f); }
    tPathEventNode* getAllEvents() { return Events; }
    int getNumEvents() const { return NumEvents; }

    // The vtable order is the retail one (doc/evidence/vtables_ntsc.tsv).
    // Collects the events between two distances along the path into the global list, from index; returns how many.
    // Tricky's takes extra arguments (the list and a mask of the event types it found) and has one fork type.
    virtual int getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index);
    // Whether a fork event lies between two distances along the path.
    virtual bool isForkInPath(float l, float h);
    virtual void populateDataWithDefaults() {} // called before the data is read
    virtual void populateData(char* p, int id, int size) {} // reads one extra block of the data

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
    float intersectPath(const t4vect& position, t4vect* nearest, float* distance);
    float intersectPath(const t4vect& position, t4vect* nearest, float* distance, tPathIntersectInfo* last);
    t4Vector getPathHeading(float distance); // the direction there
    // Descriptive name: Returns the path's event of a type with an argument.
    tPathEventNode* findEvent(int type, int arg); // its first event of a type with an argument
    // Descriptive name: Returns the path's first event of a type.
    tPathEventNode* findEvent(int type); // its first event of a type
    // How far position is from the path's bounds along the worst axis, 0 inside them (SSX 3 name).
    float getProximity(const t4vect& position) const;
    // The sum of the segments' lengths.
    float getLength() const;

    // Whether the path's bounds reach into a box (compared in x and y only).
    bool isPathInBox(const t3Vector& boxMin, const t3Vector& boxMax) const;
};

#endif /* PATH_BASEPATH_H */
