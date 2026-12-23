#include "common.h"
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
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00227AC0(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
