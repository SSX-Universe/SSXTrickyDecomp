#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

struct tPadDeviceState;

// The bits of a pad's buttons. The names are those of the game's own table, kPadButtonNames (input/input.cpp), which the
// button map files use; SHIFT and SHIFT2 are L1/R1 and L2/R2. UP to LEFT, a direction by either the d-pad or the left stick,
// and SHOULDERS are descriptive names.
enum ePadButton {
    PAD_DPAD_UP = 0x1,
    PAD_DPAD_DOWN = 0x2,
    PAD_DPAD_RIGHT = 0x4,
    PAD_DPAD_LEFT = 0x8,
    PAD_SQUARE = 0x10,
    PAD_TRIANGLE = 0x20,
    PAD_CIRCLE = 0x40,
    PAD_START = 0x80,
    PAD_SELECT = 0x100,
    PAD_LSHIFT = 0x200,
    PAD_RSHIFT = 0x400,
    PAD_X = 0x800,
    PAD_LSHIFT2 = 0x1000,
    PAD_RSHIFT2 = 0x2000,
    PAD_LJOY = 0x4000,
    PAD_RJOY = 0x8000,
    PAD_LJOY_UP = 0x20000,
    PAD_LJOY_DOWN = 0x40000,
    PAD_LJOY_RIGHT = 0x80000,
    PAD_LJOY_LEFT = 0x100000,
    PAD_RJOY_UP = 0x200000,
    PAD_RJOY_DOWN = 0x400000,
    PAD_RJOY_RIGHT = 0x800000,
    PAD_RJOY_LEFT = 0x1000000,
    PAD_UP = PAD_DPAD_UP | PAD_LJOY_UP,
    PAD_DOWN = PAD_DPAD_DOWN | PAD_LJOY_DOWN,
    PAD_RIGHT = PAD_DPAD_RIGHT | PAD_LJOY_RIGHT,
    PAD_LEFT = PAD_DPAD_LEFT | PAD_LJOY_LEFT,
    PAD_SHOULDERS = PAD_LSHIFT | PAD_RSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
};

// A pad as the menu system reads it. The vtable pointer sits at 0x38 (GCC 2.x layout). Virtuals are in the order
// of the retail vtable; slots 8-10 are pure here and filled in by cPS2Device (cPS2Device::GetInputBufferSize,
// ::Read, ::ConvertToBxFormat in the early hand-given names). Only the members used by decompiled code are declared.
class cPadDevice {
public:
    cPadDevice();
    virtual ~cPadDevice() {}
    int func_0017AB50() { return Unknown00; }
    // Descriptive name: whether the pad was connected when it was last read.
    int isConnected() { return Unknown04; }
    // Descriptive name: whether the pad says how hard this button is pressed.
    virtual int hasPressure(int button); // whether a button reports pressure
    // Descriptive name: how hard a button is pressed, from 0 to 1.
    virtual float getPressure(int button); // how hard a button is pressed (0 to 1)
    // Descriptive name: runs the pad's small motor for a number of frames.
    virtual void setSmallMotor(int on, int frames); // runs the small motor
    // Descriptive name: runs the pad's large motor for a number of frames.
    virtual void setLargeMotor(int frames, float strength); // runs the large motor
    // Descriptive name: turns the pad's motors on or off.
    virtual void setMotorsOn(int on); // turns the motors on or off
    // Descriptive name: copies the buttons and sticks out.
    virtual void getState(tPadDeviceState* out);
    // Descriptive name: copies the buttons and sticks in.
    virtual void setState(tPadDeviceState* in);
    virtual int GetInputBufferSize() = 0;
    virtual void Read(void* buffer) = 0;
    virtual void ConvertToBxFormat(void* buffer) = 0;

    // Descriptive name: turns the buttons held into a key that repeats while it is held.
    void updateKey();
    // Descriptive name: sets whether a held key repeats.
    void setKeyRepeat(int value);
    // Descriptive name: makes no button count as just pressed, and forgets the key.
    void clearPressed();
    // Descriptive name: makes the buttons of a mask not count as just pressed.
    void clearPressedButtons(int mask);
    // Descriptive name: forgets the present key.
    void clearKey();
    // Descriptive name: the present key.
    int getKey();
    // Descriptive name: returns the right stick's vertical position, from -1 to 1.
    float getRightStickY();
    // Descriptive name: returns the right stick's horizontal position, from -1 to 1.
    float getRightStickX();
    // Descriptive name: returns the left stick's vertical position, from -1 to 1.
    float getLeftStickY();
    // Descriptive name: returns the left stick's horizontal position, from -1 to 1.
    float getLeftStickX();
    // Descriptive name: returns the vertical direction of the direction buttons, -1, 0 or 1.
    float getDirectionY();
    // Descriptive name: returns the horizontal direction of the direction buttons, -1, 0 or 1.
    float getDirectionX();
    // Descriptive name: the buttons that just went up.
    int getReleased();
    // Descriptive name: the buttons that just went down.
    int getPressed();
    // Descriptive name: the buttons held.
    int getHeld();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08; // set to 1 by the constructor
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    // Descriptive name: The left stick sideways, -1 to 1.
    /* 0x1C */ float LeftStickX;
    // Descriptive name: The left stick up and down, -1 to 1.
    /* 0x20 */ float LeftStickY;
    // Descriptive name: The right stick sideways, -1 to 1.
    /* 0x24 */ float RightStickX;
    // Descriptive name: The right stick up and down, -1 to 1.
    /* 0x28 */ float RightStickY;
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
    /* 0x10 */ bool Connected;
    /* 0x14 */ bool HasSticks;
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
    // Descriptive name: whether the pad says how hard this button is pressed.
    virtual int hasPressure(int button);
    // Descriptive name: how hard a button is pressed, from 0 to 1.
    virtual float getPressure(int button);
    // Descriptive name: runs the pad's small motor for a number of frames.
    virtual void setSmallMotor(int on, int frames);
    // Descriptive name: runs the pad's large motor for a number of frames.
    virtual void setLargeMotor(int frames, float strength);
    // Descriptive name: turns the pad's motors on or off.
    virtual void setMotorsOn(int on);
    // Descriptive name: copies the buttons and sticks out.
    virtual void getState(tPadDeviceState* out);
    // Descriptive name: copies the buttons and sticks in.
    virtual void setState(tPadDeviceState* in);
    virtual int GetInputBufferSize();
    virtual void Read(void* buffer);
    virtual void ConvertToBxFormat(void* buffer);

    void PadReadImpl(void* buffer);

    /* 0x3C */ int Port;
    /* 0x40 */ int Slot;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48; // 1 after construction; the motor setters do nothing while it is 0
    // Descriptive name: Whether the buttons report pressure.
    /* 0x4C */ bool HasPressure; // the buttons report pressure
    // Descriptive name: Whether the pad is a DualShock 2.
    /* 0x50 */ bool IsDualShock2; // a DualShock 2
    // Descriptive name: Set once the motors are set up.
    /* 0x54 */ int MotorsReady; // the motors are set up
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int State; // descriptive name: the setup state machine's state (0 = port closed)
    // Descriptive name: How often the pad was read since the last request was done.
    /* 0x64 */ int ReadsSinceRequest; // reads since the last request was done
    /* 0x68 */ unsigned char Buttons[0x10]; // descriptive name: one byte per button
    /* 0x78 */ unsigned char SmallMotor; // descriptive name
    /* 0x79 */ unsigned char LargeMotor; // descriptive name
    /* 0x7A */ char Unknown7A[6];
    // volatile: the main thread sets it (setSmallMotor, setLargeMotor and setMotorsOn), while PadReadImpl tests and
    // clears it in the timer thread (see cPadCache::CacheWritePos: ReadPads calls Read, which calls PadReadImpl).
    // Retail shows it there: the load isn't moved into the delay slot of the branch before it.
    /* 0x80 */ volatile int MotorsChanged; // descriptive name: the motor bytes need sending to the pad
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
    // Descriptive name: throws away the input that hasn't been read yet.
    void flush();
    void ReadPads();
    int GetInputs();
    cPadDevice* GetPad(int pad);
    // Descriptive name: the first key pressed on any pad, and which pad.
    int findKey(int* pad);
    // Descriptive name: a pad's present key.
    int getKey(int pad);
    void clearAllVibrations();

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
