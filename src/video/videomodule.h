// Descriptive file name (the real one isn't known).
#ifndef VIDEO_VIDEOMODULE_H
#define VIDEO_VIDEOMODULE_H

#include "bx/appman.h"

class cVideoPlayer;

// The module that plays a video before a loading screen (RTTI name).  Size 0x114.
class cVideoModule : public cGameModule {
public:
    cVideoModule(const char* name, int value);
    virtual ~cVideoModule();
    virtual void Init();
    virtual int unknownSlot2();
    virtual int unknownSlot3() { return Unknown04; }
    virtual void gainFocus();
    virtual void unknownSlot5();
    virtual int unknownSlot6();

    /* 0x04 */ int Unknown04;
    /* 0x08 */ cVideoPlayer* Player;
    /* 0x0C */ char Unknown0C[0x100];
    /* 0x10C */ int Unknown10C;
    /* 0x110 */ int Unknown110; // set once the next loading screen is up
};

// The loading module of a video (RTTI name): it is done at once.
class cVideoLoadModule : public cLoadModule {
public:
    virtual ~cVideoLoadModule() {}
    virtual void unknownSlot1() {}
    virtual int unknownSlot2() { return 1; }
    virtual int unknownSlot3() { return 1; }
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow() {}
    virtual void unknownSlot5() {}
    virtual void unknownSlot6() {}
};

#endif /* VIDEO_VIDEOMODULE_H */
