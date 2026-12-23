#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_002B6AE0.h"
#include "deci2_callees.h"
#include "snd2.h"
#include "string.h"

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
// The link's state, shared with the handler that Sony's Deci2 code calls from its interrupt.
struct tDeci2State {
    /* 0x00 */ int Unknown00; // the socket
    /* 0x04 */ int Unknown04; // bytes left to send
    /* 0x08 */ int Unknown08; // bytes received so far
    /* 0x0C */ char* Unknown0C; // what to send next
    /* 0x10 */ char* Unknown10; // where a whole packet is put
    /* 0x14 */ int Unknown14; // size of the packet that is waiting, or 0
    /* 0x18 */ int Unknown18; // its type: 0 = data, 1 = status
    /* 0x1C */ int Unknown1C; // error
    /* 0x20 */ int Unknown20; // whether the send has ended
};

class CDeci2CopydataCommDriver : public CCommDriver {
public:
    CDeci2CopydataCommDriver();
    virtual ~CDeci2CopydataCommDriver();
    virtual void unknownSlot1();
    virtual bool unknownSlot2(const void* data, int size);
    virtual void unknownSlot5(int value);
    virtual bool unknownSlot6();
    virtual int unknownSlot7();
    virtual int unknownSlot8();
    void func_002B7530(tDeci2Header* header, int size, int protocol, int source, int dest, int value);
    int func_002B7570();

    /* 0x1CC */ int Unknown1CC;
    /* 0x1D0 */ int Unknown1D0;
    /* 0x1D4 */ int Unknown1D4;
};

extern tDeci2State D_003D37C0;
extern char D_003D3800[0x10000]; // sent from here
extern char D_003E3800[0x10000]; // the last whole packet
extern char D_003F3800[0x10000]; // received into here
extern CDeci2CopydataCommDriver* D_00403800;

int func_002B7700();
int func_002B7718(void* buffer, int size);
int func_002B7848();

// Descriptive name: the uncached address of the same memory.
template <class T> inline T* uncached(T* address)
{
    return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(address) | 0x20000000);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot1__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Opens the link.
void CDeci2CopydataCommDriver::unknownSlot1()
{
    libc__unoptimized_memset(&D_003D37C0, 0, sizeof(D_003D37C0));
    D_003D37C0.Unknown0C = uncached(D_003D3800);
    D_003D37C0.Unknown10 = uncached(D_003E3800);
    D_003D37C0.Unknown14 = 0;
    D_003D37C0.Unknown00 = ps2sdk__sceDeci2Open(0xE001, &D_003D37C0, CDeci2CopyDataDriver__DeciHandler);
    if (D_003D37C0.Unknown00 >= 0) {
        D_00403800 = this;
        func_002CEBE8(func_002B7848, 0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot2__24CDeci2CopydataCommDriverPCvi);

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot5__24CDeci2CopydataCommDriveri);

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot6__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Waits for an answer, reading packets meanwhile.
bool CDeci2CopydataCommDriver::unknownSlot6()
{
    Unknown00.push(false);
    Unknown0C.push(false);
    while (!Unknown00.top()) {
        func_002B7570();
    }
    Unknown00.func_002B7118();
    bool answer = Unknown0C.top();
    Unknown0C.func_002B7118();
    return answer;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7570__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Reads one packet.
int CDeci2CopydataCommDriver::func_002B7570()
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
int func_002B7848()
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

INCLUDE_ASM("_Unknown/tu_002B71D0", __24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
CDeci2CopydataCommDriver::CDeci2CopydataCommDriver()
    : Unknown1CC(0),
      Unknown1D0(0),
      Unknown1D4(0)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", CDeci2CopyDataDriver___rtti_init);
