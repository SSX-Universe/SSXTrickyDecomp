#include "common.h"
#ifdef SKIP_ASM
class CCommDriver;
typedef void (*tCommHandler)(int, void*, int, void*);
typedef int (*tCommStart)(CCommDriver*, int, void*);
typedef int (*tCommCallback)(CCommDriver*, void*);

class CCommDriver {
public:
    virtual ~CCommDriver();
    virtual void unknownSlot1();
    virtual void unknownSlot2() = 0;
    virtual void unknownSlot3(int* data, int size);
    virtual void unknownSlot4(int* value);
    virtual void unknownSlot5() = 0;
    virtual void unknownSlot6();
    virtual void unknownSlot7() = 0;
    virtual int unknownSlot8();
    virtual void unknownSlot9(tCommHandler handler, void* context);
    virtual tCommHandler unknownSlot10();
    virtual void unknownSlot11(tCommStart start, void* first, tCommCallback step, void* second, tCommCallback end, void* third);
    virtual int unknownSlot12(int* result);
    virtual int unknownSlot13(int value);
    int* func_002B6E60();
    int* func_002B6E68();

    /* 0x00 */ int Unknown00[3];
    /* 0x0C */ int Unknown0C[3];
    /* 0x18 */ tCommHandler Unknown18;
    /* 0x1C */ void* Unknown1C;
    /* 0x20 */ tCommStart Unknown20;
    /* 0x24 */ void* Unknown24;
    /* 0x28 */ tCommCallback Unknown28;
    /* 0x2C */ void* Unknown2C;
    /* 0x30 */ tCommCallback Unknown30;
    /* 0x34 */ void* Unknown34;
    /* 0x38 */ char Unknown38[0x190]; // two arrays of ten 0x14-byte strings
};
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", func_002B6AE0);

INCLUDE_ASM("_Unknown/tu_002B6AE0", func_002B6B70);

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot3__11CCommDriverPii);
#ifdef SKIP_ASM
void CCommDriver::unknownSlot3(int* data, int size)
{
    Unknown18(data[0], data + 1, size - 4, Unknown1C);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", func_002B6C90);

INCLUDE_ASM("_Unknown/tu_002B6AE0", func_002B6D50);

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot13__11CCommDriveri);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot13(int value)
{
    if (!Unknown20(this, value, Unknown24)) {
        return 0;
    }
    int result = 1;
    int stopped = 0;
    while (!stopped && unknownSlot12(&result)) {
        stopped = Unknown28(this, Unknown2C);
    }
    if (!Unknown30(this, Unknown34)) {
        return 0;
    }
    return !stopped && result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", func_002B6E60__11CCommDriver);
#ifdef SKIP_ASM
int* CCommDriver::func_002B6E60()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", func_002B6E68__11CCommDriver);
#ifdef SKIP_ASM
int* CCommDriver::func_002B6E68()
{
    return Unknown00;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot12__11CCommDriverPi);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot12(int* result)
{
    *result = 1;
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot11__11CCommDriverPFP11CCommDriveriPv_iPvPFP11CCommDriverPv_iT2T3T2);
#ifdef SKIP_ASM
void CCommDriver::unknownSlot11(tCommStart start, void* first, tCommCallback step, void* second, tCommCallback end, void* third)
{
    Unknown20 = start;
    Unknown24 = first;
    Unknown28 = step;
    Unknown2C = second;
    Unknown30 = end;
    Unknown34 = third;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot10__11CCommDriver);
#ifdef SKIP_ASM
tCommHandler CCommDriver::unknownSlot10()
{
    return Unknown18;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot9__11CCommDriverPFiPviPv_vPv);
#ifdef SKIP_ASM
void CCommDriver::unknownSlot9(tCommHandler handler, void* context)
{
    Unknown18 = handler;
    Unknown1C = context;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B6AE0", unknownSlot8__11CCommDriver);
#ifdef SKIP_ASM
int CCommDriver::unknownSlot8()
{
    return 5;
}
#endif

void func_002B6EC0()
{
}

INCLUDE_ASM("_Unknown/tu_002B6AE0", CCommDriver___CCommDriver);

INCLUDE_ASM("_Unknown/tu_002B6AE0", CCommDriver__CCommDriver);

INCLUDE_ASM("_Unknown/tu_002B6AE0", CCommDriver___rtti_init);
