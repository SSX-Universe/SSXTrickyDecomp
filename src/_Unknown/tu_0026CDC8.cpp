#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0026CDC8.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "_Unknown/tu_0026D1C0.h"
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

INCLUDE_ASM("_Unknown/tu_0026CDC8", isEnterKey__FPCi);
#ifdef SKIP_ASM
int isEnterKey(const int* key)
{
    return *key == 0xD;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isEscapeKey__FPCi);
#ifdef SKIP_ASM
int isEscapeKey(const int* key)
{
    return *key == 0x1B;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isSelectKey__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int isSelectKey(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 0x64 || record->Unknown00 == 0xD;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isBackKey__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int isBackKey(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 0x62 || record->Unknown00 == 0x1B;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isKeyA__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int isKeyA(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 0x61;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isKeyC__FPCi);
#ifdef SKIP_ASM
int isKeyC(const int* key)
{
    return *key == 0x63;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isUpKey__FPCi);
#ifdef SKIP_ASM
int isUpKey(const int* key)
{
    return *key == 0x4800;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isDownKey__FPCi);
#ifdef SKIP_ASM
int isDownKey(const int* key)
{
    return *key == 0x5000;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isLeftKey__FPCi);
#ifdef SKIP_ASM
int isLeftKey(const int* key)
{
    return *key == 0x4B00;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isRightKey__FPCi);
#ifdef SKIP_ASM
int isRightKey(const int* key)
{
    return *key == 0x4D00;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isLowerRKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 0x72.
int isLowerRKey(const int* key)
{
    return *key == 0x72;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isUpperRKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 0x52.
int isUpperRKey(const int* key)
{
    return *key == 0x52;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isLowerLKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 0x6C.
int isLowerLKey(const int* key)
{
    return *key == 0x6C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isUpperLKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 0x4C.
int isUpperLKey(const int* key)
{
    return *key == 0x4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", isPadConnected__FP14tFE3DUnknown74);
#ifdef SKIP_ASM
int isPadConnected(tFE3DUnknown74* record)
{
    return cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CDC8", func_0026CF28__FP14tFE3DUnknown74i);
#ifdef SKIP_ASM
void func_0026CF28(tFE3DUnknown74* record, int value)
{
    cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown08 = value;
}
#endif
