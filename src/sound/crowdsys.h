#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#include "common.h"
#include "sound/speechsys.h"

class cCrowdSys;
class cSndPlayOpts;

// The strengths of the crowd's reaction (SSX 3's name). The count also stands for none. The others are descriptive
// names.
enum eCrowdIntensity {
    keCrowdIntensity_Low = 0,
    keCrowdIntensity_Medium = 1,
    keCrowdIntensity_High = 2,
    keCrowdIntensity_Num = 3
};

// The first is SSX 3's name, the others are descriptive.
enum {
    kCROWDSYS_MAXVARIATIONS_PER_CATEGORY = 5,
    MAX_CROWD_OBJECTS = 15,
    MAX_CROWD_AMBIENCES = 3
};

// tCrowdInstance::mState. Descriptive names.
enum tCrowdAnticipation {
    CROWD_ANTICIPATE_OFF,
    CROWD_ANTICIPATE_WAITING, // for the rider's trick to be worth it
    CROWD_ANTICIPATE_PLAYING
};

// A list of up to five loaded files, one of which is picked at random (SSX 3's tCrowdFileList). Size 0x18.
struct tCrowdFileList {
    tCrowdFileList();
    ~tCrowdFileList();
    bool Load(const char* name, int memFlags); // adds a file (SSX 3's name)
    char* GetRandom(); // one of the files, or 0 when there are none
    void Purge(); // frees the files

    /* 0x00 */ int mNumEventData;
    /* 0x04 */ char* mpData[kCROWDSYS_MAXVARIATIONS_PER_CATEGORY];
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

// One crowd (SSX 3's tCrowdInstance; "CrowdInstances" is the allocation tag of the array). Size 0x190.
struct tCrowdInstance {
    tCrowdInstance();
    ~tCrowdInstance();
    // Descriptive name: Updates the sounds, level and pan of the crowd.
    void Update();
    // Descriptive name: Sets the volume of a crowd slot.
    void SetSlotVolume(int slot, int volume);
    // Descriptive name: Puts a crowd sound into a free slot and returns its index.
    int AddSound(cSndPlayOpts& opts, int sound);
    // Descriptive name: Stops a crowd slot and frees it.
    void StopSlot(int slot, float fadeTime);
    // Descriptive name: Stops every crowd slot.
    void StopAll(float fadeTime);
    // Descriptive name: Plays the crowd's cheer for a trick.
    void PlayTrick(int intensity);
    // Descriptive name: Plays the crowd's reaction to a fall.
    void PlayFall(int intensity);
    // Descriptive name: Marks that the crowd starts to anticipate a trick.
    void StartAnticipate();
    // Descriptive name: Ends the crowd's anticipation.
    void StopAnticipate();
    // Descriptive name: Stops the swell of the crowd sound.
    void StopSwell();
    // Descriptive name: Updates the pitch and volume of the crowd's swell.
    void UpdateSwell(cBankMonitorInstance* monitor, float delta);

    /* 0x000 */ int mViewPort;
    /* 0x004 */ char Unknown004[0xC];
    /* 0x010 */ t4Vector mPosition; // the crowd's position vector, given to the play options
    /* 0x020 */ tCrowdSlot mCrowdObjectsInfo[MAX_CROWD_OBJECTS];
    /* 0x0D4 */ int mNumCrowdObjects;
    /* 0x0D8 */ int mBank;
    /* 0x0DC */ char Unknown0DC[0x4];
    /* 0x0E0 */ tCrowdEntry mCrowdAmbientInfo[MAX_CROWD_AMBIENCES];
    /* 0x170 */ int mNumCrowdAmbience;
    /* 0x174 */ int mHandle;
    /* 0x178 */ int mVolume;
    /* 0x17C */ float* mVolControl;
    /* 0x180 */ int mState; // a tCrowdAnticipation
    /* 0x184 */ int mAmbientCheerIntensity;
    /* 0x188 */ float mSwellTime;
    /* 0x18C */ int mLevel; // what it does: 1 to 3 cheers (intensity + 1), -1 to -3 reacts to a fall, 0 neither
};

// The crowd sound system, on the speech system (RTTI: cCrowdSys : cSpeechSys). Size 0x382C.
class cCrowdSys : public cSpeechSys {
public:
    cCrowdSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode);
    ~cCrowdSys();
    tCrowdLevelData* CROWD_GetData(int intensity) { return &CrowdData[intensity]; } // SSX 3's name
    // Overrides of slots 5 and 6 of cBankMonitor's vtable.
    virtual void BANKMONITOR_DestroyAll();
    virtual void BANKMONITOR_DestroyAll(tSndPlayCallback Callback) { cBankMonitor::BANKMONITOR_DestroyAll(Callback); }
    void CROWD_Update();
    void CROWD_Init(const char* configName, const char* level, int numInstances, int bank); // (SSX 3's name)
    void CROWD_ReadSection(FileParser& file); // (SSX 3's name)
    // Slot 15: the viewport's crowd level, pitch and volume (SSX 3's name).
    virtual int GetCrowdTrickLevel(int viewport, int* pitch, int* volume) = 0;
    // Descriptive name: Stops the crowds and frees their instances and data.
    void CROWD_Free();
    void CROWD_SplitHandle(int handle, int* instance, int* slot);
    void CROWD_Stop(int handle, float fadeTime);
    // Descriptive name: Sets the volume of the crowd sound with this handle.
    void CROWD_SetVolume(int handle, int volume);
    // Descriptive name: Plays a crowd's cheer for a trick.
    void CROWD_PlayTrick(int intensity, int instance);
    // Descriptive name: Plays a crowd's reaction to a fall.
    void CROWD_PlayFall(int intensity, int instance);
    // Descriptive name: Starts a crowd's anticipation.
    void CROWD_StartAnticipate(int instance);
    // Descriptive name: Ends a crowd's anticipation.
    void CROWD_StopAnticipate(int instance);
    void CROWD_Open(); // opens a level of play options (SSX 3's name)
    int CROWD_Play(int sound);
    // Descriptive name: Stops every crowd.
    void CROWD_StopAll();
    // Descriptive name: Passes the monitor's update on to its crowd's swell.
    void UpdateSwellCallback(cBankMonitorInstance* monitor, float delta);
    // Descriptive name: Returns the level of a crowd.
    int GetInstanceIntensity(int instance);

    /* 0x3728 */ int mNumInstances;
    /* 0x372C */ tCrowdInstance* mpCrowdInstances;
    /* 0x3730 */ tCrowdLevelData CrowdData[keCrowdIntensity_Num];
};

// The crowd system, set by its constructor.
extern cCrowdSys* gpCrowdSys;

#endif /* SOUND_CROWDSYS_H */
