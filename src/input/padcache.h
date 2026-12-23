#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

struct tPadDeviceState;

// A pad as the menu system reads it. The vtable pointer sits at 0x38 (GCC 2.x layout). Virtuals are in the order
// of the retail vtable; slots 8-10 are pure here and filled in by cPS2Device (cPS2Device::GetInputBufferSize,
// ::Read, ::ConvertToBxFormat in the upstream names). Only the members used by decompiled code are declared.
class cPadDevice {
public:
    cPadDevice();
    virtual ~cPadDevice();
    virtual int func_0017AA68(int button); // whether a button reports pressure
    virtual float func_0017AA70(int button); // how hard a button is pressed (0 to 1)
    virtual void func_0017AA58(int on, int frames); // runs the small motor
    virtual void func_0017AA60(int frames, float strength); // runs the large motor
    virtual void func_0017AA90(int on); // turns the motors on or off
    virtual void func_0017AA88(tPadDeviceState* out);
    virtual void func_0017AA80(tPadDeviceState* in);
    virtual int GetInputBufferSize() = 0;
    virtual void Read(void* buffer) = 0;
    virtual void ConvertToBxFormat(void* buffer) = 0;

    void func_0017A958();
    void func_0017AA98(int value);
    void func_0017AAA0();
    void func_0017AAB8(int mask);
    void func_0017AAD0();
    int func_0017AAD8();
    float func_0017AAE0();
    float func_0017AAE8();
    float func_0017AAF0();
    float func_0017AAF8();
    float func_0017AB00();
    float func_0017AB08();
    int func_0017AB10();
    int func_0017AB28();
    int func_0017AB40();
    int func_0017AB48();
    int func_0017AB50();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // set to 1 by the constructor
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30; // -1 after construction
    /* 0x34 */ int Unknown34;
    /* 0x38 */ // vtable pointer
};

// The pad state that cPS2Device's slots 6 and 7 save to and load from a buffer (members 0x0C-0x28 of cPadDevice).
struct tPadDeviceState {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
};

// Descriptive name: one frame of a PS2 pad's input as the pad cache stores it. Size 0x2C (GetInputBufferSize).
struct tPS2PadInput {
    /* 0x00 */ unsigned char Pressures[0x10]; // one byte per button, in the order of cPadDevice's button bits
    /* 0x10 */ int Connected;
    /* 0x14 */ int HasSticks;
    /* 0x18 */ unsigned short Buttons; // the pad's own button bits, set when pressed
    /* 0x1C */ int LeftX;
    /* 0x20 */ int LeftY;
    /* 0x24 */ int RightX;
    /* 0x28 */ int RightY;
};

// The PS2 pad (size 0x1C0). Declared for the pad cache's constructor and the slots decompiled so far.
class cPS2Device : public cPadDevice {
public:
    cPS2Device(int port, int slot, int a, int b);
    virtual ~cPS2Device();
    virtual int func_0017AA68(int button);
    virtual float func_0017AA70(int button);
    virtual void func_0017AA58(int on, int frames);
    virtual void func_0017AA60(int frames, float strength);
    virtual void func_0017AA90(int on);
    virtual void func_0017AA88(tPadDeviceState* out);
    virtual void func_0017AA80(tPadDeviceState* in);
    virtual int GetInputBufferSize();
    virtual void Read(void* buffer);
    virtual void ConvertToBxFormat(void* buffer);

    void PadReadImpl(void* buffer);

    /* 0x3C */ int Port;
    /* 0x40 */ int Slot;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48; // 1 after construction; the motor setters do nothing while it is 0
    /* 0x4C */ int Unknown4C; // the buttons report pressure
    /* 0x50 */ int Unknown50; // a DualShock 2
    /* 0x54 */ int Unknown54; // the motors are set up
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int State; // descriptive name: the setup state machine's state (0 = port closed)
    /* 0x64 */ int Unknown64; // reads since the last request was done
    /* 0x68 */ unsigned char Buttons[0x10]; // descriptive name: one byte per button
    /* 0x78 */ unsigned char SmallMotor; // descriptive name
    /* 0x79 */ unsigned char LargeMotor; // descriptive name
    /* 0x7A */ char Unknown7A[6];
    /* 0x80 */ int MotorsChanged; // descriptive name: the motor bytes need sending to the pad
    /* 0x84 */ int SmallMotorFrames; // descriptive name: frames the small motor runs for (-1 forever)
    /* 0x88 */ int LargeMotorFrames; // descriptive name
    /* 0x8C */ char Unknown8C[0xC0 - 0x8C];
    /* 0xC0 */ char PadDMABuf[0x100]; // SSX 3 name: libpad's buffer for the port
};

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    void init(); // SSX 3 name
    void purge();
    void func_0017A658();
    void ReadPads();
    int GetInputs();
    cPadDevice* GetPad(int pad);
    int func_0017A840(int* pad);
    int func_0017A898(int pad);
    void func_0017A8B0();
    int numPads() const { return NumPads; } // the name from the PSP map

    /* 0x00 */ char* Buffer;
    /* 0x04 */ int InputSize; // bytes of one frame, summed over the pads
    /* 0x08 */ unsigned int NumFrames;
    /* 0x0C */ int CacheReadPos; // SSX 3 names; frame numbers in Buffer
    // volatile as in SSX 3: ReadPads advances it in the timer thread (the vblank interrupt signals
    // cPS2ExecutionMan::_timerThreadFunc, which runs cAppMan::OnVBlankEnd, ReadPads' only caller) while the main
    // thread compares it with CacheReadPos.
    /* 0x10 */ volatile int CacheWritePos;
    /* 0x14 */ int NumPads;
    /* 0x18 */ cPadDevice* Pads[4];
};

#endif /* INPUT_PADCACHE_H */
