#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "banksys.h"
#endif
#include "math/vector.h"
#include "realmem.h"
#include "sound/banksys.h"
#include "sound/sndplayopts.h"
#include "sound/controller.h"
#include "snd2.h"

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
#ifdef SKIP_ASM
int cBankSys::Play2DCallback(cMonitorInstance* Inst)
{
    D_00342C48->SFX_Begin(Inst->mData1, Inst->mData2);
    D_00342C48->OPTS_VolControl(static_cast<float*>(Inst->mPtr));
    D_00342C48->OPTS_Vol(Inst->mData3);
    D_00342C48->SFX_End();
    return 1;
}
#endif

INCLUDE_ASM("sound/banksys", SFX_End__8cBankSys);
#ifdef SKIP_ASM
int cBankSys::SFX_End()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
    }
    int inst = mInst;
    SNDSYS_entercritical();
    int handle = SNDBANK_play(BANK_Handle(mBank[inst]), mPatch[inst], OPTS_Current());
    SNDSYS_leavecritical();
    if (handle >= 0 || !OPTS_GetCloseOnEnd()) {
        cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_BANK);
        if (monitor) {
            monitor->SetBank(BANK_Handle(mBank[inst]), mPatch[inst]);
        }
        cDelayOpts* delay = OPTS_GetDelay();
        if (delay->mCount > 0) {
            int delayTime = 0;
            int vol = baseVol * delay->mLevel / 100;
            while (delay->mCount > 0) {
                delay->mCount--;
                delayTime += delay->mTime;
                vol = vol * delay->mFeedback / 100;
                if (vol > 0x7F) {
                    vol = 0x7F;
                }
                if (vol < 0) {
                    vol = 0;
                }
                if (vol == 0) {
                    break;
                }
                MONITOR_Create(delayTime, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback),
                               OPTS_GetVolControl(), mBank[inst], mPatch[inst], vol, 0);
            }
        }
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/banksys", func_0020CDB0__Fv);
#ifdef SKIP_ASM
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

INCLUDE_ASM("sound/banksys", SFX_Play2DVol__8cBankSysiii);
#ifdef SKIP_ASM
int cBankSys::SFX_Play2DVol(int Bank, int Patch, int Vol)
{
    SFX_Begin(Bank, Patch);
    OPTS_Vol(Vol);
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/banksys", SFX_Play2D__8cBankSysii);
#ifdef SKIP_ASM
int cBankSys::SFX_Play2D(int Bank, int Patch)
{
    OPTS_Open();
    mBank[mInst] = Bank;
    mPatch[mInst] = Patch;
    return SFX_End();
}
#endif

// The copies of the header's inline functions.
INCLUDE_ASM("sound/banksys", SFX_Begin__8cBankSysii);

INCLUDE_ASM("sound/banksys", SFX_Begin__8cBankSysi);

INCLUDE_ASM("sound/banksys", SFX_Begin__8cBankSys);

INCLUDE_ASM("sound/banksys", SFX_Patch__8cBankSysi);

INCLUDE_ASM("sound/banksys", SFX_Bank__8cBankSysi);

INCLUDE_RODATA("sound/banksys", D_0039E870);

INCLUDE_RODATA("sound/banksys", _vt$8cBankSys);

INCLUDE_ASM("sound/banksys", __tf8cBankSys);

INCLUDE_ASM("sound/banksys", func_0020D8E8__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0020D8E8(void* block)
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
