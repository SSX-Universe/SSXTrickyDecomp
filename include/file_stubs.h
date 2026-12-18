#ifndef FILE_STUBS_H
#define FILE_STUBS_H

// The SDK's file calls, under the executable's own symbol names (the SDK code stays asm).
#ifdef __cplusplus
extern "C" {
#endif

// Returns the size of the named file (unnamed; 0x002C7EC8). snd2.h declares the same function with an int argument.
int func_002C7EC8(const char* name);

#ifdef __cplusplus
}
#endif

#endif /* FILE_STUBS_H */
