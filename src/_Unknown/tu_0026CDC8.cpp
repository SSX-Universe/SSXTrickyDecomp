#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0026CDC8.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "input/padcache.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", CheatMatchHelper__FPCiT0);
#ifdef SKIP_ASM
int CheatMatchHelper(const int* buttons, const int* code)
{
    return memcmp(buttons, code, 12 * sizeof(int)) == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CDE8__FPCi);
#ifdef SKIP_ASM
int func_0026CDE8(const int* key)
{
    return *key == 0xD;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CDF8__FPCi);
#ifdef SKIP_ASM
int func_0026CDF8(const int* key)
{
    return *key == 0x1B;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE08__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int func_0026CE08(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 0x64 || record->Unknown00 == 0xD;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE30__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int func_0026CE30(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 0x62 || record->Unknown00 == 0x1B;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE58__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int func_0026CE58(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 0x61;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE68__FPCi);
#ifdef SKIP_ASM
int func_0026CE68(const int* key)
{
    return *key == 0x63;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE78__FPCi);
#ifdef SKIP_ASM
int func_0026CE78(const int* key)
{
    return *key == 0x4800;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE88__FPCi);
#ifdef SKIP_ASM
int func_0026CE88(const int* key)
{
    return *key == 0x5000;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CE98__FPCi);
#ifdef SKIP_ASM
int func_0026CE98(const int* key)
{
    return *key == 0x4B00;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CEA8__FPCi);
#ifdef SKIP_ASM
int func_0026CEA8(const int* key)
{
    return *key == 0x4D00;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CEB8__FPCi);
#ifdef SKIP_ASM
int func_0026CEB8(const int* key)
{
    return *key == 0x72;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CEC8__FPCi);
#ifdef SKIP_ASM
int func_0026CEC8(const int* key)
{
    return *key == 0x52;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CED8__FPCi);
#ifdef SKIP_ASM
int func_0026CED8(const int* key)
{
    return *key == 0x6C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CEE8__FPCi);
#ifdef SKIP_ASM
int func_0026CEE8(const int* key)
{
    return *key == 0x4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CEF8__FP14tFE3DUnknown74);
#ifdef SKIP_ASM
int func_0026CEF8(tFE3DUnknown74* record)
{
    return D_00337C58->Pads->GetPad(record->Index)->Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CF28__FP14tFE3DUnknown74i);
#ifdef SKIP_ASM
void func_0026CF28(tFE3DUnknown74* record, int value)
{
    D_00337C58->Pads->GetPad(record->Index)->Unknown08 = value;
}
#endif
