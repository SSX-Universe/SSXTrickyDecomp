#include "common.h"
#include "bx/blockman.h"
#include "bx/bxutil.h"
#include "util/bxps2memcard.h"

#ifdef SKIP_ASM
void debug_printf(const char* format, ...);

// The two per-character conversions.
short asciiToShiftJIS(unsigned char ascii);
unsigned char shiftJISToAscii(int character);
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", init__9cBlockManiPC14tBlockPoolDesc);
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

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D368__9cBlockMan);
#ifdef SKIP_ASM
void cBlockMan::func_0023D368()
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

INCLUDE_ASM("_Unknown/tu_0023D160", MemPool_Alloc);
#ifdef SKIP_ASM
// Takes a free block from the first group whose blocks are big enough and still has one; 0 when none does.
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

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D420);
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

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D448);

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D458);

INCLUDE_ASM("_Unknown/tu_0023D160", BXsrand__FUi);
#ifdef SKIP_ASM
void BXsrand(unsigned int seed)
{
    BXrandom.seed(seed);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", BXrand__Fv);
#ifdef SKIP_ASM
unsigned int BXrand()
{
    return BXrandom.random();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D4C8__FUi);
#ifdef SKIP_ASM
void func_0023D4C8(unsigned int seed)
{
    D_00345E70.seed(seed);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D4D8__Fv);
#ifdef SKIP_ASM
unsigned int func_0023D4D8()
{
    return D_00345E70.random();
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", AIfrand__Fff);
#ifdef SKIP_ASM
// A float in [lo, hi): random mantissa bits with the exponent of 1.0 give a value in [1, 2).
// 92.3%, see doc/problematic_functions.md
float AIfrand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } value;

    value.i = (func_0023D4D8() & 0x7FFFFF) | 0x3F800000;
    return lo + (hi - lo) * (value.f - 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", AIrangernd__Fff);
#ifdef SKIP_ASM
// A float in [c - r, c + r).
float AIrangernd(float c, float r)
{
    return c + r * AIfrand(-1.0f, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D5B0__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void func_0023D5B0(cBxReplayFrame* data)
{
    D_00345E70.func_002401B0(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", func_0023D5C0__FP14cBxReplayFrame);
#ifdef SKIP_ASM
void func_0023D5C0(cBxReplayFrame* data)
{
    D_00345E70.func_002401C8(data);
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", debug_printf__FPCce);
#ifdef SKIP_ASM
// The game's own printf; empty in retail.
void debug_printf(const char* format, ...)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", _GLOBAL_$I$init__9cBlockManiPC14tBlockPoolDesc);
#ifdef SKIP_ASM
cRandom BXrandom;
cRandom D_00345E70;
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", AsciiToShiftJIS__FPvPUsPCc);
#ifdef SKIP_ASM
// Converts a string to Shift-JIS; the first argument is unused.
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src)
{
    while (*src) {
        *dest++ = asciiToShiftJIS(*src++);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", ShiftJISToAscii__FPvPcPCs);
#ifdef SKIP_ASM
// Converts a string of 16-bit Shift-JIS characters to ASCII; the first argument is unused.
void ShiftJISToAscii(void*, char* dest, const short* src)
{
    for (; *src != 0; src++, dest++) {
        *dest = shiftJISToAscii(*src);
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0023D160", CreateInstance__8cMemCard);
#ifdef SKIP_ASM
cMemCard* cMemCard::CreateInstance()
{
    return new ("cPS2MemCard", 0x10) cPS2MemCard;
}
#endif

