#ifndef STRING_H
#define STRING_H

// The C library's string functions, under the names the executable's symbols give them (plain C).
#ifdef __cplusplus
extern "C" {
#endif

int stricmp_(const char* a, const char* b);
char* func_002FD7F0(const char* haystack, const char* needle); // strstr
int libc__strcmp(const char* a, const char* b);
char* libc__strcpy_newlib_(char* dest, const char* src);
void libc__memcpy(void* dest, const void* src, unsigned int size);
char* libc__newlib_memset_(char* dest, const char* src, unsigned int size); // really strncpy
void* libc__memset(void* dest, int value, unsigned int size);
void* libc__unoptimized_memset(void* dest, int value, unsigned int size);

#ifdef __cplusplus
}
#endif

#endif /* STRING_H */
