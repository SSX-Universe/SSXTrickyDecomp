#ifndef LIBDEV_H
#define LIBDEV_H

// Sony's device library (libdev.h). Only what decompiled code uses is declared.
#ifdef __cplusplus
extern "C" {
#endif

int sceDevVif0Reset(void);
void sceDevVu0Reset(void);
void sceDevVu1Reset(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBDEV_H */
