#include "common.h"
#include "fe/fe3dstate.h"

// What the application global leads to (all unnamed): its scene object at 0x734 and the two records it keeps at 0x74.
struct tFE3DUnknown74 {
    /* 0x00 */ char Unknown00[0x3C];
    /* 0x3C */ int Unknown3C;
};
struct tFE3DUnknown734 {
    /* 0x00 */ char Unknown00[0x74];
    /* 0x74 */ tFE3DUnknown74* Unknown74[2];
};
struct tFE3DUnknownApp {
    /* 0x000 */ char Unknown000[0x734];
    /* 0x734 */ tFE3DUnknown734* Unknown734;
};
extern tFE3DUnknownApp* D_00337C58;

INCLUDE_ASM("_Unknown/tu_002715C8", __10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", _$_10cFE3DState);
#ifdef SKIP_ASM
cFE3DState::~cFE3DState()
{
    func_002717E8();
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002717E8__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002717E8()
{
    func_00275468(0);
    if (Unknown34) {
        delete Unknown34;
    }
    Unknown34 = 0;
    Unknown38 = 0;
    Unknown3C = 0;
    Unknown40 = 0;
    Unknown44 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00271848__10cFE3DStatei);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00271868__10cFE3DStatec);
#ifdef SKIP_ASM
// 92.5%, see doc/problematic_functions.md
int cFE3DState::func_00271868(char bit)
{
    int mask = 1 << bit;
    return (Unknown2D & mask) != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00271888__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00271888(char bit)
{
    if (bit < 0) {
        Unknown2D = -1;
    } else {
        char mask = 1 << bit;
        Unknown2D |= mask;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002718C0__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_002718C0(char bit)
{
    char mask = ~(1 << bit);
    Unknown2D &= mask;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002718F0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002719C0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002720F8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00273F18);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274000);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274108);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274208);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274278);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002742E8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002747B0__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274878__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002749F0__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274B48__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274BE0__10cFE3DState);
#ifdef SKIP_ASM
// 90%, see doc/problematic_functions.md
void cFE3DState::func_00274BE0()
{
    if (Unknown10 == 2) {
        return;
    }
    if (Unknown10 == 5) {
        return;
    }
    if (Unknown10 == 0) {
        func_002764A8();
        Unknown34->unknownSlot6();
    } else if (Unknown10 == 3) {
        func_00274B48();
        Unknown34->unknownSlot6();
    } else {
        func_00274B48();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274C78__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274DF0__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
// 80%, see doc/problematic_functions.md
void cFE3DState::func_00274DF0(cFE3DState* other)
{
    Unknown24 = 0;
    Unknown34->unknownSlot3(1);
    Unknown34->unknownSlot4(1);
    func_002747B0();
    for (int i = 0; i < 2; i++) {
        tFE3DUnknown74** record = &D_00337C58->Unknown734->Unknown74[i];
        (*record)->Unknown3C = func_00271868(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274EC0__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00274EC0(cFE3DState* other)
{
    Unknown34->unknownSlot3(0);
    Unknown34->unknownSlot4(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00274F18__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275148__10cFE3DState);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275468__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::func_00275468(cFE3DWidget* widget)
{
    if (Unknown30) {
        Unknown30->unknownSlot29(0);
    }
    Unknown30 = widget;
    if (widget) {
        widget->unknownSlot29(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002754D8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002755E8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275760);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275888__10cFE3DStatePCi);
#ifdef SKIP_ASM
void cFE3DState::func_00275888(const int* message)
{
    if (Unknown1C) {
        func_00274878();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002758C0__10cFE3DStateP11cFE3DWidgetT1);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002759A0__10cFE3DStatePCi);
#ifdef SKIP_ASM
void cFE3DState::func_002759A0(const int* message)
{
    func_002749F0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002759C8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002759F0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275A70);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275AC8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275B10);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275B90);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275C10);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275C60);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275C88);

INCLUDE_ASM("_Unknown/tu_002715C8", unknownSlot22__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::unknownSlot22()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275D38__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::func_00275D38()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275DC0__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::func_00275DC0()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", unknownSlot19__13cFE3DTextIcon);
#ifdef SKIP_ASM
int cFE3DTextIcon::unknownSlot19()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", _$_13cFE3DTextIcon);
#ifdef SKIP_ASM
cFE3DTextIcon::~cFE3DTextIcon()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", __tf13cFE3DTextIcon);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275DB8__15cFE3DWTextEntry);
#ifdef SKIP_ASM
int cFE3DWTextEntry::func_00275DB8()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275DC0__15cFE3DWTextEntry);
#ifdef SKIP_ASM
int cFE3DWTextEntry::func_00275DC0()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", _$_15cFE3DWTextEntry);
#ifdef SKIP_ASM
cFE3DWTextEntry::~cFE3DWTextEntry()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", __tf15cFE3DWTextEntry);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275E30);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275E38);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275E88);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275ED8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275F28);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275F88);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00275FE8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002760B0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276188);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002761C0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002761F0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276268);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002762E0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002762E8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276338);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276388);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276390);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276398);

void func_002763A0()
{
}

void func_002763A8()
{
}

void func_002763B0()
{
}

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763B8__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_002763B8(int value)
{
    Unknown50 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763C0__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_002763C0()
{
    return Unknown4C;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763C8__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763C8()
{
    return Unknown44;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763D0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763D0()
{
    return Unknown40;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763D8__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763D8()
{
    return Unknown3C;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763E0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_002763E0()
{
    return Unknown38;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763E8__10cFE3DState);
#ifdef SKIP_ASM
cFE3DGroup* cFE3DState::func_002763E8()
{
    return Unknown34;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763F0);

INCLUDE_ASM("_Unknown/tu_002715C8", func_002763F8);

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276400__10cFE3DState);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DState::func_00276400()
{
    return Unknown30;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276408__10cFE3DState);
#ifdef SKIP_ASM
char cFE3DState::func_00276408()
{
    return Unknown2E;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276410__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00276410(char value)
{
    Unknown2E = value;
}
#endif

void func_00276418()
{
}

void func_00276420()
{
}

void func_00276428()
{
}

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276430__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_00276430()
{
    return 0xF;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276438__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_00276438()
{
    Unknown2D = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276440__10cFE3DState);
#ifdef SKIP_ASM
char cFE3DState::func_00276440()
{
    return Unknown2D;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276448__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00276448(char value)
{
    Unknown2D = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276450__10cFE3DState);
#ifdef SKIP_ASM
char cFE3DState::func_00276450()
{
    return Unknown2C;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276458__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::func_00276458(char value)
{
    Unknown2C = value;
}
#endif

void func_00276460()
{
}

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276468__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_00276468()
{
    return Unknown28;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276470__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276470(int value)
{
    Unknown28 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276478__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276478(int value)
{
    Unknown24 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276480__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276480(int value)
{
    Unknown20 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276488__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::func_00276488()
{
    return Unknown1C;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276490__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276490(int value)
{
    Unknown1C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_00276498__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::func_00276498(int value)
{
    Unknown18 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002764A0__10cFE3DState);
#ifdef SKIP_ASM
cFE3DState* cFE3DState::func_002764A0()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002715C8", func_002764A8__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::func_002764A8()
{
    Unknown10 = 2;
}
#endif
