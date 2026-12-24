// Descriptive file name (the real one isn't known).
#ifndef RENDER_LIGHTMANGENERIC_H
#define RENDER_LIGHTMANGENERIC_H

#include "render/lightman.h"

// A light manager that nothing uses. Only its name is left in the game, so which functions it has isn't known.
class cLightMan_Generic : public cLightMan {
public:
    virtual ~cLightMan_Generic() {}
};

#endif /* RENDER_LIGHTMANGENERIC_H */
