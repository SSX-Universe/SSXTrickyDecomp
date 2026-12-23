#ifndef LIBDEV_H
#define LIBDEV_H

// Sony's device library (libdev.h). Only what decompiled code uses is declared.
#ifdef __cplusplus
extern "C" {
#endif

int sceDevVif0Reset(void);
void func_002E62C8(void); // sceDevVu0Reset by its place in cPS2GraphicsMan::Init (as in SSX 3)
void func_002E6778(void); // sceDevVu1Reset, the same

#ifdef __cplusplus
}
#endif

#endif /* LIBDEV_H */
