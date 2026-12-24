#ifndef FE_FE3DSTATEVIDEO_H
#define FE_FE3DSTATEVIDEO_H

#include "fe/fe3dstatebase.h"
#include "string.h"
#include "video/videoplayer.h"

// The screen that plays a video (RTTI cFE3DStateVideo).
class cFE3DStateVideo : public cFE3DState {
public:
    virtual int getStateType() { return kScreen_Video; }
    cFE3DStateVideo()
        : Player(0),
          CanSkip(1),
          NextScreen(0)
    {
    }
    virtual ~cFE3DStateVideo() {}
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onGainFocus(cFE3DState* other);
    virtual void onLoseFocus(cFE3DState* other);
    virtual void onUpdate();
    // Descriptive name: Stores the name of the video's file.
    void setFileName(const char* name) { libc__strcpy_newlib_(FileName, name); }
    // Descriptive name: Stores whether a button ends the video.
    void setCanSkip(int canSkip);
    // Descriptive name: Stores the screen that follows.
    void setNextScreen(cFE3DState* screen) { NextScreen = screen; }
    // Descriptive name: Shows the video's next picture.
    virtual void showPicture() { Player->showNextPicture(-1); }

    // Descriptive name: The video's file.
    /* 0x54 */ char FileName[256];
    // Descriptive name: What plays the video, made in the first update.
    /* 0x154 */ cVideoPlayer* Player;
    // Descriptive name: Whether a button ends the video.
    /* 0x158 */ int CanSkip;
    // Descriptive name: The screen that follows, 0 for none.
    /* 0x15C */ cFE3DState* NextScreen;
};

#endif /* FE_FE3DSTATEVIDEO_H */
