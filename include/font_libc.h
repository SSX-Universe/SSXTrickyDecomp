#ifndef FONT_LIBC_H
#define FONT_LIBC_H

#include <stdarg.h>

// The C library's formatted output to a buffer, for the font's textf.
#ifdef __cplusplus
extern "C" {
#endif

int vsprintf(char* dest, const char* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif /* FONT_LIBC_H */
