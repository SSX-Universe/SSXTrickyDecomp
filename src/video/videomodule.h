// Descriptive file name (the real one isn't known).
#ifndef VIDEO_VIDEOMODULE_H
#define VIDEO_VIDEOMODULE_H

#include "bx/appman.h"

class cVideoPlayer;

// The module that plays a video before a loading screen (RTTI name). Size 0x114. The members' names are descriptive.
class cVideoModule : public cGameModule {
public:
    cVideoModule(const char* path, int canSkip);
    virtual ~cVideoModule();
    virtual void Init();
    virtual int loseFocus();
    virtual int isRunning() { return Running; }
    virtual void gainFocus();
    virtual void update();
    virtual int render();

    /* 0x04 */ int Running; // from gainFocus to loseFocus
    /* 0x08 */ cVideoPlayer* Player;
    /* 0x0C */ char Path[256];
    /* 0x10C */ int CanSkip; // whether a button ends the video
    /* 0x110 */ int LoadStarted; // the next module's loading screen has been started
};

// The loading module of a video (RTTI name): it is done at once.
class cVideoLoadModule : public cLoadModule {
public:
    virtual ~cVideoLoadModule() {}
    virtual void load() {}
    virtual int continueLoad() { return 1; }
    virtual int loseFocus() { return 1; }
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow() {}
    virtual void update() {}
    virtual void render() {}
};

#endif /* VIDEO_VIDEOMODULE_H */
