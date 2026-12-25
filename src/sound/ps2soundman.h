#ifndef SOUND_PS2SOUNDMAN_H
#define SOUND_PS2SOUNDMAN_H

#include "common.h"
#include "sound/soundsys.h"

// The state of a block. The values are July 17's (an assert there has "pCurrNode->state ==
// kePS2SoundMemAllocState_Used"); the enum's own name is made from theirs.
enum ePS2SoundMemAllocState {
    kePS2SoundMemAllocState_Unused,
    kePS2SoundMemAllocState_Free,
    kePS2SoundMemAllocState_Used
};

// Descriptive names.
enum {
    NUM_SOUND_BLOCKS = 32,
    SOUND_HEAP_SIZE = 0x32000
};

// One block of the sound heap (descriptive name; the members have SSX 3's). Size 0x18.
struct tSoundBlock {
    /* 0x00 */ int mId; // its index in mBlocks
    /* 0x04 */ int lowAddr; // the block's lowest address
    /* 0x08 */ int highAddr; // one past its highest
    /* 0x0C */ int size;
    /* 0x10 */ ePS2SoundMemAllocState state;
    /* 0x14 */ int mNext; // the next block in the free or used list, or -1
};

// Descriptive names: what the console puts out.
enum tSoundOutput {
    SOUND_OUTPUT_STEREO = 1, // two channels, also with surround sound mixed in
    SOUND_OUTPUT_DTS = 2,
};

// The PS2's sound memory manager. Blocks are taken downwards from the top of the sound library's memory; a block
// freed above the lowest one waits in a list sorted by address. Size 0x320. The vtable pointer is at 0x0.
class cPS2SoundManager : public cSoundManager {
public:
    cPS2SoundManager();
    virtual void Init(eSOUNDDEF_MODE mode);
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual void Shutdown();
    virtual int AllocSoundMem(int size);
    virtual void DeallocSoundMem(int memHandle);
    virtual void SetSoundMemLoadLimits(int soundMemHandle);
    virtual void RestoreSoundMemLoadLimits();
    virtual ~cPS2SoundManager(); // slot 8: cSoundManager declares no destructor

    tSoundBlock* AllocBlock(); // takes a block from the unused list
    void FreeBlock(tSoundBlock* block); // gives back the lowest block

    /* 0x004 */ char* mSoundHeap;
    /* 0x008 */ int mMode; // tSoundOutput; 0 before the first SetMode, and only a restart changes it
    /* 0x00C */ tSoundBlock mBlocks[NUM_SOUND_BLOCKS];
    /* 0x30C */ int mMainMemHighAddr; // the lowest address handed out
    /* 0x310 */ int mUnusedHead; // unused blocks, or -1
    /* 0x314 */ char Unknown314[0x4]; // nothing uses it
    /* 0x318 */ int mFreedHead; // freed blocks above mMainMemHighAddr, by address, or -1
    /* 0x31C */ bool mLoadLimited;
};

#endif /* SOUND_PS2SOUNDMAN_H */
