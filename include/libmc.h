#ifndef LIBMC_H
#define LIBMC_H

// Sony's memory card library (libmc, C). Only what decompiled code calls is declared, under the executable's
// symbol names; the SDK code itself stays asm. Argument lists are from the callers, not from the SDK headers.

#ifdef __cplusplus
extern "C" {
#endif

// Used like sceMcOpen(port, slot, name, mode).
int func_002F1428(int port, int slot, const char* name, int mode);
// Used like sceMcMkdir(port, slot, name).
int func_002F1560(int port, int slot, const char* name);
// Used like sceMcClose(file).
int func_002F1598(int file);
// Used like sceMcRead(file, buffer, size).
int func_002F17B8(int file, void* buffer, int size);
// Used like sceMcWrite(file, buffer, size).
int func_002F18D8(int file, const void* buffer, int size);
// Used like sceMcSync(mode, &cmd, &result).
int func_002F1AC8(int mode, int* cmd, int* result);
// Used like sceMcGetInfo(port, slot, &type, &free, &format).
int func_002F1C00(int port, int slot, int* type, int* free, int* format);
// Used like sceMcGetDir(port, slot, name, mode, maxEntries, table).
int func_002F1D88(int port, int slot, const char* name, unsigned int mode, int maxEntries, void* table);
// Used like sceMcFormat(port, slot).
int func_002F20B8(int port, int slot);
// Used like sceMcDelete(port, slot, name).
int func_002F2180(int port, int slot, const char* name);

#ifdef __cplusplus
}
#endif

#endif /* LIBMC_H */
