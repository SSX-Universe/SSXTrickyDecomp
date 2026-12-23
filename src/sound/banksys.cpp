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

INCLUDE_RODATA("sound/banksys", D_0039E850);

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

INCLUDE_ASM("sound/banksys", _GLOBAL_$I$__8cBankSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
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

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sound/banksys.h"

cBankSys* D_00342C48 = 0;
// Nothing refers to these: two curves of 128 entries.
int D_00342C50[2][128] = {
    {
        35, 37, 38, 40, 41, 41, 43, 44, 45, 46, 47, 48, 49, 49, 50, 51, 51, 52, 53, 55, 57, 57, 58, 59, 60, 62, 63,
        63, 66, 67, 69, 71, 72, 72, 73, 73, 74, 75, 75, 75, 76, 76, 76, 78, 78, 78, 79, 79, 79, 79, 80, 80, 80, 81,
        81, 81, 81, 81, 82, 82, 82, 82, 82, 82, 83, 83, 83, 83, 83, 83, 83, 83, 83, 82, 82, 82, 82, 82, 82, 82, 82,
        82, 82, 82, 82, 82, 82, 83, 83, 83, 83, 83, 83, 84, 83, 84, 84, 84, 84, 84, 85, 85, 86, 86, 87, 89, 89, 91,
        92, 93, 94, 97, 98, 100, 101, 103, 105, 107, 110, 112, 115, 117, 120, 122, 123, 124, 127, 127,
    },
    {
        0, 1, 3, 5, 7, 9, 13, 15, 16, 16, 18, 20, 21, 22, 23, 24, 24, 25, 26, 26, 26, 26, 26, 26, 25, 25, 24, 24, 23,
        23, 22, 22, 21, 20, 20, 19, 18, 17, 17, 16, 15, 14, 13, 12, 11, 10, 10, 10, 9, 9, 8, 8, 8, 7, 7, 7, 6, 6, 6,
        6, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};

INCLUDE_RODATA("sound/banksys", D_0039E960);

