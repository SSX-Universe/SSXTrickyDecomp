// Descriptive file name (the real one isn't known).
#ifndef REALMEMLIB_H
#define REALMEMLIB_H

// Memory functions of EA's REAL library (plain C).
#ifdef __cplusplus
extern "C" {
#endif
int MEMSYS_validaddress(const void* data, int size, int flags);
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
