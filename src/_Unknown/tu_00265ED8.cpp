#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dcharacter.h"
#endif
#include "fe/fe3dcharacter.h"
#include "ai/ai.h"


INCLUDE_ASM("_Unknown/tu_00265ED8", __14cFE3DCharacteri);

INCLUDE_ASM("_Unknown/tu_00265ED8", _$_14cFE3DCharacter);
#ifdef SKIP_ASM
cFE3DCharacter::~cFE3DCharacter()
{
    if (Unknown0AC) {
        delete Unknown0AC;
        Unknown0AC = 0;
    }
    if (Unknown0A8) {
        delete Unknown0A8;
        Unknown0A8 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00266190__14cFE3DCharacteri);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00266190(int value)
{
    func_00164E78(&D_0032B390, value, Unknown158);
    func_00164DF8(&D_0032B390, value, Unknown159);
}
#endif

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002661E8__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002661E8(char value)
{
    Unknown0A1 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002661F0);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00266208);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00266320);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00266390);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002663E8);

INCLUDE_ASM("_Unknown/tu_00265ED8", unknownSlot10__14cFE3DCharacteri);

INCLUDE_ASM("_Unknown/tu_00265ED8", unknownSlot12__14cFE3DCharacter);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002670A0);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002670E0__14cFE3DCharacteri);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002670E8);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002673F8);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267508);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267670);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267858);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267910);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_002679A0);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267B18);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267C20__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267C20(char value)
{
    if (Unknown158 != value) {
        Unknown158 = value;
        Unknown15C = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267C48__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267C48(char value)
{
    if (Unknown159 != value) {
        Unknown159 = value;
        Unknown160 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267C70);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267CC0);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267D88);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267E30__14cFE3DCharacter);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267E38__14cFE3DCharacter);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267E40__14cFE3DCharacteri);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267E48__14cFE3DCharacter);

INCLUDE_ASM("_Unknown/tu_00265ED8", __tf14cFE3DCharacter);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267EA0);

INCLUDE_ASM("_Unknown/tu_00265ED8", func_00267EC8);
