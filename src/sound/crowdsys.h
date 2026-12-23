#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#include "common.h"
#include "sound/speechsys.h"

class cCrowdSys;
class cSndPlayOpts;

// A list of up to five loaded files, one of which is picked at random (SSX 3's tCrowdFileList). Size 0x18.
struct tCrowdFileList {
    tCrowdFileList();
    ~tCrowdFileList();
    bool Load(const char* name, int memFlags); // adds a file (SSX 3's name)
    char* GetRandom(); // one of the files, or 0 when there are none
    void Purge(); // frees the files

    /* 0x00 */ int mNumEventData;
    /* 0x04 */ char* mpData[5];
};

// The data for one intensity level (SSX 3's tCrowdLevelData, filled from CROWD.INF). Size 0x54, the stride
// into cCrowdSys::CrowdData.
struct tCrowdLevelData {
    /* 0x00 */ tCrowdFileList mTrick;
    /* 0x18 */ tCrowdFileList mFall;
    /* 0x30 */ tCrowdFileList mAnticipate;
    /* 0x48 */ float mAttack;
    /* 0x4C */ float mDecay;
    /* 0x50 */ float mMaxBend;
};

// One of an instance's three sounds at 0xE0 (SSX 3's names, for the same offsets). Size 0x30.
struct tCrowdEntry {
    /* 0x00 */ int sampleID;   // the sound id it plays, -1 when free
    /* 0x04 */ int handle;     // the bank monitor handle, -1 when stopped
    /* 0x08 */ int numObjects; // how many slots use it
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ t4Vector mPosition;
    /* 0x20 */ int mIndex; // which of the instance's three entries this is
    /* 0x24 */ char Unknown24[0xC];
};

// One of an instance's fifteen sound slots (SSX 3's names). Size 0xC.
struct tCrowdSlot {
    /* 0x0 */ const t4Vector* pCrowdObjectPos; // non-null while the slot is in use
    /* 0x4 */ int mVolume;
    /* 0x8 */ tCrowdEntry* pInfo;
};

// One crowd (SSX 3's tCrowdInstance; "CrowdInstances" is the allocation tag of the array). Size 0x190. Only what
// decompiled code uses is declared. The functions keep their addresses as names: SSX 3's names for them are its
// own descriptions.
struct tCrowdInstance {
    tCrowdInstance();
    ~tCrowdInstance();
    void func_0021EFB0();
    void func_0021FC68(int slot, int value);
    int func_0021FC98(cSndPlayOpts& opts, int sound);
    void func_002201F8(int slot, float fadeTime);
    void func_00220338(float fadeTime);
    void func_002203A8(int intensity);
    void func_00220538(int intensity);
    void func_002206C8();
    void func_002206E0();
    void func_00220720();
    void func_00220788(cBankMonitorInstance* monitor, float delta);

    /* 0x000 */ int mViewPort;
    /* 0x004 */ char Unknown004[0xC];
    /* 0x010 */ t4Vector mPosition; // the crowd's position vector, given to the play options
    /* 0x020 */ tCrowdSlot mCrowdObjectsInfo[15];
    /* 0x0D4 */ int mNumCrowdObjects;
    /* 0x0D8 */ int mBank;
    /* 0x0DC */ char Unknown0DC[0x4];
    /* 0x0E0 */ tCrowdEntry mCrowdAmbientInfo[3];
    /* 0x170 */ int mNumCrowdAmbience;
    /* 0x174 */ int mHandle;
    /* 0x178 */ int mVolume;
    /* 0x17C */ float* mVolControl;
    /* 0x180 */ int mState;
    /* 0x184 */ int mAmbientCheerIntensity;
    /* 0x188 */ float mSwellTime;
    /* 0x18C */ int mLevel;
};

// The crowd sound system, on the speech system (RTTI: cCrowdSys : cSpeechSys). Size 0x382C. Only what decompiled
// code uses is declared.
class cCrowdSys : public cSpeechSys {
public:
    cCrowdSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode);
    ~cCrowdSys();
    // Overrides of slots 5 and 6 of cBankMonitor's vtable.
    virtual void BANKMONITOR_DestroyAll();
    virtual void BANKMONITOR_DestroyAll(tSndPlayCallback Callback);
    void CROWD_Update();
    void CROWD_Init(const char* configName, const char* level, int numInstances, int bank); // (SSX 3's name)
    void CROWD_ReadSection(FileParser& file); // (SSX 3's name)
    // Slot 15: the viewport's crowd level, pitch and volume (SSX 3's name).
    virtual int GetCrowdTrickLevel(int viewport, int* pitch, int* volume) = 0;
    void func_00220BB8();
    void CROWD_SplitHandle(int handle, int* instance, int* slot);
    void CROWD_Stop(int handle, float fadeTime);
    void func_00221000(int handle, int value);
    void func_00221068(int intensity, int instance);
    void func_00221088(int intensity, int instance);
    void func_002210A8(int instance);
    void func_002210C8(int instance);
    void CROWD_Open(); // opens a level of play options (SSX 3's name)
    int CROWD_Play(int sound);
    void func_00221330();
    void func_002213F0(cBankMonitorInstance* monitor, float delta);
    int func_002213F8(int instance);
    tCrowdLevelData* CROWD_GetData(int intensity); // SSX 3's name (inline there)

    /* 0x3728 */ int mNumInstances;
    /* 0x372C */ tCrowdInstance* mpCrowdInstances;
    /* 0x3730 */ tCrowdLevelData CrowdData[3];
};

// The crowd system, set by its constructor.
extern cCrowdSys* D_00343120;

#endif /* SOUND_CROWDSYS_H */
