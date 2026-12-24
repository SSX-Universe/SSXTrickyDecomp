#ifndef BX_CORE_LOGPRINT_H
#define BX_CORE_LOGPRINT_H

// The bx library's log output, empty in retail (SSX 3's name; this header's is descriptive). GCC can't expand a function with
// variable arguments inline, so every file that calls it has a copy at its end.
inline void bxLogPrint(char* format, ...)
{
}

#endif /* BX_CORE_LOGPRINT_H */
