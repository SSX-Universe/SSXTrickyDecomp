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
#include "render/picturefiles.h"
#include "bx/bxobjnode.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "object/objnodes.h"
#include "synctask.h"
#include "render/graphicsman.h"
#include "render/drawlayers.h"
#include "sound/bxaudio.h"
#include "video/videostreamman.h"
#include "render/2drender.h"
#include "object/lensfx.h"
#include "render/lightman.h"
#include "world/coursedata.h"
#include "fe/fe3dscenelist.h"
#include "fe/fe3dinput.h"
#include "util/loadstep.h"
#endif


void showCharactersAround(void* module, int a, int b, int c);

INCLUDE_RODATA("fe/fe3dscene", D_003A86B0);

// The unit's initialised data (doc/data_sections.md). It is above the functions, as in retail: the tables' strings
// come before the functions' constants.

// Nothing refers to these. The name is only their address.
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
char* kVideoScreenModelNames[kNumFEVenues] = {
    "mdl_videoscreen_00", "mdl_videoscreen_09", "mdl_videoscreen_08", "mdl_videoscreen_07", "mdl_videoscreen_06",
    "mdl_videoscreen_05", "mdl_videoscreen_04", "mdl_videoscreen_03", "mdl_videoscreen_02", "mdl_videoscreen_01",
};
// Descriptive name: The instance of each venue's medal on the front end's stage.
char* kMedalModelNames[kNumFEVenues] = {
    "mdl_medal_00", "mdl_medal_09", "mdl_medal_08", "mdl_medal_07", "mdl_medal_06", "mdl_medal_05", "mdl_medal_04",
    "mdl_medal_03", "mdl_medal_02", "mdl_medal_01",
};
// The order of the venues in the title screen's lists.
extern const char kFrontEndVenueOrder[kNumFEVenues] = {
    kVenueGaribaldi, kVenueSnowdream, kVenueElysiumAlps, kVenueMesablanca, kVenueMerquryCity,
    kVenueTokyoMegaplex, kVenueAlohaIceJam, kVenueAlaska, kVenueUntracked, kVenuePipedream,
};
tFE3DEventName kVenueScriptNames[kNumFEVenues] = {
    { "FEGari1", "FEGari2" }, { "FESnow1", "FESnow2" }, { "FEElys1", "FEElys2" }, { "FEMesa1", "FEMesa2" },
    { "FEMerq1", "FEMerq2" }, { "FEMega1", "FEMega2" }, { "FEAloha1", "FEAloha2" }, { "FEAlas1", "FEAlas2" },
    { "FEUntr1", "FEUntr2" }, { "FEPipe1", "FEPipe2" },
};
// Descriptive name: The movie of each venue.
const char* kVenueMovieFilenames[kNumFEVenues] = {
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
    cFE3D* fe = static_cast<cFE3D*>(scene);
    char index = player;
    for (int i = 0; i < RIDER_COUNT; i++) {
        fe->Characters[i]->setVisible(false);
    }
    fe->Characters[selected]->setVisible(true);
    fe->Characters[(selected + 1) % RIDER_COUNT]->setVisible(true);
    fe->Characters[(selected + 2) % RIDER_COUNT]->setVisible(true);
    fe->Characters[(selected + RIDER_COUNT - 1) % RIDER_COUNT]->setVisible(true);
    fe->Characters[(selected + RIDER_COUNT - 2) % RIDER_COUNT]->setVisible(true);
    // The models of the characters and the platforms have two pictures: plain and lit.
    cFE3DThing* model = static_cast<cFE3DThing*>(findByHashName(
        &cAppMan::TheAppMan->FE3D->Scene,
        bxStringHash(kCharacterModelNames[fe->PlayerChoices[index].getShown()])));
    if (model) {
        signalInstance(model, kTexFlipSignal_SetTexture, 0.0f);
    }
    model = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->FE3D->Scene,
        bxStringHash(kCharacterModelNames[selected])));
    if (model) {
        signalInstance(model, kTexFlipSignal_SetTexture, 1.0f);
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        fe->Characters[i]->setBright(0);
        model = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->FE3D->Scene,
            bxStringHash(kPlatformModelNames[i])));
        if (model) {
            signalInstance(model, kTexFlipSignal_SetTexture, 0.0f);
        }
    }
    fe->Characters[selected]->setBright(1);
    fe->PlayerChoices[index].setShown(selected);
    model = static_cast<cFE3DThing*>(findByHashName(&cAppMan::TheAppMan->FE3D->Scene,
        bxStringHash(kPlatformModelNames[selected])));
    if (model) {
        signalInstance(model, kTexFlipSignal_SetTexture, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", closeVenue__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::closeVenue()
{
    if (Venue >= 0) {
        restartScript(kVenueScriptNames[Venue].Close);
        Venue = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCharacter__FP10tFE3DStagei);
#ifdef SKIP_ASM
void sayCharacter(tFE3DStage* stage, int rider)
{
    cAppMan::TheAppMan->FE3D->Sound->sayCharacterName(rider);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCustomBodyLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayCustomBodyLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Outfit);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCustomBoardLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayCustomBoardLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Board);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayRiderProfileLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayRiderProfileLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_RiderProfile);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTrickBookLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayTrickBookLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TrickBook);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayUserNameLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayUserNameLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_UserName);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayRaceLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayRaceLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Race);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayShowoffLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayShowoffLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_ShowOff);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayFreerideLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayFreerideLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_FreeRide);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayLessonLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayLessonLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TrickTutorial);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTimedRaceLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayTimedRaceLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TimeChallenge);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCharacterSelect__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterCharacterSelect(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectCharacter);
    cAppMan::TheAppMan->FE3D->Sound->stopSpeech();
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCharacterAccept__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterCharacterAccept(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterCharacterModify__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterCharacterModify(tFE3DStage* stage)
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

INCLUDE_ASM("fe/fe3dscene", enterCustomBody__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterCustomBody(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterDifficultySelect__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterDifficultySelect(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectDifficulty);
    stage->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterEventSelect__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterEventSelect(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectEvent);
    stage->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterModeSelect__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterModeSelect(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterNumPlayers__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterNumPlayers(tFE3DStage* stage)
{
    stage->stopTitle();
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectNumPlayers);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterTitle__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterTitle(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_Title);
    stage->playTitleMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTitleLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayTitleLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Title);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterVenueSelect__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterVenueSelect(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectVenue);
    stage->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterDVDContent__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterDVDContent(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDContent);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayDVDVoicesLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayDVDVoicesLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDVoices);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayDVDJukeboxLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayDVDJukeboxLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDJukebox);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayDVDDemosLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayDVDDemosLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDDemos);
}
#endif

INCLUDE_ASM("fe/fe3dscene", enterOptions__FP10tFE3DStage);
#ifdef SKIP_ASM
void enterOptions(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Options);
    cAppMan::TheAppMan->FE3D->Sound->playOptionsMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayControllerOptionsLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayControllerOptionsLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_ControllerOptions);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayCreditsLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayCreditsLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Credits);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayGameOptionsLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayGameOptionsLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_GameOptions);
}
#endif

INCLUDE_ASM("fe/fe3dscene", func_00262730__FP10tFE3DStage);
#ifdef SKIP_ASM
// Nothing calls it. Line 42 stands with the lines of the options, but nothing shows what it says.
void func_00262730(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(42);
}
#endif

INCLUDE_ASM("fe/fe3dscene", stopLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void stopLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_None);
}
#endif

INCLUDE_ASM("fe/fe3dscene", saySoundOptionsLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void saySoundOptionsLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SoundOptions);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showPracticeMode__FP10tFE3DStage);
#ifdef SKIP_ASM
void showPracticeMode(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Practice);
    stage->showMode(kStageMode_Practice);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showSingleEventMode__FP10tFE3DStage);
#ifdef SKIP_ASM
void showSingleEventMode(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SingleEvent);
    stage->showMode(kStageMode_SingleEvent);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showWorldCircuitMode__FP10tFE3DStage);
#ifdef SKIP_ASM
void showWorldCircuitMode(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_WorldCircuit);
    stage->showMode(kStageMode_WorldCircuit);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayOnePlayerLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayOnePlayerLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_OnePlayer);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayTwoPlayersLine__FP10tFE3DStage);
#ifdef SKIP_ASM
void sayTwoPlayersLine(tFE3DStage* stage)
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_TwoPlayers);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showMode__10tFE3DStagec);
#ifdef SKIP_ASM
void tFE3DStage::showMode(char mode)
{
    if (Mode != mode) {
        switch (Mode) {
        case kStageMode_Practice:
            restartScript("onPRClose");
            break;
        case kStageMode_SingleEvent:
            restartScript("onSEClose");
            break;
        case kStageMode_WorldCircuit:
            restartScript("onWCClose");
            break;
        }
        switch (mode) {
        case kStageMode_Practice:
            restartScript("onPROpen");
            break;
        case kStageMode_SingleEvent:
            restartScript("onSEOpen");
            break;
        case kStageMode_WorldCircuit:
            restartScript("onWCOpen");
            break;
        }
        Mode = mode;
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", leaveTitle__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::leaveTitle()
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
    restartScript("onTitleOpen");
    cAppMan::TheAppMan->FE3D->Sound->playTitleTransition(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", openCharacterSelect__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::openCharacterSelect()
{
    for (int i = 0; i < 2; i++) {
        cAppMan::TheAppMan->FE3D->PlayerChoices[i].resetCharacter();
    }
    showCharactersAround(cAppMan::TheAppMan->FE3D, 0, 1, kCharacterPlace_Eddie);
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_CharacterSelect);
    cAppMan::TheAppMan->FE3D->Sound->playCharacterTransition(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", openVenueSelect__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::openVenueSelect()
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_VenueSelect);
    cAppMan::TheAppMan->FE3D->Sound->playVenueTransition(1);
}
#endif

INCLUDE_ASM("fe/fe3dscene", returnToTitle__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::returnToTitle()
{
    cAppMan::TheAppMan->FE3D->Sound->playReturnToTitle(0);
    showMode(kStageMode_None);
}
#endif

INCLUDE_ASM("fe/fe3dscene", returnToModeSelect__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::returnToModeSelect()
{
    cAppMan::TheAppMan->FE3D->Sound->playTitleTransition(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", returnToCharacterSelect__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::returnToCharacterSelect()
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterTransition(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", playCharacterMusic__Fv);
#ifdef SKIP_ASM
void playCharacterMusic()
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", stopTitle__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::stopTitle()
{
    restartScript("onTitleStop");
    cAppMan::TheAppMan->FE3D->Sound->playModeSelectMusic();
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_SelectMode);
}
#endif

INCLUDE_ASM("fe/fe3dscene", playTitleMusic__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::playTitleMusic()
{
    cAppMan::TheAppMan->FE3D->Sound->playTitleMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", showMedals__10tFE3DStagei);
#ifdef SKIP_ASM
void tFE3DStage::showMedals(int show)
{
    for (int i = 0; i < kNumFEVenues; i++) {
        cFE3DThing* thing = static_cast<cFE3DThing*>(
            findByHashName(&cAppMan::TheAppMan->FE3D->Scene, bxStringHash(kMedalModelNames[i])));
        if (thing) {
            if (cAppMan::TheAppMan->FE3D->Mode == kFEMode_WorldCircuit && show) {
                switch (gGameData.getMedal(gGameData.getRoster()->Mode, kFrontEndVenueOrder[i])) {
                case kMedalGold:
                    signalInstance(thing, kTexFlipSignal_SetTexture, 2.0f);
                    signalInstance(thing, kTexFlipSignal_Show, 1.0f);
                    break;
                case kMedalSilver:
                    signalInstance(thing, kTexFlipSignal_SetTexture, 1.0f);
                    signalInstance(thing, kTexFlipSignal_Show, 1.0f);
                    break;
                case kMedalBronze:
                    signalInstance(thing, kTexFlipSignal_SetTexture, 0.0f);
                    signalInstance(thing, kTexFlipSignal_Show, 1.0f);
                    break;
                default:
                    signalInstance(thing, kTexFlipSignal_Show, 0.0f);
                    break;
                }
            } else {
                signalInstance(thing, kTexFlipSignal_Show, 0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", playEventMusic__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::playEventMusic()
{
    cAppMan::TheAppMan->FE3D->Sound->playEventMusic();
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayStartGameLine__Fv);
#ifdef SKIP_ASM
void sayStartGameLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_StartGame);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayDVDContentLine__Fv);
#ifdef SKIP_ASM
void sayDVDContentLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDContent);
}
#endif

INCLUDE_ASM("fe/fe3dscene", showVenueMovie__10tFE3DStageci);
#ifdef SKIP_ASM
void tFE3DStage::showVenueMovie(char venue, int play)
{
    for (int i = 0; i < kNumFEVenues; i++) {
        cAppMan::TheAppMan->FE3D->VenueMovies[i]->closeMovie();
        cAppMan::TheAppMan->FE3D->VenueMovies[i]->setVisible(false);
    }
    if (static_cast<unsigned char>(venue) < kNumFEVenues) {
        if (play) {
            cAppMan::TheAppMan->FE3D->VenueMovies[venue]->openMovie(kVenueMovieFilenames[venue]);
            cAppMan::TheAppMan->FE3D->VenueMovies[venue]->setVisible(true);
        }
        cAppMan::TheAppMan->FE3D->Sound->sayVenueName(kFrontEndVenueOrder[venue]);
    }
}
#endif

INCLUDE_ASM("fe/fe3dscene", openVenue__10tFE3DStagec);
#ifdef SKIP_ASM
void tFE3DStage::openVenue(char venue)
{
    Venue = venue;
    restartScript(kVenueScriptNames[venue].Open);
    cAppMan::TheAppMan->FE3D->Sound->playVenueChosen(0);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayEasyLine__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::sayEasyLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Easy);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayMediumLine__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::sayMediumLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Medium);
}
#endif

INCLUDE_ASM("fe/fe3dscene", sayHardLine__10tFE3DStage);
#ifdef SKIP_ASM
void tFE3DStage::sayHardLine()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Hard);
}
#endif

INCLUDE_ASM("fe/fe3dscene", resetCharacter__17tFE3DPlayerChoice);
#ifdef SKIP_ASM
void tFE3DPlayerChoice::resetCharacter()
{
    Shown = kCharacterPlace_Eddie;
}
#endif

INCLUDE_ASM("fe/fe3dscene", __5cFE3Di);
#ifdef SKIP_ASM
cFE3D::cFE3D(int firstTime)
    : ActivePad(0), Leaving(0), ModelFiles(0), BoardFiles(0), TextureFiles(0), BoarderLoader(0), Camera(0),
      Sound(0)
{
    Mode = kFEMode_WorldCircuit;
    IdleFrames = 0;
    cAppMan::TheAppMan->LoadStep = 0;
    Video = 0;
    gGameData.IsReplayLoaded = 0;
    if (firstTime) {
        gGameData.NextScreen = NEXT_INTRO;
    }
    gAnimBankMan.init(0x7D3E8);
    Running = 0;
    NumPlayers = gGameData.countPlayers();
    setNumPlayers(NumPlayers);
}
#endif

INCLUDE_ASM("fe/fe3dscene", _$_5cFE3D);
#ifdef SKIP_ASM
cFE3D::~cFE3D()
{
    Stage.closeVenue();
    cAppMan::TheAppMan->TransitionMan->stop();
    for (int i = 0; i < RIDER_COUNT; i++) {
        Characters[i]->removeFromList();
        delete Characters[i];
    }
    StateStack.destroyStates();
    Scene.destroyThings();
    freeCourse(&gCourseData, 1);
    delete BoarderLoader;
    BoarderLoader = 0;
    BoardFiles->close();
    delete BoardFiles;
    TextureFiles->close();
    delete TextureFiles;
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
void cFE3D::setNumPlayers(char players)
{
    if (players < NumPlayers) {
        for (int i = players; i < NumPlayers; i++) {
            gGameData.clearSlot(i);
        }
    } else if (NumPlayers < players) {
        char added = players - static_cast<unsigned char>(NumPlayers);
        for (int i = 0; i < added; i++) {
            gGameData.setupSlot(NumPlayers + i, NumPlayers + i, 0);
        }
    }
    NumPlayers = players;
}
#endif

INCLUDE_ASM("fe/fe3dscene", loseFocus__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::loseFocus()
{
    if (!Sound->isNarratorDone()) {
        return 0;
    }
    Running = 0;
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
    if (options) {
        graphics->SetTVDisplayFormat(static_cast<GMDisplayFormat>(options->Settings.DisplayFormat));
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->UploadTextures();
    for (int i = 0; i < RIDER_COUNT; i++) {
        Characters[i]->startLoad();
        while (!Characters[i]->isLoaded()) {
            SYNCTASK_run(0);
            Characters[i]->update();
        }
        Characters[i]->setAnim(kCharacterAnim_Init);
    }
    ModelFiles->close();
    delete ModelFiles;
    ModelFiles = 0;
    for (int i = 0; i < 2; i++) {
        Inputs[i]->VibrationFrames = 10;
    }
    if (gGameData.NextScreen == NEXT_INTRO) {
        cFE3DStateVideo* intro = new ("f3dstvid", MEMF_FROMTOP) cFE3DStateVideo;
        intro->setFileName("data/video/ssxintro.mpc");
        intro->setNextScreen(gpStartState);
        intro->onCreateScreen();
        Video = new ("f3dstvid", MEMF_FROMTOP) cFE3DStateVideo;
        static_cast<cFE3DStateVideo*>(Video)->setFileName("data/video/eabig.mpc");
        static_cast<cFE3DStateVideo*>(Video)->setCanSkip(0);
        static_cast<cFE3DStateVideo*>(Video)->setNextScreen(intro);
        Video->onCreateScreen();
        StateStack.push(Video);
        gGameData.NextScreen = NEXT_FRONT_END;
    } else {
        StateStack.push(gpStartState);
    }
    Running = 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", Init__5cFE3D);
#ifdef SKIP_ASM
// Descriptive name: adds a model of the front end's world to the scene, hidden, so that it can be found by its name.
#define ADD_HIDDEN_MODEL(scene, name, modelName, signal)       \
    {                                                          \
        cFE3DGeometry* geometry = new (name, 0) cFE3DGeometry; \
        geometry->HashName = bxStringHash(modelName);          \
        geometry->setInstanceByName(modelName);                \
        geometry->setVisible(false);                           \
        signalInstance(geometry, signal, 0.0f);                \
        scene.addToEnd(geometry);                              \
    }

// Descriptive name: The pools of memory blocks the front end uses.
extern const tBlockPoolDesc kFrontEndBlockPools[4] = { { 10, 0x80 }, { 10, 0x200 }, { 200, 0x400 }, { 32, 0x800 } };

// The names of the steps are in retail's strings, in this order and behind the strings of the step each one names. For a step
// without strings of its own only the order of the names is known.
void cFE3D::Init()
{
    int previousFlags = mb_default;
    mb_default = MEMF_FROMTOP;
    cAppMan::TheAppMan->FE3D = this;
    static_cast<cBlockMan&>(gBlockMan).init(4, kFrontEndBlockPools);
    markLoadStep("gBlockMan");
    gBucketMan.init(kNumBuckets);
    markLoadStep("gBucketMan");
    for (int i = 0; i < 2; i++) {
        Inputs[i] = new ("fe3dinput", 0) cFE3DInput(i);
        setKeyRepeat(Inputs[i], 0);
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
    WorldFile = new ("f3trkbig", MEMF_FROMTOP) cBigFile;
    WorldFile->open("data/models/ssxfe.big", MEMF_FROMTOP);
    loadCourse(&gCourseData, COURSE_FRONT_END);
    WorldFile->close();
    delete WorldFile;
    WorldFile = 0;
    markLoadStep("InitMapExit");
    restartScript("FEStartScript");
    markLoadStep("FE World");
    cAppMan::TheAppMan->LoadStep = 5;
    new ("FogMan", 0) cFogObjMan(4);
    cAppMan::TheAppMan->Pictures->placeFrontEndPictures();
    markLoadStep("Init FE Shapes");
    cAppMan::TheAppMan->Pictures->loadFrontEndPictures(kPictureFile_FrontEnd, 0);
    markLoadStep("Load FE ShapeFile");
    cAppMan::TheAppMan->Pictures->createSpareTextures();
    markLoadStep("Trick Book");
    ModelFiles = new ("f3bigmod", MEMF_FROMTOP) cMemoryBigFile;
    BoardFiles = new ("f3bigbrd", 0) cMemoryBigFile;
    TextureFiles = new ("f3bigtex", 0) cAsyncBigFile;
    BoarderLoader = new ("f3biglod", 0) cAsyncBdrLoad;
    BoarderLoader->setWaitForDrawing(1);
    BoarderLoader->setArchives(ModelFiles, BoardFiles, TextureFiles);
    TextureFiles->open("data/char/texps2.big", 0);
    BoardFiles->open("data/char/brdps2.big", 0);
    ModelFiles->open("data/char/mdlps2.big", MEMF_FROMTOP);
    markLoadStep("Char Big Files");
    cAppMan::TheAppMan->LoadStep = 6;
    // Give the pads back to the players who are already set up, and show the riders they had chosen.
    for (int i = 0; i < gGameData.countPlayers(); i++) {
        char* slot = gGameData.getSlotIdPointer(i);
        if (slot && *slot >= 0) {
            Inputs[*slot]->Player = i;
            PlayerChoices[i].setShown(findCharacterPlace(gGameData.getRiderId(*slot)));
        }
    }
    // Nobody yet: one player, with Eddie.
    if (gGameData.countPlayers() == 0) {
        gGameData.setupSlot(0, 0, cAppMan::TheAppMan->getFE3D()->getCharacterAt(kCharacterPlace_Eddie));
        setNumPlayers(1);
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        Characters[i] = new ("f3char", 0) cFE3DCharacter(cAppMan::TheAppMan->getFE3D()->getCharacterAt(i));
        Characters[i]->takeLooks(0);
    }
    markLoadStep("cFE3DCharacter");
    cAppMan::TheAppMan->LoadStep = 7;
    Camera = new ("f3caman", 0) cFE3DCameraCombined;
    Scene.addToEnd(Camera);
    markLoadStep("FE Cameras");
    // The riders stand around an axis, each at the place of a platform. The group turns with the rotation.
    cFE3DGroup* characters = new ("f3grp", 0) cFE3DGroup;
    characters->HashName = bxStringHash("char grp");
    characters->setActive(1);
    Scene.addToEnd(characters);
    cFE3DAnimRotate* rotation = new ("f3anrot", 0) cFE3DAnimRotate;
    rotation->HashName = bxStringHash("char");
    rotation->setRange(t3Vector(0.0f, 0.0f, 0.0f), t3Vector(0.0f, 0.0f, 0.0f));
    characters->addToEnd(rotation);
    for (int i = 0; i < RIDER_COUNT; i++) {
        cFE3DGroup* group = new ("f3grp", 0) cFE3DGroup;
        group->HashName = bxStringHash("char");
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
        CharacterOffset = position;
        Characters[i]->Place = i;
        group->addToEnd(Characters[i]);
    }
    markLoadStep("FE Group");
    cAppMan::TheAppMan->LoadStep = 8;
    // The models of the stage that are shown and hidden by their names.
    for (char i = 0; i < RIDER_COUNT; i++) {
        ADD_HIDDEN_MODEL(Scene, "f3MacMartyScrn", kCharacterModelNames[i], kTexFlipSignal_SetTexture);
    }
    {
        cFE3DGeometry geometry;
        geometry.setInstanceByName(kCharacterModelNames[RIDER_COUNT]); // the one of Marty, hidden
        signalInstance(&geometry, kTexFlipSignal_Show, 0.0f);
        geometry.Visible = 0;
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        ADD_HIDDEN_MODEL(Scene, "f3medal", kPlatformModelNames[i], kTexFlipSignal_SetTexture);
    }
    for (int i = 0; i < kNumFEVenues; i++) {
        VenueMovies[i] = new ("f3venmv", 0) cFE3DMovieGeometry;
        VenueMovies[i]->setInstanceByName(kVideoScreenModelNames[i]);
        Scene.addToEnd(VenueMovies[i]);
    }
    for (int i = 0; i < kNumFEVenues; i++) {
        ADD_HIDDEN_MODEL(Scene, "f3medal", kMedalModelNames[i], kTexFlipSignal_Show);
    }
    markLoadStep("FE FX/Geometry");
    if (!Sound) {
        gFrontEndSoundSet ^= 1;
        Sound = new ("fe3dsound", 0) cFE3DSound(static_cast<char>(gFrontEndSoundSet));
        Sound->startMenuMusic();
    }
    markLoadStep("FE Audio");
    cAppMan::TheAppMan->LoadStep = 9;
    switch (gGameData.NextScreen) {
    case NEXT_RIDER_SETUP:
        startFade(cAppMan::TheAppMan->TransitionMan, tRGB(0.0f, 0.0f, 0.0f), 0.0f, 1.0f, 0.5f, GM_BLEND_ALPHA);
        // falls through
    case NEXT_INTRO:
    case NEXT_FRONT_END:
    case NEXT_RACE:
    case NEXT_UNKNOWN_8:
        gpStartState = new ("f3stttl", 0) cFE3DStateTitle;
        break;
    }
    gpStartState->onCreateScreen();
    markLoadStep("FE Entry State");
    mb_default = previousFlags;
    cAppMan::TheAppMan->LoadStep = 10;
}
#undef ADD_HIDDEN_MODEL
#endif

INCLUDE_ASM("fe/fe3dscene", render__5cFE3D);
#ifdef SKIP_ASM
// Draws a frame: the stage and then the texts over it, or only the film while one is shown.
int cFE3D::render()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    if (!Leaving) {
        VideoStreams->render();
    }
    if (Video == 0 && StateStack.OpenStates.last() != 0
        && static_cast<cFE3DState*>(StateStack.OpenStates.last())->getStateType() != kScreen_Video) {
        cAppMan::TheAppMan->TransitionMan->renderFade();
        if (Leaving) {
            return 1;
        }
        graphics->PushDrawState();
        graphics->PushViewport();
        graphics->PushView();
        graphics->SetTextureClamp(GM_CLAMP_REPEAT, GM_CLAMP_REPEAT);
        graphics->SetBlendMode(GM_BLEND_OPAQUE);
        int alphaSort = graphics->GetAlphaSort();
        graphics->SetAlphaSort(GM_ALPHASORT_FIRST, 0);
        graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
        if (gCourseData.Resolver.RefMan.Table != 0) {
            // The stage: the models of the scene, then the course around them.
            tLightMats mats;
            clearLightMats(&mats);
            graphics->SetLightMats(mats);
            graphics->SetDrawLayer(DRAW_LAYER_SCENE);
            Scene.render();
            renderPatches(&gCourseData);
            graphics->drawPatches();
            renderModels(&gCourseData);
            gBucketMan.renderBucket(kBucket_Objects);
            gBucketMan.renderBucket(kBucket_Emitters);
        }
        // The texts and pictures, in the 640 x 480 of the screen.
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_GREATER, 0.08f);
        gShapeRenderer.Depth = 2.0f;
        graphics->SetAlphaSort(GM_ALPHASORT_SECOND, 0);
        Scene.renderText();
        graphics->SetAlphaSort(alphaSort, 0);
        graphics->DrawFrame();
        graphics->PopDrawState();
        graphics->PopViewport();
        graphics->PopView();
    } else {
        if (Video) {
            static_cast<cFE3DStateVideo*>(Video)->showPicture();
        }
        graphics->DrawFrame();
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dscene", update__5cFE3D);
#ifdef SKIP_ASM
void cFE3D::update()
{
    cAppMan::TheAppMan->TransitionMan->update();
    VideoStreams->update();
    if (Leaving) {
        if (Leaving == 1) {
            if (gGameData.IsReplayLoaded == 1) {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) cFELoadFromQuit(1));
            } else if (gGameData.Roster.Mode == kGameModeLesson) {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) cTrickTutorialLoad);
            } else if (NumPlayers == 2) {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) c2PTrackLoad);
            } else {
                cAppMan::getAppMan()->startLoadModule(new ("GameLoad", MEMF_FROMTOP) c1PTrackLoad);
            }
            Leaving = 2;
        }
        gpBXAudio->UpdateAudio(0, 0.02f);
        gpBXAudio->UpdateAudio(0, 0.02f);
        return;
    }
    for (int i = 0; i < 2; i++) {
        readPad(Inputs[i]);
    }
    Scene.update();
    gBucketMan.updateBucket(kBucket_Objects);
    gBucketMan.updateBucket(kBucket_Emitters);
    if (!Video) {
        int pressed = 0;
        for (int i = 0; i < 2; i++) {
            if (isPadConnected(Inputs[i]) && Inputs[i]->Key) {
                pressed = 1;
            }
        }
        if (pressed) {
            IdleFrames = 0;
        } else if (static_cast<cFE3DState*>(StateStack.OpenStates.last())->getStateType() == kScreen_Title
                   && ++IdleFrames > 3600) {
            // Nobody has played for a minute: show the introduction.
            Video = new ("f3dstvid", MEMF_FROMTOP) cFE3DStateVideo;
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
    char variant = gCharacterAnimVariant + gFrontEndSoundSet * 2;
    gCharacterAnimVariant ^= 1;
    return variant;
}
#endif

INCLUDE_ASM("fe/fe3dscene", getCharacterAt__5cFE3Dc);
#ifdef SKIP_ASM
int cFE3D::getCharacterAt(char place)
{
    return kCharacterOrder[place];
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
        gGameData.Roster.Count = gGameData.Options.Settings.MaxBoarders;
        break;
    }
    gGameData.setupRoster();
    Leaving = 1;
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
int cFE3D::findCharacterPlace(char character)
{
    for (char i = 0; i < RIDER_COUNT; i++) {
        if (getCharacterAt(i) == character) {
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
    if (goesToRiderSetup()) {
        state->CtrlBits = 0;
        for (int i = 0; i < 2; i++) {
            if (Inputs[i]->Player == 0) {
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

INCLUDE_ASM("fe/fe3dscene", goesToRiderSetup__5cFE3D);
#ifdef SKIP_ASM
int cFE3D::goesToRiderSetup()
{
    return (gGameData.NextScreen & (NEXT_INTRO | NEXT_FRONT_END)) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dscene", _GLOBAL_$I$D_00347080);

INCLUDE_ASM("fe/fe3dscene", clearPlayer__10cFE3DInput);

INCLUDE_ASM("fe/fe3dscene", _$_10cFE3DInput);

INCLUDE_ASM("fe/fe3dscene", resetIdleTime__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", getMode__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", setMode__5cFE3Di);

INCLUDE_ASM("fe/fe3dscene", getChosenCharacter__5cFE3Di);

INCLUDE_ASM("fe/fe3dscene", setChosenCharacter__5cFE3Dic);
INCLUDE_ASM("fe/fe3dscene", func_00265C20__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", hasTwoPads__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", getCharacterOffset__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", setCharacterOffset__5cFE3DRC8t4Vector);

INCLUDE_ASM("fe/fe3dscene", isRunning__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", isLeaving__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", startLeaving__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", setActivePad__5cFE3Dc);

INCLUDE_ASM("fe/fe3dscene", getActivePad__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", getNumPlayers__5cFE3D);

INCLUDE_ASM("fe/fe3dscene", __5cFE3D);

INCLUDE_RODATA("fe/fe3dscene", _vt$5cFE3D);

INCLUDE_RODATA("fe/fe3dscene", _vt$10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf5cFE3D);

INCLUDE_ASM("fe/fe3dscene", _$_10tFE3DStage);

INCLUDE_ASM("fe/fe3dscene", _$_10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", __tf10cFE3DScene);

INCLUDE_ASM("fe/fe3dscene", func_00265E28);

INCLUDE_ASM("fe/fe3dscene", func_00265E50);

INCLUDE_ASM("fe/fe3dscene", func_00265E90);

INCLUDE_ASM("fe/fe3dscene", func_00265ED0__Fv);
