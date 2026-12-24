#ifndef BX_CORE_LOGPRINT_H
#define BX_CORE_LOGPRINT_H

// The bx library's log output, compiled out in retail. GCC can't expand a function with variable arguments inline, so every
// file that calls it has a copy at its end: the debug menus (0x188990), sound/bankmonitor (0x20C538), sound/speechsys
// (0x228F88). SSX 3 declares it in debug.h; this header's name is descriptive.
inline void bxLogPrint(char* format, ...)
{
}

#endif /* BX_CORE_LOGPRINT_H */
