#ifndef BIGFILE_H
#define BIGFILE_H

// More of the file library (plain C, realcore/file/cmn), under the executable's symbol names. The names here are
// unknown; the arguments are the ones the functions read.
#ifdef __cplusplus
extern "C" {
#endif

// Opens a big file and stores its handle, or 0 (0x002C8F50); returns whether it worked.
int func_002C8F50(const char* path, int arg1, int priority, int* handle);
// Closes a big file (0x002C8FC0).
int func_002C8FC0(int handle, int priority);
// Loads a whole file into dest, in one step (0x002C82F0).
int func_002C82F0(const char* path, void* dest, int size);

#ifdef __cplusplus
}
#endif

#endif /* BIGFILE_H */
