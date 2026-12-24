#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "bx/blockman.h"
#include "realmem.h"

INCLUDE_ASM("bx/blockman", __9cBlockMan);
#ifdef SKIP_ASM
cBlockMan::cBlockMan()
{
    Start = 0;
    Size = 0;
    Groups = 0;
    NumGroups = 0;
}
#endif

INCLUDE_ASM("bx/blockman", init__9cBlockManiPC14tBlockPoolDesc);
#ifdef SKIP_ASM
// Allocates one buffer holding the group table and every group's blocks (each with its header), and links each
// group's blocks into a free list.
void cBlockMan::init(int numPools, const tBlockPoolDesc* descs)
{
    Size = 0;
    for (int i = 0; i < numPools; i++) {
        Size += descs[i].NumBlocks * (allignSize(descs[i].BlockSize) + sizeof(tMemBlock));
    }
    int tableSize = allignSize(numPools * sizeof(tBlockGroup));
    Size += tableSize;
    char* memory = new ("BlockManMem", 0) char[Size];
    NumGroups = numPools;
    Start = reinterpret_cast<int>(memory);
    Groups = reinterpret_cast<tBlockGroup*>(memory);
    memory += tableSize;
    for (int pool = 0; pool < numPools; pool++) {
        int blockSize = allignSize(descs[pool].BlockSize);
        Groups[pool].FreeBlocks = reinterpret_cast<tMemBlock*>(memory);
        Groups[pool].MemBlock = memory;
        Groups[pool].Size = blockSize;
        blockSize += sizeof(tMemBlock);
        Groups[pool].NumBlocks = descs[pool].NumBlocks;
        memory += Groups[pool].NumBlocks * blockSize;
        for (int j = 0; j < Groups[pool].NumBlocks; j++) {
            tMemBlock* block = reinterpret_cast<tMemBlock*>(Groups[pool].MemBlock + j * blockSize);
            tMemBlock* next = reinterpret_cast<tMemBlock*>(Groups[pool].MemBlock + (j + 1) * blockSize);
            block->Next = j == Groups[pool].NumBlocks - 1 ? 0 : next;
        }
    }
}
#endif

INCLUDE_ASM("bx/blockman", purge__9cBlockMan);
#ifdef SKIP_ASM
void cBlockMan::purge()
{
    if (Start) {
        delete[] reinterpret_cast<char*>(Start);
    }
    Start = 0;
    Size = 0;
    Groups = 0;
    NumGroups = 0;
}
#endif

INCLUDE_ASM("bx/blockman", MemPool_Alloc);
#ifdef SKIP_ASM
// Takes a free block from the first group whose blocks are big enough and still has one. When none does it
// returns 0, and so does operator new. Only the callers that give new the flag 0x20000000 test for that.
void* MemPool_Alloc(tMemPool* pool, int size, int flags, const char* name, int arg5, int arg6)
{
    cBlockMan* man = static_cast<cBlockMan*>(pool);
    int numGroups = man->NumGroups;
    for (int i = 0; i < numGroups; i++) {
        if (man->Groups[i].Size >= size && man->Groups[i].FreeBlocks) {
            tMemBlock* block = man->Groups[i].FreeBlocks;
            block->Group = i;
            man->Groups[i].FreeBlocks = block->Next;
            block->Name = name;
            block->Unknown08 = arg5;
            block->Unknown0C = arg6;
            return block + 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("bx/blockman", func_0023D420);
#ifdef SKIP_ASM
// Puts a block back on the free list of its group.
void func_0023D420(tMemPool* pool, void* data)
{
    tMemBlock* block = static_cast<tMemBlock*>(data) - 1;
    tBlockGroup* group = &static_cast<cBlockMan*>(pool)->Groups[block->Group];
    block->Next = group->FreeBlocks;
    group->FreeBlocks = block;
}
#endif

#ifdef SKIP_ASM
cBlockMan gBlockMan;
#endif

INCLUDE_ASM("bx/blockman", _GLOBAL_$I$__9cBlockMan);

INCLUDE_ASM("bx/blockman", func_0023D458);
