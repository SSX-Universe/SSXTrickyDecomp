// Descriptive file name. A header of its own: retail has the inline members of this class only in the unit at 0x196990.
#ifndef PATH_EVENTPATH_H
#define PATH_EVENTPATH_H

#ifdef SKIP_ASM
#pragma interface
#endif

#include "path/basepath.h"

// Event paths measure positions from the other end of the course. Size 0x3C.
class cEventPath : public cPath {
public:
    virtual int getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index);
    virtual bool isForkInPath(float l, float h);
    virtual void populateDataWithDefaults();
    virtual void populateData(char* p, int id, int size);

    float getBaseDistanceLeft() const { return BaseDistanceLeft; } // SSX 3's cTrackPath has it

    /* 0x38 */ float BaseDistanceLeft; // the distance left to the end of the course at the path's start
};

#endif /* PATH_EVENTPATH_H */
