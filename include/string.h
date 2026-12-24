#ifndef STRING_H
#define STRING_H

// The C library's string functions, under the names the executable's symbols give them (plain C).
#ifdef __cplusplus
extern "C" {
#endif

int stricmp_(const char* a, const char* b);
char* libc__strstr(const char* haystack, const char* needle);
// Not plain strlen: GCC treats a function of that name as a builtin, which could change callers.
int libc__strlen(const char* text);
int libc__strcmp(const char* a, const char* b);
int libc__strncmp(const char* a, const char* b, int length);
int libc__strncasecmp(const char* a, const char* b, int length); // like strncmp, but A is the same as a
char* libc__strchr(const char* text, int ch);
char* libc__strcat(char* dest, const char* src);
char* libc__strcpy_newlib_(char* dest, const char* src);
void MEM_copy(void* dest, const void* src, unsigned int size); // EA realcore (memcopy), used as memcpy
char* strncpy(char* dest, const char* src, unsigned int size);
void MEM_fill(void* dest, unsigned int value, int size); // EA realcore (memfill), used as memset
void* memset(void* dest, int value, unsigned int size);

#ifdef __cplusplus
}
#endif

#endif /* STRING_H */
