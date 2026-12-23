// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dscene.h"
#endif
#include "fe/fe3dscene.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dstates_character.h"
#include "fe/fe3dstates_title.h"
#include "realmem.h"
#include "ai/animbank.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "_Unknown/tu_002AB860.h"
#include "ai/asyncbigfile.h"
#include "_Unknown/tu_00201B50.h"
#include "bx/blockman.h"
#include "math/eamath.h"
#include "render/fogman.h"
#include "fe/fe3dsound.h"
#include "bx/asyncbigfile.h"
#include "_Unknown/tu_001F8C98.h"
#include "bx/bxobjnode.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "object/objnodes.h"
#include "synctask.h"
#include "render/ps2graphicsman.h"
#include "sound/bxaudio.h"
#include "video/videostreamman.h"

extern float D_00337FF8;

void func_001CE278(tLightMats* mats);

extern cFE3DState* D_003471FC;

void func_0026CF60(tFE3DUnknown74* record);
void func_0026CF28(tFE3DUnknown74* record, int value);
void func_001EA408(int a, int b);
void func_0025EDF0(cObjUnknown346488* object, int course);
extern const tBlockPoolDesc D_003A8D78[4];
extern char* D_003470C8[];
extern char* D_00347100[];
extern char* D_00347130[];
void func_0025F498(cObjUnknown346488* object, int flag);
#endif

extern int D_0032E5F0;

void func_00261B38(void* module, int a, int b, int c);
void func_00269BE8(cFE3DThing* thing, int index, float value);
extern char* D_00347158[];
extern char D_003A8AF0[];
extern const char* D_003471D0[];
extern char D_003470B8[];
extern unsigned char D_003471F8;
extern unsigned char D_00347200;
int bxStringHash(char* name);
cListNode* func_0026FE50(cList* list, unsigned int hash);
int func_0026CEF8(tFE3DUnknown74* record);


// Fires a script event by name.
void func_0013BAD8(const char* name);

INCLUDE_ASM("fe/fe3dscene", func_00262960__14tFE3DUnknown70c);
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

INCLUDE_ASM("fe/fe3dscene", func_00262A68__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262A68()
{
    D_00337C58->Unknown734->Unknown50->func_0026BE38(2);
    func_0013BAD8("onTitleOpen");
    D_00337C58->Unknown734->UnknownA4->func_00271458(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262AD0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262AD0()
{
    for (int i = 0; i < 2; i++) {
        D_00337C58->Unknown734->Unknown7C[i].func_00263270();
    }
    func_00261B38(D_00337C58->Unknown734, 0, 1, 4);
    D_00337C58->Unknown734->Unknown50->func_0026BE38(6);
    D_00337C58->Unknown734->UnknownA4->func_00271450(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262B78__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262B78()
{
    D_00337C58->Unknown734->Unknown50->func_0026BE38(0xB);
    D_00337C58->Unknown734->UnknownA4->func_00271448(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262BD0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262BD0()
{
    D_00337C58->Unknown734->UnknownA4->func_00271460(0);
    func_00262960(3);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262C20__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C20()
{
    D_00337C58->Unknown734->UnknownA4->func_00271458(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262C60__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C60()
{
    D_00337C58->Unknown734->UnknownA4->func_00271450(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262CA0__Fv);
#ifdef SKIP_ASM
void func_00262CA0()
{
    D_00337C58->Unknown734->UnknownA4->func_00271420();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262CD8__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262CD8()
{
    func_0013BAD8("onTitleStop");
    D_00337C58->Unknown734->UnknownA4->func_00271428();
    D_00337C58->Unknown734->UnknownA4->func_002714B8(3);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262D48__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262D48()
{
    D_00337C58->Unknown734->UnknownA4->func_00271430();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262D80__14tFE3DUnknown70i);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262D80(int flag)
{
    for (int i = 0; i < 10; i++) {
        cFE3DThing* thing = static_cast<cFE3DThing*>(
            func_0026FE50(&D_00337C58->Unknown734->Scene, bxStringHash(D_00347158[i])));
        if (thing) {
            if (D_00337C58->Unknown734->UnknownF0 == 2 && flag) {
                switch (D_0032B390.func_00163E28(D_0032B390.getRoster()->Unknown320, D_003A8AF0[i])) {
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
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262F48__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262F48()
{
    D_00337C58->Unknown734->UnknownA4->func_00271418();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262F80__Fv);
#ifdef SKIP_ASM
void func_00262F80()
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262FC0__Fv);
#ifdef SKIP_ASM
void func_00262FC0()
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(2);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263000__14tFE3DUnknown70ci);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263000(char value, int flag)
{
    for (int i = 0; i < 10; i++) {
        D_00337C58->Unknown734->UnknownFC[i]->func_00269CC8();
        D_00337C58->Unknown734->UnknownFC[i]->unknownSlot4(0);
    }
    if (static_cast<unsigned char>(value) < 10) {
        if (flag) {
            D_00337C58->Unknown734->UnknownFC[value]->func_00269C70(D_003471D0[value]);
            D_00337C58->Unknown734->UnknownFC[value]->unknownSlot4(1);
        }
        D_00337C58->Unknown734->UnknownA4->func_002714A0(D_003A8AF0[value]);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263150__14tFE3DUnknown70c);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263150(char value)
{
    Unknown01 = value;
    func_0013BAD8(D_00347180[value].Name);
    D_00337C58->Unknown734->UnknownA4->func_002714A8(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_002631B0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_002631B0()
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x2C);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_002631F0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_002631F0()
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x2D);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263230__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263230()
{
    D_00337C58->Unknown734->UnknownA4->func_002714B8(0x2E);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263270__15tFE3DSceneEntry);
#ifdef SKIP_ASM
void tFE3DSceneEntry::func_00263270()
{
    Unknown1 = 4;
}
#endif

INCLUDE_ASM("fe/fe3dscene", __5cFE3Di);
#ifdef SKIP_ASM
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
    D_003211A8.func_00158D18(0x7D3E8);
    Unknown08 = 0;
    Unknown04 = D_0032B390.func_00164288();
    func_00263670(Unknown04);
}
#endif

INCLUDE_ASM("fe/fe3dscene", _$_5cFE3D);
#ifdef SKIP_ASM
cFE3D::~cFE3D()
{
    Unknown70.func_00261E98();
    D_00337C58->Unknown72C->func_001FF6A0();
    for (int i = 0; i < 12; i++) {
        Unknown20[i]->removeFromList();
        delete Unknown20[i];
    }
    UnknownA8.func_00275C60();
    Scene.func_0026FEB0();
    func_0025F498(&D_00346488, 1);
    delete Unknown18;
    Unknown18 = 0;
    Unknown10->func_0023BEA0();
    delete Unknown10;
    Unknown14->func_0023BEA0();
    delete Unknown14;
    delete Unknown74[0];
    delete Unknown74[1];
    UnknownA4->func_002713A8();
    delete UnknownA4;
    delete Unknown124;
    D_00337C58->func_0017B938();
    reinterpret_cast<cFont*>(D_00337C58->Unknown5C)->purge();
    reinterpret_cast<cFont*>(D_00337C58->Unknown60)->purge();
    D_00337C58->Unknown724->func_001E10B0();
    D_003211A8.func_00159070();
    D_003211A8.func_00158CC8();
    gBucketMan.purge();
    static_cast<cBlockMan&>(D_00345E48).func_0023D368();
    D_00337C58->Unknown734 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263670__5cFE3Dc);
#ifdef SKIP_ASM
void cFE3D::func_00263670(char value)
{
    if (value < Unknown04) {
        for (int i = value; i < Unknown04; i++) {
            D_0032B390.func_001637D0(i);
        }
    } else if (Unknown04 < value) {
        char count = value - static_cast<unsigned char>(Unknown04);
        for (int i = 0; i < count; i++) {
            D_0032B390.func_001635B8(Unknown04 + i, Unknown04 + i, 0);
        }
    }
    Unknown04 = value;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot2__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot2()
{
    if (!UnknownA4->func_002713A0()) {
        return 0;
    }
    Unknown08 = 0;
    return 1;
}
#endif

INCLUDE_RODATA("fe/fe3dscene", D_003A8D38);

INCLUDE_RODATA("fe/fe3dscene", D_003A8D48);

INCLUDE_ASM("fe/fe3dscene", func_00182068__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::func_00182068()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    tAIUnknownOptions* options = D_0032B390.getOptions();
    if (options != 0) {
        graphics->SetTVDisplayFormat(static_cast<GMDisplayFormat>(options->Unknown167C));
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->func_001E1090();
    for (int i = 0; i < 12; i++) {
        Unknown20[i]->func_00266320();
        while (!Unknown20[i]->func_002663E8()) {
            SYNCTASK_run(0);
            Unknown20[i]->unknownSlot12();
        }
        Unknown20[i]->func_002661E8(0);
    }
    Unknown0C->func_0023BEA0();
    delete Unknown0C;
    Unknown0C = 0;
    for (int i = 0; i < 2; i++) {
        Unknown74[i]->Unknown4C = 10;
    }
    if (D_0032B390.Unknown3260 == 1) {
        cFE3DStateVideo* intro = new ("f3dstvid", 0x10) cFE3DStateVideo;
        intro->func_002ABB58("data/video/ssxintro.mpc");
        intro->func_002ABB50(D_003471FC);
        intro->func_00276460();
        UnknownF8 = new ("f3dstvid", 0x10) cFE3DStateVideo;
        static_cast<cFE3DStateVideo*>(UnknownF8)->func_002ABB58("data/video/eabig.mpc");
        static_cast<cFE3DStateVideo*>(UnknownF8)->func_002ABA70(0);
        static_cast<cFE3DStateVideo*>(UnknownF8)->func_002ABB50(intro);
        UnknownF8->func_00276460();
        UnknownA8.func_00275B10(UnknownF8);
        D_0032B390.Unknown3260 = 2;
    } else {
        UnknownA8.func_00275B10(D_003471FC);
    }
    Unknown08 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", Init__5cFE3D);
#ifdef SKIP_ASM
// 99.0%, see doc/problematic_functions.md
void cFE3D::Init()
{
    int flags = D_003BB978;
    D_003BB978 = 0x10;
    D_00337C58->Unknown734 = this;
    static_cast<cBlockMan&>(D_00345E48).init(4, D_003A8D78);
    gBucketMan.init(14);
    for (int i = 0; i < 2; i++) {
        Unknown74[i] = new ("fe3dinput", 0) tFE3DUnknown74(i);
        func_0026CF28(Unknown74[i], 0);
    }
    D_003211A8.func_00158EA0(0, 1, 0, 0);
    D_00337C58->Unknown08 = 3;
    D_00337C58->Unknown724->func_001E1088(0);
    D_00337C58->func_0017B8A8();
    func_001EA408(1, 0);
    Unknown124 = new ("VideoStreamMan", 0) cVideoStreamMan(2);
    Unknown124->CreateVideoStream(128, 128);
    Unknown124->CreateVideoStream(128, 128);
    reinterpret_cast<cFont*>(D_00337C58->Unknown5C)->loadFont("data/fonts/title.sfn", 0);
    reinterpret_cast<cFont*>(D_00337C58->Unknown5C)->ScaleX = 1.4f;
    reinterpret_cast<cFont*>(D_00337C58->Unknown5C)->ScaleY = 1.3f;
    reinterpret_cast<cFont*>(D_00337C58->Unknown60)->loadFont("data/fonts/menu.sfn", 0);
    reinterpret_cast<cFont*>(D_00337C58->Unknown60)->ScaleX = 1.8f;
    reinterpret_cast<cFont*>(D_00337C58->Unknown60)->ScaleY = 1.4f;
    D_00337C58->Unknown08 = 4;
    Unknown1C = new ("f3trkbig", 0x10) cUnknown23BB70;
    Unknown1C->func_0023BC28("data/models/ssxfe.big", 0x10);
    func_0025EDF0(&D_00346488, -1);
    Unknown1C->func_0023BCC0();
    delete Unknown1C;
    Unknown1C = 0;
    func_0013BAD8("FEStartScript");
    D_00337C58->Unknown08 = 5;
    new ("FogMan", 0) cFogObjMan(4);
    D_00337C58->Unknown728->func_001F1580();
    D_00337C58->Unknown728->func_001F9970(0x2C9, 0);
    D_00337C58->Unknown728->func_001F9F38();
    Unknown0C = new ("f3bigmod", 0x10) cMemoryBigFile;
    Unknown10 = new ("f3bigbrd", 0) cMemoryBigFile;
    Unknown14 = new ("f3bigtex", 0) cAsyncBigFile;
    Unknown18 = new ("f3biglod", 0) cAsyncBdrLoad;
    Unknown18->func_00201788(1);
    Unknown18->func_00201C10(Unknown0C, Unknown10, Unknown14);
    Unknown14->func_0023BE90("data/char/texps2.big", 0);
    Unknown10->func_0023BE90("data/char/brdps2.big", 0);
    Unknown0C->func_0023BE90("data/char/mdlps2.big", 0x10);
    D_00337C58->Unknown08 = 6;
    for (int i = 0; i < D_0032B390.func_00164288(); i++) {
        char* slot = D_0032B390.func_00164318(i);
        if (slot != 0 && *slot >= 0) {
            Unknown74[*slot]->Unknown44 = i;
            Unknown7C[i].Unknown1 = func_002658E8(D_0032B390.func_00164330(*slot));
        }
    }
    if (D_0032B390.func_00164288() == 0) {
        D_0032B390.func_001635B8(0, 0, D_00337C58->Unknown734->func_00265788(4));
        func_00263670(1);
    }
    for (int i = 0; i < 12; i++) {
        Unknown20[i] = new ("f3char", 0) cFE3DCharacter(D_00337C58->Unknown734->func_00265788(i));
        Unknown20[i]->func_00267B18(0);
    }
    D_00337C58->Unknown08 = 7;
    Unknown50 = new ("f3caman", 0) cFE3DCameraCombined;
    Scene.addToEnd(Unknown50);
    cFE3DGroup* characters = new ("f3grp", 0) cFE3DGroup;
    characters->Unknown74 = bxStringHash("char grp");
    characters->unknownSlot3(1);
    Scene.addToEnd(characters);
    cFE3DAnimRotate* rotation = new ("f3anrot", 0) cFE3DAnimRotate;
    rotation->Unknown74 = bxStringHash("char");
    rotation->func_0026C7E0(t3Vector(0.0f, 0.0f, 0.0f), t3Vector(0.0f, 0.0f, 0.0f));
    characters->func_002ABC68(rotation);
    for (int i = 0; i < 12; i++) {
        cFE3DGroup* group = new ("f3grp", 0) cFE3DGroup;
        group->Unknown74 = bxStringHash("char");
        group->unknownSlot3(1);
        characters->func_002ABC68(group);
        t4Vector position;
        {
            cFE3DGeometry geometry;
            geometry.func_00269A70(D_00347100[0]);
            geometry.func_00269AD0(&position);
        }
        // How far the character is from the axis the group turns around.
        position.Vector.X = EA::Math::fSqrt(EA::Math::fAbs(position.Vector.X) * EA::Math::fAbs(position.Vector.X)
                                            + EA::Math::fAbs(position.Vector.Y) * EA::Math::fAbs(position.Vector.Y));
        position.Vector.W = 1.0f;
        position.Vector.Y = 0.0f;
        Unknown60 = position;
        Unknown20[i]->Unknown0B8 = i;
        group->func_002ABC68(Unknown20[i]);
    }
    D_00337C58->Unknown08 = 8;
    for (char i = 0; i < 12; i++) {
        cFE3DGeometry* geometry = new ("f3MacMartyScrn", 0) cFE3DGeometry;
        geometry->Unknown74 = bxStringHash(D_003470C8[i]);
        geometry->func_00269A70(D_003470C8[i]);
        geometry->unknownSlot4(0);
        func_00269BE8(geometry, 2, 0.0f);
        Scene.addToEnd(geometry);
    }
    {
        cFE3DGeometry geometry;
        geometry.func_00269A70(D_003470C8[12]);
        func_00269BE8(&geometry, 4, 0.0f);
        geometry.Unknown14 = 0;
    }
    for (int i = 0; i < 12; i++) {
        cFE3DGeometry* geometry = new ("f3medal", 0) cFE3DGeometry;
        geometry->Unknown74 = bxStringHash(D_00347100[i]);
        geometry->func_00269A70(D_00347100[i]);
        geometry->unknownSlot4(0);
        func_00269BE8(geometry, 2, 0.0f);
        Scene.addToEnd(geometry);
    }
    for (int i = 0; i < 10; i++) {
        UnknownFC[i] = new ("f3venmv", 0) cFE3DMovieGeometry;
        UnknownFC[i]->func_00269A70(D_00347130[i]);
        Scene.addToEnd(UnknownFC[i]);
    }
    for (int i = 0; i < 10; i++) {
        cFE3DGeometry* geometry = new ("f3medal", 0) cFE3DGeometry;
        geometry->Unknown74 = bxStringHash(D_00347158[i]);
        geometry->func_00269A70(D_00347158[i]);
        geometry->unknownSlot4(0);
        func_00269BE8(geometry, 4, 0.0f);
        Scene.addToEnd(geometry);
    }
    if (UnknownA4 == 0) {
        D_003471F8 ^= 1;
        UnknownA4 = new ("fe3dsound", 0) cFE3DSound(static_cast<char>(D_003471F8));
        UnknownA4->func_002713B0();
    }
    D_00337C58->Unknown08 = 9;
    switch (D_0032B390.Unknown3260) {
    case 16:
        func_001FF648(D_00337C58->Unknown72C, tRGB(0.0f, 0.0f, 0.0f), 0.0f, 1.0f, 0.5f, 3);
        // falls through
    case 1:
    case 2:
    case 4:
    case 8:
        D_003471FC = new ("f3stttl", 0) cFE3DStateTitle;
        break;
    }
    D_003471FC->func_00276460();
    D_003BB978 = flags;
    D_00337C58->Unknown08 = 10;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot6__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot6()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    if (Unknown06 == 0) {
        Unknown124->func_0017DF00();
    }
    if (UnknownF8 == 0 && UnknownA8.Unknown00.last() != 0
        && static_cast<cFE3DState*>(UnknownA8.Unknown00.last())->func_00276430() != 0xC) {
        D_00337C58->Unknown72C->func_001FF000();
        if (Unknown06 != 0) {
            return 1;
        }
        graphics->func_001E9698();
        graphics->PushViewport();
        graphics->PushView();
        graphics->func_001E9338(0, 0);
        graphics->func_001E9418(0);
        int saved = graphics->func_001E9FF8();
        graphics->func_001E93E8(0, 0);
        graphics->func_001E9478(1, 2, 0.08f);
        if (D_00346488.Resolver.RefMan.Table != 0) {
            tLightMats mats;
            func_001CE278(&mats);
            graphics->SetLightMats(mats);
            graphics->func_001E9458(2);
            Scene.func_0026FEB8();
            func_002008F8(&D_00346488);
            graphics->func_001E9038();
            func_00200390(&D_00346488);
            gBucketMan.func_0017D9D8(3);
            gBucketMan.func_0017D9D8(4);
        }
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->func_001E9418(3);
        graphics->func_001E9478(2, 2, 0.08f);
        D_00337FE8.Unknown10 = 2.0f;
        graphics->func_001E93E8(1, 0);
        Scene.func_0026FF40();
        graphics->func_001E93E8(saved, 0);
        graphics->DrawFrame();
        graphics->func_001E9670();
        graphics->PopViewport();
        graphics->PopView();
    } else {
        if (UnknownF8 != 0) {
            static_cast<cFE3DStateVideo*>(UnknownF8)->unknownSlot27();
        }
        graphics->DrawFrame();
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot5__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::unknownSlot5()
{
    D_00337C58->Unknown72C->func_001FECE8();
    Unknown124->update();
    if (Unknown06 != 0) {
        if (Unknown06 == 1) {
            if (D_0032B390.Unknown3710 == 1) {
                cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) cFELoadFromQuit(1));
            } else if (D_0032B390.Roster.Unknown320 == 6) {
                cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) cTrickTutorialLoad);
            } else if (Unknown04 == 2) {
                cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) c2PTrackLoad);
            } else {
                cAppMan::getAppMan()->func_0017C6B8(new ("GameLoad", 0x10) c1PTrackLoad);
            }
            Unknown06 = 2;
        }
        D_00343050->func_0020EE58(0, 0.02f);
        D_00343050->func_0020EE58(0, 0.02f);
        return;
    }
    for (int i = 0; i < 2; i++) {
        func_0026CF60(Unknown74[i]);
    }
    Scene.func_0026FF88();
    gBucketMan.updateBucket(3);
    gBucketMan.updateBucket(4);
    if (UnknownF8 == 0) {
        int pressed = 0;
        for (int i = 0; i < 2; i++) {
            if (func_0026CEF8(Unknown74[i]) && Unknown74[i]->Unknown00) {
                pressed = 1;
            }
        }
        if (pressed) {
            UnknownF4 = 0;
        } else if (!static_cast<cFE3DState*>(UnknownA8.Unknown00.last())->func_00276430() && ++UnknownF4 > 3600) {
            // Nobody has played for a minute: show the introduction.
            UnknownF8 = new ("f3dstvid", 0x10) cFE3DStateVideo;
            static_cast<cFE3DStateVideo*>(UnknownF8)->func_002ABB58("data/video/ssxintro.mpc");
            UnknownF8->func_00276460();
            UnknownA8.func_00275B10(UnknownF8);
        }
    }
    UnknownA8.func_00275AC8();
    D_00343050->func_0020EE58(0, 0.02f);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265758__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265758()
{
    char result = D_00347200 + D_003471F8 * 2;
    D_00347200 ^= 1;
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265788__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::func_00265788(char index)
{
    return D_003470B8[index];
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_002657A8__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::func_002657A8()
{
    D_0032B390.Roster.Unknown32C = 0;
    switch (D_0032B390.getRoster()->Unknown320) {
    case 1:
        D_0032B390.Roster.Count = Unknown04;
        break;
    case 6:
        D_0032B390.Roster.Count = 1;
        D_0032B390.Roster.Unknown31C = kVenueTrickTutorial;
        break;
    case 7:
        D_0032B390.Roster.Unknown32C = D_0032B390.func_00163468(2, D_0032B390.getRoster()->Unknown31C)->Entries[0].Unknown10;
        D_0032B390.Roster.Count = Unknown04;
        break;
    default:
        D_0032B390.Roster.Count = D_0032B390.Options.Unknown16B0;
        break;
    }
    D_0032B390.func_00163980();
    Unknown06 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265870__5cFE3D);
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

INCLUDE_ASM("fe/fe3dscene", func_002658E8__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::func_002658E8(char value)
{
    for (char i = 0; i < 12; i++) {
        if (func_00265788(i) == value) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265970__5cFE3DP10cFE3DState);
#ifdef SKIP_ASM
cFE3DState* cFE3D::func_00265970(cFE3DState* caller)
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

INCLUDE_ASM("fe/fe3dscene", func_00265A58__5cFE3DP10cFE3DState);
#ifdef SKIP_ASM
cFE3DState* cFE3D::func_00265A58(cFE3DState* caller)
{
    if (func_00265C28()) {
        return new ("f3stnumply", 0) cFE3DStateNumPlayers;
    }
    func_00263670(1);
    return func_00265970(caller);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265AF8__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::func_00265AF8()
{
    return (D_0032E5F0 & 3) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", _GLOBAL_$I$_$_10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", func_00265BB8__14tFE3DUnknown74);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_00265BB8()
{
    Unknown44 = -1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", _$_14tFE3DUnknown74);
#ifdef SKIP_ASM
tFE3DUnknown74::~tFE3DUnknown74() {}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265BE8__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::func_00265BE8()
{
    UnknownF4 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265BF0__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::func_00265BF0()
{
    return UnknownF0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265BF8__5cFE3Di);
#ifdef SKIP_ASM
void cFE3D::func_00265BF8(int value)
{
    UnknownF0 = value;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C00__5cFE3Di);
#ifdef SKIP_ASM
char cFE3D::func_00265C00(int index)
{
    return (index + Unknown7C)->Unknown0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C10__5cFE3Dic);

void func_00265C20()
{
}

INCLUDE_ASM("fe/fe3dscene", func_00265C28__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265C50__5cFE3D);
#ifdef SKIP_ASM
t4Vector* cFE3D::func_00265C50()
{
    return &Unknown60;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C58__5cFE3DRC8t4Vector);
#ifdef SKIP_ASM
void cFE3D::func_00265C58(const t4Vector& value)
{
    Unknown60 = value;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot3__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot3()
{
    return Unknown08;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C70__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265C70()
{
    return Unknown06;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C78__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::func_00265C78()
{
    Unknown06 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C88__5cFE3Dc);
#ifdef SKIP_ASM
void cFE3D::func_00265C88(char value)
{
    Unknown05 = value;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C90__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265C90()
{
    return Unknown05;
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265C98__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::func_00265C98()
{
    return Unknown04;
}
#endif

INCLUDE_ASM("fe/fe3dscene", __5cFE3D);
#ifdef SKIP_ASM
cFE3D::cFE3D()
{
}
#endif

INCLUDE_RODATA("fe/fe3dscene", _vt$5cFE3D);

INCLUDE_RODATA("fe/fe3dscene", _vt$10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf5cFE3D);

INCLUDE_ASM("fe/fe3dscene", _$_14tFE3DUnknown70);
#ifdef SKIP_ASM
tFE3DUnknown70::~tFE3DUnknown70() {}
#endif

INCLUDE_ASM("fe/fe3dscene", _$_10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", func_00265E28);

// The unit's .data, at the end of the file (doc/data_sections.md).
extern char D_003A8770[];
extern char D_003A8780[];
extern char D_003A8790[];
extern char D_003A87A0[];
extern char D_003A87B0[];
extern char D_003A87C0[];
extern char D_003A87D0[];
extern char D_003A87E0[];
extern char D_003A87F0[];
extern char D_003A8800[];
extern char D_003A8810[];
extern char D_003A8820[];
extern char D_003A8830[];
extern char D_003A8840[];
extern char D_003A8858[];
extern char D_003A8870[];
extern char D_003A8888[];
extern char D_003A88A0[];
extern char D_003A88B8[];
extern char D_003A88D0[];
extern char D_003A88E8[];
extern char D_003A8900[];
extern char D_003A8918[];
extern char D_003A8930[];
extern char D_003A8948[];
extern char D_003A8960[];
extern char D_003A8978[];
extern char D_003A8990[];
extern char D_003A89A8[];
extern char D_003A89C0[];
extern char D_003A89D8[];
extern char D_003A89F0[];
extern char D_003A8A08[];
extern char D_003A8A20[];
extern char D_003A8A38[];
extern char D_003A8A50[];
extern char D_003A8A60[];
extern char D_003A8A70[];
extern char D_003A8A80[];
extern char D_003A8A90[];
extern char D_003A8AA0[];
extern char D_003A8AB0[];
extern char D_003A8AC0[];
extern char D_003A8AD0[];
extern char D_003A8AE0[];
extern const char D_003A8B00[];
extern const char D_003A8B08[];
extern const char D_003A8B10[];
extern const char D_003A8B18[];
extern const char D_003A8B20[];
extern const char D_003A8B28[];
extern const char D_003A8B30[];
extern const char D_003A8B38[];
extern const char D_003A8B40[];
extern const char D_003A8B48[];
extern const char D_003A8B50[];
extern const char D_003A8B58[];
extern const char D_003A8B60[];
extern const char D_003A8B70[];
extern const char D_003A8B80[];
extern const char D_003A8B88[];
extern const char D_003A8B90[];
extern const char D_003A8B98[];
extern const char D_003A8BA0[];
extern const char D_003A8BA8[];
extern const char D_003A8BB0[];
extern const char D_003A8BC8[];
extern const char D_003A8BE0[];
extern const char D_003A8BF8[];
extern const char D_003A8C10[];
extern const char D_003A8C28[];
extern const char D_003A8C40[];
extern const char D_003A8C58[];
extern const char D_003A8C70[];
extern const char D_003A8C88[];

char D_003470B8[12] = { 3, 1, 8, 10, 0, 7, 11, 9, 2, 6, 5, 4 };
char* D_003470C8[14] = {
    D_003A8770, D_003A8780, D_003A8790, D_003A87A0, D_003A87B0, D_003A87C0, D_003A87D0, D_003A87E0, D_003A87F0,
    D_003A8800, D_003A8810, D_003A8820, D_003A8830, 0,
};
char* D_00347100[12] = {
    D_003A8840, D_003A8858, D_003A8870, D_003A8888, D_003A88A0, D_003A88B8, D_003A88D0, D_003A88E8, D_003A8900,
    D_003A8918, D_003A8930, D_003A8948,
};
char* D_00347130[10] = {
    D_003A8960, D_003A8978, D_003A8990, D_003A89A8, D_003A89C0, D_003A89D8, D_003A89F0, D_003A8A08, D_003A8A20,
    D_003A8A38,
};
char* D_00347158[10] = {
    D_003A8A50, D_003A8A60, D_003A8A70, D_003A8A80, D_003A8A90, D_003A8AA0, D_003A8AB0, D_003A8AC0, D_003A8AD0,
    D_003A8AE0,
};
tFE3DEventName D_00347180[10] = {
    { D_003A8B00, D_003A8B08 },
    { D_003A8B10, D_003A8B18 },
    { D_003A8B20, D_003A8B28 },
    { D_003A8B30, D_003A8B38 },
    { D_003A8B40, D_003A8B48 },
    { D_003A8B50, D_003A8B58 },
    { D_003A8B60, D_003A8B70 },
    { D_003A8B80, D_003A8B88 },
    { D_003A8B90, D_003A8B98 },
    { D_003A8BA0, D_003A8BA8 },
};
const char* D_003471D0[10] = {
    D_003A8BB0, D_003A8BC8, D_003A8BE0, D_003A8BF8, D_003A8C10, D_003A8C28, D_003A8C40, D_003A8C58, D_003A8C70,
    D_003A8C88,
};
unsigned char D_003471F8 = 0;
cFE3DState* D_003471FC = 0;
unsigned char D_00347200 = 0;

INCLUDE_ASM("fe/fe3dscene", func_00265E50);

INCLUDE_ASM("fe/fe3dscene", func_00265E90);
