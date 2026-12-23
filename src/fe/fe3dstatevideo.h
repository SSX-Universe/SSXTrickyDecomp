#ifndef FE_FE3DSTATEVIDEO_H
#define FE_FE3DSTATEVIDEO_H

#include "fe/fe3dstatebase.h"

class cVideoPlayer;

// The front end's movie screen. Its functions are in _Unknown/tu_002AB860.
class cFE3DStateVideo : public cFE3DState {
public:
    // Only seen inlined in cFE3D's functions.
    cFE3DStateVideo()
    {
        Unknown154 = 0;
        Unknown158 = 1;
        Unknown15C = 0;
    }
    virtual ~cFE3DStateVideo();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00275148();
    virtual void unknownSlot27();
    void func_002ABA70(int value);
    void func_002ABB50(int value);
    void func_002ABB58(const char* value);

    /* 0x54 */ char Unknown54[0x100];
    /* 0x154 */ cVideoPlayer* Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ cFE3DStateVideo* Unknown15C; // the screen that follows it
};

#endif /* FE_FE3DSTATEVIDEO_H */
