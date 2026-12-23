#ifndef CAMERA_CAMDIRECTOR_H
#define CAMERA_CAMDIRECTOR_H

#include "camera/camera.h"

// The camera scripts. Descriptive file name.
// One thing a camera script does at its time (descriptive name): what it is depends on Type.
struct tCamDirectorCue {
    /* 0x00 */ char Name[16];
    /* 0x10 */ int Type;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Start; // in seconds from the start of the script
    /* 0x24 */ float End;
    /* 0x28 */ int Unknown28;
};

// A camera script (descriptive name).
struct tCamDirectorData {
    /* 0x000 */ tCamDirectorCue Cues[20];
    /* 0x370 */ int Count;
};

// The camera script of a name (RTTI name; vtable 0x380200).
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name);

    /* 0x4 */ tCamDirectorData* Data;
};

#endif /* CAMERA_CAMDIRECTOR_H */
