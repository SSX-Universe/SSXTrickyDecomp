#ifndef UTIL_SURFPROP_H
#define UTIL_SURFPROP_H

// The properties of the kinds of surface (SSX 3 has the file; its class there is cSurfPropCache).

// One of the records of the object the game keeps at 0x24. Size 0x64.
struct tSurfData {
    /* 0x00 */ float Gravity; // the gravity (SSX 3's Gravity)
    /* 0x04 */ float Unknown04; // the three terms of the friction, by speed
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Dig; // how well an edge digs in (SSX 3's Dig)
    /* 0x14 */ float MaxLeanAngle; // degrees
    /* 0x18 */ float AirHeight; // how high over the snow the rider is in the air (SSX 3's AirHeight)
    /* 0x1C */ float PowderDepth1G;
    /* 0x20 */ float PowderDepth3G;
    /* 0x24 */ float PowderDamping; // the snow's damping (SSX 3's PowderDamping)
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float AutoBoostSpeed; // km/h (SSX 3's AutoBoostSpeed)
    /* 0x30 */ float AutoBoostFactor; // SSX 3's AutoBoostFactor
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    // Descriptive name: The shortest life of a spray particle.
    /* 0x3C */ float SprayMinLife;
    // Descriptive name: The longest life of a spray particle.
    /* 0x40 */ float SprayMaxLife;
    // Descriptive name: The texture of the snow spray's particles.
    /* 0x44 */ int SprayTexture; // the index of a texture
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    // Descriptive name: The opacity of a spray particle.
    /* 0x50 */ float SprayOpacity;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
};

// The game keeps one, allocated as "SnowCache".
class cAIUnknown24 {
public:
    // Descriptive name: fills in the values of each surface type.
    void initSurfaces();
    void func_002575B0(); // empty

    /* 0x000 */ tSurfData SurfData[20]; // one for each surface type (descriptive)
};

#endif /* UTIL_SURFPROP_H */
