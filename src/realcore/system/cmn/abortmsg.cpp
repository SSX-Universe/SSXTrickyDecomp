#include "common.h"

#ifdef SKIP_ASM
#include "abortmsg.h"
#include "print.h"
#include "realthread.h"
#include "stdarg.h"
#include "string.h"

// Descriptive name: a message to report instead of the caller's, or 0.
const char* gAbortMessage = 0;
const char* REALabortfilename = 0;       // the source file to report, or 0
int REALabortlinenum = 0;               // and its line
// Descriptive name: Sees an abort message first.
int (*gAbortFilter)(char* message) = 0; // sees the message first; returns 0 to go on running
// Descriptive name: Set while an abort message is being reported.
int gReportingAbort = 0;               // set while a message is being reported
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
            if (gAbortMessage != 0) {
                libc__strcpy_newlib_(message, gAbortMessage);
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

INCLUDE_ASM("realcore/system/cmn/abortmsg", resetAbortHandler);
#ifdef SKIP_ASM
void resetAbortHandler()
{
    REALabortmessage = SYSTEM_abortmessage;
}
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", setAbortMessage);
#ifdef SKIP_ASM
void setAbortMessage(const char* message)
{
    gAbortMessage = message;
}
#endif
