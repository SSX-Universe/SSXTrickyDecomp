#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_002B6AE0.h"

// descriptive name
struct tDeci2Header {
    /* 0x00 */ unsigned short Size;
    /* 0x02 */ unsigned short Unknown02;
    /* 0x04 */ unsigned short Protocol;
    /* 0x06 */ char Source;
    /* 0x07 */ char Dest;
    /* 0x08 */ int Unknown08;
};

// descriptive name
struct tDeci2State {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int Unknown14;
};

extern tDeci2State D_003D37C0;
int func_002B7718(void* buffer, int size);

class CDeci2CopydataCommDriver : public CCommDriver {
public:
    virtual ~CDeci2CopydataCommDriver();
    virtual int unknownSlot7();
    virtual int unknownSlot8();
    void func_002B7530(tDeci2Header* header, int size, int protocol, int source, int dest, int value);
};
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", CDeci2CopyDataDriver__Init);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7290);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7390);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7488);

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot7__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::unknownSlot7()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7530__24CDeci2CopydataCommDriverP12tDeci2Headeriiiii);
#ifdef SKIP_ASM
void CDeci2CopydataCommDriver::func_002B7530(tDeci2Header* header, int size, int protocol, int source, int dest, int value)
{
    header->Size = size;
    header->Unknown02 = 0;
    header->Protocol = protocol;
    header->Source = source;
    header->Dest = dest;
    header->Unknown08 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7550);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7570__Fv);
#ifdef SKIP_ASM
int func_002B7570()
{
    char buffer[0x2800];
    return func_002B7718(buffer, sizeof(buffer));
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", CDeci2CopyDataDriver__DeciHandler);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7700__Fv);
#ifdef SKIP_ASM
// 65.7%, see doc/problematic_functions.md
int func_002B7700()
{
    return D_003D37C0.Unknown14 > 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7718__FPvi);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7848__Fv);
#ifdef SKIP_ASM
bool func_002B7848()
{
    return func_002B7700() != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot8__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::unknownSlot8()
{
    return 10000;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", _$_24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
CDeci2CopydataCommDriver::~CDeci2CopydataCommDriver()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7888);

INCLUDE_ASM("_Unknown/tu_002B71D0", CDeci2CopyDataDriver___rtti_init);
