#ifndef FE_FE3DSTATEVIDEO_H
#define FE_FE3DSTATEVIDEO_H

#include "fe/fe3dstatebase.h"
#include "string.h"
#include "video/videoplayer.h"

// The screen that plays a video (RTTI cFE3DStateVideo).
class cFE3DStateVideo : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return 12; }
    cFE3DStateVideo()
        : Unknown154(0),
          Unknown158(1),
          Unknown15C(0)
    {
    }
    virtual ~cFE3DStateVideo() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called when the state is popped; deletes the widgets.
    virtual void onDestroyScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    virtual void onLoseFocus(cFE3DState* other);
    // Descriptive name: Called every frame on the top state by the stack's update.
    virtual void onUpdate();
    // Descriptive name: Stores the name of the video's file.
    void setFileName(const char* value) { libc__strcpy_newlib_(Unknown54, value); }
    void func_002ABA70(int value);
    // Sets the screen that follows. Retail's copy is among the unit's inline functions, and cFE3D::gainFocus has it in
    // line.
    void func_002ABB50(cFE3DState* value) { Unknown15C = value; }
    virtual void unknownSlot27() { Unknown154->unknownSlot3(-1); }

    /* 0x54 */ char Unknown54[0x100];
    /* 0x154 */ cVideoPlayer* Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ cFE3DState* Unknown15C; // the screen that follows
};

#endif /* FE_FE3DSTATEVIDEO_H */
