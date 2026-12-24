#ifndef SOUND_ICEPICK_WORLDTRIGGERMANAGER_H
#define SOUND_ICEPICK_WORLDTRIGGERMANAGER_H

#include "common.h"
#include "math/vector.h"

class cBoarder;

// The world triggers that the code tells apart: a sound bank of their own, named after its file, or a crowd's sound (the crowd's
// and the chant's names are descriptive). Type and prefix are SSX 3's; its numbers differ. 0x5F and 0x86 both play either traffic
// loop. The others are level data and play a patch of the common bank.
enum eAudioTrigger {
    kAUDIO_TRIGGER_Dynkicker1 = 0x4F,
    kAUDIO_TRIGGER_Dynkicker2 = 0x50,
    kAUDIO_TRIGGER_GoGo1 = 0x51,
    kAUDIO_TRIGGER_GoGo2 = 0x52,
    kAUDIO_TRIGGER_Gravelpit = 0x53,
    kAUDIO_TRIGGER_Helicopter2 = 0x54,
    kAUDIO_TRIGGER_Megaplexfan = 0x55,
    kAUDIO_TRIGGER_Movingramp = 0x56,
    kAUDIO_TRIGGER_Octocar1 = 0x57,
    kAUDIO_TRIGGER_River = 0x58,
    kAUDIO_TRIGGER_RiverSmall = 0x59,
    kAUDIO_TRIGGER_Snowmachine = 0x5A,
    kAUDIO_TRIGGER_Snowmachinemist = 0x5B,
    kAUDIO_TRIGGER_Snowcat = 0x5C,
    kAUDIO_TRIGGER_Steam1 = 0x5D,
    kAUDIO_TRIGGER_Steam2 = 0x5E,
    kAUDIO_TRIGGER_Trafficloop = 0x5F,
    kAUDIO_TRIGGER_Truckidle = 0x60,
    kAUDIO_TRIGGER_Crowd_1 = 0x61,
    kAUDIO_TRIGGER_Crowd_2 = 0x62,
    kAUDIO_TRIGGER_Crowd_3 = 0x63,
    kAUDIO_TRIGGER_Chant = 0x66,
    kAUDIO_TRIGGER_Birds1 = 0x67,
    kAUDIO_TRIGGER_Cowbell = 0x68,
    kAUDIO_TRIGGER_CowbellsWoo = 0x69,
    kAUDIO_TRIGGER_Dog1 = 0x6A,
    kAUDIO_TRIGGER_Tunnel1 = 0x6B,
    kAUDIO_TRIGGER_Woo1 = 0x6C,
    kAUDIO_TRIGGER_Woo2 = 0x6D,
    kAUDIO_TRIGGER_Bird_Crows = 0x6E,
    kAUDIO_TRIGGER_Bird_Eagle = 0x6F,
    kAUDIO_TRIGGER_Bird_Flap = 0x70,
    kAUDIO_TRIGGER_Bird_Owl = 0x71,
    kAUDIO_TRIGGER_Bird_Woodpecker = 0x72,
    kAUDIO_TRIGGER_Coyote = 0x73,
    kAUDIO_TRIGGER_Wind1 = 0x74,
    kAUDIO_TRIGGER_Wind2 = 0x75,
    kAUDIO_TRIGGER_Wolf = 0x76,
    kAUDIO_TRIGGER_Plane_Far = 0x77,
    kAUDIO_TRIGGER_Birds_Summer = 0x78,
    kAUDIO_TRIGGER_Birds_Vulture = 0x79,
    kAUDIO_TRIGGER_Birds_Tropical = 0x7A,
    kAUDIO_TRIGGER_Boat = 0x7B,
    kAUDIO_TRIGGER_TV1 = 0x7C,
    kAUDIO_TRIGGER_TV2 = 0x7D,
    kAUDIO_TRIGGER_TV3 = 0x7E,
    kAUDIO_TRIGGER_TV4 = 0x7F,
    kAUDIO_TRIGGER_Dog2 = 0x80,
    kAUDIO_TRIGGER_Parkade = 0x81,
    kAUDIO_TRIGGER_MineShaft = 0x82,
    kAUDIO_TRIGGER_RattleSnake = 0x83,
    kAUDIO_TRIGGER_Seagulls1 = 0x84,
    kAUDIO_TRIGGER_Seagulls2 = 0x85,
    kAUDIO_TRIGGER_Traffic_Loop2 = 0x86,
    kAUDIO_TRIGGER_Penguins = 0x87,
    kAUDIO_TRIGGER_Birds_Nightingale = 0x88,
    kAUDIO_TRIGGER_Dog3 = 0x89,
    kAUDIO_TRIGGER_Birds_Hawk = 0x8A,
    kAUDIO_TRIGGER_Birds_Lark = 0x8B,
    kAUDIO_TRIGGER_Birds_Pigeon = 0x8C,
    kAUDIO_TRIGGER_Birds_Falcon = 0x8D,
    kAUDIO_TRIGGER_Birds_Woodpecker2 = 0x8E,
    kAUDIO_TRIGGER_Birds_Sparrow = 0x8F,
    kAUDIO_TRIGGER_Bird_Crows2 = 0x90,
    kAUDIO_TRIGGER_Bird_Crows3 = 0x91,
    kAUDIO_TRIGGER_Bird_Eagle2 = 0x92,
    kAUDIO_TRIGGER_Bird_Eagle3 = 0x93,
    kAUDIO_TRIGGER_SkyTrain_Outdoors = 0x9F,
    kAUDIO_TRIGGER_SkyTrainStation = 0xA0,
    kAUDIO_TRIGGER_Mall = 0xA1,
    kAUDIO_TRIGGER_Sewer = 0xA2,
    kAUDIO_TRIGGER_Office = 0xA3,
    kAUDIO_TRIGGER_Port = 0xA4,
    kAUDIO_TRIGGER_Alleyway_1 = 0xA5,
    kAUDIO_TRIGGER_Alleyway_2 = 0xA6,
    kAUDIO_TRIGGER_Alleyway_3 = 0xA7,
    kAUDIO_TRIGGER_Alleyway_4 = 0xA8,
    kAUDIO_TRIGGER_Alleyway_5 = 0xA9,
    kAUDIO_TRIGGER_Alleyway_6 = 0xAA,
    kAUDIO_TRIGGER_Alleyway_7 = 0xAB,
    kAUDIO_TRIGGER_Alleyway_8 = 0xAC,
    kAUDIO_TRIGGER_ElectricRoof = 0xAD,
    kAUDIO_TRIGGER_ElectricRoof2 = 0xAE,
    kAUDIO_TRIGGER_Magnetic_Turbo_Donut = 0xAF,
    kAUDIO_TRIGGER_Super_Conducting_Collider = 0xB0,
    kAUDIO_TRIGGER_CopCar = 0xB1,
    kAUDIO_TRIGGER_Waterfall = 0xB2,
    kAUDIO_TRIGGER_Construction1 = 0xB7,
    kAUDIO_TRIGGER_Construction2 = 0xB8,
    kAUDIO_TRIGGER_UFO = 0xB9,
};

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
