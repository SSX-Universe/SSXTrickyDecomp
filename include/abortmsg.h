#ifndef ABORTMSG_H
#define ABORTMSG_H

// EA RealCore abort messages (realcore/system/cmn/abortmsg, C linkage).
extern "C" {
// Prints a message to channel 2 and stops the program.
void func_002CE2C8(const char* format, ...);
// Makes func_002CE2C8 the abort message handler.
void func_002CE3A8();
// Sets the message that func_002CE2C8 prints instead of the caller's.
void func_002CE3B8(const char* message);
}

#endif /* ABORTMSG_H */
