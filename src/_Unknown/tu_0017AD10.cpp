#include "common.h"
#include "input/padcache.h"
#include "libpad.h"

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

INCLUDE_ASM("_Unknown/tu_0017AD10", Read__10cPS2DevicePv);
#ifdef SKIP_ASM
void cPS2Device::Read(void* buffer)
{
    PadReadImpl(buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", ConvertToBxFormat__10cPS2DevicePv);

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B590__10cPS2Deviceii);
#ifdef SKIP_ASM
void cPS2Device::func_0017B590(int on, int frames)
{
    if (Unknown48) {
        MotorsChanged = 1;
        SmallMotorFrames = frames;
        SmallMotor = on;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B5B0__10cPS2Deviceif);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cPS2Device::func_0017B5B0(int frames, float strength)
{
    if (Unknown48) {
        MotorsChanged = 1;
        LargeMotorFrames = frames;
        LargeMotor = (int)(strength * 255.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B5E8__10cPS2Devicei);
#ifdef SKIP_ASM
void cPS2Device::func_0017B5E8(int mode)
{
    if (Unknown48 != mode) {
        Unknown48 = mode;
        MotorsChanged = 1;
        LargeMotor = 0;
        SmallMotor = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B610__10cPS2Devicei);
#ifdef SKIP_ASM
int cPS2Device::func_0017B610(int button)
{
    int ok = 0;
    if (Unknown4C && (unsigned int)button < 14 && button != 7) {
        ok = button != 8;
    }
    return ok;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B640__10cPS2Devicei);
#ifdef SKIP_ASM
// 50%, see doc/problematic_functions.md
float cPS2Device::func_0017B640(int index)
{
    return Buttons[index] / 255.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B668__10cPS2DeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPS2Device::func_0017B668(tPadDeviceState* out)
{
    out->Unknown00 = Unknown0C;
    out->Unknown04 = Unknown10;
    out->Unknown08 = Unknown14;
    out->Unknown0C = Unknown18;
    out->Unknown10 = Unknown1C;
    out->Unknown14 = Unknown20;
    out->Unknown18 = Unknown24;
    out->Unknown1C = Unknown28;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", func_0017B6B0__10cPS2DeviceP15tPadDeviceState);
#ifdef SKIP_ASM
void cPS2Device::func_0017B6B0(tPadDeviceState* in)
{
    Unknown0C = in->Unknown00;
    Unknown10 = in->Unknown04;
    Unknown14 = in->Unknown08;
    Unknown18 = in->Unknown0C;
    Unknown1C = in->Unknown10;
    Unknown20 = in->Unknown14;
    Unknown24 = in->Unknown18;
    Unknown28 = in->Unknown1C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017AD10", cPS2Device___rtti_init);
