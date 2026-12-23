#ifndef SOUND_ICEPICK_WORLDTRIGGERMANAGER_H
#define SOUND_ICEPICK_WORLDTRIGGERMANAGER_H

#include "common.h"
#include "math/vector.h"

class cBoarder;

// One world sound trigger: a sound a track object plays while the camera is near it. Size 0x50 (SSX 3's is 0x70:
// Tricky's has no swap string, only the handle of the bank a swap trigger loads). SSX 3's cWorldTriggerInstance;
// the names are its PSP names. Only the members used by decompiled code are named. Bools are 4 bytes here.
class cWorldTriggerInstance {
public:
    cWorldTriggerInstance();
    ~cWorldTriggerInstance();
    bool SameTriggerInstance(int ObjectRef, int VolNum, int ViewPort);
    void Update();
    void Stop();
    int TriggerToPatch(int trigger, int& bank, int& patch, int viewport);
    bool CrowdTrigger(int trigger);
    bool func_0022C648(int trigger, int& swapBank); // starts loading a swap trigger's bank
    void Reset();
    bool InUse() const { return m_bInUse; }
    void SetInUse(bool value) { m_bInUse = value; }
    bool Touched() const { return m_bTouch; }
    void Touch(bool value) { m_bTouch = value; }
    int GetAudioTrigger() const { return m_eAudioTrigger; }

    /* 0x00 */ bool m_bInUse;
    /* 0x04 */ int m_iObjectRef;
    /* 0x08 */ int m_iVolNum;
    /* 0x0C */ int m_eAudioTrigger;
    /* 0x10 */ float m_fVolume;
    /* 0x14 */ bool m_bPositional;
    /* 0x18 */ char Unknown18[8];
    /* 0x20 */ t4Vector m_vPosition;
    /* 0x30 */ int m_iAudioHandle;
    /* 0x34 */ bool m_bTouch;
    /* 0x38 */ bool m_bCrowdTrigger;
    /* 0x3C */ int m_iViewPort;
    /* 0x40 */ int m_iSwapBank; // handle of the bank a swap trigger loads, -1 for none
    /* 0x44 */ char Unknown44[0xC];
};

// Tracks which world sound triggers the camera is in. Size 0x4448 (SSX 3's is 0x344: Tricky's has a table of 0x4108
// bytes of trigger data it reads in place, where SSX 3 loads a settings file). Only the members used by decompiled
// code are named.
class cWorldTriggerManager {
public:
    cWorldTriggerManager();
    ~cWorldTriggerManager();
    cWorldTriggerInstance* GetFreeInstance();
    cWorldTriggerInstance* GetTriggerInstance(int ObjectRef, int VolNum, int ViewPort);
    // SSX 3's HandleTrigger takes the same arguments.
    void HandleTrigger(int ObjectRef, int VolNum, int ViewPort, int AudioTrigger, float Volume, bool Positional,
                       t3Vector Position);
    void Update();
    void StopAllTriggers();
    void StopTrigger(int audioTrigger);
    // Plays a collision sound for an instance; returns its handle, or -1 (SSX 3's name).
    int HandleCollision(int Inst, int AudioTrigger, const cBoarder* Rider, int Vol);
    // Gives the bank (6 for a swap trigger) and patch a trigger plays; viewport is not used.
    bool TriggerToPatch(int trigger, int& bank, int& patch, int viewport);
    // Whether a swap bank is loaded for another trigger (SSX 3's returns how many).
    bool SwapTriggerPlaying(int OtherThan);
    bool PlayingTriggerInstance(int ObjectRef, int VolNum, cWorldTriggerInstance* Inst);
    bool HasAfterCollisionTrigger(int pInst);
    int AfterCollisionTrigger(int trigger);
    bool ObjectHit(int Inst);
    void AddHitObject(int Inst);
    void Reset();
    void ResetStates();
    bool SwapTrigger(int trigger);
    bool func_0022E3F0(int trigger);
    // Turns trigger monitoring on or off; turning it on can be delayed (SSX 3's name).
    void MonitorTriggers(bool monitor, bool delayed);
    // Reads the chant bank list file at path: how many chant banks there are and the names of each character's
    // (descriptive name; not SSX 3's LoadTriggerInfo, which reads a binary trigger settings file).
    void LoadChantBanks(const char* path);

    /* 0x0000 */ cWorldTriggerInstance* m_aWorldTriggerInstances;
    // The file names of the chant banks of 13 characters, 20 each, in the order of the file's sections: Eddie, Kaori,
    // Luther, Mac, Moby, Zoe, JP, Elise, Psymon, Seeiah, Brodi, Marisol, general.
    /* 0x0004 */ char ChantBank[13][20][0x40];
    /* 0x4104 */ int NumCharChantBanks; // the file's CHARCHANTBANKS
    /* 0x4108 */ int NumGenChantBanks; // the file's GENCHANTBANKS
    /* 0x410C */ int mHitObjects[200];
    /* 0x442C */ int mNumHitObjects;
    /* 0x4430 */ int mLastHitObject;
    /* 0x4434 */ int mLastHitObjectChecked;
    /* 0x4438 */ bool mLastHitObjectResult;
    /* 0x443C */ bool mMonitorTriggers;
    /* 0x4440 */ int Unknown4440;
    /* 0x4444 */ int Unknown4444;
};

// Creates the world trigger manager if it does not exist yet (SSX 3's name).
void WORLDTRIGGERMANAGER_Init();
// Deletes the world trigger manager (SSX 3's name).
void WORLDTRIGGERMANAGER_DeInit();

// The one world trigger manager (SSX 3's name).
extern cWorldTriggerManager* gWorldTriggerManager;

#endif /* SOUND_ICEPICK_WORLDTRIGGERMANAGER_H */
