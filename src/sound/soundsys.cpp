#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "realmem.h"
#include "sound/soundsys.h"

INCLUDE_ASM("sound/soundsys", __9cSoundSys14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSoundSys::cSoundSys(eSOUNDDEF_MODE mode)
{
    D_003436F8 = this;
    pManager = cSoundManager::Construct();
    pManager->Init(mode);
}
#endif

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

INCLUDE_ASM("sound/soundsys", GetSoundManager__9cSoundSys);
#ifdef SKIP_ASM
cSoundManager* cSoundSys::GetSoundManager()
{
    return pManager;
}
#endif

INCLUDE_RODATA("sound/soundsys", _vt$9cSoundSys);

INCLUDE_ASM("sound/soundsys", __tf9cSoundSys);

INCLUDE_ASM("sound/soundsys", func_00227AC0__FPv);
