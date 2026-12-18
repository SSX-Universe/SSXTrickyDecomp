#include "common.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/soundsys", _$_9cSoundSys);
#ifdef SKIP_ASM
cSoundSys::~cSoundSys()
{
    pManager->Shutdown();
    delete pManager;
    D_003436F8 = 0;
}
#endif

INCLUDE_ASM("sound/soundsys", SetMode__9cSoundSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cSoundSys::SetMode(eSOUNDDEF_MODE mode)
{
    return pManager->SetMode(mode);
}
#endif
