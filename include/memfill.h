#ifndef MEMFILL_H
#define MEMFILL_H

// Small memory functions of EA's REAL library (realcore/system/cmn/memfill.cpp and memmove.cpp, plain C).
extern "C" {
// Fills count bytes with zeros (SSX 3's name).
void MEM_clear(void* dest, int count);
// Copies count bytes; the two may overlap. MEM_bcopy has the source first.
void MEM_move(void* dest, const void* src, int count);
void MEM_bcopy(const void* src, void* dest, int count);
// Allocates size bytes with the library's default name and flags, and frees them.
void* func_002CC958(int size);
void func_002CC980(void* block);
}

#endif /* MEMFILL_H */
