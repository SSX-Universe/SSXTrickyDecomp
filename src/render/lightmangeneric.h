// Descriptive file name (the real one isn't known).
#ifndef RENDER_LIGHTMANGENERIC_H
#define RENDER_LIGHTMANGENERIC_H

#include "render/lightman.h"

// A light manager that nothing uses (RTTI name). Retail has only its name: in render/lightman, in front of cLightMan's, and
// in the units that include the PS2 one or this one alone (_Unknown/tu_002008F8); units that use only cLightMan don't have it. So its
// virtual functions are inline; which it has isn't known.
class cLightMan_Generic : public cLightMan {
public:
    virtual ~cLightMan_Generic() {}
};

#endif /* RENDER_LIGHTMANGENERIC_H */
