#ifndef PATH_PATHSYS_H
#define PATH_PATHSYS_H

#include "path/aipath.h"
#include "path/eventpath.h"

// The course's paths (SSX 3's cPathSys, an older layout).
class cPathSys {
public:
    void loadPaths(const char* fileName); // SSX 3 names
    void purgePaths();
    // Descriptive name: the first path that reaches a distance from the end of the course, with the position there.
    cEventPath* findTrackPathAt(t4vect* position, float distance);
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
