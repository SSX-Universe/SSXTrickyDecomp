#ifndef RENDER_PARTICLE_H
#define RENDER_PARTICLE_H

#include "math/vector.h"

// A static particle emitter, as the graphics manager draws it: slot 74 copies its 20 quadwords into the packet. The
// layout and the names are SSX 3's (render/particle.h), whose version has one more quadword. EndTime is the member the
// replay frames save. Size 0x140.
struct tParticleEmitter {
    /* 0x00 */ int NumParticles;
    /* 0x04 */ int NumBlur;
    /* 0x08 */ float EndTime;
    /* 0x0C */ char Unknown0C[0x134];
};

#endif /* RENDER_PARTICLE_H */
