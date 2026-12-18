#ifndef LIBPAD_H
#define LIBPAD_H

// Stand-in for Sony's libpad (the SDK code itself stays asm), under the executable's own symbol names.
#ifdef __cplusplus
extern "C" {
#endif

int scePadPortClose(int port, int slot);

#ifdef __cplusplus
}
#endif

#endif /* LIBPAD_H */
