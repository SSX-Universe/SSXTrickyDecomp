// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dcharacter.h"
#endif
#include "fe/fe3dcharacter.h"
#include "ai/ai.h"
#include "main/gamedata.h"


INCLUDE_ASM("fe/fe3dcharacter", __14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", _$_14cFE3DCharacter);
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

INCLUDE_ASM("fe/fe3dcharacter", func_00266190__14cFE3DCharacteri);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00266190(int value)
{
    D_0032B390.func_00164E78(value, Unknown158);
    D_0032B390.func_00164DF8(value, Unknown159);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002661E8__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002661E8(char value)
{
    Unknown0A1 = value;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002661F0__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002661F0()
{
    Unknown0A1 = 3;
    Unknown0AC->Unknown46C0.func_0015EE30();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00266208);

INCLUDE_ASM("fe/fe3dcharacter", func_00266320);

INCLUDE_ASM("fe/fe3dcharacter", func_00266390);

INCLUDE_ASM("fe/fe3dcharacter", func_002663E8__14cFE3DCharacter);
#ifdef SKIP_ASM
int cFE3DCharacter::func_002663E8()
{
    return Unknown0AC->Unknown46B0;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", unknownSlot10__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", unknownSlot12__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_002670A0);

INCLUDE_ASM("fe/fe3dcharacter", func_002670E0__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", func_002670E8);

INCLUDE_ASM("fe/fe3dcharacter", func_002673F8__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002673F8(tFE3DCharacterLights* lights)
{
    lights->Ambient = tVec4F(1.0f, 0.25f, 0.25f, 0.25f);
    lights->Colors[0] = tVec4F(0.0f, 1.25f, 1.25f, 1.25f);
    lights->Pitch[0] = 60.0f;
    lights->Yaw[0] = 0.0f;
    lights->Colors[1] = tVec4F(0.0f, 1.25f, 1.25f, 1.25f);
    lights->Pitch[1] = 120.0f;
    lights->Yaw[1] = 0.0f;
    lights->Colors[2] = tVec4F(0.0f, 0.0f, 0.0f, 0.0f);
    lights->Pitch[2] = 0.0f;
    lights->Yaw[2] = 0.0f;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267508__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267508(tFE3DCharacterLights* lights)
{
    lights->Ambient = tVec4F(1.0f, 0.1f, 0.1f, 0.1f);
    lights->Colors[0] = tVec4F(0.0f, 10.0f, 10.0f, 10.0f);
    lights->Pitch[0] = 75.0f;
    lights->Yaw[0] = 58.0f;
    lights->Colors[1] = tVec4F(0.0f, 2.1f, 1.9f, 1.7f);
    lights->Pitch[1] = 345.0f;
    lights->Yaw[1] = 20.0f;
    lights->Colors[2] = tVec4F(0.0f, 1.0f, 1.0f, 2.0f);
    lights->Pitch[2] = 285.0f;
    lights->Yaw[2] = -20.0f;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267670__14cFE3DCharacterP20tFE3DCharacterLightsPC20tFE3DCharacterLightsT2f);
#ifdef SKIP_ASM
// Blends two rigs: amount of a and the rest of b.
void cFE3DCharacter::func_00267670(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b, float amount)
{
    out->Ambient.X = a->Ambient.X * amount + b->Ambient.X * (1.0f - amount);
    out->Ambient.Y = a->Ambient.Y * amount + b->Ambient.Y * (1.0f - amount);
    out->Ambient.Z = a->Ambient.Z * amount + b->Ambient.Z * (1.0f - amount);
    out->Ambient.W = a->Ambient.W * amount + b->Ambient.W * (1.0f - amount);
    for (int i = 0; i < 3; i++) {
        out->Pitch[i] = a->Pitch[i] * amount + b->Pitch[i] * (1.0f - amount);
        out->Yaw[i] = a->Yaw[i] * amount + b->Yaw[i] * (1.0f - amount);
        out->Colors[i].X = a->Colors[i].X * amount + b->Colors[i].X * (1.0f - amount);
        out->Colors[i].Y = a->Colors[i].Y * amount + b->Colors[i].Y * (1.0f - amount);
        out->Colors[i].Z = a->Colors[i].Z * amount + b->Colors[i].Z * (1.0f - amount);
        out->Colors[i].W = a->Colors[i].W * amount + b->Colors[i].W * (1.0f - amount);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267858__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267858(char first, char id, char bit)
{
    int result = 0;
    if ((bit == D_0032B390.func_00164DC0(id) && Unknown0B0 == D_0032B390.func_00164330(id)) || !D_0032B390.func_00163D98(first, bit)) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267910__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267910(char first, char id, char bit)
{
    int result = 0;
    if (bit == D_0032B390.func_00164DC0(id)) {
        result = Unknown0B0 == D_0032B390.func_00164330(id);
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002679A0__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::func_002679A0(char player, char bit, char step)
{
    int result = bit;
    char first = *D_0032B390.func_00164318(player);
    if (player > 0) {
        int taken = 0;
        for (char i = 0; i < player; i++) {
            if (Unknown0B0 == D_0032B390.func_00164330(*D_0032B390.func_00164318(i))) {
                taken = 1;
            }
        }
        if (taken) {
            result = 0;
            for (char j = 0; j < player; j++) {
                if (func_00267910(first, *D_0032B390.func_00164318(j), 0)) {
                    result = (step + 7) % 7;
                    break;
                }
            }
        }
    } else if (!D_0032B390.func_00163D98(first, bit)) {
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267B18__14cFE3DCharacterc);
#ifdef SKIP_ASM
// 94.8%, see doc/problematic_functions.md
void cFE3DCharacter::func_00267B18(char value)
{
    char id = *D_0032B390.func_00164318(value);
    char first = 0;
    char second = 0;
    if (Unknown0B0 == D_0032B390.func_00164330(id)) {
        first = D_0032B390.func_00164E40(id);
        second = D_0032B390.func_00164DC0(id);
    }
    if (!D_0032B390.func_00163D30(id, first)) {
        first = 0;
    }
    if (!D_0032B390.func_00163D98(id, second)) {
        second = 0;
    }
    int next = func_002679A0(value, second, 1);
    func_00267C20(first);
    func_00267C48(next);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267C20__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267C20(char value)
{
    if (Unknown158 != value) {
        Unknown158 = value;
        Unknown15C = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267C48__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267C48(char value)
{
    if (Unknown159 != value) {
        Unknown159 = value;
        Unknown160 = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267C70__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267C70(int player, char bit)
{
    return D_0032B390.func_00163D30(*D_0032B390.func_00164318(player), bit);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267CC0__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267CC0(int player, char bit)
{
    char first = *D_0032B390.func_00164318(player);
    if (player > 0) {
        for (char i = 0; i < player; i++) {
            if (func_00267858(first, *D_0032B390.func_00164318(i), bit)) {
                return 0;
            }
        }
    }
    return D_0032B390.func_00163D98(first, bit);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267D88);

INCLUDE_ASM("fe/fe3dcharacter", func_00267E30__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_00267E38__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_00267E40__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", func_00267E48__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", __tf14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_00267EA0);

INCLUDE_ASM("fe/fe3dcharacter", func_00267EC8);
