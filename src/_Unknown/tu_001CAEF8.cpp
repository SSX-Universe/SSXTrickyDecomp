#include "common.h"
#include "shape.h"
#include "bx/appman.h"
#include "filesys.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"

// A particle texture: its shape's name and how it is loaded (descriptive name).
struct tParticleTexture {
    /* 0x0 */ char Name[8];
    /* 0x8 */ eGMTexLockType LockType;
};
extern tParticleTexture D_0033EDF0[38];

// The particle textures (unnamed).
class cUnknown1CAEF8 {
public:
    cUnknown1CAEF8();

    /* 0x00 */ int Textures[38];
};

INCLUDE_ASM("_Unknown/tu_001CAEF8", __14cUnknown1CAEF8);
#ifdef SKIP_ASM
cUnknown1CAEF8::cUnknown1CAEF8()
{
    void* file = REAL__loadfileadr_("data/textures/particle.ssh", 0x10);
    for (int i = 0; i < 38; i++) {
        const SHAPE* shape = SHAPE_locatez(file, D_0033EDF0[i].Name);
        if (shape == 0) {
            Textures[i] = 0;
        } else {
            Textures[i] = D_00337C58->Unknown724->AddTexture(shape, D_0033EDF0[i].Name, D_0033EDF0[i].LockType);
        }
    }
    REAL__MEM_free(file);
}
#endif
