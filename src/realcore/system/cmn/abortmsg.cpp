#include "common.h"

#ifdef SKIP_ASM
#include "abortmsg.h"
#include "print.h"
#include "realthread.h"
#include "stdarg.h"
#include "string.h"

extern const char* D_003BB9B0;       // a message to report instead of the caller's, or 0
extern const char* REALabortfilename;       // the source file to report, or 0
extern int REALabortlinenum;               // and its line
// Descriptive name: Sees an abort message first.
extern int (*gAbortFilter)(char* message); // sees the message first; returns 0 to go on running
// Descriptive name: Set while an abort message is being reported.
extern int gReportingAbort;               // set while a message is being reported
extern void (*REALabortmessage)(const char* format, ...); // the abort message handler
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", SYSTEM_abortmessage);
#ifdef SKIP_ASM
// Prints an abort message to channel 2 and stops the program.
void SYSTEM_abortmessage(const char* format, ...)
{
    char message[0x200];
    va_list args;

    if (gReportingAbort == 0) {
        gReportingAbort = 1;
        if (format != 0) {
            va_start(args, format);
            vsprintf(message, format, args);
            va_end(args);
        } else {
            message[0] = 0;
        }
        if (gAbortFilter != 0 && gAbortFilter(message) == 0) {
            gReportingAbort = 0;
        } else {
            if (D_003BB9B0 != 0) {
                libc__strcpy_newlib_(message, D_003BB9B0);
            }
            PRINT_string(2, "ERROR: %s", message);
            if (REALabortfilename != 0) {
                PRINT_string(2, "FILE %s LINE %d\n", REALabortfilename, REALabortlinenum);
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
    REALabortmessage = SYSTEM_abortmessage;
}
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", func_002CE3B8);
#ifdef SKIP_ASM
void func_002CE3B8(const char* message)
{
    D_003BB9B0 = message;
}
#endif
