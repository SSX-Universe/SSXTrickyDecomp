// Descriptive file name (the real one isn't known).
#ifndef REALMEMLIB_H
#define REALMEMLIB_H

// The flags of an allocation, in the low 16 bits: the class id, how to look for a free block, and what follows the data. A
// block keeps them in MEMBLOCK::type, and MEMCLASS::flags has the ones that all blocks of a class get. Descriptive names.
#define MEMF_CLASS 0xF
#define MEMF_FROMTOP 0x10      // from the highest free block down
#define MEMF_LARGEST 0x20      // the largest free block, not the first that is big enough
#define MEMF_CLASSALIGN 0x40   // aligned to MEMCLASS::align, not to its defaultalign
#define MEMF_NAME 0x100        // the block's name
#define MEMF_ENDMARK 0x200     // the mark "BEND", which checksentinel looks for
#define MEMF_ENDVALUE 0x800    // 4 bytes at 12 after the data, set to 0

// Memory functions of EA's REAL library (plain C).
#ifdef __cplusplus
extern "C" {
#endif
int MEMSYS_validaddress(const void* address, int size, int flags);
int func_002CD790(void);
int MEM_tailsize(int type);
int MEM_size(void* data);
int MEM_type(void* data); // the class id and flags of a block; descriptive name

// Allocates size bytes from the pool; name is the debug name for the memory tracker.
void* REAL__MEM_alloc(const char* name, int size, int flags);
int REAL__MEM_free(void* block);

#ifdef __cplusplus
}
#endif

#endif /* REALMEMLIB_H */
