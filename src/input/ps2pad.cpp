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

extern const tPadKey D_003857C0[14];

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

INCLUDE_ASM("input/ps2pad", func_0017A840__9cPadCachePi);
#ifdef SKIP_ASM
int cPadCache::func_0017A840(int* pad)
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

INCLUDE_ASM("input/ps2pad", func_0017A898__9cPadCachei);
#ifdef SKIP_ASM
int cPadCache::func_0017A898(int pad)
{
    return Pads[pad]->Unknown2C;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017A8B0__9cPadCache);
#ifdef SKIP_ASM
void cPadCache::func_0017A8B0()
{
    for (int i = 0; i < NumPads; i++) {
        Pads[i]->func_0017AA58(0, -1);
        Pads[i]->func_0017AA60(-1, 0.0f);
    }
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017A958__10cPadDevice);
#ifdef SKIP_ASM
// Turns the pressed buttons into a key, with auto-repeat while it is held.
void cPadDevice::func_0017A958()
{
    int buttons = Unknown10;
    int key = 0;

    int i = 0;
    do {
        if (buttons & D_003857C0[i].Mask) {
            key = (buttons & 0x3600) ? D_003857C0[i].ShiftKey : D_003857C0[i].Key;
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

INCLUDE_ASM("input/ps2pad", func_0017AA58__10cPadDeviceii);
#ifdef SKIP_ASM
void cPadDevice::func_0017AA58(int on, int frames)
{
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA60__10cPadDeviceif);
#ifdef SKIP_ASM
void cPadDevice::func_0017AA60(int frames, float strength)
{
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA68__10cPadDevicei);
#ifdef SKIP_ASM
int cPadDevice::func_0017AA68(int button)
{
    return 0;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA70__10cPadDevicei);
#ifdef SKIP_ASM
float cPadDevice::func_0017AA70(int button)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA80__10cPadDeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPadDevice::func_0017AA80(tPadDeviceState* in)
{
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA88__10cPadDeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPadDevice::func_0017AA88(tPadDeviceState* out)
{
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA90__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::func_0017AA90(int on)
{
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AA98__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::func_0017AA98(int value)
{
    Unknown08 = value;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAA0__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::func_0017AAA0()
{
    Unknown2C = 0;
    Unknown0C |= Unknown10;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAB8__10cPadDevicei);
#ifdef SKIP_ASM
void cPadDevice::func_0017AAB8(int mask)
{
    Unknown0C |= Unknown10 & mask;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAD0__10cPadDevice);
#ifdef SKIP_ASM
void cPadDevice::func_0017AAD0()
{
    Unknown2C = 0;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AAD8__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AAD8()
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

INCLUDE_ASM("input/ps2pad", func_0017AB10__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AB10()
{
    return ~Unknown10 & Unknown0C;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AB28__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AB28()
{
    return Unknown10 & ~Unknown0C;
}
#endif

INCLUDE_ASM("input/ps2pad", func_0017AB40__10cPadDevice);
#ifdef SKIP_ASM
int cPadDevice::func_0017AB40()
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
extern const tPadKey D_003857C0[14] = {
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
