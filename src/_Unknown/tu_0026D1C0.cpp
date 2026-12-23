#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "input/padcache.h"
// These two add part of the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

tFE3DUnknown74 D_00347E10(0);
#endif

INCLUDE_ASM("_Unknown/tu_0026D1C0", func_0026D1C0__14tFE3DUnknown74i);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D1C0(int value)
{
    Unknown48 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D1C0", func_0026D1C8__14tFE3DUnknown74);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D1C8()
{
    if (Unknown48) {
        D_00337C58->Pads->GetPad(Index)->func_0017AA90(1);
        D_00337C58->Pads->GetPad(Index)->func_0017AA58(1, Unknown4C);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D1C0", _GLOBAL_$D$D_00347E10);

INCLUDE_ASM("_Unknown/tu_0026D1C0", _GLOBAL_$I$D_00347E10);

INCLUDE_ASM("_Unknown/tu_0026D1C0", func_0026D348__14tFE3DUnknown74);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D348()
{
    Unknown44 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D1C0", func_0026D358);

INCLUDE_ASM("_Unknown/tu_0026D1C0", func_0026D378);
