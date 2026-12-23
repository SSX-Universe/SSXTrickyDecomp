#include "common.h"
#include "snd.h"
#include "realmem.h"
#include "sound/ps2soundman.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/ps2soundman", func_00225FA0);
#ifdef SKIP_ASM
// The sound library's message callback: does nothing.
int func_00225FA0()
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
    mSoundHeap = new ("mSoundHeap", 0) char[0x32000];
    SNDSYS_vectortoreal();
    SetMode(mode);
    SNDSYSI_init(mSoundHeap, 0x32000, 0x21);
    mUnusedHead = 31;
    mFreedHead = -1;
    for (int i = 31; i >= 0; i--) {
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
    options.vec.Unknown08 = func_00225FA0;
    options.set.outputrate = 36000;
    options.set.loadiopmodules = 0;
    options.set.resamplequality = 50;
    options.set.outputrateiopcpu = 24000;
    options.set.iopcpuresamplequality = 50;
    switch (mode) {
    case keSOUNDDEF_MODE_Num:
        if (mMode == 1) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 24;
        options.set.outputchannels = 4;
        options.set.numrendermodes = mode;
        options.set.rendermode[0] = 0x28;
        options.set.rendermode[1] = 0x120;
        options.set.rendermode[2] = 0x24;
        options.set.outputspdifmode = 2;
        SNDSYS_linkdtsencoder();
        mMode = 2;
        break;
    case keSOUNDDEF_MODE_DOLBYSURROUND:
        if (mMode == mode) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 48;
        options.set.outputspdifmode = 1;
        options.set.outputchannels = mode;
        options.set.numrendermodes = 6;
        options.set.rendermode[0] = 0x48;
        options.set.rendermode[1] = 0x140;
        options.set.rendermode[2] = 0x44;
        options.set.rendermode[3] = 0x28;
        options.set.rendermode[4] = 0x120;
        options.set.rendermode[5] = 0x24;
        mMode = 1;
        break;
    case keSOUNDDEF_MODE_MONO:
    case keSOUNDDEF_MODE_STEREO:
        if (mMode == 2) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 48;
        options.set.outputspdifmode = 1;
        options.set.outputchannels = 2;
        options.set.numrendermodes = 3;
        options.set.rendermode[0] = 0x28;
        options.set.rendermode[1] = 0x120;
        options.set.rendermode[2] = 0x24;
        mMode = 1;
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
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_002267C8(void* block)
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

INCLUDE_ASM("sound/ps2soundman", func_00226808__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00226808(void* block)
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
