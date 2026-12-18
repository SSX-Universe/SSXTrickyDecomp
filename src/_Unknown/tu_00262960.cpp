#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dscene.h"
#endif
#include "fe/fe3dscene.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dstates_character.h"
#include "fe/fe3dstates_title.h"
#include "realmem.h"

extern int D_0032E5F0;

void func_0026BE38(void* widget, int value);
void func_00261B38(void* module, int a, int b, int c);
void func_00269CC8(cFE3DThing* thing);
void func_00269C70(cFE3DThing* thing, int value);
void func_00269BE8(cFE3DThing* thing, int index, float value);
struct tFE3DEventName {
    /* 0x0 */ const char* Name;
    /* 0x4 */ int Unknown4;
};
extern tFE3DEventName D_00347180[];
extern char* D_00347158[];
extern char D_003A8AF0[];
extern int D_003471D0[];
extern char D_003470B8[];
extern unsigned char D_003471F8;
extern unsigned char D_00347200;
int bxStringHash(char* name);
extern char D_003211A8[];
extern float D_003D2DF8[];
extern float D_003D2E08[];
extern float D_003D2E18[];
struct tFE3DUnknown3D2E28 {
    int Unknown00;
    float Unknown04;
    float Unknown08;
    float Unknown0C;
    float Unknown10;
    float Unknown14;
    float Unknown18;
};
extern tFE3DUnknown3D2E28 D_003D2E28;
void func_00158D18(void* object, int value);
char func_00164288(void* game);
cListNode* func_0026FE50(cList* list, unsigned int hash);
int func_00163E28(void* game, int a, char mode);
void func_001637D0(void* game, int value);
void func_001635B8(void* game, int a, int b, void* c);
int func_0026CEF8(tFE3DUnknown74* record);


// Fires a script event by name.
void func_0013BAD8(const char* name);

INCLUDE_ASM("_Unknown/tu_00262960", func_00262960__14tFE3DUnknown70c);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262960(char value)
{
    if (Unknown00 != value) {
        switch (Unknown00) {
        case 0:
            func_0013BAD8("onPRClose");
            break;
        case 1:
            func_0013BAD8("onSEClose");
            break;
        case 2:
            func_0013BAD8("onWCClose");
            break;
        }
        switch (value) {
        case 0:
            func_0013BAD8("onPROpen");
            break;
        case 1:
            func_0013BAD8("onSEOpen");
            break;
        case 2:
            func_0013BAD8("onWCOpen");
            break;
        }
        Unknown00 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262A68__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262A68()
{
    func_0026BE38(D_00337C58->Unknown734->Unknown50, 2);
    func_0013BAD8("onTitleOpen");
    D_00337C58->Unknown734->UnknownA4->unknownSlot13(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262AD0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262AD0()
{
    for (int i = 0; i < 2; i++) {
        D_00337C58->Unknown734->Unknown7C[i].func_00263270();
    }
    func_00261B38(D_00337C58->Unknown734, 0, 1, 4);
    func_0026BE38(D_00337C58->Unknown734->Unknown50, 6);
    D_00337C58->Unknown734->UnknownA4->unknownSlot14(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262B78__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262B78()
{
    func_0026BE38(D_00337C58->Unknown734->Unknown50, 0xB);
    D_00337C58->Unknown734->UnknownA4->unknownSlot15(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262BD0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262BD0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot12(0);
    func_00262960(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262C20__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C20()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot13(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262C60__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C60()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot14(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262CA0__Fv);
#ifdef SKIP_ASM
void func_00262CA0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot20();
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262CD8__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262CD8()
{
    func_0013BAD8("onTitleStop");
    D_00337C58->Unknown734->UnknownA4->unknownSlot19();
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(3);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262D48__Fv);
#ifdef SKIP_ASM
void func_00262D48()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot18();
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262D80__14tFE3DUnknown70i);
#ifdef SKIP_ASM
// 83%, see doc/problematic_functions.md
void tFE3DUnknown70::func_00262D80(int flag)
{
    int i = 0;
    do {
        cFE3DThing* thing = static_cast<cFE3DThing*>(
            func_0026FE50(&D_00337C58->Unknown734->Scene, bxStringHash(D_00347158[i])));
        if (thing) {
            if (D_00337C58->Unknown734->UnknownF0 == 2 && flag) {
                switch (func_00163E28(&D_0032B390, D_0032B390.Unknown2AFC, D_003A8AF0[i])) {
                case 0:
                    func_00269BE8(thing, 2, 2.0f);
                    func_00269BE8(thing, 4, 1.0f);
                    break;
                case 1:
                    func_00269BE8(thing, 2, 1.0f);
                    func_00269BE8(thing, 4, 1.0f);
                    break;
                case 2:
                    func_00269BE8(thing, 2, 0.0f);
                    func_00269BE8(thing, 4, 1.0f);
                    break;
                default:
                    func_00269BE8(thing, 4, 0.0f);
                    break;
                }
            } else {
                func_00269BE8(thing, 4, 0.0f);
            }
        }
        i++;
    } while (i < 10);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262F48__Fv);
#ifdef SKIP_ASM
void func_00262F48()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot21();
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262F80__Fv);
#ifdef SKIP_ASM
void func_00262F80()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00262FC0__Fv);
#ifdef SKIP_ASM
void func_00262FC0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00263000__14tFE3DUnknown70ci);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
void tFE3DUnknown70::func_00263000(char value, int flag)
{
    for (int i = 0; i < 10; i++) {
        func_00269CC8(D_00337C58->Unknown734->UnknownFC[i]);
        D_00337C58->Unknown734->UnknownFC[i]->unknownSlot4(0);
    }
    if (static_cast<unsigned char>(value) < 10) {
        if (flag) {
            func_00269C70(D_00337C58->Unknown734->UnknownFC[value], D_003471D0[value]);
            D_00337C58->Unknown734->UnknownFC[value]->unknownSlot4(1);
        }
        D_00337C58->Unknown734->UnknownA4->unknownSlot4(D_003A8AF0[value]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00263150__14tFE3DUnknown70c);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263150(char value)
{
    Unknown01 = value;
    func_0013BAD8(D_00347180[value].Name);
    D_00337C58->Unknown734->UnknownA4->unknownSlot3(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_002631B0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_002631B0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0x2C);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_002631F0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_002631F0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0x2D);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00263230__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263230()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0x2E);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00263270__15tFE3DSceneEntry);
#ifdef SKIP_ASM
void tFE3DSceneEntry::func_00263270()
{
    Unknown1 = 4;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", __5cFE3Di);
#ifdef SKIP_ASM
// 78%, see doc/problematic_functions.md
cFE3D::cFE3D(int flag)
    : Unknown05(0), Unknown06(0), Unknown0C(0), Unknown10(0), Unknown14(0), Unknown18(0), Unknown50(0),
      UnknownA4(0)
{
    UnknownF0 = 2;
    UnknownF4 = 0;
    D_00337C58->Unknown08 = 0;
    UnknownF8 = 0;
    D_0032B390.Unknown3710 = 0;
    if (flag) {
        D_0032B390.Unknown3260 = 1;
    }
    func_00158D18(D_003211A8, 0x7D3E8);
    Unknown08 = 0;
    Unknown04 = func_00164288(&D_0032B390);
    func_00263670(Unknown04);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", _$_5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", func_00263670__5cFE3Dc);
#ifdef SKIP_ASM
// 93%, see doc/problematic_functions.md
void cFE3D::func_00263670(char value)
{
    if (value < Unknown04) {
        for (int i = value; i < Unknown04; i++) {
            func_001637D0(&D_0032B390, i);
        }
    } else if (Unknown04 < value) {
        char count = value - static_cast<unsigned char>(Unknown04);
        for (int i = 0; i < count; i++) {
            func_001635B8(&D_0032B390, Unknown04 + i, Unknown04 + i, 0);
        }
    }
    Unknown04 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", unknownSlot2__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot2()
{
    if (!UnknownA4->unknownSlot36()) {
        return 0;
    }
    Unknown08 = 0;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00182068__5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", unknownSlot1__5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", unknownSlot6__5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", unknownSlot5__5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", func_00265758__Fv);
#ifdef SKIP_ASM
char func_00265758()
{
    char result = D_00347200 + D_003471F8 * 2;
    D_00347200 ^= 1;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265788__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::func_00265788(char index)
{
    return D_003470B8[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_002657A8__5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", func_00265870__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::func_00265870()
{
    char count = 0;
    for (int i = 0; i < 2; i++) {
        if (func_0026CEF8(Unknown74[i])) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_002658E8__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::func_002658E8(char value)
{
    char i = 0;
    do {
        if (func_00265788(i) == value) {
            return i;
        }
        i++;
    } while (i < 12);
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265970__5cFE3Di);
#ifdef SKIP_ASM
cFE3DState* cFE3D::func_00265970(int value)
{
    cFE3DStateCharacterSelect* state = new ("f3stcharsel", 0) cFE3DStateCharacterSelect;
    if (func_00265AF8()) {
        state->Unknown2D = 0;
        for (int i = 0; i < 2; i++) {
            if (Unknown74[i]->Unknown44 == 0) {
                state->func_00271888(i);
            }
        }
        if (state->Unknown2D == 0) {
            state->func_00271888(-1);
        }
    } else {
        state->func_00271888(-1);
    }
    return state;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265A58__5cFE3Di);
#ifdef SKIP_ASM
cFE3DState* cFE3D::func_00265A58(int value)
{
    if (func_00265C28()) {
        return new ("f3stnumply", 0) cFE3DStateNumPlayers;
    }
    func_00263670(1);
    return func_00265970(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265AF8__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::func_00265AF8()
{
    return (D_0032E5F0 & 3) == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265B10__Fv);
#ifdef SKIP_ASM
// 62%, see doc/problematic_functions.md
void func_00265B10()
{
    D_003D2DF8[0] = 1.0f;
    D_003D2DF8[1] = 0.9645f;
    D_003D2DF8[2] = 0.0f;
    D_003D2E08[0] = 1.0f;
    D_003D2E08[1] = 0.4746f;
    D_003D2E08[2] = 0.0f;
    D_003D2E18[0] = 1.0f;
    D_003D2E18[1] = 0.0758f;
    D_003D2E18[2] = 0.002f;
    D_003D2E28.Unknown00 = -1;
    D_003D2E28.Unknown04 = 1.0f;
    D_003D2E28.Unknown08 = 1.0f;
    D_003D2E28.Unknown0C = 0.0f;
    D_003D2E28.Unknown10 = 0.0f;
    D_003D2E28.Unknown14 = 1.0f;
    D_003D2E28.Unknown18 = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265BB8__14tFE3DUnknown74);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_00265BB8()
{
    Unknown44 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", _$_14tFE3DUnknown74);
#ifdef SKIP_ASM
tFE3DUnknown74::~tFE3DUnknown74() {}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265BE8__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::func_00265BE8()
{
    UnknownF4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265BF0__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::func_00265BF0()
{
    return UnknownF0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265BF8__5cFE3Di);
#ifdef SKIP_ASM
void cFE3D::func_00265BF8(int value)
{
    UnknownF0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C00__5cFE3Di);
#ifdef SKIP_ASM
// 95%, see doc/problematic_functions.md
char cFE3D::func_00265C00(int index)
{
    return Unknown7C[index].Unknown0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C10__5cFE3Dic);
#ifdef SKIP_ASM
// 95%, see doc/problematic_functions.md
void cFE3D::func_00265C10(int index, char value)
{
    Unknown7C[index].Unknown0 = value;
}
#endif

void func_00265C20()
{
}

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C28__5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C50__5cFE3D);
#ifdef SKIP_ASM
t4Vector* cFE3D::func_00265C50()
{
    return &Unknown60;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C58__5cFE3DRC8t4Vector);
#ifdef SKIP_ASM
void cFE3D::func_00265C58(const t4Vector& value)
{
    Unknown60 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", unknownSlot3__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot3()
{
    return Unknown08;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C70__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265C70()
{
    return Unknown06;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C78__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::func_00265C78()
{
    Unknown06 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C88__5cFE3Dc);
#ifdef SKIP_ASM
void cFE3D::func_00265C88(char value)
{
    Unknown05 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C90__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265C90()
{
    return Unknown05;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", func_00265C98__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265C98()
{
    return Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", __5cFE3D);
#ifdef SKIP_ASM
// 68%, see doc/problematic_functions.md
cFE3D::cFE3D()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", __tf5cFE3D);

INCLUDE_ASM("_Unknown/tu_00262960", _$_14tFE3DUnknown70);
#ifdef SKIP_ASM
tFE3DUnknown70::~tFE3DUnknown70() {}
#endif

INCLUDE_ASM("_Unknown/tu_00262960", _$_10cFE3DScene);
