#ifndef RENDER_PS2LIGHTMAN_H
#define RENDER_PS2LIGHTMAN_H

#include "common.h"
#include "render/lightman.h"

// The PS2 light manager (RTTI name; size 0x90). Only what decompiled code uses is declared.
class cPS2LightMan : public cLightMan {
public:
    cPS2LightMan() {}
    virtual void func_001EA238(); // slot 1 (empty, as are the slots after it)

    /* 0x00 */ // vtable pointer
    /* 0x04 */ char Unknown04[0x8C];
};

#endif /* RENDER_PS2LIGHTMAN_H */
