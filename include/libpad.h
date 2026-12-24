#ifndef LIBPAD_H
#define LIBPAD_H

// Declares what the game uses of Sony's pad library, whose code stays asm. The executable has no names for these functions:
// the library's own ones were given to them by their arguments and by what cPS2Device::PadReadImpl does with the results.
#ifdef __cplusplus
extern "C" {
#endif

// What scePadGetState returns.
enum {
    scePadStateDiscon = 0, // no pad there
    scePadStateExecCmd = 5, // busy with a request
    scePadStateStable = 6,
};
// What scePadGetReqState returns.
enum {
    scePadReqStateComplete = 0,
    scePadReqStateFailed = 1,
};

int scePadPortOpen(int port, int slot, void* dmaBuffer);
int scePadPortClose(int port, int slot);
int scePadRead(int port, int slot, unsigned char* data);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadInfoMode(int port, int slot, int term, int offset); // term 1: the pad's kind, 2: the same for an analog one
int scePadSetMainMode(int port, int slot, int offset, int lock); // offset 1: analog; lock 3: the pad's button can't change it
int scePadInfoPressMode(int port, int slot); // whether the buttons can say how hard they are pressed
int scePadEnterPressMode(int port, int slot);
int scePadInfoAct(int port, int slot, int actuator, int term); // the motors
int scePadSetActAlign(int port, int slot, const unsigned char* data); // which byte is for which motor
int scePadSetActDirect(int port, int slot, const unsigned char* data); // the motors' bytes

#ifdef __cplusplus
}
#endif

#endif /* LIBPAD_H */
