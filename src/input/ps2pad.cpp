#include "common.h"
#include "input/padcache.h"
#include "libpad.h"
#include "string.h"

// Descriptive name: the PS2's own bit for each of ePadButton's bits, in their order.
extern int kPadButtonMasks[16];
// Descriptive name: which motor each byte sent to the pad is for: the small one, the large one, none.
extern unsigned char kPadMotorOrder[6];

// Descriptive names: what scePadInfoMode tells and the kinds of pad it knows.
enum { kPadInfo_Kind = 1, kPadInfo_AnalogKind = 2 };
enum { kPadKind_None = 0, kPadKind_Digital = 4, kPadKind_DualShock = 7 };
// Descriptive name: a request counts as done after so many readings in a row that say so.
enum { kReadsUntilDone = 5 };

INCLUDE_ASM("input/ps2pad", __10cPS2Deviceiiii);
#ifdef SKIP_ASM
cPS2Device::cPS2Device(int port, int slot, int wantAnalog, int lockMode)
{
    Port = port;
    Slot = slot;
    WantAnalog = wantAnalog;
    LockMode = lockMode;
    Connected = 0;
    Reconnecting = 0;
    MotorsOn = 1;
    HasPressure = false;
    IsDualShock2 = false;
    MotorsReady = 0;
    State = kPadSetup_Closed;
    ReadsSinceRequest = 0;
    SmallMotorFrames = -1;
    LargeMotorFrames = -1;
    MotorsChanged = 1;
    Buttons = 0;
    LastButtons = 0;
    DirectionX = 32768.0f;
    DirectionY = 32768.0f;
    HeldKey = -1;
    Key = 0;
    RepeatCount = 0;
}
#endif

INCLUDE_ASM("input/ps2pad", _$_10cPS2Device);
#ifdef SKIP_ASM
cPS2Device::~cPS2Device()
{
    scePadPortClose(Port, Slot);
}
#endif

INCLUDE_ASM("input/ps2pad", GetInputBufferSize__10cPS2Device);
#ifdef SKIP_ASM
int cPS2Device::GetInputBufferSize()
{
    return sizeof(tPS2PadInput);
}
#endif

INCLUDE_ASM("input/ps2pad", PadReadImpl__10cPS2DevicePv);
#ifdef SKIP_ASM
// Goes one step on with setting the pad up or, once that is done, reads it, and runs the motors.
void cPS2Device::PadReadImpl(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    unsigned char data[32];
    int read = 0;
    if (State == kPadSetup_Closed) {
        int result = scePadPortOpen(Port, Slot, PadDMABuf);
        if (result == 1) {
            State = result;
            Reconnecting = 0;
        }
    }
    int state = scePadGetState(Port, Slot);
    if (state == scePadStateDiscon) {
        Reconnecting = 0;
        State = kPadSetup_FindMode;
    }
    switch (State) {
    case kPadSetup_FindMode:
        if (state == scePadStateStable) {
            HasPressure = false;
            IsDualShock2 = false;
            MotorsReady = 0;
            int id = scePadInfoMode(Port, Slot, kPadInfo_Kind, 0);
            if (id != kPadKind_None) {
                switch (scePadInfoMode(Port, Slot, kPadInfo_AnalogKind, 0)) {
                case kPadKind_None:
                    if (id == kPadKind_Digital) {
                        State = kPadSetup_Ready;
                    }
                    break;
                case kPadKind_Digital:
                    State = kPadSetup_SetMode;
                    break;
                case kPadKind_DualShock:
                    IsDualShock2 = true;
                    State = kPadSetup_SetMode;
                    break;
                }
            }
        }
        break;
    case kPadSetup_SetMode:
        if (IsDualShock2 != WantAnalog && (LockMode || !Reconnecting)) {
            int lock = LockMode ? 3 : 2; // 3 keeps the player from changing the mode on the pad
            int mode = 0;
            if (WantAnalog) {
                mode = 1;
            }
            if (scePadSetMainMode(Port, Slot, mode, lock) == 1) {
                State = kPadSetup_WaitMode;
            }
        } else if (IsDualShock2) {
            State = kPadSetup_CheckPressure;
        } else {
            State = kPadSetup_CheckMotors;
        }
        break;
    case kPadSetup_WaitMode:
        if (scePadGetState(Port, Slot) != scePadStateExecCmd) {
            State = kPadSetup_FindMode;
        }
        break;
    case kPadSetup_CheckPressure:
        if (scePadInfoPressMode(Port, Slot) == 1) {
            State = kPadSetup_SetPressure;
        } else {
            State = kPadSetup_CheckMotors;
        }
        break;
    case kPadSetup_SetPressure:
        if (scePadEnterPressMode(Port, Slot) == 1) {
            ReadsSinceRequest = 0;
            State = kPadSetup_WaitPressure;
        }
        break;
    case kPadSetup_WaitPressure: {
        int result = scePadGetReqState(Port, Slot);
        if (result == scePadReqStateFailed) {
            State = kPadSetup_SetPressure;
        } else if (result == scePadReqStateComplete) {
            if (++ReadsSinceRequest >= kReadsUntilDone) {
                HasPressure = false; // the original never sets it, so the pressures stay unread
                State = kPadSetup_CheckMotors;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case kPadSetup_CheckMotors:
        if (scePadInfoAct(Port, Slot, -1, 0) != 0) {
            State = kPadSetup_SetMotors;
        } else {
            State = kPadSetup_Ready;
        }
        break;
    case kPadSetup_SetMotors:
        if (scePadSetActAlign(Port, Slot, kPadMotorOrder) == 1) {
            ReadsSinceRequest = 0;
            State = kPadSetup_WaitMotors;
        }
        break;
    case kPadSetup_WaitMotors: {
        int result = scePadGetReqState(Port, Slot);
        if (result == scePadReqStateFailed) {
            State = kPadSetup_SetMotors;
        } else if (result == scePadReqStateComplete) {
            if (++ReadsSinceRequest >= kReadsUntilDone) {
                MotorsReady = 1;
                State = kPadSetup_Ready;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case kPadSetup_Ready:
        if (scePadRead(Port, Slot, data) == 0 || data[0] != 0) {
            State = kPadSetup_FindMode;
            Reconnecting = 1;
        } else {
            Reconnecting = 0;
            read = 1;
        }
        break;
    }

    if (input) {
        if (read) {
            input->Connected = true;
            input->Buttons = ~((data[2] << 8) | data[3]);
            input->RightX = data[4];
            input->RightY = data[5];
            input->LeftX = data[6];
            input->LeftY = data[7];
            input->HasSticks = IsDualShock2;
            if (HasPressure) {
                input->Pressures[0] = data[10]; // up
                input->Pressures[1] = data[11]; // down
                input->Pressures[2] = data[8]; // right
                input->Pressures[3] = data[9]; // left
                input->Pressures[4] = data[15]; // square
                input->Pressures[5] = data[12]; // triangle
                input->Pressures[6] = data[13]; // circle
                input->Pressures[9] = data[16]; // L1
                input->Pressures[10] = data[17]; // R1
                input->Pressures[11] = data[14]; // X
                input->Pressures[12] = data[18]; // L2
                input->Pressures[13] = data[19]; // R2
                // The others have none.
                input->Pressures[7] = 0;
                input->Pressures[8] = 0;
                input->Pressures[14] = 0;
                input->Pressures[15] = 0;
            } else {
                MEM_fill(input->Pressures, 0, sizeof(input->Pressures));
            }
        } else {
            MEM_fill(input, 0, sizeof(tPS2PadInput));
            if (Reconnecting) {
                input->Connected = true;
            }
        }
    }

    if (State == kPadSetup_Ready) {
        if (SmallMotorFrames > 0) {
            SmallMotorFrames--;
        } else if (SmallMotorFrames == 0) {
            SmallMotorFrames = -1;
            MotorsChanged = 1;
            SmallMotor = 0;
        }
        if (LargeMotorFrames > 0) {
            LargeMotorFrames--;
        } else if (LargeMotorFrames == 0) {
            LargeMotorFrames = -1;
            MotorsChanged = 1;
            LargeMotor = 0;
        }
    } else {
        LargeMotor = 0;
        SmallMotor = 0;
        LargeMotorFrames = -1;
        SmallMotorFrames = -1;
    }
    if (MotorsChanged) {
        scePadSetActDirect(Port, Slot, &SmallMotor);
        MotorsChanged = 0;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", Read__10cPS2DevicePv);
#ifdef SKIP_ASM
void cPS2Device::Read(void* buffer)
{
    PadReadImpl(buffer);
}
#endif

INCLUDE_ASM("input/ps2pad", ConvertToBxFormat__10cPS2DevicePv);
#ifdef SKIP_ASM
// A stick pushed more than half way counts as a button too.
void cPS2Device::ConvertToBxFormat(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    Connected = input->Connected;
    if (Connected) {
        LastButtons = Buttons;
        Buttons = 0;
        for (int i = 0; i < 16; i++) {
            if (kPadButtonMasks[i] >= 0 && (input->Buttons & kPadButtonMasks[i])) {
                Buttons |= 1 << i;
            }
        }
        MEM_copy(Pressures, input->Pressures, sizeof(Pressures));
        if (input->HasSticks) {
            LeftStickX = (input->LeftX - 127.5f) / 127.5f;
            LeftStickY = (input->LeftY - 127.5f) / 127.5f;
            RightStickX = (input->RightX - 127.5f) / 127.5f;
            RightStickY = (input->RightY - 127.5f) / 127.5f;
            DirectionX = (Buttons & PAD_DPAD_LEFT) ? -1.0f : (Buttons & PAD_DPAD_RIGHT) ? 1.0f : 0.0f;
            DirectionY = (Buttons & PAD_DPAD_UP) ? -1.0f : (Buttons & PAD_DPAD_DOWN) ? 1.0f : 0.0f;
            if (LeftStickX < -0.5f) {
                Buttons |= PAD_LJOY_LEFT;
            }
            if (LeftStickX > 0.5f) {
                Buttons |= PAD_LJOY_RIGHT;
            }
            if (LeftStickY < -0.5f) {
                Buttons |= PAD_LJOY_UP;
            }
            if (LeftStickY > 0.5f) {
                Buttons |= PAD_LJOY_DOWN;
            }
            if (RightStickX < -0.5f) {
                Buttons |= PAD_RJOY_LEFT;
            }
            if (RightStickX > 0.5f) {
                Buttons |= PAD_RJOY_RIGHT;
            }
            if (RightStickY < -0.5f) {
                Buttons |= PAD_RJOY_UP;
            }
            if (RightStickY > 0.5f) {
                Buttons |= PAD_RJOY_DOWN;
            }
        } else {
            LeftStickX = 0.0f;
            LeftStickY = 0.0f;
            RightStickX = 0.0f;
            RightStickY = 0.0f;
            DirectionX = (Buttons & PAD_DPAD_LEFT) ? -1.0f : (Buttons & PAD_DPAD_RIGHT) ? 1.0f : 0.0f;
            DirectionY = (Buttons & PAD_DPAD_UP) ? -1.0f : (Buttons & PAD_DPAD_DOWN) ? 1.0f : 0.0f;
        }
        updateKey();
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setSmallMotor__10cPS2Deviceii);
#ifdef SKIP_ASM
void cPS2Device::setSmallMotor(int on, int frames)
{
    if (MotorsOn) {
        MotorsChanged = 1;
        SmallMotorFrames = frames;
        SmallMotor = on;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setLargeMotor__10cPS2Deviceif);
#ifdef SKIP_ASM
void cPS2Device::setLargeMotor(int frames, float strength)
{
    if (MotorsOn) {
        MotorsChanged = 1;
        LargeMotorFrames = frames;
        LargeMotor = static_cast<int>(strength * 255.0f);
    }
}
#endif

INCLUDE_ASM("input/ps2pad", setMotorsOn__10cPS2Devicei);
#ifdef SKIP_ASM
void cPS2Device::setMotorsOn(int on)
{
    if (MotorsOn != on) {
        MotorsOn = on;
        MotorsChanged = 1;
        LargeMotor = 0;
        SmallMotor = 0;
    }
}
#endif

INCLUDE_ASM("input/ps2pad", hasPressure__10cPS2Devicei);
#ifdef SKIP_ASM
// The buttons without: START and SELECT, the bits 7 and 8, and the sticks' buttons, 14 and 15. As one condition it doesn't
// match.
int cPS2Device::hasPressure(int button)
{
    int has = 0;
    if (HasPressure && static_cast<unsigned int>(button) < 14 && button != 7) {
        has = button != 8;
    }
    return has;
}
#endif

INCLUDE_ASM("input/ps2pad", getPressure__10cPS2Devicei);
#ifdef SKIP_ASM
float cPS2Device::getPressure(int button)
{
    return Pressures[button] / 255.0f;
}
#endif

INCLUDE_ASM("input/ps2pad", getState__10cPS2DeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPS2Device::getState(tPadDeviceState* out)
{
    out->LastButtons = LastButtons;
    out->Buttons = Buttons;
    out->DirectionX = DirectionX;
    out->DirectionY = DirectionY;
    out->LeftStickX = LeftStickX;
    out->LeftStickY = LeftStickY;
    out->RightStickX = RightStickX;
    out->RightStickY = RightStickY;
}
#endif

INCLUDE_ASM("input/ps2pad", setState__10cPS2DeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPS2Device::setState(tPadDeviceState* in)
{
    LastButtons = in->LastButtons;
    Buttons = in->Buttons;
    DirectionX = in->DirectionX;
    DirectionY = in->DirectionY;
    LeftStickX = in->LeftStickX;
    LeftStickY = in->LeftStickY;
    RightStickX = in->RightStickX;
    RightStickY = in->RightStickY;
}
#endif

INCLUDE_RODATA("input/ps2pad", _vt$10cPS2Device);

INCLUDE_ASM("input/ps2pad", __tf10cPS2Device);

int kPadButtonMasks[16] = {
    0x1000, 0x4000, 0x2000, 0x8000, // up, down, right, left
    0x80, 0x10, 0x20,               // square, triangle, circle
    0x800, 0x100,                   // start, select
    0x4, 0x8,                       // L1, R1
    0x40,                           // X
    0x1, 0x2,                       // L2, R2
    0x200, 0x400,                   // the left and the right stick's button
};
int D_00337C48[2] = { 0 }; // nothing uses these
unsigned char kPadMotorOrder[6] = { 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF };
