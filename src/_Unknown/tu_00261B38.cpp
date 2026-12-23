#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscene.h"
#include "fe/fe3dstates_character.h"

extern char* D_003470C8[]; // a name for each character
extern char* D_00347100[]; // another name for each character

void func_00269BE8(cFE3DThing* thing, int index, float value);
int bxStringHash(char* name);
cListNode* func_0026FE50(cList* list, unsigned int hash);
void func_0013BAD8(const char* name);
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261B38__FPviii);
#ifdef SKIP_ASM
// Shows the five characters around the selected one, and moves the highlight from a player's last choice to the
// new one.
void func_00261B38(void* scene, int player, int current, int selected)
{
    cFE3D* module = static_cast<cFE3D*>(scene);
    char index = player;
    for (int i = 0; i < 12; i++) {
        module->Unknown20[i]->unknownSlot4(0);
    }
    module->Unknown20[selected]->unknownSlot4(1);
    module->Unknown20[(selected + 1) % 12]->unknownSlot4(1);
    module->Unknown20[(selected + 2) % 12]->unknownSlot4(1);
    module->Unknown20[(selected + 11) % 12]->unknownSlot4(1);
    module->Unknown20[(selected + 10) % 12]->unknownSlot4(1);
    cFE3DThing* thing;
    thing = static_cast<cFE3DThing*>(func_0026FE50(
        &D_00337C58->Unknown734->Scene, bxStringHash(D_003470C8[module->Unknown7C[index].getUnknown1()])));
    if (thing) {
        func_00269BE8(thing, 2, 0.0f);
    }
    thing = static_cast<cFE3DThing*>(func_0026FE50(&D_00337C58->Unknown734->Scene, bxStringHash(D_003470C8[selected])));
    if (thing) {
        func_00269BE8(thing, 2, 1.0f);
    }
    for (int i = 0; i < 12; i++) {
        module->Unknown20[i]->func_002670E0(0);
        thing = static_cast<cFE3DThing*>(func_0026FE50(&D_00337C58->Unknown734->Scene, bxStringHash(D_00347100[i])));
        if (thing) {
            func_00269BE8(thing, 2, 0.0f);
        }
    }
    module->Unknown20[selected]->func_002670E0(1);
    module->Unknown7C[index].setUnknown1(selected);
    thing = static_cast<cFE3DThing*>(func_0026FE50(&D_00337C58->Unknown734->Scene, bxStringHash(D_00347100[selected])));
    if (thing) {
        func_00269BE8(thing, 2, 1.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261E98__14tFE3DUnknown70);
#ifdef SKIP_ASM
// Undoes func_00263150: fires the second event of the current entry.
void tFE3DUnknown70::func_00261E98()
{
    if (Unknown01 >= 0) {
        func_0013BAD8(D_00347180[Unknown01].Unknown4);
        Unknown01 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261EE0__FP14tFE3DUnknown70i);
#ifdef SKIP_ASM
void func_00261EE0(tFE3DUnknown70* manager, int value)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B0(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261F20__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261F20(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x1E);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261F60__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261F60(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x1F);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261FA0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261FA0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x20);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261FE0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261FE0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x22);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262020__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262020(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x23);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262060__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262060(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(8);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002620A0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002620A0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(9);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002620E0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002620E0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0xA);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262120__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262120(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0xB);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262160__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262160(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002621A0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002621A0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x10);
    D_00337C58->Unknown734->UnknownA4->func_00271468();
    D_00337C58->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262228__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262228(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262260__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262260(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x1D);
    D_00337C58->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002622C8__FPv);
#ifdef SKIP_ASM
void func_002622C8(void* object)
{
    D_00337C58->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262300__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262300(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262338__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262338(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x2B);
    manager->func_00262F48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262388__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262388(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(7);
    manager->func_00262F48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002623D8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002623D8(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->Unknown50->func_0026BE38(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002623F0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002623F0(tFE3DUnknown70* manager)
{
    manager->func_00262CD8();
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0xD);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262438__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262438(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->Unknown50->func_0026BE38(1);
    manager->func_00262D48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262478__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262478(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002624B8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002624B8(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x2F);
    manager->func_00262F48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262508__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262508(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262548__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262548(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x3E);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262588__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262588(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x41);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002625C8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002625C8(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x42);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262608__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262608(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x24);
    D_00337C58->Unknown734->UnknownA4->func_00271410();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262670__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262670(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x27);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002626B0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002626B0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x29);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002626F0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002626F0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x25);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262730__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262730(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x2A);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262770__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262770(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002627B0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002627B0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x26);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002627F0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002627F0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(6);
    manager->func_00262960(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262840__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262840(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(4);
    manager->func_00262960(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262890__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262890(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(5);
    manager->func_00262960(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002628E0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002628E0(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0xE);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262920__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262920(tFE3DUnknown70* manager)
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0xF);
}
#endif
