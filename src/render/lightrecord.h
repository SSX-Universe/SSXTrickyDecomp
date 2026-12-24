#ifndef RENDER_LIGHTRECORD_H
#define RENDER_LIGHTRECORD_H

#include "math/vector.h"

// The kinds of light (SSX 3's).
enum eNEWLightType {
    eNEWLight_Directional = 0,
    eNEWLight_Spot = 1,
    eNEWLight_Point = 2,
    eNEWLight_Ambient = 3,
};

// Descriptive names: the bits of tLightRecord::m_iFlags.
enum tLightFlags {
    LIGHT_SMALL_HALO = 0x10,
    LIGHT_MEDIUM_HALO = 0x20,
    LIGHT_LARGE_HALO = 0x40,
    LIGHT_ANY_HALO = LIGHT_SMALL_HALO | LIGHT_MEDIUM_HALO | LIGHT_LARGE_HALO,
    LIGHT_TINTS_OTHERS = 0x100, // it gives no light of its own but colours the other lights
    LIGHT_NOT_TINTED = 0x200,
};

// A light of the course data (SSX 3's name, as the members with an m; the others are descriptive). Size 0x5C.
struct tLightRecord {
    /* 0x00 */ eNEWLightType m_eLightType;
    /* 0x04 */ unsigned int m_iFlags;
    /* 0x08 */ float ColourScale; // descriptive name: a factor of the colour
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ t3Vector Colour;
    /* 0x1C */ t3Vector m_fvDirection;
    /* 0x28 */ t3Vector m_fvWorldPos;
    /* 0x34 */ char Unknown34[0x18];
    /* 0x4C */ float SpotCosine;  // a spotlight gives nothing outside this angle
    /* 0x50 */ int DecayRate;     // the power of the distance the light falls off with, up to 3; 0 for none
    /* 0x54 */ float SpotFalloff; // the power of the angle's cosine a spotlight falls off with
    /* 0x58 */ char Unknown58[4];
};

#endif /* RENDER_LIGHTRECORD_H */
