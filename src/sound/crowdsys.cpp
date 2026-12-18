#include "common.h"
#include "math/vector.h"
#include "sound/controller.h"

INCLUDE_ASM("sound/crowdsys", func_0021EFB0__14tCrowdInstance);

INCLUDE_ASM("sound/crowdsys", func_0021FC68__14tCrowdInstanceii);
#ifdef SKIP_ASM
void tCrowdInstance::func_0021FC68(int slot, int value)
{
    if (slot >= 0 && mCrowdObjectsInfo[slot].pCrowdObjectPos) {
        mCrowdObjectsInfo[slot].mVolume = value;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_0021FC98__14tCrowdInstanceR12cSndPlayOptsi);

INCLUDE_ASM("sound/crowdsys", func_002201F8__14tCrowdInstanceif);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void tCrowdInstance::func_002201F8(int slot, float fadeTime)
{
    if (slot >= 0 && mCrowdObjectsInfo[slot].pCrowdObjectPos) {
        tCrowdEntry* pInfo = mCrowdObjectsInfo[slot].pInfo;
        mCrowdObjectsInfo[slot].pCrowdObjectPos = 0;
        mNumCrowdObjects--;
        mCrowdObjectsInfo[slot].pInfo = 0;
        pInfo->numObjects--;
        if (pInfo->numObjects == 0) {
            if (pInfo->handle >= 0) {
                D_00343120->BANKMONITOR_StopHandle(pInfo->handle, fadeTime, MONITOR_BANK);
            }
            pInfo->handle = -1;
            pInfo->sampleID = -1;
            mLevel = 0;
            mNumCrowdAmbience--;
        }
        if (mNumCrowdObjects == 0) {
            if (mSwellTime > 0.25f) {
                mSwellTime = 0.25f;
            }
            if (mHandle >= 0) {
                if (fadeTime == 0.0f) {
                    D_00343120->BANKMONITOR_StopHandle(mHandle, fadeTime, MONITOR_MIDI);
                }
                mHandle = -1;
                if (mState == 2) {
                    mState = 1;
                }
            }
            mVolume = 0;
            mViewPort = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00220338__14tCrowdInstancef);
#ifdef SKIP_ASM
void tCrowdInstance::func_00220338(float fadeTime)
{
    for (int i = 0; i < 15; i++) {
        if (mCrowdObjectsInfo[i].pCrowdObjectPos) {
            func_002201F8(i, fadeTime);
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002203A8__14tCrowdInstancei);
#ifdef SKIP_ASM
// 87.4%, see doc/problematic_functions.md
void tCrowdInstance::func_002203A8(int intensity)
{
    func_00220720();
    if (mNumCrowdObjects != 0) {
        mAmbientCheerIntensity = intensity;
        tCrowdLevelData* data = &D_00343120->CrowdData[intensity];
        mSwellTime = data->mAttack + data->mDecay;
        char* name = data->mTrick.GetRandom();
        if (name) {
            D_00343120->MIDI_Open(mBank, name);
            D_00343120->OPTS_Position(mPosition);
            D_00343120->OPTS_Vol(mVolume);
            D_00343120->OPTS_VolControl(mVolControl);
            D_00343120->OPTS_ExternalVol(1);
            D_00343120->OPTS_Viewport(mViewPort);
            mHandle = D_00343120->MIDI_Play();
            mLevel = intensity + 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00220538__14tCrowdInstancei);
#ifdef SKIP_ASM
// 87.4%, see doc/problematic_functions.md
void tCrowdInstance::func_00220538(int intensity)
{
    func_00220720();
    if (mNumCrowdObjects != 0) {
        mAmbientCheerIntensity = intensity;
        tCrowdLevelData* data = &D_00343120->CrowdData[intensity];
        mSwellTime = data->mAttack + data->mDecay;
        char* name = data->mFall.GetRandom();
        if (name) {
            D_00343120->MIDI_Open(mBank, name);
            D_00343120->OPTS_Position(mPosition);
            D_00343120->OPTS_Vol(mVolume);
            D_00343120->OPTS_VolControl(mVolControl);
            D_00343120->OPTS_ExternalVol(1);
            D_00343120->OPTS_Viewport(mViewPort);
            mHandle = D_00343120->MIDI_Play();
            mLevel = ~intensity;
        }
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002206C8__14tCrowdInstance);
#ifdef SKIP_ASM
void tCrowdInstance::func_002206C8()
{
    if (mState == 0) {
        mState = 1;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002206E0__14tCrowdInstance);
#ifdef SKIP_ASM
void tCrowdInstance::func_002206E0()
{
    if (mState == 2) {
        func_00220720();
    }
    mState = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00220720__14tCrowdInstance);
#ifdef SKIP_ASM
void tCrowdInstance::func_00220720()
{
    if (mSwellTime > 0.25f) {
        mSwellTime = 0.25f;
    }
    mState = 0;
    if (mHandle >= 0) {
        D_00343120->BANKMONITOR_StopHandle(mHandle, 0.0f, MONITOR_MIDI);
        mHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00220788__14tCrowdInstanceP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// 82.8%, see doc/problematic_functions.md
void tCrowdInstance::func_00220788(cBankMonitorInstance* monitor, float delta)
{
    if (monitor->mHandle < 0) {
        monitor->Reset();
        return;
    }
    if (mSwellTime <= 0.0f) {
        return;
    }
    mSwellTime -= delta;
    tCrowdLevelData* data = &D_00343120->CrowdData[mAmbientCheerIntensity];
    int bend = 64;
    if (mSwellTime > data->mDecay) {
        bend = static_cast<int>(data->mMaxBend * (data->mAttack - (mSwellTime - data->mDecay)) / data->mAttack) + 64;
    } else if (mSwellTime > 0.0f) {
        bend = static_cast<int>(data->mMaxBend * mSwellTime / data->mDecay) + 64;
    }
    monitor->func_0021E7E0(bend);
}
#endif

INCLUDE_ASM("sound/crowdsys", __9cCrowdSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cCrowdSys::cCrowdSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cSpeechSys(MaxBanks, numStreams, audioMode), mNumInstances(0), mpCrowdInstances(0)
{
    D_00343120 = this;
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_9cCrowdSys);
#ifdef SKIP_ASM
// 86.5%, see doc/problematic_functions.md
cCrowdSys::~cCrowdSys()
{
    func_00220BB8();
    D_00343120 = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Update__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_Update()
{
    for (int i = 0; i < mNumInstances; i++) {
        mpCrowdInstances[i].func_0021EFB0();
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002209C8);

INCLUDE_ASM("sound/crowdsys", func_00220BB8__9cCrowdSys);
#ifdef SKIP_ASM
// 76.6%, see doc/problematic_functions.md
void cCrowdSys::func_00220BB8()
{
    func_00221330();
    if (mpCrowdInstances) {
        delete[] mpCrowdInstances;
        mpCrowdInstances = 0;
        mNumInstances = 0;
    }
    for (int i = 0; i < 3; i++) {
        CrowdData[i].mAttack = 0.0f;
        CrowdData[i].mDecay = 0.0f;
        CrowdData[i].mMaxBend = 0.0f;
        CrowdData[i].mAnticipate.Purge();
        CrowdData[i].mFall.Purge();
        CrowdData[i].mTrick.Purge();
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00220CE8);

INCLUDE_ASM("sound/crowdsys", CROWD_SplitHandle__9cCrowdSysiPiT2);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_SplitHandle(int handle, int* instance, int* slot)
{
    *instance = handle & 0xFF;
    *slot = handle >> 8;
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Stop__9cCrowdSysif);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_Stop(int handle, float fadeTime)
{
    if (handle >= 0 && mpCrowdInstances) {
        int instance;
        int slot;
        CROWD_SplitHandle(handle, &instance, &slot);
        mpCrowdInstances[instance].func_002201F8(slot, fadeTime);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00221000__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_00221000(int handle, int value)
{
    if (handle >= 0 && mpCrowdInstances) {
        int instance;
        int slot;
        CROWD_SplitHandle(handle, &instance, &slot);
        mpCrowdInstances[instance].func_0021FC68(slot, value);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00221068__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_00221068(int intensity, int instance)
{
    if (mpCrowdInstances) {
        mpCrowdInstances[instance].func_002203A8(intensity);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00221088__9cCrowdSysii);
#ifdef SKIP_ASM
void cCrowdSys::func_00221088(int intensity, int instance)
{
    if (mpCrowdInstances) {
        mpCrowdInstances[instance].func_00220538(intensity);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002210A8__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002210A8(int instance)
{
    if (mpCrowdInstances) {
        mpCrowdInstances[instance].func_002206C8();
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002210C8__9cCrowdSysi);
#ifdef SKIP_ASM
void cCrowdSys::func_002210C8(int instance)
{
    if (mpCrowdInstances) {
        mpCrowdInstances[instance].func_002206E0();
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Open__9cCrowdSys);
#ifdef SKIP_ASM
// 75.4%, see doc/problematic_functions.md
void cCrowdSys::CROWD_Open()
{
    OPTS_Open();
}
#endif

INCLUDE_ASM("sound/crowdsys", CROWD_Play__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::CROWD_Play(int sound)
{
    if (!mpCrowdInstances) {
        return -1;
    }
    int slot = mpCrowdInstances[OPTS_GetViewport()].func_0021FC98(*this, sound);
    if (slot >= 0) {
        slot = (slot << 8) | OPTS_GetViewport();
    }
    OPTS_Close();
    return slot;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00221330__9cCrowdSys);
#ifdef SKIP_ASM
// 69.8%, see doc/problematic_functions.md
void cCrowdSys::func_00221330()
{
    for (int i = 0; i < mNumInstances; i++) {
        mpCrowdInstances[i].func_00220338(0.0f);
    }
    BANKMONITOR_DestroyAll(&cCrowdSys::func_002213F0);
}
#endif

INCLUDE_ASM("sound/crowdsys", BANKMONITOR_DestroyAll__9cCrowdSys);
#ifdef SKIP_ASM
void cCrowdSys::BANKMONITOR_DestroyAll()
{
    func_00221330();
    cBankMonitor::BANKMONITOR_DestroyAll();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002213F0__9cCrowdSysP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cCrowdSys::func_002213F0(cBankMonitorInstance* monitor, float delta)
{
    static_cast<tCrowdInstance*>(monitor->mPtr)->func_00220788(monitor, delta);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002213F8__9cCrowdSysi);
#ifdef SKIP_ASM
int cCrowdSys::func_002213F8(int instance)
{
    if (instance < mNumInstances) {
        return mpCrowdInstances[instance].mLevel;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00221428__Fv);
#ifdef SKIP_ASM
// 93.8%, see doc/problematic_functions.md
// The static initialiser of three t3Vector globals (the same three as banksys's func_0020CDB0), listed in the
// constructor table.
extern t3Vector D_003D2A38;
extern t3Vector D_003D2A48;
extern t3Vector D_003D2A58;

void func_00221428()
{
    D_003D2A58.Vector.X = 1.0f;
    D_003D2A58.Vector.Y = 0.0758f;
    D_003D2A58.Vector.Z = 0.002f;
    D_003D2A48.Vector.X = 1.0f;
    D_003D2A48.Vector.Y = 0.4746f;
    D_003D2A48.Vector.Z = 0.0f;
    D_003D2A38.Vector.X = 1.0f;
    D_003D2A38.Vector.Y = 0.9645f;
    D_003D2A38.Vector.Z = 0.0f;
}
#endif

INCLUDE_ASM("sound/crowdsys", BANKMONITOR_DestroyAll__9cCrowdSysPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cCrowdSys::BANKMONITOR_DestroyAll(tSndPlayCallback Callback)
{
    cBankMonitor::BANKMONITOR_DestroyAll(Callback);
}
#endif
