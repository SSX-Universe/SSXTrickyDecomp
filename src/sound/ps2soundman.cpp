#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "snd.h"
#include "realmem.h"
#include "snd_internal.h"
#include "sound/ps2soundman.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/ps2soundman", nullSoundCallback__Fv);
#ifdef SKIP_ASM
// Descriptive name: a callback of the sound library that does nothing.
int nullSoundCallback()
{
    return 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", __16cPS2SoundManager);
#ifdef SKIP_ASM
cPS2SoundManager::cPS2SoundManager()
{
    mSoundHeap = 0;
    mMode = 0;
    mMainMemHighAddr = -1;
    mUnusedHead = -1;
    mFreedHead = -1;
    mLoadLimited = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", _$_16cPS2SoundManager);
#ifdef SKIP_ASM
cPS2SoundManager::~cPS2SoundManager()
{
    if (mSoundHeap) {
        delete[] mSoundHeap;
    }
}
#endif

INCLUDE_ASM("sound/ps2soundman", Init__16cPS2SoundManager14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
void cPS2SoundManager::Init(eSOUNDDEF_MODE mode)
{
    mSoundHeap = new ("mSoundHeap", 0) char[SOUND_HEAP_SIZE];
    SNDSYS_vectortoreal();
    SetMode(mode);
    SNDSYSI_init(mSoundHeap, SOUND_HEAP_SIZE, 33);
    mUnusedHead = NUM_SOUND_BLOCKS - 1;
    mFreedHead = -1;
    for (int i = NUM_SOUND_BLOCKS - 1; i >= 0; i--) {
        mBlocks[i].mId = i;
        mBlocks[i].lowAddr = -1;
        mBlocks[i].highAddr = -1;
        mBlocks[i].size = 0;
        mBlocks[i].state = kePS2SoundMemAllocState_Unused;
        mBlocks[i].mNext = i - 1;
    }
    mLoadLimited = 0;
    int base = 0;
    int size = SNDmemlargest(&base);
    mMainMemHighAddr = base + size;
}
#endif

INCLUDE_ASM("sound/ps2soundman", SetMode__16cPS2SoundManager14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cPS2SoundManager::SetMode(eSOUNDDEF_MODE mode)
{
    SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.vec.Unknown08 = nullSoundCallback;
    options.set.outputrate = 36000;
    options.set.loadiopmodules = 0;
    options.set.resamplequality = 50;
    options.set.outputrateiopcpu = 24000;
    options.set.iopcpuresamplequality = 50;
    switch (mode) {
    case keSOUNDDEF_MODE_Num:
        if (mMode == SOUND_OUTPUT_STEREO) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 24;
        options.set.outputchannels = 4;
        options.set.numrendermodes = 3;
        options.set.rendermode[0] = RENDERMODE_SPU | RENDERMODE_PAN;
        options.set.rendermode[1] = RENDERMODE_IOPCPU | RENDERMODE_PAN;
        options.set.rendermode[2] = RENDERMODE_MAINCPU | RENDERMODE_PAN;
        options.set.outputspdifmode = SPDIF_DTS;
        SNDSYS_linkdtsencoder();
        mMode = SOUND_OUTPUT_DTS;
        break;
    case keSOUNDDEF_MODE_DOLBYSURROUND:
        if (mMode == SOUND_OUTPUT_DTS) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 48;
        options.set.outputspdifmode = SPDIF_PCM;
        options.set.outputchannels = 2;
        options.set.numrendermodes = 6;
        options.set.rendermode[0] = RENDERMODE_SPU | RENDERMODE_SURROUND;
        options.set.rendermode[1] = RENDERMODE_IOPCPU | RENDERMODE_SURROUND;
        options.set.rendermode[2] = RENDERMODE_MAINCPU | RENDERMODE_SURROUND;
        options.set.rendermode[3] = RENDERMODE_SPU | RENDERMODE_PAN;
        options.set.rendermode[4] = RENDERMODE_IOPCPU | RENDERMODE_PAN;
        options.set.rendermode[5] = RENDERMODE_MAINCPU | RENDERMODE_PAN;
        mMode = SOUND_OUTPUT_STEREO;
        break;
    case keSOUNDDEF_MODE_MONO:
    case keSOUNDDEF_MODE_STEREO:
        if (mMode == SOUND_OUTPUT_DTS) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 48;
        options.set.outputspdifmode = SPDIF_PCM;
        options.set.outputchannels = 2;
        options.set.numrendermodes = 3;
        options.set.rendermode[0] = RENDERMODE_SPU | RENDERMODE_PAN;
        options.set.rendermode[1] = RENDERMODE_IOPCPU | RENDERMODE_PAN;
        options.set.rendermode[2] = RENDERMODE_MAINCPU | RENDERMODE_PAN;
        mMode = SOUND_OUTPUT_STEREO;
        break;
    }
    SNDSYS_setopts(&options);
    return keSOUNDMANAGER_SETMODE_SUCCESS;
}
#endif

INCLUDE_ASM("sound/ps2soundman", Shutdown__16cPS2SoundManager);
#ifdef SKIP_ASM
void cPS2SoundManager::Shutdown()
{
    SNDmemlimits(-1, -1);
    SNDSYS_restore();
    if (mSoundHeap) {
        delete[] mSoundHeap;
    }
    mSoundHeap = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", Construct__13cSoundManager);
#ifdef SKIP_ASM
cSoundManager* cSoundManager::Construct()
{
    return new ("PS2SoundManager", 0) cPS2SoundManager;
}
#endif

INCLUDE_ASM("sound/ps2soundman", AllocSoundMem__16cPS2SoundManageri);
#ifdef SKIP_ASM
// Reuses a freed block of the same size, splits a bigger one, or takes new memory below mMainMemHighAddr. Returns the
// block's id, -1 when there isn't room and -2 while loads are limited.
int cPS2SoundManager::AllocSoundMem(int size)
{
    tSoundBlock* block;

    if (mFreedHead >= 0) {
        tSoundBlock* prev = 0;
        block = &mBlocks[mFreedHead];
        for (;;) {
            if (block->size == size) {
                block->state = kePS2SoundMemAllocState_Used;
                if (prev) {
                    prev->mNext = block->mNext;
                }
                block->mNext = -1;
                return block->mId;
            }
            if (size < block->size) {
                tSoundBlock* split = AllocBlock();
                int end = block->highAddr;
                split->size = size;
                split->mNext = -1;
                split->highAddr = end;
                split->lowAddr = end - size;
                block->highAddr = end - size;
                block->size -= size;
                split->state = kePS2SoundMemAllocState_Used;
                return split->mId;
            }
            if (block->mNext < 0) {
                break;
            }
            prev = block;
            block = &mBlocks[block->mNext];
        }
    }

    int address = 0;
    if (SNDmemlargest(&address) < size) {
        return -1;
    }
    if (mLoadLimited) {
        return -2;
    }
    block = AllocBlock();
    int end = mMainMemHighAddr;
    block->size = size;
    block->mNext = -1;
    block->highAddr = end;
    block->lowAddr = end - size;
    block->state = kePS2SoundMemAllocState_Used;
    mMainMemHighAddr -= size;
    SNDmemlimits(-1, mMainMemHighAddr);
    return block->mId;
}
#endif

INCLUDE_ASM("sound/ps2soundman", DeallocSoundMem__16cPS2SoundManageri);
#ifdef SKIP_ASM
void cPS2SoundManager::DeallocSoundMem(int memHandle)
{
    tSoundBlock* block = &mBlocks[memHandle];
    int atTop = block->lowAddr == mMainMemHighAddr;
    block->state = kePS2SoundMemAllocState_Free;
    if (atTop) {
        FreeBlock(block);
        int head = mFreedHead;
        if (head >= 0) {
            do {
                tSoundBlock* next = &mBlocks[head];
                if (next->lowAddr != mMainMemHighAddr) {
                    break;
                }
                mFreedHead = next->mNext;
                FreeBlock(next);
                head = mFreedHead;
            } while (head >= 0);
        }
    } else if (mFreedHead < 0) {
        block->mNext = mFreedHead;
        mFreedHead = block->mId;
    } else {
        tSoundBlock* prev = 0;
        tSoundBlock* other = &mBlocks[mFreedHead];
        for (;;) {
            if (block->lowAddr < other->lowAddr) {
                if (prev) {
                    block->mNext = prev->mNext;
                    prev->mNext = block->mId;
                    return;
                }
                block->mNext = mFreedHead;
                mFreedHead = block->mId;
                return;
            }
            if (other->mNext < 0) {
                other->mNext = block->mId;
                block->mNext = -1;
                return;
            }
            prev = other;
            other = &mBlocks[other->mNext];
        }
    }
}
#endif

INCLUDE_ASM("sound/ps2soundman", SetSoundMemLoadLimits__16cPS2SoundManageri);
#ifdef SKIP_ASM
void cPS2SoundManager::SetSoundMemLoadLimits(int soundMemHandle)
{
    mLoadLimited = 1;
    tSoundBlock* block = &mBlocks[soundMemHandle];
    SNDmemlimits(block->lowAddr, block->highAddr);
}
#endif

INCLUDE_ASM("sound/ps2soundman", RestoreSoundMemLoadLimits__16cPS2SoundManager);
#ifdef SKIP_ASM
void cPS2SoundManager::RestoreSoundMemLoadLimits()
{
    SNDmemlimits(-1, mMainMemHighAddr);
    mLoadLimited = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", AllocBlock__16cPS2SoundManager);
#ifdef SKIP_ASM
tSoundBlock* cPS2SoundManager::AllocBlock()
{
    if (mUnusedHead < 0) {
        return 0;
    }
    tSoundBlock* block = &mBlocks[mUnusedHead];
    mUnusedHead = block->mNext;
    block->mNext = -1;
    return block;
}
#endif

INCLUDE_ASM("sound/ps2soundman", FreeBlock__16cPS2SoundManagerP11tSoundBlock);
#ifdef SKIP_ASM
void cPS2SoundManager::FreeBlock(tSoundBlock* block)
{
    mMainMemHighAddr = block->highAddr;
    block->lowAddr = -1;
    block->highAddr = -1;
    block->size = 0;
    block->mNext = mUnusedHead;
    block->state = kePS2SoundMemAllocState_Unused;
    mUnusedHead = block->mId;
    if (!mLoadLimited) {
        SNDmemlimits(-1, mMainMemHighAddr);
    }
}
#endif

INCLUDE_RODATA("sound/ps2soundman", _vt$16cPS2SoundManager);

INCLUDE_ASM("sound/ps2soundman", __tf16cPS2SoundManager);

INCLUDE_ASM("sound/ps2soundman", __tf13cSoundManager);

INCLUDE_ASM("sound/ps2soundman", func_002267C8__FPv);

INCLUDE_ASM("sound/ps2soundman", func_00226808__FPv);
