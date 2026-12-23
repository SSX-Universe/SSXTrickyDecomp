// Descriptive file name. A header of its own: retail has the inline members of this class only in path/aipath.
#ifndef PATH_AIPATH_H
#define PATH_AIPATH_H

#ifdef SKIP_ASM
#pragma interface
#endif

#include "path/basepath.h"

// An AI rider's path. Size 0x40.
class cAIPath : public cPath {
public:
    virtual void populateDataWithDefaults();
    virtual void populateData(char* p, int id, int size);
    t4Vector getResetPos(float& dist) const; // SSX 3 names
    int getPathAttributes() const { return PathAttributes; }
    int getIsResetPath() const { return IsResetPath; }

    /* 0x38 */ int PathAttributes;
    /* 0x3C */ int IsResetPath;
};

#endif /* PATH_AIPATH_H */
