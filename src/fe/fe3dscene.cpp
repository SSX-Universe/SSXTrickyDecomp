// Descriptive file name (the real one isn't known).
#include "common.h"
#include "bx/core/hashname.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "object/objunknown346488.h"
#include "object/scriptnode.h"
#include "video/videoplayer.h"
#include "fe/fe3dscene.h"
#include "sound/soundsys.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dtextentry.h"
#endif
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
#include "animation/bdrload.h"
#include "bx/blockman.h"
#include "math/eamath.h"
#include "render/fogman.h"
#include "bx/asyncbigfile.h"
#include "render/pictureman.h"
#include "bx/bxobjnode.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "object/objnodes.h"
#include "synctask.h"
#include "render/graphicsman.h"
#include "sound/bxaudio.h"
#include "video/videostreamman.h"
#include "render/2drender.h"
#include "object/lensfx.h"
#include "util/loadstep.h"


void clearLightMats(tLightMats* mats);

void readPad(tFE3DUnknown74* record);
void func_0026CF28(tFE3DUnknown74* record, int value);
void loadCourse(cCourseData* object, int course);
void freeCourse(cCourseData* object, int flag);
#endif


void showCharactersAround(void* module, int a, int b, int c);
void signalInstance(cFE3DThing* thing, int index, float value);
cListNode* findByHashName(cList* list, unsigned int hash);
int isPadConnected(tFE3DUnknown74* record);
void restartScript(const char* name);

INCLUDE_RODATA("fe/fe3dscene", D_003A86B0);

// The unit's initialised data (doc/data_sections.md). It is above the functions, as in retail: the tables' strings
// come before the functions' constants.

// Nothing refers to these.
const char* D_00347080[14] = {
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", 0,
};

// Descriptive name: the character at each place of the selection screen.
char kCharacterOrder[RIDER_COUNT] = {
    RIDER_MAC, RIDER_KAORI, RIDER_PSYMON, RIDER_BRODI, RIDER_EDDIE, RIDER_ELISE,
    RIDER_MARISOL, RIDER_SEEIAH, RIDER_LUTHER, RIDER_JP, RIDER_ZOE, RIDER_MOBY,
};
// Descriptive name: The instance of each character on the front end's stage.
char* kCharacterModelNames[14] = {
    "mdl_csMac_0", "mdl_csKaori_0", "mdl_csPsymon_0", "mdl_csBrodi_0", "mdl_csEddie_0", "mdl_csElise_0",
    "mdl_csMarisol_0", "mdl_csSeeiah_0", "mdl_csLuther_0", "mdl_csJp_0", "mdl_csZoe_0", "mdl_csMoby_0", "mdl_csMarty_0",
    0,
};
// Descriptive name: The instance of each character's platform on the front end's stage.
char* kPlatformModelNames[12] = {
    "mdl_Cplatform_01", "mdl_Cplatform_02", "mdl_Cplatform_03", "mdl_Cplatform_04", "mdl_Cplatform_05",
    "mdl_Cplatform_06", "mdl_Cplatform_07", "mdl_Cplatform_08", "mdl_Cplatform_09", "mdl_Cplatform_010",
    "mdl_Cplatform_011", "mdl_Cplatform_012",
};
// Descriptive name: The instance of each venue's video screen on the front end's stage.
char* kVideoScreenModelNames[10] = {
    "mdl_videoscreen_00", "mdl_videoscreen_09", "mdl_videoscreen_08", "mdl_videoscreen_07", "mdl_videoscreen_06",
    "mdl_videoscreen_05", "mdl_videoscreen_04", "mdl_videoscreen_03", "mdl_videoscreen_02", "mdl_videoscreen_01",
};
// Descriptive name: The instance of each venue's medal on the front end's stage.
char* kMedalModelNames[10] = {
    "mdl_medal_00", "mdl_medal_09", "mdl_medal_08", "mdl_medal_07", "mdl_medal_06", "mdl_medal_05", "mdl_medal_04",
    "mdl_medal_03", "mdl_medal_02", "mdl_medal_01",
};
// The order of the venues in the title screen's lists.
extern const char kFrontEndVenueOrder[10] = {
    kVenueGaribaldi, kVenueSnowdream, kVenueElysiumAlps, kVenueMesablanca, kVenueMerquryCity,
    kVenueTokyoMegaplex, kVenueAlohaIceJam, kVenueAlaska, kVenueUntracked, kVenuePipedream,
};
tFE3DEventName kVenueScriptNames[10] = {
    { "FEGari1", "FEGari2" }, { "FESnow1", "FESnow2" }, { "FEElys1", "FEElys2" }, { "FEMesa1", "FEMesa2" },
    { "FEMerq1", "FEMerq2" }, { "FEMega1", "FEMega2" }, { "FEAloha1", "FEAloha2" }, { "FEAlas1", "FEAlas2" },
    { "FEUntr1", "FEUntr2" }, { "FEPipe1", "FEPipe2" },
};
// Descriptive name: The movie of each venue.
const char* kVenueMovieFilenames[10] = {
    "data/video/gari.sss", "data/video/snow.sss", "data/video/elysium.sss", "data/video/mesa.sss",
    "data/video/merquer.sss", "data/video/megaple.sss", "data/video/aloha.sss", "data/video/alaska.sss",
    "data/video/untrack.sss", "data/video/pipe.sss",
};
// Descriptive name: Which of two sets of sounds the front end uses, the other one each time.
unsigned char gFrontEndSoundSet = 0;
// Descriptive name: The state the front end starts with.
cFE3DState* gpStartState = 0;
// Descriptive name: which of two animations a chosen character plays, the other one each time.
unsigned char gCharacterAnimVariant = 0;

INCLUDE_ASM("fe/fe3dscene", showCharactersAround__FPviii);
#ifdef SKIP_ASM
// Shows the five characters around the selected one, and moves the highlight from a player's last choice to the
// new one.
void showCharactersAround(void* scene, int player, int current, int selected)
{
    cFE3D* module = static_cast<cFE3D*>(scene);
    char index = player;
    for (int i = 0; i < 12; i++) {
        module->Characters[i]->setVisible(0);
    }
    module->Characters[selected]->setVisible(1);
    module->Characters[(selected + 1) % 12]->setVisible(1);
    module->Characters[(selected + 2) % 12]->setVisible(1);
    module->Characters[(selected + 11) % 12]->setVisible(1);
    module->Characters[(selected + 10) % 12]->setVisible(1);
    cFE3DThing* thing;
    thing = static_cast<cFE3DThing*>(findByHashName(
        &cAppMan::TheAppMan->FE3D->Scene,
        bxStringHash(kCharacterModelNames[module->Unknown7C[index].getUnknown1()])));
    if (thing) {
        signalInstance(thing, 2, 0.0f);
    }
    thing = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->FE3D->Scene,
        bxStringHash(kCharacterModelNames[selected])));
    if (thing) {
        signalInstance(thing, 2, 1.0f);
    }
    for (int i = 0; i < 12; i++) {
        module->Characters[i]->setBright(0);
        thing = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->FE3D->Scene,
            bxStringHash(kPlatformModelNames[i])));
        if (thing) {
            signalInstance(thing, 2, 0.0f);
        }
    }
    module->Characters[selected]->setBright(1);
    module->Unknown7C[index].setUnknown1(selected);
    thing = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->FE3D->Scene,
        bxStringHash(kPlatformModelNames[selected])));
    if (thing) {
        signalInstance(thing, 2, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", closeEntry__14tFE3DUnknown70);
#ifdef SKIP_ASM
// Undoes openEntry: fires the second event of the current entry.
void tFE3DUnknown70::closeEntry()
{
    if (Unknown01 >= 0) {
        restartScript(kVenueScriptNames[Unknown01].Unknown4);
        Unknown01 = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCharacter__FP14tFE3DUnknown70i);
#ifdef SKIP_ASM
void sayCharacter(tFE3DUnknown70* manager, int value)
{
    cAppMan::TheAppMan->FE3D->Sound->sayCharacterName(value);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCustomBodyLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayCustomBodyLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Outfit);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCustomBoardLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayCustomBoardLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Board);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayRiderProfileLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayRiderProfileLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_RiderProfile);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTrickBookLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayTrickBookLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TrickBook);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayUserNameLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayUserNameLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_UserName);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayRaceLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayRaceLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Race);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayShowoffLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayShowoffLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_ShowOff);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayFreerideLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayFreerideLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_FreeRide);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayLessonLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayLessonLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TrickTutorial);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTimedRaceLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayTimedRaceLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TimeChallenge);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCharacterSelect__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterCharacterSelect(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectCharacter);
    cAppMan::TheAppMan->FE3D->Sound->stopSpeech();
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCharacterAccept__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterCharacterAccept(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCharacterModify__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterCharacterModify(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_ModifyCharacter);
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCustomBoard__FPv);
#ifdef SKIP_ASM
void enterCustomBoard(void* object)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCustomBody__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterCustomBody(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterDifficultySelect__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterDifficultySelect(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectDifficulty);
    manager->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterEventSelect__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterEventSelect(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectEvent);
    manager->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterModeSelect__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterModeSelect(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterNumPlayers__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterNumPlayers(tFE3DUnknown70* manager)
{
    manager->stopTitle();
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectNumPlayers);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterTitle__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterTitle(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_Title);
    manager->playTitleMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262478__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262478(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Title);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterVenueSelect__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterVenueSelect(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectVenue);
    manager->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterDVDContent__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterDVDContent(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDContent);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262548__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262548(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDVoices);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262588__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262588(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDJukebox);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_002625C8__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_002625C8(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDDemos);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterOptions__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void enterOptions(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Options);
    cAppMan::TheAppMan->FE3D->Sound->playOptionsMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayControllerOptionsLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayControllerOptionsLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_ControllerOptions);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCreditsLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayCreditsLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Credits);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayGameOptionsLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayGameOptionsLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_GameOptions);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262730__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262730(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(0x2A);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262770__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void func_00262770(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_None);
}
#endif

INCLUDE_ASM("fe/fe3dscene", saySoundOptionsLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void saySoundOptionsLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SoundOptions);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showPracticeMode__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void showPracticeMode(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Practice);
    manager->showMode(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showSingleEventMode__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void showSingleEventMode(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SingleEvent);
    manager->showMode(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showWorldCircuitMode__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void showWorldCircuitMode(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_WorldCircuit);
    manager->showMode(2);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayOnePlayerLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayOnePlayerLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_OnePlayer);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTwoPlayersLine__FP14tFE3DUnknown70);
#ifdef SKIP_ASM
void sayTwoPlayersLine(tFE3DUnknown70* manager)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TwoPlayers);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showMode__14tFE3DUnknown70c);
#ifdef SKIP_ASM
void tFE3DUnknown70::showMode(char value)
{
    if (Unknown00 != value) {
        switch (Unknown00) {
        case 0:
            restartScript("onPRClose");
            break;
        case 1:
            restartScript("onSEClose");
            break;
        case 2:
            restartScript("onWCClose");
            break;
        }
        switch (value) {
        case 0:
            restartScript("onPROpen");
            break;
        case 1:
            restartScript("onSEOpen");
            break;
        case 2:
            restartScript("onWCOpen");
            break;
        }
        Unknown00 = value;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", leaveTitle__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::leaveTitle()
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
    restartScript("onTitleOpen");
    cAppMan::TheAppMan->FE3D->Sound->playTitleTransition(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", openCharacterSelect__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::openCharacterSelect()
{
    for (int i = 0; i < 2; i++) {
        cAppMan::TheAppMan->FE3D->Unknown7C[i].resetCharacter();
    }
    showCharactersAround(cAppMan::TheAppMan->FE3D, 0, 1, kCharacterPlace_Eddie);
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_CharacterSelect);
    cAppMan::TheAppMan->FE3D->Sound->playCharacterTransition(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262B78__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262B78()
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_VenueSelect);
    cAppMan::TheAppMan->FE3D->Sound->func_00271448(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262BD0__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262BD0()
{
    cAppMan::TheAppMan->FE3D->Sound->func_00271460(0);
    showMode(3);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262C20__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C20()
{
    cAppMan::TheAppMan->FE3D->Sound->playTitleTransition(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262C60__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::func_00262C60()
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterTransition(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262CA0__Fv);
#ifdef SKIP_ASM
void func_00262CA0()
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", stopTitle__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::stopTitle()
{
    restartScript("onTitleStop");
    cAppMan::TheAppMan->FE3D->Sound->playModeSelectMusic();
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectMode);
}
#endif

INCLUDE_ASM("fe/fe3dscene", playTitleMusic__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::playTitleMusic()
{
    cAppMan::TheAppMan->FE3D->Sound->playTitleMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", showMedals__14tFE3DUnknown70i);
#ifdef SKIP_ASM
void tFE3DUnknown70::showMedals(int flag)
{
    for (int i = 0; i < 10; i++) {
        cFE3DThing* thing = static_cast<cFE3DThing*>(
            findByHashName(&cAppMan::TheAppMan->FE3D->Scene, bxStringHash(kMedalModelNames[i])));
        if (thing) {
            if (cAppMan::TheAppMan->FE3D->UnknownF0 == kFEMode_WorldCircuit && flag) {
                switch (gGameData.getMedal(gGameData.getRoster()->Mode, kFrontEndVenueOrder[i])) {
                case kMedalGold:
                    signalInstance(thing, 2, 2.0f);
                    signalInstance(thing, 4, 1.0f);
                    break;
                case kMedalSilver:
                    signalInstance(thing, 2, 1.0f);
                    signalInstance(thing, 4, 1.0f);
                    break;
                case kMedalBronze:
                    signalInstance(thing, 2, 0.0f);
                    signalInstance(thing, 4, 1.0f);
                    break;
                default:
                    signalInstance(thing, 4, 0.0f);
                    break;
                }
            } else {
                signalInstance(thing, 4, 0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", playEventMusic__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::playEventMusic()
{
    cAppMan::TheAppMan->FE3D->Sound->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262F80__Fv);
#ifdef SKIP_ASM
void func_00262F80()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_StartGame);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262FC0__Fv);
#ifdef SKIP_ASM
void func_00262FC0()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDContent);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showVenueMovie__14tFE3DUnknown70ci);
#ifdef SKIP_ASM
void tFE3DUnknown70::showVenueMovie(char value, int flag)
{
    for (int i = 0; i < 10; i++) {
        cAppMan::TheAppMan->FE3D->VenueMovies[i]->closeMovie();
        cAppMan::TheAppMan->FE3D->VenueMovies[i]->setVisible(0);
    }
    if (static_cast<unsigned char>(value) < 10) {
        if (flag) {
            cAppMan::TheAppMan->FE3D->VenueMovies[value]->openMovie(kVenueMovieFilenames[value]);
            cAppMan::TheAppMan->FE3D->VenueMovies[value]->setVisible(1);
        }
        cAppMan::TheAppMan->FE3D->Sound->sayVenueName(kFrontEndVenueOrder[value]);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", openEntry__14tFE3DUnknown70c);
#ifdef SKIP_ASM
void tFE3DUnknown70::openEntry(char value)
{
    Unknown01 = value;
    restartScript(kVenueScriptNames[value].Name);
    cAppMan::TheAppMan->FE3D->Sound->func_002714A8(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayEasyLine__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::sayEasyLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Easy);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayMediumLine__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::sayMediumLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Medium);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayHardLine__14tFE3DUnknown70);
#ifdef SKIP_ASM
void tFE3DUnknown70::sayHardLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Hard);
}
#endif

INCLUDE_ASM("fe/fe3dscene", resetCharacter__15tFE3DSceneEntry);
#ifdef SKIP_ASM
void tFE3DSceneEntry::resetCharacter()
{
    Unknown1 = 4;
}
#endif

INCLUDE_ASM("fe/fe3dscene", __5cFE3Di);
#ifdef SKIP_ASM
cFE3D::cFE3D(int flag)
    : ActivePad(0), Unknown06(0), Unknown0C(0), Unknown10(0), Unknown14(0), Unknown18(0), Camera(0),
      Sound(0)
{
    UnknownF0 = kFEMode_WorldCircuit;
    UnknownF4 = 0;
    cAppMan::TheAppMan->LoadStep = 0;
    Video = 0;
    gGameData.Unknown3710 = 0;
    if (flag) {
        gGameData.Unknown3260 = tUnknown3260_1;
    }
    gAnimBankMan.init(0x7D3E8);
    Unknown08 = 0;
    NumPlayers = gGameData.countPlayers();
    setNumPlayers(NumPlayers);
}
#endif

INCLUDE_ASM("fe/fe3dscene", _$_5cFE3D);
#ifdef SKIP_ASM
cFE3D::~cFE3D()
{
    Unknown70.closeEntry();
    cAppMan::TheAppMan->Unknown72C->stop();
    for (int i = 0; i < 12; i++) {
        Characters[i]->removeFromList();
        delete Characters[i];
    }
    StateStack.destroyStates();
    Scene.destroyThings();
    freeCourse(&gCourseData, 1);
    delete Unknown18;
    Unknown18 = 0;
    Unknown10->func_0023BEA0();
    delete Unknown10;
    Unknown14->func_0023BEA0();
    delete Unknown14;
    delete Inputs[0];
    delete Inputs[1];
    Sound->stopMusicAndSpeech();
    delete Sound;
    delete VideoStreams;
    cAppMan::TheAppMan->freeEffects();
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->TitleFont)->purge();
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont)->purge();
    cAppMan::TheAppMan->GraphicsMan->PurgeTextures();
    gAnimBankMan.reset();
    gAnimBankMan.purge();
    gBucketMan.purge();
    static_cast<cBlockMan&>(gBlockMan).purge();
    cAppMan::TheAppMan->FE3D = 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", setNumPlayers__5cFE3Dc);
#ifdef SKIP_ASM
void cFE3D::setNumPlayers(char value)
{
    if (value < NumPlayers) {
        for (int i = value; i < NumPlayers; i++) {
            gGameData.clearSlot(i);
        }
    } else if (NumPlayers < value) {
        char count = value - static_cast<unsigned char>(NumPlayers);
        for (int i = 0; i < count; i++) {
            gGameData.setupSlot(NumPlayers + i, NumPlayers + i, 0);
        }
    }
    NumPlayers = value;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot2__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot2()
{
    if (!Sound->isNarratorDone()) {
        return 0;
    }
    Unknown08 = 0;
    return 1;
}
#endif

INCLUDE_RODATA("fe/fe3dscene", D_003A8D38);

INCLUDE_RODATA("fe/fe3dscene", D_003A8D48);

INCLUDE_ASM("fe/fe3dscene", gainFocus__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::gainFocus()
{
    markLoadStep("gainFocus Marker"); // its place isn't shown, only that it comes before the names of the videos
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    tGameOptions* options = gGameData.getOptions();
    if (options != 0) {
        graphics->SetTVDisplayFormat(static_cast<GMDisplayFormat>(options->Settings.DisplayFormat));
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->UploadTextures();
    for (int i = 0; i < 12; i++) {
        Characters[i]->startLoad();
        while (!Characters[i]->func_002663E8()) {
            SYNCTASK_run(0);
            Characters[i]->update();
        }
        Characters[i]->func_002661E8(0);
    }
    Unknown0C->func_0023BEA0();
    delete Unknown0C;
    Unknown0C = 0;
    for (int i = 0; i < 2; i++) {
        Inputs[i]->Unknown4C = 10;
    }
    if (gGameData.Unknown3260 == tUnknown3260_1) {
        cFE3DStateVideo* intro = new ("f3dstvid", 0x10) cFE3DStateVideo;
        intro->setFileName("data/video/ssxintro.mpc");
        intro->func_002ABB50(gpStartState);
        intro->onCreateScreen();
        Video = new ("f3dstvid", 0x10) cFE3DStateVideo;
        static_cast<cFE3DStateVideo*>(Video)->setFileName("data/video/eabig.mpc");
        static_cast<cFE3DStateVideo*>(Video)->func_002ABA70(0);
        static_cast<cFE3DStateVideo*>(Video)->func_002ABB50(intro);
        Video->onCreateScreen();
        StateStack.push(Video);
        gGameData.Unknown3260 = tUnknown3260_2;
    } else {
        StateStack.push(gpStartState);
    }
    Unknown08 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", Init__5cFE3D);
#ifdef SKIP_ASM
// Descriptive name: The pools of memory blocks the front end uses.
extern const tBlockPoolDesc kFrontEndBlockPools[4] = { { 10, 0x80 }, { 10, 0x200 }, { 200, 0x400 }, { 32, 0x800 } };

// The names of the steps are in retail's strings, in this order and behind the strings of the step each one names. For a step
// without strings of its own only the order of the names is known.
void cFE3D::Init()
{
    int flags = mb_default;
    mb_default = 0x10;
    cAppMan::TheAppMan->FE3D = this;
    static_cast<cBlockMan&>(gBlockMan).init(4, kFrontEndBlockPools);
    markLoadStep("gBlockMan");
    gBucketMan.init(14);
    markLoadStep("gBucketMan");
    for (int i = 0; i < 2; i++) {
        Inputs[i] = new ("fe3dinput", 0) tFE3DUnknown74(i);
        func_0026CF28(Inputs[i], 0);
    }
    markLoadStep("cFE3DInput[]");
    gAnimBankMan.loadMode(kAnimBanks_FrontEnd, 1, 0, 0);
    markLoadStep("LoadAnimBankSet");
    cAppMan::TheAppMan->LoadStep = 3;
    cAppMan::TheAppMan->GraphicsMan->InitTextures(0);
    cAppMan::TheAppMan->loadEffects();
    createLensFX(1, 0);
    markLoadStep("cLensFXObjNode");
    VideoStreams = new ("VideoStreamMan", 0) cVideoStreamMan(2);
    VideoStreams->CreateVideoStream(128, 128);
    VideoStreams->CreateVideoStream(128, 128);
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->TitleFont)->loadFont("data/fonts/title.sfn", 0);
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->TitleFont)->ScaleX = 1.4f;
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->TitleFont)->ScaleY = 1.3f;
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont)->loadFont("data/fonts/menu.sfn", 0);
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont)->ScaleX = 1.8f;
    reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont)->ScaleY = 1.4f;
    markLoadStep("FE Fonts");
    cAppMan::TheAppMan->LoadStep = 4;
    Unknown1C = new ("f3trkbig", 0x10) cUnknown23BB70;
    Unknown1C->open("data/models/ssxfe.big", 0x10);
    loadCourse(&gCourseData, -1);
    Unknown1C->close();
    delete Unknown1C;
    Unknown1C = 0;
    markLoadStep("InitMapExit");
    restartScript("FEStartScript");
    markLoadStep("FE World");
    cAppMan::TheAppMan->LoadStep = 5;
    new ("FogMan", 0) cFogObjMan(4);
    cAppMan::TheAppMan->Pictures->func_001F1580();
    markLoadStep("Init FE Shapes");
    cAppMan::TheAppMan->Pictures->loadFrontEndPictures(0x2C9, 0);
    markLoadStep("Load FE ShapeFile");
    cAppMan::TheAppMan->Pictures->createSpareTextures();
    markLoadStep("Trick Book");
    Unknown0C = new ("f3bigmod", 0x10) cMemoryBigFile;
    Unknown10 = new ("f3bigbrd", 0) cMemoryBigFile;
    Unknown14 = new ("f3bigtex", 0) cAsyncBigFile;
    Unknown18 = new ("f3biglod", 0) cAsyncBdrLoad;
    Unknown18->setWaitForDrawing(1);
    Unknown18->setArchives(Unknown0C, Unknown10, Unknown14);
    Unknown14->func_0023BE90("data/char/texps2.big", 0);
    Unknown10->func_0023BE90("data/char/brdps2.big", 0);
    Unknown0C->func_0023BE90("data/char/mdlps2.big", 0x10);
    markLoadStep("Char Big Files");
    cAppMan::TheAppMan->LoadStep = 6;
    for (int i = 0; i < gGameData.countPlayers(); i++) {
        char* slot = gGameData.getSlotIdPointer(i);
        if (slot != 0 && *slot >= 0) {
            Inputs[*slot]->Unknown44 = i;
            Unknown7C[i].setUnknown1(findCharacterPlace(gGameData.getRiderId(*slot)));
        }
    }
    if (gGameData.countPlayers() == 0) {
        gGameData.setupSlot(0, 0, cAppMan::TheAppMan->getFE3D()->getCharacterAt(kCharacterPlace_Eddie));
        setNumPlayers(1);
    }
    for (int i = 0; i < 12; i++) {
        Characters[i] = new ("f3char", 0) cFE3DCharacter(cAppMan::TheAppMan->getFE3D()->getCharacterAt(i));
        Characters[i]->takeLooks(0);
    }
    markLoadStep("cFE3DCharacter");
    cAppMan::TheAppMan->LoadStep = 7;
    Camera = new ("f3caman", 0) cFE3DCameraCombined;
    Scene.addToEnd(Camera);
    markLoadStep("FE Cameras");
    cFE3DGroup* characters = new ("f3grp", 0) cFE3DGroup;
    characters->Unknown74 = bxStringHash("char grp");
    characters->setActive(1);
    Scene.addToEnd(characters);
    cFE3DAnimRotate* rotation = new ("f3anrot", 0) cFE3DAnimRotate;
    rotation->Unknown74 = bxStringHash("char");
    rotation->setRange(t3Vector(0.0f, 0.0f, 0.0f), t3Vector(0.0f, 0.0f, 0.0f));
    characters->addToEnd(rotation);
    for (int i = 0; i < 12; i++) {
        cFE3DGroup* group = new ("f3grp", 0) cFE3DGroup;
        group->Unknown74 = bxStringHash("char");
        group->setActive(1);
        characters->addToEnd(group);
        t4Vector position;
        {
            cFE3DGeometry geometry;
            geometry.setInstanceByName(kPlatformModelNames[0]);
            geometry.getInstancePosition(&position);
        }
        // How far the character is from the axis the group turns around.
        position.Vector.X = EA::Math::fSqrt(EA::Math::fAbs(position.Vector.X) * EA::Math::fAbs(position.Vector.X)
                                            + EA::Math::fAbs(position.Vector.Y) * EA::Math::fAbs(position.Vector.Y));
        position.Vector.W = 1.0f;
        position.Vector.Y = 0.0f;
        Unknown60 = position;
        Characters[i]->Unknown0B8 = i;
        group->addToEnd(Characters[i]);
    }
    markLoadStep("FE Group");
    cAppMan::TheAppMan->LoadStep = 8;
    for (char i = 0; i < 12; i++) {
        cFE3DGeometry* geometry = new ("f3MacMartyScrn", 0) cFE3DGeometry;
        geometry->Unknown74 = bxStringHash(kCharacterModelNames[i]);
        geometry->setInstanceByName(kCharacterModelNames[i]);
        geometry->setVisible(0);
        signalInstance(geometry, 2, 0.0f);
        Scene.addToEnd(geometry);
    }
    {
        cFE3DGeometry geometry;
        geometry.setInstanceByName(kCharacterModelNames[12]);
        signalInstance(&geometry, 4, 0.0f);
        geometry.Visible = 0;
    }
    for (int i = 0; i < 12; i++) {
        cFE3DGeometry* geometry = new ("f3medal", 0) cFE3DGeometry;
        geometry->Unknown74 = bxStringHash(kPlatformModelNames[i]);
        geometry->setInstanceByName(kPlatformModelNames[i]);
        geometry->setVisible(0);
        signalInstance(geometry, 2, 0.0f);
        Scene.addToEnd(geometry);
    }
    for (int i = 0; i < 10; i++) {
        VenueMovies[i] = new ("f3venmv", 0) cFE3DMovieGeometry;
        VenueMovies[i]->setInstanceByName(kVideoScreenModelNames[i]);
        Scene.addToEnd(VenueMovies[i]);
    }
    for (int i = 0; i < 10; i++) {
        cFE3DGeometry* geometry = new ("f3medal", 0) cFE3DGeometry;
        geometry->Unknown74 = bxStringHash(kMedalModelNames[i]);
        geometry->setInstanceByName(kMedalModelNames[i]);
        geometry->setVisible(0);
        signalInstance(geometry, 4, 0.0f);
        Scene.addToEnd(geometry);
    }
    markLoadStep("FE FX/Geometry");
    if (Sound == 0) {
        gFrontEndSoundSet ^= 1;
        Sound = new ("fe3dsound", 0) cFE3DSound(static_cast<char>(gFrontEndSoundSet));
        Sound->startMenuMusic();
    }
    markLoadStep("FE Audio");
    cAppMan::TheAppMan->LoadStep = 9;
    switch (gGameData.Unknown3260) {
    case tUnknown3260_10:
        startFade(cAppMan::TheAppMan->Unknown72C, tRGB(0.0f, 0.0f, 0.0f), 0.0f, 1.0f, 0.5f, 3);
        // falls through
    case tUnknown3260_1:
    case tUnknown3260_2:
    case tUnknown3260_4:
    case tUnknown3260_8:
        gpStartState = new ("f3stttl", 0) cFE3DStateTitle;
        break;
    }
    gpStartState->onCreateScreen();
    markLoadStep("FE Entry State");
    mb_default = flags;
    cAppMan::TheAppMan->LoadStep = 10;
}
#endif

INCLUDE_ASM("fe/fe3dscene", unknownSlot6__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::unknownSlot6()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    if (Unknown06 == 0) {
        VideoStreams->render();
    }
    if (Video == 0 && StateStack.Unknown00.last() != 0
        && static_cast<cFE3DState*>(StateStack.Unknown00.last())->getStateType() != 0xC) {
        cAppMan::TheAppMan->Unknown72C->renderFade();
        if (Unknown06 != 0) {
            return 1;
        }
        graphics->PushDrawState();
        graphics->PushViewport();
        graphics->PushView();
        graphics->SetTextureClamp(0, 0);
        graphics->SetBlendMode(0);
        int saved = graphics->GetAlphaSort();
        graphics->SetAlphaSort(0, 0);
        graphics->SetPixelTest(1, 2, 0.08f);
        if (gCourseData.Resolver.RefMan.Table != 0) {
            tLightMats mats;
            clearLightMats(&mats);
            graphics->SetLightMats(mats);
            graphics->SetDrawLayer(2);
            Scene.render();
            renderPatches(&gCourseData);
            graphics->drawPatches();
            renderModels(&gCourseData);
            gBucketMan.renderBucket(3);
            gBucketMan.renderBucket(4);
        }
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetBlendMode(3);
        graphics->SetPixelTest(2, 2, 0.08f);
        gShapeRenderer.Depth = 2.0f;
        graphics->SetAlphaSort(1, 0);
        Scene.renderText();
        graphics->SetAlphaSort(saved, 0);
        graphics->DrawFrame();
        graphics->PopDrawState();
        graphics->PopViewport();
        graphics->PopView();
    } else {
        if (Video != 0) {
            static_cast<cFE3DStateVideo*>(Video)->unknownSlot27();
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
    cAppMan::TheAppMan->Unknown72C->update();
    VideoStreams->update();
    if (Unknown06 != 0) {
        if (Unknown06 == 1) {
            if (gGameData.Unknown3710 == 1) {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) cFELoadFromQuit(1));
            } else if (gGameData.Roster.Mode == kGameModeLesson) {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) cTrickTutorialLoad);
            } else if (NumPlayers == 2) {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) c2PTrackLoad);
            } else {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", 0x10) c1PTrackLoad);
            }
            Unknown06 = 2;
        }
        gpBXAudio->UpdateAudio(0, 0.02f);
        gpBXAudio->UpdateAudio(0, 0.02f);
        return;
    }
    for (int i = 0; i < 2; i++) {
        readPad(Inputs[i]);
    }
    Scene.update();
    gBucketMan.updateBucket(3);
    gBucketMan.updateBucket(4);
    if (Video == 0) {
        int pressed = 0;
        for (int i = 0; i < 2; i++) {
            if (isPadConnected(Inputs[i]) && Inputs[i]->Unknown00) {
                pressed = 1;
            }
        }
        if (pressed) {
            UnknownF4 = 0;
        } else if (!static_cast<cFE3DState*>(StateStack.Unknown00.last())->getStateType() && ++UnknownF4 > 3600) {
            // Nobody has played for a minute: show the introduction.
            Video = new ("f3dstvid", 0x10) cFE3DStateVideo;
            static_cast<cFE3DStateVideo*>(Video)->setFileName("data/video/ssxintro.mpc");
            Video->onCreateScreen();
            StateStack.push(Video);
        }
    }
    StateStack.update();
    gpBXAudio->UpdateAudio(0, 0.02f);
}
#endif

INCLUDE_ASM("fe/fe3dscene", getNextAnimVariant__5cFE3D);
#ifdef SKIP_ASM
char cFE3D::getNextAnimVariant()
{
    char result = gCharacterAnimVariant + gFrontEndSoundSet * 2;
    gCharacterAnimVariant ^= 1;
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dscene", getCharacterAt__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::getCharacterAt(char index)
{
    return kCharacterOrder[index];
}
#endif

INCLUDE_ASM("fe/fe3dscene", startRace__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::startRace()
{
    gGameData.Roster.TimeToBeat = 0;
    switch (gGameData.getRoster()->Mode) {
    case kGameModePracticeFreeride:
        gGameData.Roster.Count = NumPlayers;
        break;
    case kGameModeLesson:
        gGameData.Roster.Count = 1;
        gGameData.Roster.Course = kVenueTrickTutorial;
        break;
    case kGameModePracticeTimedRace:
        gGameData.Roster.TimeToBeat =
            gGameData.getRecords(kRecordList_TimedRace, gGameData.getRoster()->Course)->Entries[0].Value;
        gGameData.Roster.Count = NumPlayers;
        break;
    default:
        gGameData.Roster.Count = gGameData.Options.Settings.Unknown16B0;
        break;
    }
    gGameData.setupRoster();
    Unknown06 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", getNumPads__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::getNumPads()
{
    char count = 0;
    for (int i = 0; i < 2; i++) {
        if (isPadConnected(Inputs[i])) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("fe/fe3dscene", findCharacterPlace__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::findCharacterPlace(char value)
{
    for (char i = 0; i < 12; i++) {
        if (getCharacterAt(i) == value) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", createCharacterSelect__5cFE3DP10cFE3DState);
#ifdef SKIP_ASM
cFE3DState* cFE3D::createCharacterSelect(cFE3DState* caller)
{
    cFE3DStateCharacterSelect* state = new ("f3stcharsel", 0) cFE3DStateCharacterSelect;
    if (func_00265AF8()) {
        state->CtrlBits = 0;
        for (int i = 0; i < 2; i++) {
            if (Inputs[i]->Unknown44 == 0) {
                state->setCtrlBitsByCtrlIndex(i);
            }
        }
        if (state->CtrlBits == 0) {
            state->setCtrlBitsByCtrlIndex(-1);
        }
    } else {
        state->setCtrlBitsByCtrlIndex(-1);
    }
    return state;
}
#endif

INCLUDE_ASM("fe/fe3dscene", createNumPlayers__5cFE3DP10cFE3DState);
#ifdef SKIP_ASM
cFE3DState* cFE3D::createNumPlayers(cFE3DState* caller)
{
    if (hasTwoPads()) {
        return new ("f3stnumply", 0) cFE3DStateNumPlayers;
    }
    setNumPlayers(1);
    return createCharacterSelect(caller);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00265AF8__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::func_00265AF8()
{
    return (gGameData.Unknown3260 & (tUnknown3260_1 | tUnknown3260_2)) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", _GLOBAL_$I$D_00347080);

INCLUDE_ASM("fe/fe3dscene", func_00265BB8__14tFE3DUnknown74);

INCLUDE_ASM("fe/fe3dscene", _$_14tFE3DUnknown74);

INCLUDE_ASM("fe/fe3dscene", func_00265BE8__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265BF0__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265BF8__5cFE3Di);

INCLUDE_ASM("fe/fe3dscene", func_00265C00__5cFE3Di);

INCLUDE_ASM("fe/fe3dscene", setChosenCharacter__5cFE3Dic);
INCLUDE_ASM("fe/fe3dscene", func_00265C20__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", hasTwoPads__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265C50__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265C58__5cFE3DRC8t4Vector);

INCLUDE_ASM("fe/fe3dscene", unknownSlot3__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265C70__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", func_00265C78__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", setActivePad__5cFE3Dc);

INCLUDE_ASM("fe/fe3dscene", getActivePad__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", getNumPlayers__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", __5cFE3D);

INCLUDE_RODATA("fe/fe3dscene", _vt$5cFE3D);

INCLUDE_RODATA("fe/fe3dscene", _vt$10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf5cFE3D);

INCLUDE_ASM("fe/fe3dscene", _$_14tFE3DUnknown70);

INCLUDE_ASM("fe/fe3dscene", _$_10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", func_00265E28);

INCLUDE_ASM("fe/fe3dscene", func_00265E50);

INCLUDE_ASM("fe/fe3dscene", func_00265E90);

INCLUDE_ASM("fe/fe3dscene", func_00265ED0__Fv);
