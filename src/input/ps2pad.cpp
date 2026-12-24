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

INCLUDE_ASM("input/ps2pad", init__9cPadCache);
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

INCLUDE_ASM("input/ps2pad", purge__9cPadCache);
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

INCLUDE_ASM("input/ps2pad", func_0017A658__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::func_0017A658()
{
    CacheReadPos = CacheWritePos;
}
#endif

INCLUDE_ASM("input/ps2pad", ReadPads__9cPadCache);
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

INCLUDE_ASM("input/ps2pad", GetInputs__9cPadCache);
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

INCLUDE_ASM("input/ps2pad", GetPad__9cPadCachei);
#ifdef SKIP_ASM
cPadDevice* cPadCache::GetPad(int pad)
{
    return Pads[pad];
}
#endif

INCLUDE_ASM("input/ps2pad", findKey__9cPadCachePi);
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

INCLUDE_ASM("input/ps2pad", getKey__9cPadCachei);
#ifdef SKIP_ASM
int cPadCache::getKey(int pad)
{
    return Pads[pad]->Unknown2C;
}
#endif

INCLUDE_ASM("input/ps2pad", clearAllVibrations__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::clearAllVibrations()
{
    for (int i = 0; i < NumPads; i++) {
        Pads[i]->setSmallMotor(0, -1);
        Pads[i]->setLargeMotor(-1, 0.0f);
    }
}
#endif

INCLUDE_ASM("input/ps2pad", updateKey__10cPadDevice);
#ifdef SKIP_ASM
// Turns the pressed buttons into a key, with auto-repeat while it is held.
void cPadDevice::updateKey()
{
    int buttons = Unknown10;
    int key = 0;

    int i = 0;
    do {
        if (buttons & kPadKeys[i].Mask) {
            key = (buttons & 0x3600) ? kPadKeys[i].ShiftKey : kPadKeys[i].Key;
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

INCLUDE_ASM("input/ps2pad", __10cPadDevice);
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
    Unknown1C = 0.0f;
    Unknown20 = 0.0f;
    Unknown24 = 0.0f;
    Unknown28 = 0.0f;
}
#endif

INCLUDE_ASM("input/ps2pad", setSmallMotor__10cPadDeviceii);
#ifdef SKIP_ASM
void cPadDevice::setSmallMotor(int on, int frames)
{
}
#endif

INCLUDE_ASM("input/ps2pad", setLargeMotor__10cPadDeviceif);
#ifdef SKIP_ASM
void cPadDevice::setLargeMotor(int frames, float strength)
{
}
#endif

INCLUDE_ASM("input/ps2pad", hasPressure__10cPadDevicei);
#ifdef SKIP_ASM
int cPadDevice::hasPressure(int button)
{
    return 0;
}
#endif

INCLUDE_ASM("input/ps2pad", getPressure__10cPadDevicei);
#ifdef SKIP_ASM
float cPadDevice::getPressure(int button)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("input/ps2pad", setState__10cPadDeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPadDevice::setState(tPadDeviceState* in)
{
}
#endif

INCLUDE_ASM("input/ps2pad", getState__10cPadDeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPadDevice::getState(tPadDeviceState* out)
{
}
#endif

INCLUDE_ASM("input/ps2pad", setMotorsOn__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::setMotorsOn(int on)
{
}
#endif

INCLUDE_ASM("input/ps2pad", setKeyRepeat__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::setKeyRepeat(int value)
{
    Unknown08 = value;
}
#endif

INCLUDE_ASM("input/ps2pad", clearPressed__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearPressed()
{
    Unknown2C = 0;
    Unknown0C |= Unknown10;
}
#endif

INCLUDE_ASM("input/ps2pad", clearPressedButtons__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::clearPressedButtons(int mask)
{
    Unknown0C |= Unknown10 & mask;
}
#endif

INCLUDE_ASM("input/ps2pad", clearKey__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::clearKey()
{
    Unknown2C = 0;
}
#endif

INCLUDE_ASM("input/ps2pad", getKey__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getKey()
{
    return Unknown2C;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAE0__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_0017AAE0()
{
    return Unknown28;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAE8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_0017AAE8()
{
    return Unknown24;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAF0__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_0017AAF0()
{
    return Unknown20;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAF8__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_0017AAF8()
{
    return Unknown1C;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AB00__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_0017AB00()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AB08__10cPadDevice);
#ifdef SKIP_ASM
float cPadDevice::func_0017AB08()
{
    return Unknown14;
}
#endif

INCLUDE_ASM("input/ps2pad", getReleased__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getReleased()
{
    return ~Unknown10 & Unknown0C;
}
#endif

INCLUDE_ASM("input/ps2pad", getPressed__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getPressed()
{
    return Unknown10 & ~Unknown0C;
}
#endif

INCLUDE_ASM("input/ps2pad", getHeld__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::getHeld()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AB48__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AB48()
{
    return Unknown04;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AB50__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AB50()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("input/ps2pad", _$_10cPadDevice);
#ifdef SKIP_ASM
cPadDevice::~cPadDevice()
{
}
#endif


// Pad button masks to the key they type, plain and with a shoulder button held (0x3600).
extern const tPadKey kPadKeys[14] = {
    { 0x100, 0x1B, 0x1B },
    { 0x80, 0x0D, 0x0D },
    { 0x10, 0x61, 0x41 },
    { 0x20, 0x62, 0x42 },
    { 0x40, 0x63, 0x43 },
    { 0x800, 0x64, 0x44 },
    { 0x100008, 0x4B00, 0x4700 },
    { 0x80004, 0x4D00, 0x4F00 },
    { 0x40002, 0x5000, 0x5100 },
    { 0x20001, 0x4800, 0x4900 },
    { 0x400, 0x72, 0x72 },
    { 0x2000, 0x52, 0x52 },
    { 0x200, 0x6C, 0x6C },
    { 0x1000, 0x4C, 0x4C },
};

INCLUDE_RODATA("input/ps2pad", _vt$10cPadDevice);

INCLUDE_ASM("input/ps2pad", __tf10cPadDevice);

INCLUDE_ASM("input/ps2pad", func_0017ABC0);

INCLUDE_ASM("input/ps2pad", func_0017AC00);
