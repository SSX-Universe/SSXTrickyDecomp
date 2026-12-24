#ifndef UNKNOWN_TU_00150670_H
#define UNKNOWN_TU_00150670_H

#include "math/vector.h"

class cPadDevice;

// The pad rumble of a player (SSX 3 keeps its two levels in cPlayer itself).
// Descriptive name: The pad rumble of a player.
class cPadRumble {
public:
    cPadRumble(cPadDevice* pad);
    // Descriptive name: adds a hit to the rumble, by the speed into the surface.
    void addHit(const t4Vector& velocity, const t4Vector& normal); // a hit
    // Descriptive name: adds an amount to the rumble, up to 2.
    void addAmount(float amount);
    // Descriptive name: passes the rumble's level to the pad and lets it fade.
    void update(); // passes the level to the pad and lets it fade

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Unknown4; // the rumble's level
};

#endif /* UNKNOWN_TU_00150670_H */
