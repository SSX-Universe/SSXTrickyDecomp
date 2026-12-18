#include "common.h"
#include "realmem.h"
#include "sound/banksys.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/banksys", __8cBankSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankSys::cBankSys(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cBankManager(MaxBanks, audioMode)
{
    D_00342C48 = this;
    mBank = new ("mBank", 0) int[4];
    mPatch = new ("mPath", 0) int[4];
}
#endif

INCLUDE_ASM("sound/banksys", _$_8cBankSys);
#ifdef SKIP_ASM
cBankSys::~cBankSys()
{
    if (mBank) {
        func_0014A040(mBank);
    }
    if (mPatch) {
        func_0014A040(mPatch);
    }
    D_00342C48 = 0;
}
#endif

INCLUDE_ASM("sound/banksys", func_0020C680);

INCLUDE_ASM("sound/banksys", func_0020C948);

INCLUDE_ASM("sound/banksys", func_0020CDB0);

INCLUDE_ASM("sound/banksys", func_0020CE30);

INCLUDE_ASM("sound/banksys", func_0020D0D0);
