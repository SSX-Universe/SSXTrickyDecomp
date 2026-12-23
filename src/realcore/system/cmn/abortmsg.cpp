#include "common.h"

#ifdef SKIP_ASM
#include "abortmsg.h"
#include "print.h"
#include "realthread.h"
#include "stdarg.h"
#include "string.h"

extern const char* D_003BB9B0;       // a message to report instead of the caller's, or 0
extern const char* D_003BB9B4;       // the source file to report, or 0
extern int D_003BB9B8;               // and its line
extern int (*D_003BB9BC)(char* message); // sees the message first; returns 0 to go on running
extern int D_003BB9C0;               // set while a message is being reported
extern void (*D_003BBAAC)(const char* format, ...); // the abort message handler
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", func_002CE2C8);
#ifdef SKIP_ASM
// Prints an abort message to channel 2 and stops the program.
void func_002CE2C8(const char* format, ...)
{
    char message[0x200];
    va_list args;

    if (D_003BB9C0 == 0) {
        D_003BB9C0 = 1;
        if (format != 0) {
            va_start(args, format);
            vsprintf(message, format, args);
            va_end(args);
        } else {
            message[0] = 0;
        }
        if (D_003BB9BC != 0 && D_003BB9BC(message) == 0) {
            D_003BB9C0 = 0;
        } else {
            if (D_003BB9B0 != 0) {
                libc__strcpy_newlib_(message, D_003BB9B0);
            }
            PRINT_string(2, "ERROR: %s", message);
            if (D_003BB9B4 != 0) {
                PRINT_string(2, "FILE %s LINE %d\n", D_003BB9B4, D_003BB9B8);
            }
            REAL_exit();
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", func_002CE3A8);
#ifdef SKIP_ASM
void func_002CE3A8()
{
    D_003BBAAC = func_002CE2C8;
}
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", func_002CE3B8);
#ifdef SKIP_ASM
void func_002CE3B8(const char* message)
{
    D_003BB9B0 = message;
}
#endif
