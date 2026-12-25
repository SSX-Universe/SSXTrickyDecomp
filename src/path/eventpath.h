// Descriptive file name. A header of its own, so that one file only writes the inline functions.
#ifndef PATH_EVENTPATH_H
#define PATH_EVENTPATH_H

#ifdef SKIP_ASM
#pragma interface
#endif

#include "path/basepath.h"

// Event paths measure positions from the other end of the course. Size 0x3C.
class cEventPath : public cPath {
public:
    virtual int getEventsInRange(float start, float end, tPathEventNode*** list, int* typeMask, int index);
    virtual bool isForkInPath(float start, float end);
    virtual void populateDataWithDefaults();
    virtual void populateData(char* data, int type, int size);

    float getBaseDistanceLeft() const { return BaseDistanceLeft; } // SSX 3's cTrackPath has it

    /* 0x38 */ float BaseDistanceLeft; // the distance left to the end of the course at the path's start
};

#endif /* PATH_EVENTPATH_H */
