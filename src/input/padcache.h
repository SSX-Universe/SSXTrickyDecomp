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

// PAD_NONE is no button at all: a control that has none (descriptive names, both).
enum { PAD_NONE = -1 };

// Descriptive name: the keys that a pad types (cPadDevice::Key). The first ones are letters: a to d for square, triangle, circle
// and X, l, L, r and R for the shoulder buttons, A to D with a shoulder button held. The others are a PC keyboard's codes.
enum ePadKey {
    KEY_ENTER = 0x0D,
    KEY_ESCAPE = 0x1B,
    KEY_HOME = 0x4700,
    KEY_UP = 0x4800,
    KEY_PAGE_UP = 0x4900,
    KEY_LEFT = 0x4B00,
    KEY_RIGHT = 0x4D00,
    KEY_END = 0x4F00,
    KEY_DOWN = 0x5000,
    KEY_PAGE_DOWN = 0x5100,
};

// A pad: its buttons and sticks, and the key that its buttons type.
class cPadDevice {
public:
    cPadDevice();
    virtual ~cPadDevice() {}
    int func_0017AB50() { return Unknown00; }
    // Descriptive name: whether the pad was connected when it was last read.
    int isConnected() { return Connected; }
    // Descriptive name: whether the pad says how hard a button is pressed. A button is the number of its bit here.
    virtual int hasPressure(int button);
    // Descriptive name: returns how hard a button is pressed, from 0 to 1.
    virtual float getPressure(int button);
    // Descriptive name: runs the small motor for a number of frames, -1 for ever.
    virtual void setSmallMotor(int on, int frames);
    // Descriptive name: runs the large motor for a number of frames, -1 for ever, with a strength from 0 to 1.
    virtual void setLargeMotor(int frames, float strength);
    // Descriptive name: allows the motors or stops them.
    virtual void setMotorsOn(int on);
    // Descriptive name: copies the buttons and sticks out.
    virtual void getState(tPadDeviceState* out);
    // Descriptive name: replaces the buttons and sticks.
    virtual void setState(tPadDeviceState* in);
    // The pad cache's part: how many bytes one reading takes, reading the pad, and taking a reading over into the members.
    virtual int GetInputBufferSize() = 0;
    virtual void Read(void* buffer) = 0;
    virtual void ConvertToBxFormat(void* buffer) = 0;

    // Descriptive name: turns the buttons held into a key, which repeats while it is held.
    void updateKey();
    // Descriptive name: sets whether a held key repeats.
    void setKeyRepeat(int on);
    // Descriptive name: returns the present key.
    int getKey();
    // Descriptive name: forgets the present key.
    void clearKey();
    // Descriptive name: makes no button count as just pressed, and forgets the key.
    void clearPressed();
    // Descriptive name: makes these buttons not count as just pressed.
    void clearPressedButtons(int mask);
    // Descriptive name: returns the buttons held.
    int getHeld();
    // Descriptive name: returns the buttons that just went down.
    int getPressed();
    // Descriptive name: returns the buttons that just went up.
    int getReleased();
    // Descriptive names: return a direction, from -1 to 1. Left and up are negative; the d-pad gives -1, 0 or 1.
    float getLeftStickX();
    float getLeftStickY();
    float getRightStickX();
    float getRightStickY();
    float getDirectionX();
    float getDirectionY();

    // Descriptive names.
    /* 0x00 */ int Unknown00; // only func_0017AB50 reads it, and nothing sets it
    /* 0x04 */ int Connected;
    /* 0x08 */ int KeyRepeats;
    /* 0x0C */ int LastButtons; // the buttons held at the reading before
    /* 0x10 */ int Buttons; // the buttons held, ePadButton
    /* 0x14 */ float DirectionX;
    /* 0x18 */ float DirectionY;
    /* 0x1C */ float LeftStickX;
    /* 0x20 */ float LeftStickY;
    /* 0x24 */ float RightStickX;
    /* 0x28 */ float RightStickY;
    /* 0x2C */ int Key; // the key typed in this frame, 0 for none
    /* 0x30 */ int HeldKey;
    /* 0x34 */ int RepeatCount; // frames since the held key last came; it comes again at KEY_REPEAT_FRAMES
    /* 0x38 */ // vtable pointer
};

// Descriptive name: a pad's buttons and sticks, as cPadDevice has them.
struct tPadDeviceState {
    /* 0x00 */ int LastButtons;
    /* 0x04 */ int Buttons;
    /* 0x08 */ float DirectionX;
    /* 0x0C */ float DirectionY;
    /* 0x10 */ float LeftStickX;
    /* 0x14 */ float LeftStickY;
    /* 0x18 */ float RightStickX;
    /* 0x1C */ float RightStickY;
};

// Descriptive name: one reading of a PS2 pad, as the pad cache stores it.
struct tPS2PadInput {
    /* 0x00 */ unsigned char Pressures[16]; // one per button, in the order of ePadButton's bits
    /* 0x10 */ bool Connected;
    /* 0x14 */ bool HasSticks;
    /* 0x18 */ unsigned short Buttons; // the PS2's own bits, set when pressed
    /* 0x1C */ int LeftX;
    /* 0x20 */ int LeftY;
    /* 0x24 */ int RightX;
    /* 0x28 */ int RightY;
};

// Descriptive name: the steps in which a PS2 pad is set up, one try per reading (cPS2Device::State).
enum tPadSetup {
    kPadSetup_Closed,
    kPadSetup_FindMode,
    kPadSetup_SetMode,
    kPadSetup_WaitMode,
    kPadSetup_CheckPressure,
    kPadSetup_SetPressure,
    kPadSetup_WaitPressure,
    kPadSetup_CheckMotors,
    kPadSetup_SetMotors,
    kPadSetup_WaitMotors,
    kPadSetup_Ready,
};

// A PS2 pad.
class cPS2Device : public cPadDevice {
public:
    cPS2Device(int port, int slot, int wantAnalog, int lockMode);
    virtual ~cPS2Device();
    virtual int hasPressure(int button);
    virtual float getPressure(int button);
    virtual void setSmallMotor(int on, int frames);
    virtual void setLargeMotor(int frames, float strength);
    virtual void setMotorsOn(int on);
    virtual void getState(tPadDeviceState* out);
    virtual void setState(tPadDeviceState* in);
    virtual int GetInputBufferSize();
    virtual void Read(void* buffer);
    virtual void ConvertToBxFormat(void* buffer);

    void PadReadImpl(void* buffer);

    // Descriptive names, but for PadDMABuf, which is SSX 3's.
    /* 0x3C */ int Port;
    /* 0x40 */ int Slot;
    /* 0x44 */ int Reconnecting; // a reading failed: the pad counts as connected while it is set up again
    /* 0x48 */ int MotorsOn; // whether the motors may run
    /* 0x4C */ bool HasPressure;
    /* 0x50 */ bool IsDualShock2;
    /* 0x54 */ int MotorsReady;
    /* 0x58 */ int WantAnalog; // the mode the pad is set to: analog or digital
    /* 0x5C */ int LockMode; // whether the player can't change that mode with the pad's button
    /* 0x60 */ int State; // tPadSetup
    /* 0x64 */ int ReadsSinceRequest; // readings since the pad's last request was done
    /* 0x68 */ unsigned char Pressures[16]; // one per button, in the order of ePadButton's bits
    /* 0x78 */ unsigned char SmallMotor; // the bytes sent to the pad: 0 or 1, and 0 to 255
    /* 0x79 */ unsigned char LargeMotor;
    /* 0x7A */ unsigned char OtherMotors[4]; // the pad gets six bytes, but has only two motors
    // volatile: the main thread sets it, while PadReadImpl tests and clears it in the timer thread (see
    // cPadCache::CacheWritePos).
    /* 0x80 */ volatile int MotorsChanged; // the motor bytes need sending
    /* 0x84 */ int SmallMotorFrames; // the frames left, -1 for ever
    /* 0x88 */ int LargeMotorFrames;
    /* 0x8C */ char Unknown8C[0xC0 - 0x8C]; // keeps the buffer on a multiple of 64
    /* 0xC0 */ char PadDMABuf[0x100]; // libpad's buffer
};

// Keeps the readings of the pads between two frames: the timer thread reads the pads, the game takes the readings one by one.
class cPadCache {
public:
    void init();
    void purge();
    // Descriptive name: throws away the readings that haven't been taken yet.
    void flush();
    void ReadPads();
    // Takes the next reading over into the pads; whether there was one.
    int GetInputs();
    cPadDevice* GetPad(int pad);
    // Descriptive name: returns the first pad's key that is not 0, and which pad.
    int findKey(int* pad);
    // Descriptive name: returns a pad's present key.
    int getKey(int pad);
    void clearAllVibrations();

    /* 0x00 */ char* Buffer; // NumFrames readings of all pads
    /* 0x04 */ int InputSize; // bytes of one reading of all pads
    /* 0x08 */ unsigned int NumFrames;
    /* 0x0C */ int CacheReadPos;
    // volatile: ReadPads advances it in the timer thread (cPS2ExecutionMan::_timerThreadFunc runs cAppMan::OnVBlankEnd, its
    // only caller), while the main thread compares it with CacheReadPos.
    /* 0x10 */ volatile int CacheWritePos;
    /* 0x14 */ int NumPads;
    /* 0x18 */ cPadDevice* Pads[4];
};

#endif /* INPUT_PADCACHE_H */
