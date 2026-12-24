#ifndef MEMVARS_H
#define MEMVARS_H

#include "realmemlib.h"

// The variables of EA's memory library that several files share (mem/memvars.cpp).
extern int mb_default; // the class of the functions that don't take one, and the flags of the library's own blocks
// Descriptive name: The memory block that the default heap was made from.
extern void* gDefaultHeap;
// Descriptive name: the name of a block that is allocated without one.
extern const char* gDefaultBlockName;

#endif /* MEMVARS_H */
