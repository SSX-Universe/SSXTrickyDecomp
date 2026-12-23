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
#include "fe/fe3dstatevideo.h"
#include "ai/asyncbigfile.h"
#include "_Unknown/tu_00201B50.h"
#include "bx/blockman.h"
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

extern cFE3DStateVideo* D_003471FC;

void func_0026CF60(tFE3DUnknown74* record);
void func_001FF6A0(cAIUnknown72C* fade);
void func_0025F498(cObjUnknown346488* object, int flag);
#endif

extern int D_0032E5F0;

void func_00261B38(void* module, int a, int b, int c);
void func_00269BE8(cFE3DThing* thing, int index, float value);
struct tFE3DEventName {
    /* 0x0 */ const char* Name;
    /* 0x4 */ int Unknown4;
};
extern tFE3DEventName D_00347180[];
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
    D_00337C58->Unknown734->UnknownA4->unknownSlot13(1);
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
    D_00337C58->Unknown734->UnknownA4->unknownSlot14(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262B78__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262B78()
{
    D_00337C58->Unknown734->Unknown50->func_0026BE38(0xB);
    D_00337C58->Unknown734->UnknownA4->unknownSlot15(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262BD0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262BD0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot12(0);
    func_00262960(3);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262C20__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C20()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot13(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262C60__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C60()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot14(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262CA0__Fv);
#ifdef SKIP_ASM
void func_00262CA0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot20();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262CD8__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262CD8()
{
    func_0013BAD8("onTitleStop");
    D_00337C58->Unknown734->UnknownA4->unknownSlot19();
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(3);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262D48__Fv);
#ifdef SKIP_ASM
void func_00262D48()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot18();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262D80__14tFE3DUnknown70i);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
void tFE3DUnknown70::func_00262D80(int flag)
{
    int i = 0;
    do {
        cFE3DThing* thing = static_cast<cFE3DThing*>(
            func_0026FE50(&D_00337C58->Unknown734->Scene, bxStringHash(D_00347158[i])));
        if (thing) {
            if (D_00337C58->Unknown734->UnknownF0 == 2 && flag) {
                switch (D_0032B390.func_00163E28(D_0032B390.Roster.Unknown320, D_003A8AF0[i])) {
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

INCLUDE_ASM("fe/fe3dscene", func_00262F48__Fv);
#ifdef SKIP_ASM
void func_00262F48()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot21();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262F80__Fv);
#ifdef SKIP_ASM
void func_00262F80()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262FC0__Fv);
#ifdef SKIP_ASM
void func_00262FC0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(2);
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
        D_00337C58->Unknown734->UnknownA4->unknownSlot4(D_003A8AF0[value]);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263150__14tFE3DUnknown70c);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263150(char value)
{
    Unknown01 = value;
    func_0013BAD8(D_00347180[value].Name);
    D_00337C58->Unknown734->UnknownA4->unknownSlot3(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_002631B0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_002631B0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0x2C);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_002631F0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_002631F0()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0x2D);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00263230__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00263230()
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(0x2E);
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
    func_001FF6A0(D_00337C58->Unknown72C);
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
    UnknownA4->unknownSlot35();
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
    if (!UnknownA4->unknownSlot36()) {
        return 0;
    }
    Unknown08 = 0;
    return 1;
}
#endif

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
        intro->Unknown15C = D_003471FC;
        intro->func_00276460();
        UnknownF8 = new ("f3dstvid", 0x10) cFE3DStateVideo;
        UnknownF8->func_002ABB58("data/video/eabig.mpc");
        UnknownF8->func_002ABA70(0);
        UnknownF8->Unknown15C = intro;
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
        if (D_00346488.Table != 0) {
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
            UnknownF8->unknownSlot27();
        }
        graphics->DrawFrame();
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot5__5cFE3D);
#ifdef SKIP_ASM
// Descriptive name. cFE3D::unknownSlot5 reads the application before it makes the module it passes.
inline cApplication* getApp() { return D_00337C58; }
void cFE3D::unknownSlot5()
{
    D_00337C58->Unknown72C->func_001FECE8();
    Unknown124->update();
    if (Unknown06 != 0) {
        if (Unknown06 == 1) {
            if (D_0032B390.Unknown3710 == 1) {
                getApp()->func_0017C6B8(reinterpret_cast<cAppModule*>(new ("GameLoad", 0x10) cFELoadFromQuit(1)));
            } else if (D_0032B390.Roster.Unknown320 == 6) {
                getApp()->func_0017C6B8(reinterpret_cast<cAppModule*>(new ("GameLoad", 0x10) cTrickTutorialLoad));
            } else if (Unknown04 == 2) {
                getApp()->func_0017C6B8(reinterpret_cast<cAppModule*>(new ("GameLoad", 0x10) c2PTrackLoad));
            } else {
                getApp()->func_0017C6B8(reinterpret_cast<cAppModule*>(new ("GameLoad", 0x10) c1PTrackLoad));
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
            UnknownF8->func_002ABB58("data/video/ssxintro.mpc");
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
// 96.0%, see doc/problematic_functions.md
void cFE3D::func_002657A8()
{
    D_0032B390.getRoster()->Unknown32C = 0;
    switch (D_0032B390.getRoster()->Unknown320) {
    case 1:
        D_0032B390.Roster.Count = Unknown04;
        break;
    case 6:
        D_0032B390.Roster.Count = 1;
        D_0032B390.Roster.Unknown31C = 10;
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

INCLUDE_ASM("fe/fe3dscene", __tf5cFE3D);

INCLUDE_ASM("fe/fe3dscene", _$_14tFE3DUnknown70);
#ifdef SKIP_ASM
tFE3DUnknown70::~tFE3DUnknown70() {}
#endif

INCLUDE_ASM("fe/fe3dscene", _$_10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", func_00265E28);
