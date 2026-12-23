#ifndef TU_002AB860_H
#define TU_002AB860_H
#pragma interface

#include "fe/fe3dstate.h"
#include "video/videoplayer.h"

// The screen that plays a video (RTTI cFE3DStateVideo).
class cFE3DStateVideo : public cFE3DState {
public:
    cFE3DStateVideo()
        : Unknown154(0),
          Unknown158(1),
          Unknown15C(0)
    {
    }
    virtual ~cFE3DStateVideo();
    virtual int func_00276430();
    virtual void func_00276460();
    virtual void func_002717E8();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00275148();
    virtual void unknownSlot27();
    void func_002ABA70(int value);
    // Sets the screen that follows. Retail's copy is among the unit's inline functions, and cFE3D::func_00182068 has it in
    // line; it only matches when 0x15C has the type of cFE3D's own pointer to this screen (UnknownF8).
    void func_002ABB50(cFE3DState* value) { Unknown15C = static_cast<cFE3DStateVideo*>(value); }
    void func_002ABB58(const char* value);

    /* 0x54 */ char Unknown54[0x100];
    /* 0x154 */ cVideoPlayer* Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ cFE3DStateVideo* Unknown15C; // the screen that follows
};

#endif /* TU_002AB860_H */
