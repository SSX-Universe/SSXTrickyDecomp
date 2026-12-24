#ifndef ABORTMSG_H
#define ABORTMSG_H

// EA RealCore abort messages (realcore/system/cmn/abortmsg, C linkage).
extern "C" {
// Prints a message to channel 2 and stops the program.
void SYSTEM_abortmessage(const char* format, ...);
// Makes SYSTEM_abortmessage the abort message handler.
// Descriptive name: makes SYSTEM_abortmessage the abort handler again.
void resetAbortHandler();
// Sets the message that SYSTEM_abortmessage prints instead of the caller's.
// Descriptive name: sets the message to report instead of the caller's.
void setAbortMessage(const char* message);
extern void (*REALabortmessage)(const char* format, ...); // the abort message handler (systemvars.cpp)
extern const char* REALabortfilename; // the source file to report, or 0
extern int REALabortlinenum;          // and its line
}

#endif /* ABORTMSG_H */
