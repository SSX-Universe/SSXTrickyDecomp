#ifndef RENDER_LIGHTMAN_H
#define RENDER_LIGHTMAN_H

#include "common.h"

// The light manager's interface (SSX 3 name). The vtable pointer is its only member. Only what decompiled code uses
// is declared.
class cLightMan {
public:
    cLightMan();
    virtual ~cLightMan();

    static cLightMan* TheLightMan; // set by the constructor
};

#endif /* RENDER_LIGHTMAN_H */
