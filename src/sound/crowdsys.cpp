#include "common.h"
#include "bx/bxutil.h"
#include "filesys_internal.h"
#include "math/vector.h"
#include "realmem.h"
#include "snd_internal.h"
#include "stdio.h"
#include "string.h"
#include "sound/fileparser.h"
#include "sound/controller.h"


INCLUDE_ASM("sound/crowdsys", __14tCrowdFileList);
#ifdef SKIP_ASM
tCrowdFileList::tCrowdFileList()
{
    mNumEventData = 0;
    for (int i = 4; i >= 0; i--) {
        mpData[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_14tCrowdFileList);
#ifdef SKIP_ASM
tCrowdFileList::~tCrowdFileList()
{
    Purge();
}
#endif

INCLUDE_ASM("sound/crowdsys", Load__14tCrowdFileListPCci);
#ifdef SKIP_ASM
bool tCrowdFileList::Load(const char* name, int memFlags)
{
    if (mNumEventData < 5) {
        char* data = static_cast<char*>(FILE_loadz(name, memFlags));
        mpData[mNumEventData] = data;
        if (data) {
            mNumEventData++;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/crowdsys", GetRandom__14tCrowdFileList);
#ifdef SKIP_ASM
char* tCrowdFileList::GetRandom()
{
    if (mNumEventData == 0) {
        return 0;
    }
    return mpData[BXrand() % mNumEventData];
}
#endif

INCLUDE_ASM("sound/crowdsys", Purge__14tCrowdFileList);
#ifdef SKIP_ASM
void tCrowdFileList::Purge()
{
    for (int i = 0; i < mNumEventData; i++) {
        delete[] mpData[i];
        mpData[i] = 0;
    }
    mNumEventData = 0;
}
#endif

INCLUDE_ASM("sound/crowdsys", __14tCrowdInstance);
#ifdef SKIP_ASM
tCrowdInstance::tCrowdInstance()
    : mViewPort(-1), mPosition(0.0f, 0.0f, 0.0f, 0.0f), mNumCrowdObjects(0), mBank(-1)
{
    mHandle = -1;
    mNumCrowdAmbience = 0;
    mVolume = 0;
    mVolControl = 0;
    mState = 0;
    mSwellTime = 0.0f;
    mLevel = 0;
    mAmbientCheerIntensity = 3;
    for (int i = 0; i < 15; i++) {
        mCrowdObjectsInfo[i].pCrowdObjectPos = 0;
        mCrowdObjectsInfo[i].mVolume = 0;
        mCrowdObjectsInfo[i].pInfo = 0;
    }
    for (int j = 0; j < 3; j++) {
        mCrowdAmbientInfo[j].mIndex = j;
        mCrowdAmbientInfo[j].sampleID = -1;
        mCrowdAmbientInfo[j].handle = -1;
        mCrowdAmbientInfo[j].numObjects = 0;
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", _$_14tCrowdInstance);
#ifdef SKIP_ASM
tCrowdInstance::~tCrowdInstance()
{
    func_00220720();
    func_00220338(0.0f);
}
#endif

INCLUDE_ASM("sound/crowdsys", func_0021EFB0__14tCrowdInstance);
#ifdef SKIP_ASM
// Finds the crowd's mean position and volume from its slots, keeps its sounds going there, and runs its cheer.
void tCrowdInstance::func_0021EFB0()
{
    if (mNumCrowdObjects == 0) {
        return;
    }
    int k = 0;
    int bonus = 0;
    t4Vector mean(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector entryPos[3];
    int entryMax[3];
    int entrySum[3];
    int i;
    for (i = 0; i < 3; i++) {
        entryPos[i].x() = 0.0f;
        entryPos[i].y() = 0.0f;
        entryPos[i].z() = 0.0f;
        entryPos[i].w() = 0.0f;
        entryMax[i] = 0;
        entrySum[i] = 0;
    }
    tCrowdSlot* slot;
    tCrowdEntry* entry;
    do {
        slot = &mCrowdObjectsInfo[k];
        entry = slot->pInfo;
        k++;
        if (slot->pCrowdObjectPos != 0) {
            break;
        }
    } while (k < 15);
    mean = *slot->pCrowdObjectPos;
    int best = slot->mVolume;
    entryPos[entry->mIndex] = mean;
    entryMax[entry->mIndex] = slot->mVolume;
    for (i = 1; i < mNumCrowdObjects; i++) {
        do {
            slot = &mCrowdObjectsInfo[k];
            entry = slot->pInfo;
            k++;
            if (slot->pCrowdObjectPos != 0) {
                break;
            }
        } while (k < 15);
        float weight = static_cast<float>(slot->mVolume) / static_cast<float>(best + slot->mVolume);
        mean.x() += (slot->pCrowdObjectPos->x() - mean.x()) * weight;
        mean.y() += (slot->pCrowdObjectPos->y() - mean.y()) * weight;
        mean.z() += (slot->pCrowdObjectPos->z() - mean.z()) * weight;
        if (best < slot->mVolume) {
            bonus += best >> 2;
            best = slot->mVolume;
        } else {
            bonus += slot->mVolume >> 2;
        }
        if (mNumCrowdAmbience >= 2) {
            weight = static_cast<float>(slot->mVolume) / static_cast<float>(entryMax[entry->mIndex] + slot->mVolume);
            entryPos[entry->mIndex].x() += (slot->pCrowdObjectPos->x() - entryPos[entry->mIndex].x()) * weight;
            entryPos[entry->mIndex].y() += (slot->pCrowdObjectPos->y() - entryPos[entry->mIndex].y()) * weight;
            entryPos[entry->mIndex].z() += (slot->pCrowdObjectPos->z() - entryPos[entry->mIndex].z()) * weight;
            if (entryMax[entry->mIndex] < slot->mVolume) {
                entrySum[entry->mIndex] += entryMax[entry->mIndex] >> 2;
                entryMax[entry->mIndex] = slot->mVolume;
            } else {
                entrySum[entry->mIndex] += slot->mVolume >> 2;
            }
        }
    }
    best += bonus;
    if (mNumCrowdAmbience == 1) {
        if (entry->handle >= 0) {
            entry->mPosition = mean;
            cBankMonitorInstance* voice = D_00343120->BANKMONITOR_GetHandle(entry->handle, MONITOR_BANK);
            if (voice == 0) {
                D_00343120->SFX_Begin(mBank, entry->sampleID);
                D_00343120->OPTS_Position(&entry->mPosition);
                D_00343120->OPTS_Vol(best);
                D_00343120->OPTS_VolControl(mVolControl);
                D_00343120->OPTS_ExternalVol(true);
                D_00343120->OPTS_Callback(static_cast<tSndPlayCallback>(&cCrowdSys::func_002213F0));
                D_00343120->OPTS_Ptr(this);
                D_00343120->OPTS_CloseOnEnd(false);
                D_00343120->OPTS_Viewport(mViewPort);
                entry->handle = D_00343120->SFX_End();
            } else {
                voice->UpdateVol(best);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            entry = &mCrowdAmbientInfo[i];
            if (entry->numObjects != 0 && entry->handle >= 0) {
                entry->mPosition = entryPos[entry->mIndex];
                cBankMonitorInstance* voice = D_00343120->BANKMONITOR_GetHandle(entry->handle, MONITOR_BANK);
                if (voice == 0) {
                    D_00343120->SFX_Begin(mBank, entry->sampleID);
                    D_00343120->OPTS_Position(&entry->mPosition);
                    D_00343120->OPTS_Vol(entryMax[entry->mIndex] + entrySum[entry->mIndex]);
                    D_00343120->OPTS_VolControl(mVolControl);
                    D_00343120->OPTS_ExternalVol(true);
                    D_00343120->OPTS_Viewport(mViewPort);
                    D_00343120->OPTS_Callback(static_cast<tSndPlayCallback>(&cCrowdSys::func_002213F0));
                    D_00343120->OPTS_Ptr(this);
                    D_00343120->OPTS_CloseOnEnd(false);
                    entry->handle = D_00343120->SFX_End();
                } else {
                    voice->UpdateVol(entryMax[entry->mIndex] + entrySum[entry->mIndex]);
                }
            }
        }
    }
    int pitch = 0x1000;
    int volume = 0x1000;
    if (mState != 0) {
        int level = D_00343120->GetCrowdTrickLevel(mViewPort, &pitch, &volume);
        if (level == 1 || level == 2) {
            mLevel = level;
        }
        if (mState == 1 && level != 3) {
            func_00220720();
            char* data = D_00343120->CrowdData[level].mAnticipate.GetRandom();
            if (data) {
                D_00343120->MIDI_Open(mBank, data);
                D_00343120->OPTS_Position(&mPosition);
                D_00343120->OPTS_Vol(best * volume >> 12);
                D_00343120->OPTS_VolControl(mVolControl);
                D_00343120->OPTS_ExternalVol(true);
                D_00343120->OPTS_Viewport(mViewPort);
                mHandle = D_00343120->MIDI_Play();
                if (mHandle >= 0) {
                    mState = 2;
                }
            }
        }
    }
    if (mHandle >= 0) {
        cBankMonitorInstance* voice = D_00343120->BANKMONITOR_GetHandle(mHandle, MONITOR_MIDI);
        if (voice == 0) {
            func_00220720();
            mLevel = 0;
        } else {
            int cheerVolume = best;
            if (mState == 2) {
                voice->PitchUpdate(pitch);
                cheerVolume = best * volume >> 12;
            }
            voice->UpdateVol(cheerVolume);
        }
    }
    mVolume = best;
    mPosition = mean;
}
#endif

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
#ifdef SKIP_ASM
// Adds a sound at the play options' position; returns its slot, or -1.
int tCrowdInstance::func_0021FC98(cSndPlayOpts& opts, int sound)
{
    int index;
    if (mNumCrowdObjects >= 15 || !opts.mPosition[opts.mInst]) {
        return -1;
    }
    tCrowdSlot* slot = 0;
    int i;
    for (i = 0; i < 15; i++) {
        if (!slot && !mCrowdObjectsInfo[i].pCrowdObjectPos) {
            slot = &mCrowdObjectsInfo[i];
            index = i;
        }
    }
    mNumCrowdObjects++;
    slot->pCrowdObjectPos = static_cast<const t4Vector*>(opts.mPosition[opts.mInst]);
    slot->mVolume = opts.mBaseVol[opts.mInst];
    for (i = 0; i < 3; i++) {
        if (mCrowdAmbientInfo[i].sampleID == sound) {
            slot->pInfo = &mCrowdAmbientInfo[i];
            mCrowdAmbientInfo[i].numObjects++;
            break;
        }
    }
    if (mNumCrowdObjects == 1) {
        mViewPort = opts.OPTS_GetViewport();
        mVolControl = opts.mVolControl[opts.mInst];
        mPosition = *slot->pCrowdObjectPos;
    }
    if (!slot->pInfo) {
        i = 0;
        do {
            if (mCrowdAmbientInfo[i].numObjects == 0) {
                mCrowdAmbientInfo[i].sampleID = sound;
                mCrowdAmbientInfo[i].numObjects = 1;
                slot->pInfo = &mCrowdAmbientInfo[i];
                mNumCrowdAmbience++;
                break;
            }
            i++;
        } while (i < 3);
        slot->pInfo->mPosition = *slot->pCrowdObjectPos;
        D_00343120->SFX_Begin(mBank, sound);
        D_00343120->OPTS_Position(&slot->pInfo->mPosition);
        D_00343120->OPTS_Vol(slot->mVolume);
        D_00343120->OPTS_VolControl(mVolControl);
        D_00343120->OPTS_ExternalVol(true);
        D_00343120->OPTS_Viewport(mViewPort);
        D_00343120->OPTS_Callback(static_cast<tSndPlayCallback>(&cCrowdSys::func_002213F0));
        D_00343120->OPTS_Ptr(this);
        D_00343120->OPTS_CloseOnEnd(false);
        slot->pInfo->handle = D_00343120->SFX_End();
    }
    return index;
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002201F8__14tCrowdInstanceif);
#ifdef SKIP_ASM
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
            D_00343120->OPTS_Position(&mPosition);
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
            D_00343120->OPTS_Position(&mPosition);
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

INCLUDE_RODATA("sound/crowdsys", D_0039FBD8);

INCLUDE_ASM("sound/crowdsys", CROWD_Init__9cCrowdSysPCcT1ii);
#ifdef SKIP_ASM
// Makes the crowds and loads the level's settings over the global ones.
void cCrowdSys::CROWD_Init(const char* configName, const char* level, int numInstances, int bank)
{
    int i;
    mNumInstances = numInstances;
    mpCrowdInstances = new ("CrowdInstances", 0) tCrowdInstance[numInstances];
    for (i = 0; i < 3; i++) {
        CrowdData[i].mAttack = 0.0f;
        CrowdData[i].mDecay = 0.0f;
        CrowdData[i].mMaxBend = 0.0f;
        CrowdData[i].mAnticipate.Purge();
        CrowdData[i].mFall.Purge();
        CrowdData[i].mTrick.Purge();
    }
    for (i = 0; i < numInstances; i++) {
        mpCrowdInstances[i].mBank = bank;
    }
    FileParser file(configName, 0x10);
    file.rewind();
    if (file.FindSection("GLOBAL")) {
        CROWD_ReadSection(file);
    }
    file.rewind();
    if (file.FindSection(level)) {
        CROWD_ReadSection(file);
    }
}
#endif

INCLUDE_ASM("sound/crowdsys", func_00220BB8__9cCrowdSys);
#ifdef SKIP_ASM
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

INCLUDE_ASM("sound/crowdsys", CROWD_ReadSection__9cCrowdSysR10FileParser);
#ifdef SKIP_ASM
void cCrowdSys::CROWD_ReadSection(FileParser& file)
{
    char value[0x200];
    while (!file.IsEOF()) {
        char* key = file.GetName();
        for (int i = 0; i < 3; i++) {
            char name[0x200];
            sprintf(name, "TRICK%d", i + 1);
            if (stricmp_(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mTrick.Load(value, 0);
                break;
            }
            sprintf(name, "FALL%d", i + 1);
            if (stricmp_(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mFall.Load(value, 0);
                break;
            }
            sprintf(name, "ANTICIPATE%d", i + 1);
            if (stricmp_(key, name) == 0) {
                file.AssignString(key, value);
                CrowdData[i].mAnticipate.Load(value, 0);
                break;
            }
            sprintf(name, "ATTACK%d", i + 1);
            if (stricmp_(key, name) == 0) {
                file.AssignFloat(key, &CrowdData[i].mAttack);
                break;
            }
            sprintf(name, "DECAY%d", i + 1);
            if (stricmp_(key, name) == 0) {
                file.AssignFloat(key, &CrowdData[i].mDecay);
                break;
            }
            sprintf(name, "MAXBEND%d", i + 1);
            if (stricmp_(key, name) == 0) {
                file.AssignFloat(key, &CrowdData[i].mMaxBend);
                break;
            }
        }
    }
}
#endif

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

INCLUDE_ASM("sound/crowdsys", CROWD_GetData__9cCrowdSysi);
#ifdef SKIP_ASM
tCrowdLevelData* cCrowdSys::CROWD_GetData(int intensity)
{
    return &CrowdData[intensity];
}
#endif

INCLUDE_RODATA("sound/crowdsys", _vt$9cCrowdSys);

INCLUDE_ASM("sound/crowdsys", __tf9cCrowdSys);

INCLUDE_ASM("sound/crowdsys", _$_15tCrowdLevelData);

INCLUDE_ASM("sound/crowdsys", func_002215A8__FP20cBankMonitorInstancei);
#ifdef SKIP_ASM
// The same code as cBankMonitorInstance::func_0021E7E0 again.
void func_002215A8(cBankMonitorInstance* instance, int bend)
{
    SNDSYS_entercritical();
    SNDpitchbend(instance->mHandle, bend);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/crowdsys", func_002215E8__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_002215E8(void* block)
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

INCLUDE_ASM("sound/crowdsys", func_00221628__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00221628(void* block)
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
