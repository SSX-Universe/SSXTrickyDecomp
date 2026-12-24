#include "common.h"
#include "input/padcache.h"
#include "libpad.h"
#include "string.h"
// Descriptive name: The pad's bit for each of cPadDevice's button bits, -1 for none.
extern int kPadButtonMasks[16];          // the pad's bit for each of cPadDevice's button bits, -1 for none
// Descriptive name: The order of the motor bytes handed to the pad library.
extern unsigned char kPadMotorOrder[6]; // the order of the motor bytes

INCLUDE_ASM("_Unknown/tu_0017AD10", __10cPS2Deviceiiii);
#ifdef SKIP_ASM
cPS2Device::cPS2Device(int port, int slot, int a, int b)
{
    Port = port;
    Slot = slot;
    Unknown58 = a;
    Unknown5C = b;
    Unknown04 = 0;
    Unknown44 = 0;
    Unknown48 = 1;
    HasPressure = false;
    IsDualShock2 = false;
    MotorsReady = 0;
    State = 0;
    ReadsSinceRequest = 0;
    SmallMotorFrames = -1;
    LargeMotorFrames = -1;
    MotorsChanged = 1;
    Unknown10 = 0;
    Unknown0C = 0;
    Unknown14 = 32768.0f;
    Unknown18 = 32768.0f;
    Unknown30 = -1;
    Unknown2C = 0;
    Unknown34 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", _$_10cPS2Device);
#ifdef SKIP_ASM
cPS2Device::~cPS2Device()
{
    scePadPortClose(Port, Slot);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", GetInputBufferSize__10cPS2Device);
#ifdef SKIP_ASM
int cPS2Device::GetInputBufferSize()
{
    return 0x2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", PadReadImpl__10cPS2DevicePv);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
// Steps the pad's set-up once and, when it is ready, reads the pad (if a buffer is given) and runs the motors.
void cPS2Device::PadReadImpl(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    unsigned char data[32];
    int read = 0;
    if (State == 0) {
        int result = scePadPortOpen(Port, Slot, PadDMABuf);
        if (result == 1) {
            State = result;
            Unknown44 = 0;
        }
    }
    int state = func_002E76A8(Port, Slot);
    if (state == 0) {
        Unknown44 = 0;
        State = 1;
    }
    switch (State) {
    case 1:
        if (state == 6) {
            HasPressure = false;
            IsDualShock2 = false;
            MotorsReady = 0;
            int id = func_002E7A88(Port, Slot, 1, 0);
            if (id != 0) {
                switch (func_002E7A88(Port, Slot, 2, 0)) {
                case 0:
                    if (id == 4) {
                        State = 10;
                    }
                    break;
                case 4:
                    State = 2;
                    break;
                case 7:
                    IsDualShock2 = true;
                    State = 2;
                    break;
                }
            }
        }
        break;
    case 2:
        if (IsDualShock2 != Unknown58 && (Unknown5C || !Unknown44)) {
            int lock = 2;
            if (Unknown5C) {
                lock = 3;
            }
            int mode = 0;
            if (Unknown58) {
                mode = 1;
            }
            if (func_002E7BC0(Port, Slot, mode, lock) == 1) {
                State = 3;
            }
        } else if (IsDualShock2) {
            State = 4;
        } else {
            State = 7;
        }
        break;
    case 3:
        if (func_002E76A8(Port, Slot) != 5) {
            State = 1;
        }
        break;
    case 4:
        if (func_002E7F70(Port, Slot) == 1) {
            State = 5;
        } else {
            State = 7;
        }
        break;
    case 5:
        if (func_002E7FD0(Port, Slot) == 1) {
            ReadsSinceRequest = 0;
            State = 6;
        }
        break;
    case 6: {
        int result = func_002E77C0(Port, Slot);
        if (result == 1) {
            State = 5;
        } else if (result == 0) {
            if (++ReadsSinceRequest >= 5) {
                HasPressure = false;
                State = 7;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case 7:
        if (func_002E7848(Port, Slot, -1, 0) != 0) {
            State = 8;
        } else {
            State = 10;
        }
        break;
    case 8:
        if (func_002E7D30(Port, Slot, kPadMotorOrder) == 1) {
            ReadsSinceRequest = 0;
            State = 9;
        }
        break;
    case 9: {
        int result = func_002E77C0(Port, Slot);
        if (result == 1) {
            State = 8;
        } else if (result == 0) {
            if (++ReadsSinceRequest >= 5) {
                MotorsReady = 1;
                State = 10;
            }
        } else {
            ReadsSinceRequest = 0;
        }
        break;
    }
    case 10:
        if (ps2sdk__scePadRead(Port, Slot, data) == 0 || data[0] != 0) {
            State = 1;
            Unknown44 = 1;
        } else {
            Unknown44 = 0;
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
                input->Pressures[0] = data[10];
                input->Pressures[1] = data[11];
                input->Pressures[2] = data[8];
                input->Pressures[3] = data[9];
                input->Pressures[4] = data[15];
                input->Pressures[5] = data[12];
                input->Pressures[6] = data[13];
                input->Pressures[9] = data[16];
                input->Pressures[10] = data[17];
                input->Pressures[11] = data[14];
                input->Pressures[12] = data[18];
                input->Pressures[13] = data[19];
                input->Pressures[7] = 0;
                input->Pressures[8] = 0;
                input->Pressures[14] = 0;
                input->Pressures[15] = 0;
            } else {
                MEM_fill(input->Pressures, 0, sizeof(input->Pressures));
            }
        } else {
            MEM_fill(input, 0, sizeof(tPS2PadInput));
            if (Unknown44) {
                input->Connected = true;
            }
        }
    }

    if (State == 10) {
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
        ps2sdk__sceDoSomething(Port, Slot, &SmallMotor);
        MotorsChanged = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", Read__10cPS2DevicePv);
#ifdef SKIP_ASM
void cPS2Device::Read(void* buffer)
{
    PadReadImpl(buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", ConvertToBxFormat__10cPS2DevicePv);
#ifdef SKIP_ASM
// Turns a frame of input into cPadDevice's button bits and stick positions.
void cPS2Device::ConvertToBxFormat(void* buffer)
{
    tPS2PadInput* input = static_cast<tPS2PadInput*>(buffer);
    Unknown04 = input->Connected;
    if (Unknown04) {
        Unknown0C = Unknown10;
        Unknown10 = 0;
        for (int i = 0; i < 16; i++) {
            if (kPadButtonMasks[i] >= 0 && (input->Buttons & kPadButtonMasks[i])) {
                Unknown10 |= 1 << i;
            }
        }
        MEM_copy(Buttons, input->Pressures, sizeof(Buttons));
        if (input->HasSticks) {
            LeftStickX = (input->LeftX - 127.5f) / 127.5f;
            LeftStickY = (input->LeftY - 127.5f) / 127.5f;
            RightStickX = (input->RightX - 127.5f) / 127.5f;
            RightStickY = (input->RightY - 127.5f) / 127.5f;
            Unknown14 = (Unknown10 & 8) ? -1.0f : (Unknown10 & 4) ? 1.0f : 0.0f;
            Unknown18 = (Unknown10 & 1) ? -1.0f : (Unknown10 & 2) ? 1.0f : 0.0f;
            if (LeftStickX < -0.5f) {
                Unknown10 |= 0x100000;
            }
            if (LeftStickX > 0.5f) {
                Unknown10 |= 0x80000;
            }
            if (LeftStickY < -0.5f) {
                Unknown10 |= 0x20000;
            }
            if (LeftStickY > 0.5f) {
                Unknown10 |= 0x40000;
            }
            if (RightStickX < -0.5f) {
                Unknown10 |= 0x1000000;
            }
            if (RightStickX > 0.5f) {
                Unknown10 |= 0x800000;
            }
            if (RightStickY < -0.5f) {
                Unknown10 |= 0x200000;
            }
            if (RightStickY > 0.5f) {
                Unknown10 |= 0x400000;
            }
        } else {
            LeftStickX = 0.0f;
            LeftStickY = 0.0f;
            RightStickX = 0.0f;
            RightStickY = 0.0f;
            Unknown14 = (Unknown10 & 8) ? -1.0f : (Unknown10 & 4) ? 1.0f : 0.0f;
            Unknown18 = (Unknown10 & 1) ? -1.0f : (Unknown10 & 2) ? 1.0f : 0.0f;
        }
        updateKey();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", setSmallMotor__10cPS2Deviceii);
#ifdef SKIP_ASM
void cPS2Device::setSmallMotor(int on, int frames)
{
    if (Unknown48) {
        MotorsChanged = 1;
        SmallMotorFrames = frames;
        SmallMotor = on;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", setLargeMotor__10cPS2Deviceif);
#ifdef SKIP_ASM
void cPS2Device::setLargeMotor(int frames, float strength)
{
    if (Unknown48) {
        MotorsChanged = 1;
        LargeMotorFrames = frames;
        LargeMotor = (int)(strength * 255.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", setMotorsOn__10cPS2Devicei);
#ifdef SKIP_ASM
void cPS2Device::setMotorsOn(int on)
{
    if (Unknown48 != on) {
        Unknown48 = on;
        MotorsChanged = 1;
        LargeMotor = 0;
        SmallMotor = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", hasPressure__10cPS2Devicei);
#ifdef SKIP_ASM
int cPS2Device::hasPressure(int button)
{
    int ok = 0;
    if (HasPressure && (unsigned int)button < 14 && button != 7) {
        ok = button != 8;
    }
    return ok;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", getPressure__10cPS2Devicei);
#ifdef SKIP_ASM
float cPS2Device::getPressure(int button)
{
    return Buttons[button] / 255.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", getState__10cPS2DeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPS2Device::getState(tPadDeviceState* out)
{
    out->Unknown00 = Unknown0C;
    out->Unknown04 = Unknown10;
    out->Unknown08 = Unknown14;
    out->Unknown0C = Unknown18;
    out->Unknown10 = LeftStickX;
    out->Unknown14 = LeftStickY;
    out->Unknown18 = RightStickX;
    out->Unknown1C = RightStickY;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", setState__10cPS2DeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPS2Device::setState(tPadDeviceState* in)
{
    Unknown0C = in->Unknown00;
    Unknown10 = in->Unknown04;
    Unknown14 = in->Unknown08;
    Unknown18 = in->Unknown0C;
    LeftStickX = in->Unknown10;
    LeftStickY = in->Unknown14;
    RightStickX = in->Unknown18;
    RightStickY = in->Unknown1C;
}
#endif

INCLUDE_RODATA("_Unknown/tu_0017AD10", _vt$10cPS2Device);

INCLUDE_ASM("_Unknown/tu_0017AD10", __tf10cPS2Device);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The pad's bit for each of cPadDevice's button bits.
int kPadButtonMasks[16] = {
    0x1000, 0x4000, 0x2000, 0x8000, 0x80, 0x10, 0x20, 0x800,
    0x100, 0x4, 0x8, 0x40, 0x1, 0x2, 0x200, 0x400
};
int D_00337C48[2] = { 0 }; // nothing refers to these
// The order of the motor bytes.
unsigned char kPadMotorOrder[6] = { 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0xFF };
