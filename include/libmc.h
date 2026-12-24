#ifndef LIBMC_H
#define LIBMC_H

// Declares what the game uses of Sony's memory card library, whose code stays asm. The executable has no names for these
// functions: the library's own ones were given to them by their arguments and by what cPS2MemCard does with the results.
#ifdef __cplusplus
extern "C" {
#endif

// How sceMcOpen opens a file.
enum {
    SCE_RDONLY = 0x1,
    SCE_RDWR = 0x3,
    SCE_CREAT = 0x200,
};
// What sceMcSync gives as the result of a call, if it failed.
enum {
    sceMcResChangedCard = -1,
    sceMcResNoFormat = -2,
    sceMcResNoEntry = -4,
};
// The kind of card from sceMcGetInfo.
enum {
    sceMcTypePS2 = 2,
};

// Each of these only starts something; sceMcSync tells when it is done.
int sceMcOpen(int port, int slot, const char* name, int mode);
int sceMcClose(int file);
int sceMcRead(int file, void* buffer, int size);
int sceMcWrite(int file, const void* buffer, int size);
int sceMcMkdir(int port, int slot, const char* name);
int sceMcDelete(int port, int slot, const char* name);
int sceMcFormat(int port, int slot);
int sceMcGetDir(int port, int slot, const char* name, unsigned int mode, int maxEntries, void* table);
int sceMcGetInfo(int port, int slot, int* type, int* free, int* format);
int sceMcSync(int wait, int* function, int* result); // wait 0: until it is done

#ifdef __cplusplus
}
#endif

#endif /* LIBMC_H */
