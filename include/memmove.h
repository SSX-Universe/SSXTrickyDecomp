#ifndef MEMMOVE_H
#define MEMMOVE_H

#ifdef __cplusplus
extern "C" {
#endif

void MEM_move(void* dest, const void* src, unsigned int size); // EA realcore (memmove)

#ifdef __cplusplus
}
#endif

#endif /* MEMMOVE_H */
