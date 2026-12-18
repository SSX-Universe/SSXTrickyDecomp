#ifndef STRICMP_H
#define STRICMP_H

// The case-insensitive string compare of the executable's string library, under its own symbol name (plain C).
#ifdef __cplusplus
extern "C" {
#endif

int stricmp_(const char* a, const char* b);

#ifdef __cplusplus
}
#endif

#endif /* STRICMP_H */
