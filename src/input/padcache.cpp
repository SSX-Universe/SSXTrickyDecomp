#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "input/padcache.h"
#include "realmem.h"

// Pad button masks to the key they type, plain and with a shoulder button held (0x3600).
struct tPadKey {
    int Mask;
    int Key;
    int ShiftKey;
};

// Descriptive name: The key each pad button types, alone and with a shoulder button.
extern const tPadKey kPadKeys[14];

// Frees a block from the memory pool (unnamed).

INCLUDE_ASM("input/padcache", init__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::init()
{
    NumPads = 0;
    Pads[NumPads] = new ("PS2joypad0", 0x40) cPS2Device(0, 0, 1, 1);
    NumPads++;
    Pads[NumPads] = new ("PS2joypad1", 0x40) cPS2Device(1, 0, 1, 1);
    NumPads++;
    NumFrames = 8;
    InputSize = 0;
    for (int i = 0; i < NumPads; i++) {
        InputSize += Pads[i]->GetInputBufferSize();
    }
    Buffer = new ("InputCache", 0) char[InputSize * NumFrames];
    CacheReadPos = 0;
    CacheWritePos = 0;
}
#endif

INCLUDE_ASM("input/padcache", purge__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::purge()
{
    for (int i = 0; i < NumPads; i++) {
        delete Pads[i];
    }
    NumPads = 0;
    if (Buffer) {
        delete[] Buffer;
    }
    Buffer = 0;
}
#endif

INCLUDE_ASM("input/padcache", flush__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::flush()
{
    CacheReadPos = CacheWritePos;
}
#endif

INCLUDE_ASM("input/padcache", ReadPads__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::ReadPads()
{
    int i = 0;
    char* buffer = Buffer + CacheWritePos * InputSize;
    for (; i < NumPads; i++) {
        Pads[i]->Read(buffer);
        buffer += Pads[i]->GetInputBufferSize();
    }
    CacheWritePos = (CacheWritePos + 1) % NumFrames;
}
#endif

INCLUDE_ASM("input/padcache", GetInputs__9cPadCache);
#ifdef SKIP_ASM
int cPadCache::GetInputs()
{
    if (CacheReadPos == CacheWritePos) {
        return 0;
    }
    int i = 0;
    char* buffer = Buffer + CacheReadPos * InputSize;
    for (; i < NumPads; i++) {
        Pads[i]->ConvertToBxFormat(buffer);
        buffer += Pads[i]->GetInputBufferSize();
    }
    CacheReadPos = (CacheReadPos + 1) % NumFrames;
    return 1;
}
#endif

INCLUDE_ASM("input/padcache", GetPad__9cPadCachei);
#ifdef SKIP_ASM
cPadDevice* cPadCache::GetPad(int pad)
{
    return Pads[pad];
}
#endif

INCLUDE_ASM("input/padcache", findKey__9cPadCachePi);
#ifdef SKIP_ASM
int cPadCache::findKey(int* pad)
{
    int numPads = NumPads;
    for (int i = 0; i < numPads; i++) {
        int key = Pads[i]->Unknown2C;
        if (key) {
            if (pad) {
                *pad = i;
            }
            return key;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("input/padcache", getKey__9cPadCachei);
#ifdef SKIP_ASM
int cPadCache::getKey(int pad)
{
    return Pads[pad]->Unknown2C;
}
#endif

INCLUDE_ASM("input/padcache", clearAllVibrations__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::clearAllVibrations()
{
    for (int i = 0; i < NumPads; i++) {
        Pads[i]->setSmallMotor(0, -1);
        Pads[i]->setLargeMotor(-1, 0.0f);
    }
}
#endif

INCLUDE_ASM("input/padcache", updateKey__10cPadDevice);
#ifdef SKIP_ASM
// Turns the pressed buttons into a key, with auto-repeat while it is held.
void cPadDevice::updateKey()
{
    int buttons = Unknown10;
    int key = 0;

    int i = 0;
    do {
        if (buttons & kPadKeys[i].Mask) {
            key = (buttons & PAD_SHOULDERS) ? kPadKeys[i].ShiftKey : kPadKeys[i].Key;
            break;
        }
        i++;
    } while (i < 14);

    Unknown2C = 0;
    if (key && Unknown30 == key) {
        Unknown34++;
        if (Unknown34 >= 8 && Unknown08) {
            Unknown2C = key;
            Unknown34 = 0;
        }
        return;
    }
    Unknown30 = key;
    Unknown34 = -7;
    Unknown2C = key;
}
#endif

INCLUDE_ASM("input/padcache", __10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::cPadDevice()
{
    Unknown30 = -1;
    Unknown08 = 1;
    Unknown10 = 0;
    Unknown0C = 0;
    Unknown14 = 0.0f;
    Unknown18 = 0.0f;
    Unknown2C = 0;
    Unknown34 = 0;
    LeftStickX = 0.0f;
    LeftStickY = 0.0f;
    RightStickX = 0.0f;
    RightStickY = 0.0f;
}
#endif

INCLUDE_ASM("input/padcache", setSmallMotor__10cPadDeviceii);
#ifdef SKIP_ASM
void cPadDevice::setSmallMotor(int on, int frames)
{
}
#endif

INCLUDE_ASM("input/padcache", setLargeMotor__10cPadDeviceif);
#ifdef SKIP_ASM
void cPadDevice::setLargeMotor(int frames, float strength)
{
}
#endif

INCLUDE_ASM("input/padcache", hasPressure__10cPadDevicei);
#ifdef SKIP_ASM
int cPadDevice::hasPressure(int button)
{
    return 0;
}
#endif

INCLUDE_ASM("input/padcache", getPressure__10cPadDevicei);
#ifdef SKIP_ASM
float cPadDevice::getPressure(int button)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("input/padcache", setState__10cPadDeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPadDevice::setState(tPadDeviceState* in)
{
}
#endif

INCLUDE_ASM("input/padcache", getState__10cPadDeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPadDevice::getState(tPadDeviceState* out)
{
}
#endif

INCLUDE_ASM("input/padcache", setMotorsOn__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::setMotorsOn(int on)
{
}
#endif

INCLUDE_ASM("input/padcache", setKeyRepeat__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::setKeyRepeat(int value)
{
    Unknown08 = value;
}
#endif

INCLUDE_ASM("input/padcache", clearPressed__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearPressed()
{
    Unknown2C = 0;
    Unknown0C |= Unknown10;
}
#endif

INCLUDE_ASM("input/padcache", clearPressedButtons__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::clearPressedButtons(int mask)
{
    Unknown0C |= Unknown10 & mask;
}
#endif

INCLUDE_ASM("input/padcache", clearKey__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearKey()
{
    Unknown2C = 0;
}
#endif

INCLUDE_ASM("input/padcache", getKey__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getKey()
{
    return Unknown2C;
}
#endif

INCLUDE_ASM("input/padcache", getRightStickY__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getRightStickY()
{
    return RightStickY;
}
#endif

INCLUDE_ASM("input/padcache", getRightStickX__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getRightStickX()
{
    return RightStickX;
}
#endif

INCLUDE_ASM("input/padcache", getLeftStickY__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getLeftStickY()
{
    return LeftStickY;
}
#endif

INCLUDE_ASM("input/padcache", getLeftStickX__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getLeftStickX()
{
    return LeftStickX;
}
#endif

INCLUDE_ASM("input/padcache", getDirectionY__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getDirectionY()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("input/padcache", getDirectionX__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::getDirectionX()
{
    return Unknown14;
}
#endif

INCLUDE_ASM("input/padcache", getReleased__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getReleased()
{
    return ~Unknown10 & Unknown0C;
}
#endif

INCLUDE_ASM("input/padcache", getPressed__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getPressed()
{
    return Unknown10 & ~Unknown0C;
}
#endif

INCLUDE_ASM("input/padcache", getHeld__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getHeld()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("input/padcache", isConnected__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::isConnected()
{
    return Unknown04;
}
#endif

INCLUDE_ASM("input/padcache", func_0017AB50__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AB50()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("input/padcache", _$_10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::~cPadDevice()
{
}
#endif


// Pad button masks to the key they type, plain and with a shoulder button held (0x3600).
extern const tPadKey kPadKeys[14] = {
    { PAD_SELECT, 0x1B, 0x1B },
    { PAD_START, 0x0D, 0x0D },
    { PAD_SQUARE, 'a', 'A' },
    { PAD_TRIANGLE, 'b', 'B' },
    { PAD_CIRCLE, 'c', 'C' },
    { PAD_X, 'd', 'D' },
    { PAD_LEFT, 0x4B00, 0x4700 },
    { PAD_RIGHT, 0x4D00, 0x4F00 },
    { PAD_DOWN, 0x5000, 0x5100 },
    { PAD_UP, 0x4800, 0x4900 },
    { PAD_RSHIFT, 'r', 'r' },
    { PAD_RSHIFT2, 'R', 'R' },
    { PAD_LSHIFT, 'l', 'l' },
    { PAD_LSHIFT2, 'L', 'L' },
};

INCLUDE_RODATA("input/padcache", _vt$10cPadDevice);

INCLUDE_ASM("input/padcache", __tf10cPadDevice);

INCLUDE_ASM("input/padcache", func_0017ABC0);

INCLUDE_ASM("input/padcache", func_0017AC00);
