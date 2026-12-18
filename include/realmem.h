#ifndef REALMEM_H
#define REALMEM_H

// Memory functions of EA's REAL library (plain C).
#ifdef __cplusplus
extern "C" {
#endif

// Allocates size bytes from the pool; name is the debug name for the memory tracker.
void* REAL__MEM_alloc(const char* name, int size, int flags);
void REAL__MEM_free(void* block);

#ifdef __cplusplus
}
#endif

#endif /* REALMEM_H */
