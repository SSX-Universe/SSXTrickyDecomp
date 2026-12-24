#include "common.h"
#include "bx/appman.h"
#include "shape.h"
#include "filesys.h"
#include "realmem.h"
#include "render/graphicsman.h"

// A particle texture: its shape's name and how it is loaded (descriptive name).
struct tParticleTexture {
    /* 0x0 */ char Name[8];
    /* 0x8 */ eGMTexLockType LockType;
};
// Descriptive name: the textures in the order of tEffectTexture.
extern tParticleTexture kParticleTextures[FXTEX_COUNT];

#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("visualfx/fxloader", __14cEffectsLoader);
#ifdef SKIP_ASM
cEffectsLoader::cEffectsLoader()
{
    void* file = REAL__loadfileadr_("data/textures/particle.ssh", MEMF_FROMTOP);
    for (int i = 0; i < FXTEX_COUNT; i++) {
        const SHAPE* shape = SHAPE_locatez(file, kParticleTextures[i].Name);
        if (shape == 0) {
            Textures[i] = 0;
        } else {
            Textures[i] =
                cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, kParticleTextures[i].Name,
                    kParticleTextures[i].LockType);
        }
    }
    REAL__MEM_free(file);
}
#endif

INCLUDE_ASM("visualfx/fxloader", _GLOBAL_$I$__14cEffectsLoader);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tParticleTexture kParticleTextures[FXTEX_COUNT] = {
    { "part", GM_TEXTYPE_DYNAMIC },
    { "snfl", GM_TEXTYPE_DYNAMIC },
    { "clod", GM_TEXTYPE_DYNAMIC },
    { "spry", GM_TEXTYPE_DYNAMIC },
    { "halo", GM_TEXTYPE_DYNAMIC },
    { "brk1", GM_TEXTYPE_DYNAMIC },
    { "brk2", GM_TEXTYPE_DYNAMIC },
    { "brk3", GM_TEXTYPE_DYNAMIC },
    { "ndl1", GM_TEXTYPE_DYNAMIC },
    { "ndl2", GM_TEXTYPE_DYNAMIC },
    { "swd1", GM_TEXTYPE_DYNAMIC },
    { "swd2", GM_TEXTYPE_DYNAMIC },
    { "swp1", GM_TEXTYPE_DYNAMIC },
    { "swp2", GM_TEXTYPE_DYNAMIC },
    { "cnf1", GM_TEXTYPE_DYNAMIC },
    { "cnf2", GM_TEXTYPE_DYNAMIC },
    { "blb1", GM_TEXTYPE_DYNAMIC },
    { "blb2", GM_TEXTYPE_DYNAMIC },
    { "str1", GM_TEXTYPE_DYNAMIC },
    { "str2", GM_TEXTYPE_DYNAMIC },
    { "str3", GM_TEXTYPE_DYNAMIC },
    { "nois", GM_TEXTYPE_DYNAMIC },
    { "strk", GM_TEXTYPE_DYNAMIC },
    { "tral", GM_TEXTYPE_DYNAMIC },
    { "ex06", GM_TEXTYPE_DYNAMIC },
    { "ex07", GM_TEXTYPE_DYNAMIC },
    { "ex08", GM_TEXTYPE_DYNAMIC },
    { "ex09", GM_TEXTYPE_DYNAMIC },
    { "lens", GM_TEXTYPE_DYNAMIC },
    { "blnk", GM_TEXTYPE_DYNAMIC },
    { "mip1", GM_TEXTYPE_LOCKED8H },
    { "mip1", GM_TEXTYPE_LOCKED },
    { "mip2", GM_TEXTYPE_LOCKED },
    { "beam", GM_TEXTYPE_DYNAMIC },
    { "fog0", GM_TEXTYPE_DYNAMIC },
    { "spec", GM_TEXTYPE_DYNAMIC },
    { "envr", GM_TEXTYPE_DYNAMIC },
    { "exlm", GM_TEXTYPE_DYNAMIC }
};
