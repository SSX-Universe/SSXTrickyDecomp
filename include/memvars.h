#ifndef MEMVARS_H
#define MEMVARS_H

// The variables of EA's memory library that several files share (mem/memvars.cpp).
extern int mb_default; // the default memory flags (SSX 3's mb_default)
// Descriptive name: The memory block that the default heap was made from.
extern void* gDefaultHeap;
extern const char* D_003BB98C; // the default block name

#endif /* MEMVARS_H */
