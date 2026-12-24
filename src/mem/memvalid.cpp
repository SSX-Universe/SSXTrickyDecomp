#include "common.h"

#ifdef SKIP_ASM
#include "memclass.h"
#include "realthread.h"

// Why the last check failed. Descriptive names.
#define MEMERR_FREELINK 1 // a free list link doesn't lead to a free block
#define MEMERR_TYPE 2 // a sentinel without its type bit
#define MEMERR_ENDMARK 3 // no end mark: something wrote past the end
#define MEMERR_SIGNATURE 4 // not a block at all
#define MEMERR_NEIGHBOUR 5 // a neighbour doesn't link back
#define MEMERR_FREELIST 6 // the free list doesn't lead back to its head
int gMemValidError = 0;
#endif

INCLUDE_ASM("mem/memvalid", checkfreelink);
#ifdef SKIP_ASM
// Whether a free list link points at a block header.
int checkfreelink(MEMBLOCK* block)
{
    int valid = 0;

    if (MEMSYS_validaddress(block, sizeof(FREEBLOCK), 0) &&
        (block->signature == MEMSIG_FREE || block->signature == MEMSIG_SENTINEL)) {
        valid = 1;
    } else {
        gMemValidError = MEMERR_FREELINK;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", checksentinel);
#ifdef SKIP_ASM
// Checks a block's signature, free links and end mark. Returns 2 for a block that has no end mark to check.
int checksentinel(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == MEMSIG_SENTINEL) {
        if (block->type & MEMTYPE_SENTINEL) {
            valid = 2;
        } else {
            gMemValidError = MEMERR_TYPE;
        }
    } else if (block->signature == MEMSIG_FREE) {
        if (block->type & MEMTYPE_FREE) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = checkfreelink(reinterpret_cast<MEMBLOCK*>(free->nextfree));
            if (valid) {
                valid = checkfreelink(reinterpret_cast<MEMBLOCK*>(free->prevfree));
            }
        }
    } else if (block->signature == MEMSIG_BLOCK) {
        if (block->type & MEMF_ENDMARK) {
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
                gMemValidError = MEMERR_ENDMARK;
            }
        } else {
            valid = 2;
        }
    } else {
        gMemValidError = MEMERR_SIGNATURE;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", checklinks);
#ifdef SKIP_ASM
// Whether a block's neighbours (a free block's list neighbours) link back to it.
int checklinks(MEMBLOCK* block)
{
    int valid = 0;

    if (block->signature == MEMSIG_SENTINEL) {
        if (block->type & MEMTYPE_SENTINEL) {
            valid = 2;
        } else {
            gMemValidError = MEMERR_TYPE;
        }
    } else if (block->signature == MEMSIG_FREE) {
        if (block->type & MEMTYPE_FREE) {
            FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
            valid = free->nextfree->prevfree == free && free->prevfree->nextfree == free;
            if (!valid) {
                gMemValidError = MEMERR_NEIGHBOUR;
            }
        }
    } else if (block->signature == MEMSIG_BLOCK) {
        valid = block->next->prev == block && block->prev->next == block;
        if (!valid) {
            gMemValidError = MEMERR_NEIGHBOUR;
        }
    } else {
        gMemValidError = MEMERR_SIGNATURE;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", checkfreelist);
#ifdef SKIP_ASM
// Whether the free list leads back to its head in both directions.
int checkfreelist(FREEBLOCK* block)
{
    int valid = 0;
    FREEBLOCK* head = block;

    do {
        block = block->nextfree;
    } while (block->signature == MEMSIG_FREE && (block->type & MEMTYPE_FREE));
    if (block->signature == MEMSIG_SENTINEL) {
        do {
            block = block->prevfree;
        } while (block->signature == MEMSIG_FREE && (block->type & MEMTYPE_FREE));
        valid = block == head;
    }
    if (!valid) {
        gMemValidError = MEMERR_FREELIST;
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", checkclass);
#ifdef SKIP_ASM
// Checks every block of a class and its free list.
int checkclass(int classID)
{
    MEMCLASS* mem = memclass[classID & MEMF_CLASS];
    int valid;

    if (mem->mutex) {
        takeThreadLock(mem->mutex);
    }
    MEMBLOCK* block = mem->bottomblock;
    do {
        valid = 0;
        if (checksentinel(block) && checklinks(block)) {
            valid = 1;
        }
        if (valid) {
            block = block->next;
        }
    } while (block && valid);
    if (valid) {
        valid = checkfreelist(&mem->freehead);
    }
    if (mem->mutex) {
        releaseThreadLock(mem->mutex);
    }
    return valid;
}
#endif

INCLUDE_ASM("mem/memvalid", checkAllClasses__Fv);
#ifdef SKIP_ASM
// Checks every class.
int checkAllClasses(void)
{
    int valid = 1;
    for (int i = 0; i < NUMMEMCLASSES && valid; i++) {
        if (memclass[i]) {
            valid = checkclass(i);
        }
    }
    return valid;
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv). Its last step is in the delay slot of its own return:
// as C with inline asm GCC gives the two halves of the result each other's register, so it is defined here as top-level
// assembly.
INCLUDE_ASM("mem/memvalid", MEM_checksum__FPCvi);
#ifdef SKIP_ASM
// int MEM_checksum(const void* data, int size), a 16-bit checksum of a block: two running bytes go through the two tables
// in kMemCRCTable, four bytes a pass and then one at a time.
__asm__(".text\n"
        ".align 2\n"
        ".globl MEM_checksum__FPCvi\n"
        ".ent MEM_checksum__FPCvi\n"
        "MEM_checksum__FPCvi:\n"
        ".set push\n"
        ".set noreorder\n"
        ".set noat\n"
        "lui $9, %hi(kMemCRCTable)\n"
        "addiu $9, $9, %lo(kMemCRCTable)\n"
        "addiu $3, $0, 0xFB\n"
        "addiu $5, $5, -0x4\n"
        "bltz $5, 2f\n"
        "addiu $2, $0, 0xEA\n"
        "1:\n"
        "lbu $10, 0x0($4)\n"
        "lbu $11, 0x1($4)\n"
        "xor $10, $10, $2\n"
        "addu $12, $10, $9\n"
        "lbu $13, 0x0($12)\n"
        "lbu $14, 0x100($12)\n"
        "xor $2, $13, $3\n"
        "xor $11, $11, $2\n"
        "addu $12, $11, $9\n"
        "lbu $13, 0x0($12)\n"
        "lbu $3, 0x100($12)\n"
        "xor $2, $13, $14\n"
        "lbu $10, 0x2($4)\n"
        "lbu $11, 0x3($4)\n"
        "xor $10, $10, $2\n"
        "addu $12, $10, $9\n"
        "lbu $13, 0x0($12)\n"
        "lbu $14, 0x100($12)\n"
        "xor $2, $13, $3\n"
        "xor $11, $11, $2\n"
        "addu $12, $11, $9\n"
        "lbu $13, 0x0($12)\n"
        "lbu $3, 0x100($12)\n"
        "xor $2, $13, $14\n"
        "addiu $5, $5, -0x4\n"
        "bgez $5, 1b\n"
        "addiu $4, $4, 0x4\n"
        "2:\n"
        "addiu $5, $5, 0x3\n"
        "bltz $5, 4f\n"
        "nop\n"
        "3:\n"
        "lbu $10, 0x0($4)\n"
        "nop\n"
        "xor $10, $10, $2\n"
        "addu $12, $10, $9\n"
        "lbu $13, 0x0($12)\n"
        "lbu $14, 0x100($12)\n"
        "xor $2, $13, $3\n"
        "daddu $3, $14, $0\n"
        "addiu $5, $5, -0x1\n"
        "bgez $5, 3b\n"
        "addiu $4, $4, 0x1\n"
        "4:\n"
        "sll $3, $3, 8\n"
        "jr $31\n"
        "or $2, $2, $3\n"
        ".set pop\n"
        ".end MEM_checksum__FPCvi\n");
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The table of MEM_checksum: the CRC-16 of every byte, all the low halves and then the high ones. Descriptive name.
unsigned char kMemCRCTable[512] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2,
    0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD,
    0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8,
    0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F,
    0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6,
    0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1,
    0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB,
    0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA,
    0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5,
    0x27, 0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
    0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,
    0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE,
    0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79,
    0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
    0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73,
    0xB1, 0x71, 0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,
    0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C, 0x5D, 0x9D,
    0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98,
    0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F,
    0x8D, 0x4D, 0x4C, 0x8C, 0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86,
    0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};
