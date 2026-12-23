#ifndef LIBPAD_H
#define LIBPAD_H

// Stand-in for Sony's libpad (the SDK code itself stays asm), under the executable's own symbol names.
#ifdef __cplusplus
extern "C" {
#endif

int scePadPortClose(int port, int slot);
int scePadPortOpen(int port, int slot, void* dmaBuffer);
// Unnamed functions of the library; the comments say what cPS2Device::PadReadImpl uses them for.
int func_002E76A8(int port, int slot);                             // the pad's state (0 none, 5 busy, 6 stable)
int func_002E77C0(int port, int slot);                             // the last request's state (0 done, 1 failed)
int func_002E7848(int port, int slot, int actuator, int term);     // the motors' information
int func_002E7A88(int port, int slot, int term, int offset);       // the mode's information (1 current, 2 extended)
int func_002E7BC0(int port, int slot, int offset, int lock);       // sets the main mode
int func_002E7D30(int port, int slot, const unsigned char* align); // sets the order of the motor bytes
int func_002E7F70(int port, int slot);                             // whether the buttons can report pressure
int func_002E7FD0(int port, int slot);                             // turns on pressure
int ps2sdk__scePadRead(int port, int slot, unsigned char* data);
int ps2sdk__sceDoSomething(int port, int slot, const unsigned char* data); // sends the motor bytes

#ifdef __cplusplus
}
#endif

#endif /* LIBPAD_H */
