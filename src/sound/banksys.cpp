#include "common.h"
#include "math/vector.h"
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
        delete[] mBank;
    }
    if (mPatch) {
        delete[] mPatch;
    }
    D_00342C48 = 0;
}
#endif

INCLUDE_ASM("sound/banksys", Play2DCallback__8cBankSysP16cMonitorInstance);

INCLUDE_ASM("sound/banksys", SFX_End__8cBankSys);

INCLUDE_ASM("sound/banksys", func_0020CDB0__Fv);
#ifdef SKIP_ASM
// 93.8%, see doc/problematic_functions.md
// The static initialiser of three t3Vector globals (the same three as crowdsys's func_00221428), listed in the
// constructor table.
extern t3Vector D_003D2988;
extern t3Vector D_003D2998;
extern t3Vector D_003D29A8;

void func_0020CDB0()
{
    D_003D29A8.Vector.X = 1.0f;
    D_003D29A8.Vector.Y = 0.0758f;
    D_003D29A8.Vector.Z = 0.002f;
    D_003D2998.Vector.X = 1.0f;
    D_003D2998.Vector.Y = 0.4746f;
    D_003D2998.Vector.Z = 0.0f;
    D_003D2988.Vector.X = 1.0f;
    D_003D2988.Vector.Y = 0.9645f;
    D_003D2988.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("sound/banksys", func_0020CE30);

INCLUDE_ASM("sound/banksys", SFX_Play2D__8cBankSysii);
#ifdef SKIP_ASM
// 81.1%, see doc/problematic_functions.md
int cBankSys::SFX_Play2D(int Bank, int Patch)
{
    OPTS_Open();
    mBank[mInst] = Bank;
    mPatch[mInst] = Patch;
    return SFX_End();
}
#endif
