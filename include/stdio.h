#ifndef STDIO_H
#define STDIO_H

// The C library's formatted output, under the executable's own symbol name (plain C).
#ifdef __cplusplus
extern "C" {
#endif

int sscanf(const char* text, const char* format, ...); // sscanf
int sprintf(char* dest, const char* format, ...);

#ifdef __cplusplus
}
#endif

#endif /* STDIO_H */
