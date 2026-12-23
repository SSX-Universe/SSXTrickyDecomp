#ifndef GAMESOCK_LIBC_H
#define GAMESOCK_LIBC_H

#ifdef __cplusplus
extern "C" {
#endif

void* memcpy(void* dest, const void* src, unsigned int size);
int memcmp(const void* a, const void* b, unsigned int size);
void* libc__realloc(void* data, unsigned int size);
void libc__free(void* data);
void libc____assert_fail(const char* file, int line, const char* expression);

#ifdef __cplusplus
}
#endif

#endif /* GAMESOCK_LIBC_H */
