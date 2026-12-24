#ifndef MEMCLASS_H
#define MEMCLASS_H

// The memory classes (heaps) of EA's REAL library (src/mem, plain C). Struct and member names are SSX 3's.
#include "realmemlib.h"
#include "string.h"

// The header in front of every block a memory class hands out. Size 0x10.
struct MEMBLOCK {
    /* 0x0 */ unsigned short signature; // 0x424D ("MB"), 0x424F while its state changes, 0x4253 for the two end blocks
    /* 0x2 */ unsigned short type;      // the class id and the allocation flags; 0x4000 free, 0x8000 an end block
    /* 0x4 */ int size;
    /* 0x8 */ MEMBLOCK* next;
    /* 0xC */ MEMBLOCK* prev;
};

// A free block: a block header followed by the free list links. Size 0x18.
struct FREEBLOCK {
    /* 0x00 */ unsigned short signature; // 0x4246 ("FB")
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

// The memory classes by class id (SSX 3's memclass).
extern MEMCLASS* memclass[16];

extern "C" {
// Writes a block's header, end mark and name; returns the length of it all.
int MEM_initblock(MEMBLOCK* block, const char* name, int size, int infosize, int type, MEMBLOCK* prev, MEMBLOCK* next);
// The bytes the class of flags adds after a block's data, its name included.
int func_002CC9A0(const char* name, int flags);
// Changes the size of a block in place, as far as the free memory after it allows. Returns data.
void* _MEM_resize(void* data, int size);
// The name stored after a block's data, or 0.
const char* func_002CD9B8(void* data);

void* _MEM_allocaligna(const char* name, int size, int align, int offset, int flags, int arg6);
// Allocate a named block: with an alignment and an offset, and with neither.
void* _MEM_allocalign(const char* name, int size, int align, int offset, int flags);
void* _MEM_allocz(const char* name, int size, int flags);

void func_002CD250(void); // clears the class table
int MEMCLASS_create(int classID, const char* name, void* memory, int size, int minBlock, int alignment, int infosize,
                  int endmarks, int arg9, int names, int lock, int (*arg12)(void));
int MEMCLASS_remove(int classID);
void MEMCLASS_purge(int classID);
int MEMCLASS_getfree(void);
int func_002CD620(void);
int func_002CD6B0(int classID);
int MEM_totalunused(void);

// Setting up and removing the classes (mem/meminit.cpp).
void* libc__malloc(unsigned int size);
int MEM_initadr(void* memory, int size);
int func_002CD820(int size);
int func_002CD890(void);
void func_002CD8B0(void);

// Heap checks (memvalid.cpp).
int func_00252248(MEMBLOCK* block);
int func_002CDCC8(MEMBLOCK* block);
int func_002CDDC0(MEMBLOCK* block);
int func_002CDE70(FREEBLOCK* block);
int func_002CDF08(int classID);
}

// Descriptive name: Checks every memory class and returns whether all are valid.
int checkAllClasses(void);

// Links a block into its class's free list, which is kept in address order, searching from the nearer end
// (SSX 3's name; inlined in retail).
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
    free->signature = 0x4246;
    free->type |= 0x4000;
}

#endif /* MEMCLASS_H */
