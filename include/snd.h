#ifndef SND_H
#define SND_H

// EA's sound library (SND), plain C. Prototypes are added as decompiled code needs them.
#ifdef __cplusplus
extern "C" {
#endif

// Unregisters a function the library calls at 100 Hz (unnamed; 0x002D09A0).
void func_002D09A0(void (*callback)(void));

#ifdef __cplusplus
}
#endif

#endif /* SND_H */
