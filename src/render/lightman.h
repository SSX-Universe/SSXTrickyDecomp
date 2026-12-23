#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"

// The light manager's interface (SSX 3 name). The vtable pointer is its only member. Only what decompiled code uses
// is declared.
class cLightMan {
public:
    static cLightMan* construct(); // makes the platform's light manager (SSX 3's name)
    cLightMan();
    virtual ~cLightMan();

    static cLightMan* TheLightMan; // set by the constructor
};

#endif /* RENDER_LIGHTMAN_H */
