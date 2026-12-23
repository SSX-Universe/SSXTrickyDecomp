#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"

struct t4Vector;
struct tLightMats; // render/ps2graphicsman.h

// The light manager's interface (SSX 3 name). The vtable pointer is its only member. Only what decompiled code uses
// is declared.
class cLightMan {
public:
    static cLightMan* construct(); // makes the platform's light manager (SSX 3's name)
    cLightMan();
    virtual ~cLightMan();

    static cLightMan* TheLightMan; // set by the constructor
};

// Fills the matrices from an ambient colour and three lights, each a direction and a colour. The colours are scaled by 128.
void func_001CE140(tLightMats* mats, const t4Vector* ambient, const t4Vector* direction0, const t4Vector* colour0,
                   const t4Vector* direction1, const t4Vector* colour1, const t4Vector* direction2, const t4Vector* colour2);
void func_001CE278(tLightMats* mats); // no lights, full ambient

#endif /* RENDER_LIGHTMAN_H */
