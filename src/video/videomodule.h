// Descriptive file name (the real one isn't known).
#ifndef VIDEO_VIDEOMODULE_H
#define VIDEO_VIDEOMODULE_H

#include "bx/appman.h"
#include "video/videoplayer.h"

// The module that plays a video before a loading screen (RTTI name).  Size 0x114.
class cVideoModule : public cGameModule {
public:
    cVideoModule(const char* name, int value);
    virtual ~cVideoModule();
    virtual void Init();
    virtual int unknownSlot2();
    virtual int unknownSlot3() { return Unknown04; }
    virtual void func_00182068();
    virtual void unknownSlot5();
    virtual int unknownSlot6();

    /* 0x04 */ int Unknown04;
    /* 0x08 */ cVideoPlayer* Player;
    /* 0x0C */ char Unknown0C[0x100];
    /* 0x10C */ int Unknown10C;
    /* 0x110 */ int Unknown110; // set once the next loading screen is up
};

#endif /* VIDEO_VIDEOMODULE_H */
