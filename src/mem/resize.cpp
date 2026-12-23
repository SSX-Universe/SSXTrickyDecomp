#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "memfill.h"
#include "realthread.h"
#endif

INCLUDE_ASM("mem/resize", MEM_tailsize);
#ifdef SKIP_ASM
int MEM_tailsize(int type)
{
    return D_0034EFF8[type & 15]->infosize;
}
#endif

INCLUDE_ASM("mem/resize", func_002CD9B0);
#ifdef SKIP_ASM
int func_002CD9B0(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->size;
}
#endif

INCLUDE_ASM("mem/resize", func_002CD9B8);
#ifdef SKIP_ASM
const char* func_002CD9B8(void* data)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data) - 1;
    int type = block->type;
    const char* name = 0;
    if (type & 0x100) {
        name = static_cast<char*>(data) + block->size + MEM_tailsize(type);
    }
    return name;
}
#endif

INCLUDE_ASM("mem/resize", func_002CDA10);
#ifdef SKIP_ASM
int func_002CDA10(void* data)
{
    return (static_cast<MEMBLOCK*>(data) - 1)->type;
}
#endif

INCLUDE_ASM("mem/resize", _MEM_resize);
#ifdef SKIP_ASM
// Absorbs a free block that follows, moves the info after the data to the new end and frees what is left over.
void* _MEM_resize(void* data, int size)
{
    MEMBLOCK* block = static_cast<MEMBLOCK*>(data) - 1;
    int type = block->type;
    MEMCLASS* mem = D_0034EFF8[type & 0xF];

    if (mem->mutex) {
        func_002CF4D0(mem->mutex);
    }
    MEMBLOCK* next = block->next;
    if (next->type & 0x4000) {
        FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(next);
        FREEBLOCK* prevfree = free->prevfree;
        FREEBLOCK* nextfree = free->nextfree;
        prevfree->nextfree = nextfree;
        nextfree->prevfree = prevfree;
        free->signature = 0x424F;
        free->type &= ~0x4000;
        next = next->next;
        block->next = next;
        next->prev = block;
    }
    int used = size;
    if (used < 8) {
        if (used == -1) {
            used = 0x40000000;
        } else if (used >= 0) {
            used = 8;
        }
    }
    int info = func_002CC9A0(func_002CD9B8(data), type);
    int largest = reinterpret_cast<char*>(next) - reinterpret_cast<char*>(block) - sizeof(MEMBLOCK);
    used = ((used + info + 0xF + mem->defaultalign) & -mem->defaultalign) - sizeof(MEMBLOCK);
    if (largest < used) {
        used = largest;
        size = largest - info;
    }
    MEM_move(static_cast<char*>(data) + size, static_cast<char*>(data) + block->size, info);
    block->size = size;
    if (largest - used > 0x40) {
        MEMBLOCK* rest = reinterpret_cast<MEMBLOCK*>(static_cast<char*>(data) + (used + sizeof(MEMBLOCK)));
        MEM_initblock(rest, 0, 0, 0, 0, block, next);
        FREE_add(mem, rest);
        next->prev = rest;
        block->next = rest;
    }
    if (mem->mutex) {
        func_002CF550(mem->mutex);
    }
    return data;
}
#endif
