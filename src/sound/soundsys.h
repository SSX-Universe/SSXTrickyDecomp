#ifndef SOUND_SOUNDSYS_H
#define SOUND_SOUNDSYS_H

#include "common.h"

// The speaker mode the sound system runs in (SSX 3's PSP enum).
enum eSOUNDDEF_MODE {
    keSOUNDDEF_MODE_MONO = 0,
    keSOUNDDEF_MODE_STEREO = 1,
    keSOUNDDEF_MODE_DOLBYSURROUND = 2,
    keSOUNDDEF_MODE_Num = 3,
};

// The result of cSoundSys::SetMode (SSX 3's PSP enum).
enum eSOUNDMANAGER_SETMODE {
    keSOUNDMANAGER_SETMODE_FAIL = 0,
    keSOUNDMANAGER_SETMODE_RESTART = 1,
    keSOUNDMANAGER_SETMODE_SUCCESS = 2,
};

// The platform's sound memory manager (cPS2SoundManager on the PS2). Virtual order follows the retail calls
// (SetMode +0x10, Shutdown +0x18, AllocSoundMem +0x20, DeallocSoundMem +0x28, SetSoundMemLoadLimits +0x30,
// RestoreSoundMemLoadLimits +0x38) and the SSX 3 decomp; the slots no decompiled code calls are placeholders.
// They are pure: retail has the class's type name in every file that includes this header, and no function of the class
// but Construct.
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
    cSoundManager* GetSoundManager(); // SSX 3's name (inline there)

    /* 0x0 */ cSoundManager* pManager;
    /* 0x4 */ // vtable pointer
};

// The one cSoundSys (set by its constructor).
extern cSoundSys* D_003436F8;

#endif /* SOUND_SOUNDSYS_H */
