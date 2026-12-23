#include "common.h"
#include "sound/bankmonitor.h"
#include "realmem.h"
#include "snd2.h"

void bxLogPrint(char* format, ...);

INCLUDE_ASM("sound/bankmonitor", __12cBankMonitori14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankMonitor::cBankMonitor(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cMonitor(MaxBanks, audioMode)
{
    mReEntry = 0;
    mDopplerEnable = 1;
    mPositionalEnable = 1;
    mBankMonitorInstance = new ("mBankMonitorInstance", 0) cBankMonitorInstance[64];
}
#endif

INCLUDE_ASM("sound/bankmonitor", _$_12cBankMonitor);
#ifdef SKIP_ASM
cBankMonitor::~cBankMonitor()
{
    delete[] mBankMonitorInstance;
}
#endif

INCLUDE_ASM("sound/bankmonitor", FindFreeInstance__12cBankMonitori);
#ifdef SKIP_ASM
// The index of the which-th free instance (counting from 1), or -1.
int cBankMonitor::FindFreeInstance(int SkipCount)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].IsFree() && --SkipCount == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Create__12cBankMonitorii12eMonitorType);
#ifdef SKIP_ASM
cBankMonitorInstance* cBankMonitor::BANKMONITOR_Create(int Handle, int Vol, eMonitorType Type)
{
    cBankMonitorInstance* instance = 0;
    mReEntry++;
    int index = FindFreeInstance(mReEntry);
    if (index >= 0) {
        instance = &mBankMonitorInstance[index];
        instance->Reset();
        instance->SetType(Type);
        instance->SetHandle(Handle);
        instance->SetVolControl(OPTS_GetVolControl());
        instance->SetBaseVol(Vol);
        instance->SetPosition(static_cast<const t4vect*>(OPTS_GetPos()));
        instance->SetCallback(OPTS_GetCallback());
        instance->SetPtr(OPTS_GetPtr());
        instance->SetViewport(OPTS_GetViewport());
        if (OPTS_GetStaticPos()) {
            instance->SetStatic();
        }
        instance->SetVanish(OPTS_GetVanish());
        instance->SetRadius(OPTS_GetRadius());
        instance->SetExternalVol(OPTS_GetExternalVol());
        instance->SetCloseOnEnd(OPTS_GetCloseOnEnd());
        instance->SetVolMultiplier(-1.0f);
        if (OPTS_GetPos()) {
            instance->SetLastDistance(this);
        }
        instance->SetActive(Handle >= 0);
    } else {
        bxLogPrint("************* WARNING: Out of BankMonitor instances\n");
        switch (Type) {
            case MONITOR_BANK:
                func_002D3260(Handle);
                break;
            case MONITOR_MIDI:
                SNDseqstop(Handle);
                break;
        }
    }
    mReEntry--;
    return instance;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Pause__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Pause()
{
    mPaused = 1;
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Pause();
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Resume__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Resume()
{
    for (int i = 0; i < 64; i++) {
        mBankMonitorInstance[i].Resume();
    }
    mPaused = 0;
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_FadeOut__12cBankMonitorif12eMonitorType);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_FadeOut(int handle, float fadeTime, eMonitorType type)
{
    cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, type);
    if (instance) {
        instance->Fade(fadeTime, -1, false);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_Destroy__12cBankMonitori);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_Destroy(int Index)
{
    mBankMonitorInstance[Index].Reset();
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitor);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll()
{
    for (int i = 0; i < 64; i++) {
        BANKMONITOR_Destroy(i);
    }
}
#endif

INCLUDE_ASM("sound/bankmonitor", BANKMONITOR_DestroyAll__12cBankMonitorPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cBankMonitor::BANKMONITOR_DestroyAll(tSndPlayCallback Callback)
{
    for (int i = 0; i < 64; i++) {
        if (mBankMonitorInstance[i].Calls(Callback)) {
            mBankMonitorInstance[i].Reset();
        }
    }
}
#endif
