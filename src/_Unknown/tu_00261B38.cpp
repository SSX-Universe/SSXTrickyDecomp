#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dscene.h"
#include "fe/fe3dstates_character.h"
#include "fe/fe3dsound.h"

extern char* D_003470C8[]; // a name for each character
extern char* D_00347100[]; // another name for each character

void signalInstance(cFE3DThing* thing, int index, float value);
int bxStringHash(char* name);
cListNode* findByHashName(cList* list, unsigned int hash);
void restartScript(const char* name);
#endif

// The unit's initialised data (doc/data_sections.md). It is above the functions, as in retail: the tables' strings
// come before the functions' constants.
#include "fe/fe3dscene.h"

// Nothing refers to these.
const char* D_00347080[14] = {
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", 0,
};

char D_003470B8[12] = { 3, 1, 8, 10, 0, 7, 11, 9, 2, 6, 5, 4 };
char* D_003470C8[14] = {
    "mdl_csMac_0", "mdl_csKaori_0", "mdl_csPsymon_0", "mdl_csBrodi_0", "mdl_csEddie_0", "mdl_csElise_0",
    "mdl_csMarisol_0", "mdl_csSeeiah_0", "mdl_csLuther_0", "mdl_csJp_0", "mdl_csZoe_0", "mdl_csMoby_0", "mdl_csMarty_0",
    0,
};
char* D_00347100[12] = {
    "mdl_Cplatform_01", "mdl_Cplatform_02", "mdl_Cplatform_03", "mdl_Cplatform_04", "mdl_Cplatform_05",
    "mdl_Cplatform_06", "mdl_Cplatform_07", "mdl_Cplatform_08", "mdl_Cplatform_09", "mdl_Cplatform_010",
    "mdl_Cplatform_011", "mdl_Cplatform_012",
};
char* D_00347130[10] = {
    "mdl_videoscreen_00", "mdl_videoscreen_09", "mdl_videoscreen_08", "mdl_videoscreen_07", "mdl_videoscreen_06",
    "mdl_videoscreen_05", "mdl_videoscreen_04", "mdl_videoscreen_03", "mdl_videoscreen_02", "mdl_videoscreen_01",
};
char* D_00347158[10] = {
    "mdl_medal_00", "mdl_medal_09", "mdl_medal_08", "mdl_medal_07", "mdl_medal_06", "mdl_medal_05", "mdl_medal_04",
    "mdl_medal_03", "mdl_medal_02", "mdl_medal_01",
};
// The order of the venues in the title screen's lists.
extern const char D_003A8AF0[10] = { 0, 1, 2, 3, 4, 8, 5, 11, 7, 6 };
tFE3DEventName D_00347180[10] = {
    { "FEGari1", "FEGari2" }, { "FESnow1", "FESnow2" }, { "FEElys1", "FEElys2" }, { "FEMesa1", "FEMesa2" },
    { "FEMerq1", "FEMerq2" }, { "FEMega1", "FEMega2" }, { "FEAloha1", "FEAloha2" }, { "FEAlas1", "FEAlas2" },
    { "FEUntr1", "FEUntr2" }, { "FEPipe1", "FEPipe2" },
};
const char* D_003471D0[10] = {
    "data/video/gari.sss", "data/video/snow.sss", "data/video/elysium.sss", "data/video/mesa.sss",
    "data/video/merquer.sss", "data/video/megaple.sss", "data/video/aloha.sss", "data/video/alaska.sss",
    "data/video/untrack.sss", "data/video/pipe.sss",
};
unsigned char D_003471F8 = 0;
cFE3DState* D_003471FC = 0;
unsigned char D_00347200 = 0;

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261B38__FPviii);
#ifdef SKIP_ASM
// Shows the five characters around the selected one, and moves the highlight from a player's last choice to the
// new one.
void func_00261B38(void* scene, int player, int current, int selected)
{
    cFE3D* module = static_cast<cFE3D*>(scene);
    char index = player;
    for (int i = 0; i < 12; i++) {
        module->Unknown20[i]->setVisible(0);
    }
    module->Unknown20[selected]->setVisible(1);
    module->Unknown20[(selected + 1) % 12]->setVisible(1);
    module->Unknown20[(selected + 2) % 12]->setVisible(1);
    module->Unknown20[(selected + 11) % 12]->setVisible(1);
    module->Unknown20[(selected + 10) % 12]->setVisible(1);
    cFE3DThing* thing;
    thing = static_cast<cFE3DThing*>(findByHashName(
        &cAppMan::TheAppMan->Unknown734->Scene, bxStringHash(D_003470C8[module->Unknown7C[index].getUnknown1()])));
    if (thing) {
        signalInstance(thing, 2, 0.0f);
    }
    thing = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->Unknown734->Scene, bxStringHash(D_003470C8[selected])));
    if (thing) {
        signalInstance(thing, 2, 1.0f);
    }
    for (int i = 0; i < 12; i++) {
        module->Unknown20[i]->func_002670E0(0);
        thing = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->Unknown734->Scene, bxStringHash(D_00347100[i])));
        if (thing) {
            signalInstance(thing, 2, 0.0f);
        }
    }
    module->Unknown20[selected]->func_002670E0(1);
    module->Unknown7C[index].setUnknown1(selected);
    thing = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->Unknown734->Scene, bxStringHash(D_00347100[selected])));
    if (thing) {
        signalInstance(thing, 2, 1.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", closeEntry__14tFE3DUnknown70);
#ifdef SKIP_ASM
// Undoes openEntry: fires the second event of the current entry.
void tFE3DUnknown70::closeEntry()
{
    if (Unknown01 >= 0) {
        restartScript(D_00347180[Unknown01].Unknown4);
        Unknown01 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261EE0__FP14tFE3DUnknown70i);
#ifdef SKIP_ASM
void func_00261EE0(tFE3DUnknown70* manager, int value)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B0(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261F20__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261F20(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x1E);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261F60__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261F60(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x1F);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261FA0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261FA0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x20);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00261FE0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00261FE0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x22);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262020__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262020(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x23);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262060__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262060(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(8);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002620A0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002620A0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(9);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002620E0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002620E0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0xA);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262120__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262120(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0xB);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262160__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262160(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0xC);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002621A0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002621A0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x10);
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271468();
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262228__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262228(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262260__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262260(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x1D);
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002622C8__FPv);
#ifdef SKIP_ASM
void func_002622C8(void* object)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262300__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262300(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262338__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262338(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x2B);
    manager->func_00262F48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262388__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262388(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(7);
    manager->func_00262F48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002623D8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002623D8(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->Unknown50->func_0026BE38(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002623F0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002623F0(tFE3DUnknown70* manager)
{
    manager->func_00262CD8();
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0xD);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262438__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262438(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->Unknown50->func_0026BE38(1);
    manager->func_00262D48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262478__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262478(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002624B8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002624B8(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x2F);
    manager->func_00262F48();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262508__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262508(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262548__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262548(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x3E);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262588__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262588(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x41);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002625C8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002625C8(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x42);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262608__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262608(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x24);
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271410();
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262670__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262670(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x27);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002626B0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002626B0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x29);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002626F0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002626F0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x25);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262730__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262730(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x2A);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262770__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262770(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002627B0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002627B0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0x26);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002627F0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002627F0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(6);
    manager->func_00262960(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262840__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262840(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(4);
    manager->func_00262960(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262890__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262890(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(5);
    manager->func_00262960(2);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_002628E0__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002628E0(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0xE);
}
#endif

INCLUDE_ASM("_Unknown/tu_00261B38", func_00262920__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262920(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->Unknown734->UnknownA4->func_002714B8(0xF);
}
#endif

