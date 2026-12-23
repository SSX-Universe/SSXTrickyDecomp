#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"

// Why the last check failed: 1 bad free link, 2 an end block or free block without its type bit, 3 no end mark,
// 4 unknown signature, 5 a neighbour doesn't link back, 6 a broken free list (SSX 3's gMemValidError).
extern int D_003BB9AC;
#endif

INCLUDE_ASM("mem/memvalid", func_00252248);
#ifdef SKIP_ASM
// Partial (92.3%, SN compiler): retail also passes 0x18 and 0, but include/realmem.h declares one parameter.
// Whether a free list link points at a block header.
int func_00252248(MEMBLOCK* block)
{
    int valid = 0;

    if (func_002CE2C0(block) && (block->signature == 0x4246 || block->signature == 0x4253)) {
        valid = 1;
    } else {
        D_003BB9AC = 1;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002CDCC8);
#ifdef SKIP_ASM
// Checks a block's signature, free links and end mark. Returns 2 for a block that has no end mark to check.
int func_002CDCC8(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == 0x4253) {
        if (block->type & 0x8000) {
            valid = 2;
        } else {
            D_003BB9AC = 2;
        }
    } else if (block->signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = func_00252248(reinterpret_cast<MEMBLOCK*>(free->nextfree));
            if (valid) {
                valid = func_00252248(reinterpret_cast<MEMBLOCK*>(free->prevfree));
            }
        }
    } else if (block->signature == 0x424D) {
        if (block->type & 0x200) {
            unsigned char* mark =
                reinterpret_cast<unsigned char*>(block->size + reinterpret_cast<int>(block) + sizeof(MEMBLOCK));
            unsigned int value = 0;
            int count = 4;
            while (count--) {
                value = (value << 8) + *mark++;
            }
            if (value == 0x42454E44) { // "BEND"
                valid = 1;
            } else {
                D_003BB9AC = 3;
            }
        } else {
            valid = 2;
        }
    } else {
        D_003BB9AC = 4;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002CDDC0);
#ifdef SKIP_ASM
// Whether a block's neighbours (a free block's list neighbours) link back to it.
int func_002CDDC0(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == 0x4253) {
        if (block->type & 0x8000) {
            valid = 2;
        } else {
            D_003BB9AC = 2;
        }
    } else if (block->signature == 0x4246) {
        if (block->type & 0x4000) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = free->nextfree->prevfree == free && free->prevfree->nextfree == free;
            if (!valid) {
                D_003BB9AC = 5;
            }
        }
    } else if (block->signature == 0x424D) {
        valid = block->next->prev == block && block->prev->next == block;
        if (!valid) {
            D_003BB9AC = 5;
        }
    } else {
        D_003BB9AC = 4;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002CDE70);
#ifdef SKIP_ASM
// Whether the free list leads back to its head in both directions.
int func_002CDE70(FREEBLOCK* block)
{
    int valid = 0;
    FREEBLOCK* head = block;

    do {
        block = block->nextfree;
    } while (block->signature == 0x4246 && (block->type & 0x4000));
    if (block->signature == 0x4253) {
        do {
            block = block->prevfree;
        } while (block->signature == 0x4246 && (block->type & 0x4000));
        valid = block == head;
    }
    if (!valid) {
        D_003BB9AC = 6;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002CDF08);
#ifdef SKIP_ASM
// Checks every block of a class and its free list.
int func_002CDF08(int classID)
{
    MEMCLASS* mem = D_0034EFF8[classID & 0xF];
    int valid;

    if (mem->mutex) {
        func_002CF4D0(mem->mutex);
    }
    MEMBLOCK* block = mem->bottomblock;
    do {
        valid = 0;
        if (func_002CDCC8(block) && func_002CDDC0(block)) {
            valid = 1;
        }
        if (valid) {
            block = block->next;
        }
    } while (block && valid);
    if (valid) {
        valid = func_002CDE70(&mem->freehead);
    }
    if (mem->mutex) {
        func_002CF550(mem->mutex);
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002CDFD8__Fv);
#ifdef SKIP_ASM
// Checks every class.
int func_002CDFD8(void)
{
    int valid = 1;
    for (int i = 0; i < 16 && valid; i++) {
        if (D_0034EFF8[i]) {
            valid = func_002CDF08(i);
        }
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", func_002CE04C__FPCvi);
