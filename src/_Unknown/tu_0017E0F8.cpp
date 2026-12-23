#include "common.h"
#ifdef SKIP_ASM
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "ai/animbank.h"
#include "bx/blockman.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "camera/camcontrol.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "render/ps2graphicsman.h"
#include "render/unknown337fe8.h"
#include "realmem.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "video/videostreamman.h"
#include "util/menu.h"
#include "util/debugmenu.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

extern int D_00337C70[11];
extern int D_00337CA0[3];
extern int D_00337CB0[1];
extern cMenuSys D_00337E08;
extern int D_0032CA40; // D_0032B390.Options.Unknown16A8
extern int D_0032CA18; // D_0032B390.Options.Unknown1680
extern float D_00337FF8; // D_00337FE8.Unknown10
extern int D_0032DE8C; // D_0032B390.Roster.Unknown320
extern int D_0032E5EC; // D_0032B390.Slots
extern int D_0032CA38; // D_0032B390.Options.Unknown16A0
extern int D_0032CA3C;
class cObjUnknown346488;
void func_00180350(cAIUnknown730* game);
void func_001782A8(void* control, void* camera);
void func_001545B8();
void func_00145AE8();
void func_001C72E8(cAIUnknown730* game);
void func_0025F498(cObjUnknown346488* obj, int arg);

class cVideoLoadModule : public cLoadModule {
public:
    virtual ~cVideoLoadModule();
    virtual void unknownSlot1();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182060();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
};

// The particle manager (RTTI name, in _Unknown/tu_001D8BC8). Size 0xB60; only what the game uses is declared.
class cParticleMan : public cBxObjNode {
public:
    cParticleMan(int bucket);
    virtual ~cParticleMan();

    /* 0x00C */ char Unknown00C[0xB54];
};
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", __13cAIUnknown730);
#ifdef SKIP_ASM
cAIUnknown730::cAIUnknown730()
{
    Unknown0C = 0;
    D_0032B390.Unknown3708 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame__Init);

INCLUDE_ASM("_Unknown/tu_0017E0F8", _$_13cAIUnknown730);
#ifdef SKIP_ASM
// 97.8%, see doc/problematic_functions.md
cAIUnknown730::~cAIUnknown730()
{
    D_00337C58->Unknown08 = 0;
    while (!D_00337C58->Unknown724->IsRenderIdle()) {
    }
    gWorldTriggerManager->Reset();
    D_00343050->func_00211960();
    D_00343050->func_00211B18();
    delete Unknown40;
    Unknown3C = 0;
    delete Unknown38;
    D_00337E08.Font = 0;
    reinterpret_cast<cUnknown19C788*>(D_00337C58->Unknown5C)->func_0019C8D0();
    reinterpret_cast<cUnknown19C788*>(D_00337C58->Unknown60)->func_0019C8D0();
    D_00337C58->Unknown724->func_001E10B0();
    D_00337C58->Unknown08 = 1;
    D_00337C58->Unknown724->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    func_00115DE8(Unknown14);
    delete Unknown14;
    delete PreAI;
    Unknown1C->func_00110FA0();
    delete Unknown1C;
    func_001802B8();
    delete VideoStreamMan;
    Unknown24->func_002575B0();
    delete Unknown24;
    Unknown2C = 0;
    Unknown28->func_00259028();
    delete Unknown28;
    Unknown28 = 0;
    delete PostAI;
    func_001545B8();
    delete LessonMan;
    delete ParticleMan;
    ParticleMan = 0;
    gBucketMan.purge();
    while (!D_00337C58->Unknown724->IsRenderIdle()) {
    }
    static_cast<cBlockMan*>(&D_00345E48)->func_0023D368();
    delete Unknown30;
    D_00337C58->func_0017B938();
    func_0025F498(reinterpret_cast<cObjUnknown346488*>(&D_00346488), 0);
    func_00145AE8();
    delete DebugMenu;
    D_00337C58->Unknown724->MinFlipWait = 1;
    D_003211A8.func_00159070();
    D_003211A8.func_00158CC8();
    D_00337C58->Unknown08 = 2;
    D_00337C58->Unknown730 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F078__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F078()
{
    bool paused = false;
    if (Unknown48 || D_00337E08.isActive() || (Unknown40 && Unknown40->isPauseAI()) || Unknown38->func_001A77F8()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F0F8__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F0F8()
{
    bool paused = false;
    if (Unknown48 || D_00337E08.isActive() || Unknown38->func_001A77F8()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F158__FP13cAIUnknown730);
#ifdef SKIP_ASM
int func_0017F158(cAIUnknown730* game)
{
    return D_0032B390.getOptions()->Unknown16A8;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F168__13cAIUnknown730i);
#ifdef SKIP_ASM
void cAIUnknown730::func_0017F168(int value)
{
    if (value != D_0032B390.getOptions()->Unknown16A8) {
        D_0032B390.getOptions()->Unknown16A8 = value;
        D_0032B390.Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F190__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F190()
{
    return D_0032B390.getOptions()->Unknown1680 != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F1A0__13cAIUnknown730i);
#ifdef SKIP_ASM
void cAIUnknown730::func_0017F1A0(int value)
{
    Unknown29C = value ^ 1;
    func_00180350(this);
    if (value != D_0032B390.getOptions()->Unknown1680) {
        D_0032B390.getOptions()->Unknown1680 = value;
        D_0032B390.Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F1F0__13cAIUnknown730i);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F1F0(int id)
{
    cAIUnknown730* game = D_00337C58->Unknown730;
    if (game->Unknown40 && game->Unknown40->isPlayback()) {
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
            if (D_00337C58->Unknown730->Unknown40->func_00193CE0(D_00337C58->Unknown730->func_001814A8(i)) &&
                D_00337C58->Unknown730->func_001814A8(i)->Unknown460 == id) {
                return true;
            }
        }
        return false;
    }
    int best = 0;
    int bestValue = 30000;
    for (int i = 0; i < Unknown298; i++) {
        cBoarder* rider = func_00181D40(i)->Unknown14;
        if (rider->Unknown110 < bestValue) {
            best = rider->Unknown460;
            bestValue = rider->Unknown110;
        }
    }
    return id == best;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F328__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_0017F328()
{
    for (int i = 0; i < Unknown298; i++) {
        func_00181D40(i)->Unknown10->func_00177DB0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F390__13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180030__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00180030()
{
    if (Unknown1C->Unknown7C >= 0) {
        if (Unknown1C->Unknown7C < 2) {
            Unknown298 = 1;
        } else if (Unknown1C->Unknown7C < 4) {
            Unknown298 = 2;
        }
    }
    Unknown294 = Unknown298;
    CamControl = new ("CamController", 0x80000000) cCamControl(9);
    int last = -1;
    for (int i = 0; i < Unknown298; i++) {
        Views[i].Unknown10 = new ("Camera", 0x80000000) cBxCamera;
        if (i == 0) {
            Views[0].Unknown10->func_00173EB0(D_0032CA38);
        } else if (i == 1) {
            Views[1].Unknown10->func_00173EB0(D_0032CA3C);
        }
        func_001782A8(CamControl, Views[i].Unknown10);
        if (i < Unknown1C->Unknown7C) {
            int lowest = 4;
            cBoarder* rider;
            for (int j = 0; j < Unknown1C->Unknown7C; j++) {
                int place = D_0032B390.func_00166550(Unknown1C->Unknown8C[j]->Unknown0->Unknown464->Unknown65);
                if (place < lowest && last < place) {
                    rider = Unknown1C->Unknown8C[j] ? Unknown1C->Unknown8C[j]->Unknown0 : 0;
                    lowest = place;
                }
            }
            last = lowest;
            Views[i].Unknown14 = rider;
        } else if (i < Unknown1C->Unknown88) {
            Views[i].Unknown14 = Unknown1C->Boarders[Unknown1C->Unknown88 - i - 1];
        } else {
            Views[i].Unknown14 = Unknown1C->Boarders[0];
        }
        Views[i].Unknown14->Unknown38 = i;
        Views[i].Unknown10->func_00173C50(Views[i].Unknown14);
    }
    func_00180350(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001802B8__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_001802B8()
{
    for (int i = 0; i < Unknown298; i++) {
        delete func_00181D40(i)->Unknown10;
    }
    delete CamControl;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180350__FP13cAIUnknown730);
#ifdef SKIP_ASM
// Divides the screen between the views.
void func_00180350(cAIUnknown730* game)
{
    int width = D_00337C58->Unknown724->GetScreenWidth();
    int height = D_00337C58->Unknown724->GetScreenHeight();
    switch (game->Unknown298) {
        case 1:
            game->func_00181D40(0)->Window = tRect(0, 0, width, height);
            break;
        case 2:
            if (game->Unknown29C) {
                game->func_00181D40(0)->Window = tRect(0, 0, width / 2 - 2, height);
                game->func_00181D40(1)->Window = tRect(width / 2 + 2, 0, width / 2 - 2, height);
            } else {
                game->func_00181D40(0)->Window = tRect(0, 0, width, height / 2 - 2);
                game->func_00181D40(1)->Window = tRect(0, height / 2 + 2, width, height / 2 - 2);
            }
            break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180518__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00180518()
{
    if (Unknown68 > 0) {
        tGameView view = Views[0];
        Views[0] = Views[Unknown68];
        Views[Unknown68] = view;
    }
    for (int i = 0; i < Unknown298; i++) {
        cBoarder* rider = Unknown1C->Boarders[0];
        if (i < Unknown1C->Unknown7C) {
            rider = Unknown1C->Unknown8C[i] ? Unknown1C->Unknown8C[i]->Unknown0 : 0;
        } else if (i < Unknown1C->Unknown88) {
            rider = Unknown1C->Boarders[Unknown1C->Unknown88 - i - 1];
        }
        Views[i].Unknown14->Unknown38 = i;
        Views[i].Unknown10->func_00173C50(rider);
    }
    Unknown68 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180760__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00180760()
{
    int leader = -1;
    if (D_0032DE8C == 5 || D_0032DE8C == 3) {
        float best = 0.0f;
        for (int i = 0; i < Unknown298; i++) {
            float score = func_00181D40(i)->Unknown14->Unknown5820.Unknown74.Unknown7C;
            if (best < score || leader == -1) {
                best = score;
                leader = i;
            }
        }
    } else {
        float best = 0.0f;
        for (int i = 0; i < Unknown298; i++) {
            float value = func_00181D40(i)->Unknown14->Unknown418;
            if (value < best || leader == -1) {
                best = value;
                leader = i;
            }
        }
    }
    return leader;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180848__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00180848()
{
    Unknown68 = 0;
    if (Unknown298 >= 2) {
        int leader = func_00180760();
        if (leader > 0) {
            Unknown68 = leader;
            tGameView view = Views[0];
            Views[0] = Views[leader];
            Views[Unknown68] = view;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180A10__13cAIUnknown730);
#ifdef SKIP_ASM
// 92.2%, see doc/problematic_functions.md
void cAIUnknown730::func_00180A10()
{
    func_00180518();
    for (int i = 0; i < Unknown294; i++) {
        func_00181D40(i)->Unknown10->func_00173A98();
    }
    func_00181D40(0)->Unknown10->func_00175EB8(1);
    func_00174C48();
    if (Unknown40) {
        Unknown40->func_0018EBD0();
    }
    Unknown1C->func_001114D0();
    func_00116648(Unknown14);
    gWorldTriggerManager->Reset();
    D_00343050->func_00211B58();
    D_00337C58->Pads->func_0017A658();
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    if (roster->Unknown320 == 7) {
        table->Roster.Unknown32C = table->func_00163468(2, roster->Unknown31C)->Entries[0].Unknown10;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180B58__FP13cAIUnknown730);
#ifdef SKIP_ASM
// 91.3%, see doc/problematic_functions.md
void func_00180B58(cAIUnknown730* game)
{
    game->func_00180518();
    for (int i = 0; i < game->Unknown294; i++) {
        game->func_00181D40(i)->Unknown10->func_00173A98();
    }
    game->func_00181D40(0)->Unknown10->func_00175EB8(1);
    func_00174C48();
    if (game->Unknown40) {
        game->Unknown40->func_0018EBD0();
    }
    if (game->LessonMan) {
        game->LessonMan->func_0014B5A8();
    }
    game->Unknown1C->func_00111560();
    func_00116648(game->Unknown14);
    gWorldTriggerManager->Reset();
    D_00343050->func_00211B58();
    D_00337C58->Pads->func_0017A658();
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180C70__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00180C70()
{
    DebugMenu->func_00187AD0();
    Unknown1C->func_00111108(1, 0);
    func_00115DC0(Unknown14);
    if (Unknown40) {
        D_0032B390.func_001668A0();
        if (Unknown40->Loaded) {
            D_003211A8.func_00158EA0(1, 1, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00182068__13cAIUnknown730);
#ifdef SKIP_ASM
// 94.2%, see doc/problematic_functions.md
void cAIUnknown730::func_00182068()
{
    D_00337C58->Unknown724->SetScreenClearColour(Unknown5C);
    D_00337C58->Unknown724->func_001E1090();
    gWorldTriggerManager->Reset();
    D_00343050->func_002116D8();
    if (Unknown40 && Unknown40->Loaded) {
        Unknown38->func_001A7878(D_0032E5EC);
        Unknown38->func_001A7848(9, -1);
        Unknown38->func_001A7BE0()->func_001EF990(1);
    }
    func_00180350(this);
    Unknown0C = 1;
    Unknown6C = D_00337C58->Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot2__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::unknownSlot2()
{
    Unknown0C = 0;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot5__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::unknownSlot5()
{
    if (Unknown54) {
        if (Unknown58) {
            return;
        }
        tAIUnknownTable* table = &D_0032B390;
        if (reinterpret_cast<tAIUnknownSlotInfo*>(table)->func_00163F08()) {
            table->Unknown0004 = 0;
            cAppMan::getAppMan()->func_0017C6B8(new ("VideoLoad", 0x10) cVideoLoadModule);
        } else if (table->Unknown3710 == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) cFELoadFromQuit(1));
        } else if (table->Unknown3704 == 1 || table->Roster.Unknown320 == 6) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (table->Unknown370C == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) cRiderRankingLoad);
        } else if (table->Unknown3708 == 1) {
            if (table->func_00164288() == 1) {
                cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) c1PTrackLoad);
            } else {
                cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) c2PTrackLoad);
            }
        } else if (table->Roster.Unknown320 == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (table->func_00164288() == 1) {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) c1PFELoad);
        } else {
            cAppMan::getAppMan()->func_0017C6B8(new ("FELoad", 0x10) c2PFELoad);
        }
        Unknown58 = 1;
    } else {
        D_00337C58->Unknown72C->func_001FECE8();
        if (Unknown4C) {
            func_00181878();
        } else {
            func_00181638();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot6__13cAIUnknown730);
#ifdef SKIP_ASM
// 95.0%, see doc/problematic_functions.md
int cAIUnknown730::unknownSlot6()
{
    if (!D_00337C58->Unknown724->IsRenderReady()) {
        return 0;
    }
    if (!Unknown54) {
        D_00337C58->Unknown72C->func_001FF000();
        func_001C72E8(this);
        D_00343050->func_0020EE58(1, Unknown50 / 60.0f);
        gWorldTriggerManager->Update();
        Unknown50 = 0;
    } else {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->func_001E9478(2, 0, 0.08f);
        graphics->func_001E9458(6);
        D_00337FE8.Unknown10 = 0.01f;
        graphics->func_001E9418(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_00181A48(tRGB(0.0f, 0.0f, 0.0f));
        D_00337FE8.func_0019B108(0.0f, 0.0f, 1.0f, 1.0f);
        graphics->DrawFrame();
        D_00343050->func_0020EE58(1, Unknown50 / 60.0f);
        Unknown50 = 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181470__Fi);
#ifdef SKIP_ASM
cBxCamera* func_00181470(int id)
{
    cAIUnknown730* game = D_00337C58->Unknown730;
    if (id < game->Unknown294) {
        return game->func_00181D40(id)->Unknown10;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001814A8__13cAIUnknown730i);
#ifdef SKIP_ASM
cBoarder* cAIUnknown730::func_001814A8(int index)
{
    return Unknown1C->Boarders[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001814C0__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_001814C0()
{
    if (func_0017F078()) {
        for (int i = 0; i < 3; i++) {
            gBucketMan.updateBucket(D_00337CA0[i]);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            gBucketMan.updateBucket(D_00337C70[i]);
        }
        for (int i = 0; i < 1; i++) {
            gBucketMan.mergeBucket(D_00337CB0[i]);
        }
        gBucketMan.updateBucket(12);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001815A0__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_001815A0()
{
    if (Unknown38->func_001A77A8()) {
        return false;
    }
    tAIState state = Unknown1C->CurrentAIState;
    if (state == AIS_PreRace) {
        return false;
    }
    if (state == AIS_LoadLesson) {
        return false;
    }
    if (state == AIS_EndRace) {
        if (Unknown40 && Unknown40->isPlayback()) {
            return true;
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181638__13cAIUnknown730);
#ifdef SKIP_ASM
// 85.9%, see doc/problematic_functions.md
void cAIUnknown730::func_00181638()
{
    if (Unknown40) {
        Unknown40->func_00191298();
    }
    func_001814C0();
    if (D_00337E08.isActive()) {
        D_00337E08.input();
    } else if (func_001815A0()) {
        bool found = false;
        int pad = 0;
        if (!Unknown40 || !Unknown40->Loaded) {
            for (int i = 0; i < Unknown1C->Unknown7C; i++) {
                cAIUnknownPlayer* player = Unknown1C->Unknown8C[i];
                if (!player->Unknown870->Unknown0->Unknown04) {
                    pad = player->Unknown0->Unknown464->Unknown65;
                    found = true;
                    break;
                }
            }
        }
        if (found || (D_00337C58->Pads->func_0017A840(&pad) == 0xD && Unknown1C->func_00110F28(pad))) {
            if (D_00337C58->Unknown730->Unknown38->func_001A7BE0()->Flags) {
                if (!found || (D_00337C58->Pads->func_0017A840(&pad) == 0xD && Unknown1C->func_00110F28(pad))) {
                    D_00337C58->Unknown730->Unknown38->func_001A7BE0()->func_001EFDB0(pad);
                }
            } else {
                D_00337E08.setActivePad(pad);
                Unknown38->func_001A7878(pad);
                if (D_00337E08.MenuDepth) {
                    D_00337E08.activate(1);
                } else {
                    Unknown38->func_001A7848(6, -1);
                }
            }
        }
    }
    gBucketMan.updateBucket(9);
    func_0017F390();
    Unknown50++;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181878__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181878()
{
    gBucketMan.updateBucket(9);
    func_0017F390();
    Unknown50++;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001818C0__Fv);
#ifdef SKIP_ASM
void func_001818C0()
{
    D_00337C58->Unknown724->IdentityView();
    D_00337FF8 = 0.002f;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", _GLOBAL_$I$__13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot6__16cVideoLoadModule);
#ifdef SKIP_ASM
void cVideoLoadModule::unknownSlot6()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot5__16cVideoLoadModule);
#ifdef SKIP_ASM
void cVideoLoadModule::unknownSlot5()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00182060__16cVideoLoadModule);
#ifdef SKIP_ASM
void cVideoLoadModule::func_00182060()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot3__16cVideoLoadModule);
#ifdef SKIP_ASM
int cVideoLoadModule::unknownSlot3()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot2__16cVideoLoadModule);
#ifdef SKIP_ASM
int cVideoLoadModule::unknownSlot2()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot1__16cVideoLoadModule);
#ifdef SKIP_ASM
void cVideoLoadModule::unknownSlot1()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", _$_16cVideoLoadModule);
#ifdef SKIP_ASM
cVideoLoadModule::~cVideoLoadModule()
{
}
#endif
