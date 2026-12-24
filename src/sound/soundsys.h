#ifndef SOUND_SOUNDSYS_H
#define SOUND_SOUNDSYS_H

#include "common.h"

// The speaker mode the sound system runs in (SSX 3's PSP enum).
enum eSOUNDDEF_MODE {
    keSOUNDDEF_MODE_MONO = 0,
    keSOUNDDEF_MODE_STEREO = 1,
    keSOUNDDEF_MODE_DOLBYSURROUND = 2,
    keSOUNDDEF_MODE_DTS = 3, // descriptive name: four channels as DTS; SSX 3's enum ends before it
};

// Descriptive names, for the sound library: the pitch a sound was recorded at, as a multiplier with 12 bits after the
// point, and the middle of the bend.
enum { SOUND_PITCH_NORMAL = 0x1000, SOUND_BEND_NONE = 64 };

// The result of cSoundSys::SetMode (SSX 3's PSP enum).
enum eSOUNDMANAGER_SETMODE {
    keSOUNDMANAGER_SETMODE_FAIL = 0,
    keSOUNDMANAGER_SETMODE_RESTART = 1,
    keSOUNDMANAGER_SETMODE_SUCCESS = 2,
};

// The platform's sound memory manager (cPS2SoundManager on the PS2).
class cSoundManager {
public:
    virtual void Init(eSOUNDDEF_MODE mode) = 0;
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode) = 0;
    virtual void Shutdown() = 0;
    virtual int AllocSoundMem(int size) = 0;
    virtual void DeallocSoundMem(int memHandle) = 0;
    virtual void SetSoundMemLoadLimits(int soundMemHandle) = 0;
    virtual void RestoreSoundMemLoadLimits() = 0;
    static cSoundManager* Construct(); // makes the platform's manager
};

// The base of every sound system class, inherited virtually. The vtable pointer sits at 0x4, after pManager.
class cSoundSys {
public:
    cSoundSys(eSOUNDDEF_MODE mode);
    virtual ~cSoundSys();
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual void Unknown_2() = 0;
    virtual unsigned int SndRand() = 0;
    cSoundManager* GetSoundManager(); // SSX 3's name

    /* 0x0 */ cSoundManager* pManager;
    /* 0x4 */ // vtable pointer
};

// The one cSoundSys (set by its constructor).
extern cSoundSys* SoundSys;

#endif /* SOUND_SOUNDSYS_H */
