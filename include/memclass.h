#ifndef MEMCLASS_H
#define MEMCLASS_H

// The memory classes (heaps) of EA's REAL library (src/mem, plain C). Struct and member names are SSX 3's.
#include "realmemlib.h"
#include "string.h"

#define NUMMEMCLASSES 16

// The low 16 bits of the flags of an allocation: the class id, how to look for a free block, and what follows the data. A
// block keeps them in MEMBLOCK::type, and MEMCLASS::flags has the ones that all blocks of a class get. Descriptive names.
#define MEMF_CLASS 0xF
#define MEMF_FROMTOP 0x10      // from the highest free block down
#define MEMF_LARGEST 0x20      // the largest free block, not the first that is big enough
#define MEMF_CLASSALIGN 0x40   // aligned to MEMCLASS::align, not to its defaultalign
#define MEMF_NAME 0x100        // the block's name
#define MEMF_ENDMARK 0x200     // the mark "BEND", which checksentinel looks for
#define MEMF_ENDVALUE 0x800    // 4 bytes at 12 after the data, set to 0
#define MEMTYPE_FREE 0x4000    // only in a block: it is in the free list
#define MEMTYPE_SENTINEL 0x8000 // only in a block: one of the two at the ends of the class's memory

// What a block starts with, as text the second byte first ("MB"). Descriptive names.
#define MEMSIG_BLOCK 0x424D    // "BM", in use
#define MEMSIG_FREE 0x4246     // "BF", in the free list
#define MEMSIG_USED 0x424F     // "BO", just taken out of the free list
#define MEMSIG_SENTINEL 0x4253 // "BS", an end block, or the free list's head

// The header in front of every block a memory class hands out. Size 0x10.
struct MEMBLOCK {
    /* 0x0 */ unsigned short signature; // MEMSIG_...
    /* 0x2 */ unsigned short type;      // the class id and the flags, MEMF_... and MEMTYPE_...
    /* 0x4 */ int size;
    /* 0x8 */ MEMBLOCK* next;
    /* 0xC */ MEMBLOCK* prev;
};

// sizeof(MEMBLOCK) as an int: with the unsigned one, a size below it would count as a huge one. Descriptive name.
#define MEMBLOCKSIZE 16

// A free block: a block header followed by the free list links. Size 0x18.
struct FREEBLOCK {
    /* 0x00 */ unsigned short signature; // MEMSIG_FREE
    /* 0x02 */ unsigned short type;
    /* 0x04 */ int size;
    /* 0x08 */ MEMBLOCK* next;
    /* 0x0C */ MEMBLOCK* prev;
    /* 0x10 */ FREEBLOCK* nextfree;
    /* 0x14 */ FREEBLOCK* prevfree;
};

// A memory class, kept just after its low block's header. Size 0x44.
struct MEMCLASS {
    /* 0x00 */ char name[8];
    /* 0x08 */ MEMBLOCK* bottomblock;
    /* 0x0C */ MEMBLOCK* topblock;
    /* 0x10 */ FREEBLOCK freehead; // the free list's head, in address order
    /* 0x28 */ int defaultalign;
    /* 0x2C */ int align;
    /* 0x30 */ int infosize;
    /* 0x34 */ int flags;
    /* 0x38 */ int mutex; // a semaphore of createThreadLock, or 0
    /* 0x3C */ int (*Unknown3C)(void); // the last argument of MEMCLASS_create (func_002CD790)
    /* 0x40 */ void* freeadr;          // freed when the class is removed at exit
};

// The memory classes by class id.
extern MEMCLASS* memclass[NUMMEMCLASSES];

extern "C" {
// Writes a block's header, end mark and name; returns the length of it all.
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int infosize, int type, MEMBLOCK* prev, MEMBLOCK* next);
// The bytes the class of flags adds after a block's data, its name included. Descriptive name.
int MEM_infosize(const char* name, int flags);
// Changes the size of a block in place, as far as the free memory after it allows. Returns data.
void* _MEM_resize(void* data, int size);
// The name stored after a block's data, or 0.
const char* MEM_name(void* data);

void* _MEM_allocaligna(const char* name, int size, int align, int offset, int flags, int arg6); // arg6 isn't used
// Allocate a named block: with an alignment and an offset, and with neither.
void* _MEM_allocalign(const char* name, int size, int align, int offset, int flags);
void* _MEM_allocz(const char* name, int size, int flags);

void MEMCLASS_init(void); // clears the class table; descriptive name
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int minBlock, int alignment, int infosize,
                  int endmarks, int arg9, int names, int lock, int (*arg12)(void));
int MEMCLASS_remove(int classID);
void MEMCLASS_purge(int classID);
int MEMCLASS_getfree(void);
int MEM_largestunused(void);
int MEMCLASS_largestunused(int classID); // descriptive name
int MEM_totalunused(void);

// Setting up and removing the classes (mem/meminit.cpp).
void* libc__malloc(unsigned int size);
int MEM_initadr(void* memory, int size);
// Descriptive names.
int MEM_initsize(int size);
int MEM_init(void);
void MEM_restore(void);

// Heap checks (memvalid.cpp). Only checksentinel has SSX 3's name, the others are descriptive.
int checksentinel(MEMBLOCK* block);
int checkfreelink(MEMBLOCK* block);
int checklinks(MEMBLOCK* block);
int checkfreelist(FREEBLOCK* block);
int checkclass(int classID);
}

// Checks every memory class and returns whether all are valid. Descriptive name.
int checkAllClasses(void);

// Links a block into its class's free list, which is kept in address order, searching from the nearer end.
inline void FREE_add(MEMCLASS* mem, MEMBLOCK* block)
{
    FREEBLOCK* free = reinterpret_cast<FREEBLOCK*>(block);
    FREEBLOCK* next = &mem->freehead;
    FREEBLOCK* prev = next;
    int size = reinterpret_cast<char*>(block->next) - reinterpret_cast<char*>(block);
    char* first = reinterpret_cast<char*>(next->nextfree);
    char* last = reinterpret_cast<char*>(next->prevfree);
    if (first + static_cast<unsigned int>(last - first) / 2 < reinterpret_cast<char*>(block)) {
        do {
            prev = prev->prevfree;
        } while (free < prev);
        next = prev->nextfree;
    } else {
        do {
            next = next->nextfree;
        } while (next < free);
        prev = next->prevfree;
    }
    free->size = size;
    free->nextfree = next;
    free->prevfree = prev;
    prev->nextfree = free;
    next->prevfree = free;
    free->signature = MEMSIG_FREE;
    free->type |= MEMTYPE_FREE;
}

#endif /* MEMCLASS_H */
