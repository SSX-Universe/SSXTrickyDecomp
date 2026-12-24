#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "ui/resultsoverlay.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "ai/aimanager.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "sound/bankmanager.h"
#include "camera/camera.h"
#include "main/lessonman.h"
#include "main/game.h"
#include "ai/ai.h"
#endif
#include "common.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "sound/bxaudio.h"
#include "camera/bxcamera.h"
#include "input/input.h"
#include "ai/computer.h"
#include "ai/player.h"
#ifdef SKIP_ASM
#include "main/gamedata.h"
#include "ssort.h"
#endif
#include "realmem.h"
#include "ai/animbank.h"
#include "ui/overlayman.h"
#include "math/eamath.h"
#include "sound/icepick/worldtriggermanager.h"
#include "memclass.h"

INCLUDE_ASM("ai/ai", init__3cAI);
#ifdef SKIP_ASM
void cAI::init()
{
    cBxSortObjNode::ObjNodeSortIndex = 1;
    cBxSortObjNode::ObjNodeNoSortIndex = 1;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    IsRestart = false;
    HasNewEntries = false;
    IsLoading = 0;
    LoadingRider = -1;
    LoadingSlot = -1;
    for (int i = 3; i >= 0; i--) {
        Inputs[i] = 0;
    }
    InitPlayers();
}
#endif

INCLUDE_ASM("ai/ai", stopScriptSpeech__3cAI);
#ifdef SKIP_ASM
void cAI::stopScriptSpeech()
{
    gpBXAudio->StopAISpeech();
    gpBXAudio->PurgeScriptSpeech();
}
#endif

INCLUDE_ASM("ai/ai", loadRaceSounds__3cAI);
#ifdef SKIP_ASM
int cAI::loadRaceSounds()
{
    int count;
    int* list = gRaceLoadList.getSounds(&count);
    if (count == 0) {
        return 0;
    }
    gpBXAudio->InitScriptSpeech();
    for (int i = 0; i < count; i++) {
        gpBXAudio->QueueScriptLine(list[i]);
    }
    return 0;
}

#endif

INCLUDE_ASM("ai/ai", startRaceView__3cAI);
#ifdef SKIP_ASM
void cAI::startRaceView()
{
    const char* view = gRaceLoadList.getViewName();
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript(view, 1);
    startSqueeze(cAppMan::TheAppMan->TransitionMan, 1.0f);
}
#endif

INCLUDE_ASM("ai/ai", checkSkip__3cAI);
#ifdef SKIP_ASM
int cAI::checkSkip()
{
    int pressed = 0;
    for (int i = 0; i < cAppMan::TheAppMan->Pads->NumPads; i++) {
        if (isPadInUse(i) && cAppMan::TheAppMan->Pads->getKey(i)) {
            cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(i);
            int buttons = pad->Buttons & ~pad->LastButtons;
            pad->Key = 0;
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                if (buttons & (PAD_CIRCLE | PAD_START)) {
                    pressed = 1;
                    pad->LastButtons |= pad->Buttons & (PAD_CIRCLE | PAD_START);
                }
            } else {
                if (buttons & (PAD_START | PAD_X)) {
                    pressed = 1;
                    pad->LastButtons |= pad->Buttons & (PAD_START | PAD_X);
                }
            }
            break;
        }
    }
    if (pressed) {
        stopScriptSpeech();
        cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    }
    return pressed;
}
#endif

INCLUDE_ASM("ai/ai", InitPlayers__3cAI);
#ifdef SKIP_ASM
// Creates the pads' inputs, a player or a computer rider for each entry of the roster, and starts the models' loading.
void cAI::InitPlayers()
{
    NumberOfPlayersAllocated = NumberOfComputersAllocated = Unknown84 = NumberOfRidersAllocated = 0;
    for (int i = 0; i < 4; i++) {
        Inputs[i] = new ("Controller", 0) cInput;
    }
    tRaceRoster* roster = gGameData.getRoster();
    for (int i = 0; i < roster->Count; i++) {
        tRosterEntry* entry = &roster->Entries[i];
        if (entry->SlotId < 0) {
            Computers[NumberOfComputersAllocated] = new ("Computer", MEMF_ZERO) cComputer(kBucket_Riders);
            Computers[NumberOfComputersAllocated]->createModelBanks(0);
            Computers[NumberOfComputersAllocated]->setEntry(NumberOfRidersAllocated, entry);
            Boarders[NumberOfRidersAllocated++] = Computers[NumberOfComputersAllocated++];
        } else {
            Inputs[NumberOfPlayersAllocated]->setDefaults(cAppMan::TheAppMan->Pads->GetPad(entry->SlotId));
            Players[NumberOfPlayersAllocated] = new ("Player", MEMF_ZERO) cPlayer(kBucket_Riders);
            Players[NumberOfPlayersAllocated]->createModelBanks(0);
            Players[NumberOfPlayersAllocated]->setEntry(NumberOfRidersAllocated, entry);
            Players[NumberOfPlayersAllocated]->setInput(Inputs[NumberOfPlayersAllocated]);
            Boarders[NumberOfRidersAllocated++] = Players[NumberOfPlayersAllocated++];
        }
    }
    TextureArchive.open("data/char/texps2.big", MEMF_FROMTOP);
    ModelArchive.open("data/char/mdlps2.big", MEMF_FROMTOP);
    BoarderLoad.setArchives(&ModelArchive, 0, &TextureArchive);
}
#endif

INCLUDE_ASM("ai/ai", isPadInUse__3cAIi);
#ifdef SKIP_ASM
int cAI::isPadInUse(int pad)
{
    if (cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->Loaded) {
        return pad == gGameData.ReplayPad;
    }
    tRaceRoster* roster = gGameData.getRoster();
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        tRosterEntry* entry = &roster->Entries[i];
        if (entry->SlotId == pad) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ai", shutdown__3cAI);
#ifdef SKIP_ASM
void cAI::shutdown()
{
    if (CurrentAIStateHandler) {
        CurrentAIStateHandler->OnLoseState(*this);
    }
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        delete Boarders[i];
        Players[i] = 0;
        Computers[i] = 0;
        UnknownB4[i] = 0;
        Boarders[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (Inputs[i]) {
            delete Inputs[i];
        }
        Inputs[i] = 0;
    }
    TextureArchive.close();
    ModelArchive.close();
    gAnimBankMan.reset();
}
#endif

INCLUDE_ASM("ai/ai", resetRace__3cAIii);
#ifdef SKIP_ASM
void cAI::resetRace(int load, int async)
{
    cAppMan::TheAppMan->Game->OverlayMan->hideAll();
    tRaceRoster* roster = gGameData.getRoster();
    IsLoading = 0;
    Tick = 0;
    LoadingRider = -1;
    EventTimer = 0.0f;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    if (load) {
        for (int i = 0; i < roster->Count; i++) {
            Boarders[i]->dropModel(1);
        }
        if (async) {
            LoadingRider = -2;
            IsLoading = 1;
            if (!HasNewEntries && !IsRestart) {
                for (int i = 0; i < roster->Count; i++) {
                    BoarderLoad.createTextures(Boarders[i], 1);
                }
            }
        } else {
            for (int i = 0; i < roster->Count; i++) {
                tBoarderLoadFlags flags;
                flags.setForRace();
                if (HasNewEntries || IsRestart) {
                    BoarderLoad.loadBoarder(Boarders[i], 1, flags);
                } else {
                    BoarderLoad.loadBoarder(Boarders[i], 0, flags);
                }
            }
        }
    }
    seedAIRandom(roster->RandomSeed);
    cEventPath* path = gPaths.getMainPath();
    int offset = (6 - NumberOfRidersAllocated) / 2;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Boarders[i]->clearHighlights();
        Boarders[i]->setPaths(path, gPaths.getStartPath(i + offset));
        Boarders[i]->initAlways();
        cBxCamera* camera = Boarders[i]->getViewCamera();
        if (camera) {
            camera->setRider(Boarders[i]);
        }
    }
    for (int j = 5; j >= 0; j--) {
        IsEyesViewHeld[j] = false;
    }
    if (isLessonMode()) {
        if (load && !async) {
            gAnimBankMan.loadMode(kAnimBanks_Lesson, 1, 0, 0);
        }
        setAIState(AIS_LoadLesson);
    } else {
        checkAllClasses();
        if (load) {
            gAnimBankMan.reset();
            gRaceLoadList.setup(gGameData.getRoster());
            int count;
            int* list = gRaceLoadList.getAnimBanks(&count);
            gAnimBankMan.loadMode(kAnimBanks_Race, async ^ 1, list, count);
        }
        setAIState(AIS_PreRace);
    }
    resetAllEffects();
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI);
#ifdef SKIP_ASM
void cAI::restart()
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(4);
    gGameData.getRoster()->RandomSeed = BXrand();
    IsRestart = true;
    HasNewEntries = false;
    resetRace(0, 0);
}
#endif

INCLUDE_ASM("ai/ai", restartRiders__3cAI);
#ifdef SKIP_ASM
void cAI::restartRiders()
{
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(4);
    gGameData.getRoster()->RandomSeed = BXrand();
    HasNewEntries = true;
    IsRestart = false;
    cBxObjNode* node;
    while ((node = gBucketMan.first(kBucket_Riders)) != 0) {
        gBucketMan.remove(node);
    }
    tRaceRoster* roster = gGameData.getRoster();
    int numComputer = 0;
    int numHuman = 0;
    for (int i = 0; i < roster->Count; i++) {
        tRosterEntry* entry = &roster->Entries[i];
        if (entry->SlotId < 0) {
            Computers[numComputer]->setEntry(i, entry);
            Boarders[i] = Computers[numComputer++];
        } else {
            Players[numHuman]->setEntry(i, entry);
            Boarders[i] = Players[numHuman++];
        }
        gBucketMan.add(Boarders[i]->Handler, kBucket_Riders);
    }
    resetRace(1, 1);
}
#endif

INCLUDE_ASM("ai/ai", startRace__3cAI);
#ifdef SKIP_ASM
void cAI::startRace()
{
    setAIState(AIS_StartRace);
}
#endif

INCLUDE_ASM("ai/ai", finishRace__3cAIi);
#ifdef SKIP_ASM
void cAI::finishRace(int place)
{
    if (cAppMan::TheAppMan->Game->Replay) {
        cAppMan::TheAppMan->Game->Replay->endReplay();
        if (cAppMan::TheAppMan->Game->Replay->Loaded) {
            setAIState(AIS_ReplayEndRace);
            return;
        }
    }
    rankRiders(place);
    setAIState(AIS_EndRace);
}
#endif

INCLUDE_ASM("ai/ai", endLesson__3cAI);
#ifdef SKIP_ASM
void cAI::endLesson()
{
    setAIState(AIS_EndLesson);
}
#endif

INCLUDE_ASM("ai/ai", rankRiders__3cAIi);
#ifdef SKIP_ASM
// Ranks the riders at the end of a race: gives each a time or a score, keeps what each did for the results screen, sorts
// them and records the places. place is the place the player took, or below zero to work the places out.
void cAI::rankRiders(int place)
{
    tRaceResults& results = *gGameData.getResults();
    int i;
    int order[6];
    int scores[6];
    int players[2]; // the riders the players steer
    players[1] = players[0] = -1;
    int count = 0;
    tRaceRoster* roster = &gGameData.Roster;
    if (roster->Mode == kGameModeCircuitRace || roster->Mode == kGameModePracticeRace) {
        for (i = 0; i < NumberOfRidersAllocated; i++) {
            for (int j = 0; j < NumberOfRidersAllocated; j++) {
                if (i != j) {
                    Boarders[i]->updateRelation(Boarders[j]);
                }
            }
        }
        for (i = 0; i < NumberOfRidersAllocated; i++) {
            if (Boarders[i]->Driver == kDriver_Player) {
                players[count++] = i;
            }
        }
        if (count == 2 && gGameData.findEntry(0) != players[0]) {
            int other = players[0];
            players[0] = players[1];
            players[1] = other;
        }
    } else if (roster->Mode == kGameModeCircuitShowoff || roster->Mode == kGameModePracticeShowoff ||
               roster->Mode == kGameModePracticeTimedRace) {
        for (int j = 0; j < gGameData.countPlayers(); j++) {
            players[j] = gGameData.findEntry(j);
        }
    }

    int next = 0; // the next of the times to give out
    for (i = 0; i < NumberOfRidersAllocated; i++) {
        int score = 50000; // the time in hundredths of a second
        cBoarder* rider = Boarders[i];
        // The same record, by two names.
        tRiderResult& stats = reinterpret_cast<tRiderResult&>(rider->RiderMetrix.Totals);
        if (place >= 0) {
            int times[6] = {30000, 32000, 34000, 36000, 38000, 40000};
            tRaceRoster* roster = gGameData.getRoster();
            if (roster->Mode == kGameModeCircuitShowoff || roster->Mode == kGameModePracticeShowoff) {
                // The points of the first, second and third place and of all others, by the course. The first three are its
                // limits for the gold, silver and bronze medal.
                if (roster->Mode == kGameModePracticeShowoff && roster->Course == kVenuePipedream) {
                    if (place == 0) {
                        stats.TotalPoints = 800000;
                    } else if (place == 1) {
                        stats.TotalPoints = 500000;
                    } else if (place == 2) {
                        stats.TotalPoints = 250000;
                    } else {
                        stats.TotalPoints = 0;
                    }
                } else {
                    if (gGameData.getRoster()->Course == kVenueGaribaldi) {
                        if (place == 0) {
                            stats.TotalPoints = 55000;
                        } else if (place == 1) {
                            stats.TotalPoints = 40000;
                        } else if (place == 2) {
                            stats.TotalPoints = 25000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueSnowdream) {
                        if (place == 0) {
                            stats.TotalPoints = 95000;
                        } else if (place == 1) {
                            stats.TotalPoints = 65000;
                        } else if (place == 2) {
                            stats.TotalPoints = 35000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueElysiumAlps) {
                        if (place == 0) {
                            stats.TotalPoints = 225000;
                        } else if (place == 1) {
                            stats.TotalPoints = 150000;
                        } else if (place == 2) {
                            stats.TotalPoints = 75000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueMesablanca) {
                        if (place == 0) {
                            stats.TotalPoints = 225000;
                        } else if (place == 1) {
                            stats.TotalPoints = 150000;
                        } else if (place == 2) {
                            stats.TotalPoints = 75000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueMerquryCity) {
                        if (place == 0) {
                            stats.TotalPoints = 275000;
                        } else if (place == 1) {
                            stats.TotalPoints = 175000;
                        } else if (place == 2) {
                            stats.TotalPoints = 125000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueTokyoMegaplex) {
                        if (place == 0) {
                            stats.TotalPoints = 350000;
                        } else if (place == 1) {
                            stats.TotalPoints = 225000;
                        } else if (place == 2) {
                            stats.TotalPoints = 100000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueAlohaIceJam) {
                        if (place == 0) {
                            stats.TotalPoints = 175000;
                        } else if (place == 1) {
                            stats.TotalPoints = 115000;
                        } else if (place == 2) {
                            stats.TotalPoints = 75000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                    if (gGameData.getRoster()->Course == kVenueAlaska) {
                        if (place == 0) {
                            stats.TotalPoints = 500000;
                        } else if (place == 1) {
                            stats.TotalPoints = 300000;
                        } else if (place == 2) {
                            stats.TotalPoints = 150000;
                        } else {
                            stats.TotalPoints = 0;
                        }
                    }
                }
            } else if (rider->Entry->SlotId < 0) {
                if (place == next) {
                    next++;
                }
                score = times[next++];
            } else if (roster->Mode == kGameModePracticeTimedRace) {
                score = rider->getRaceTime();
            } else {
                score = times[place];
            }
        } else if (rider->FinishTime >= 0 || rider->Entry->SlotId < 0) {
            score = rider->estimateFinishTime();
        } else {
            rider->FinishTime = 0;
        }
        int index = rider->Entry->Index;
        results.FinishTimes[index] = score;
        results.Records[index] = stats;
        if (count == 1) {
            if (i == players[0]) {
                results.Records[index].Relations[0] = RESULT_RELATION_SELF;
                results.Records[index].Relations[1] = RESULT_RELATION_SELF;
            } else {
                results.Records[index].Relations[0] =
                    static_cast<tResultRelation>(Boarders[i]->Slots[players[0]].Relation);
                results.Records[index].AngerBefore[0] = Boarders[i]->Slots[players[0]].StartAnger;
                results.Records[index].AngerAfter[0] = Boarders[i]->Slots[players[0]].Anger;
                results.Records[index].AttackPoints[0] = Boarders[i]->Slots[players[0]].AttackPoints;
                results.Records[index].Relations[1] = RESULT_RELATION_SELF;
            }
        } else if (i == players[0]) {
            results.Records[index].Relations[0] = RESULT_RELATION_SELF;
            results.Records[index].Relations[1] =
                static_cast<tResultRelation>(Boarders[i]->Slots[players[1]].Relation);
            results.Records[index].AngerBefore[1] = Boarders[i]->Slots[players[1]].StartAnger;
            results.Records[index].AngerAfter[1] = Boarders[i]->Slots[players[1]].Anger;
            results.Records[index].AttackPoints[1] = Boarders[i]->Slots[players[1]].AttackPoints;
        } else if (i == players[1]) {
            results.Records[index].Relations[0] =
                static_cast<tResultRelation>(Boarders[i]->Slots[players[0]].Relation);
            results.Records[index].AngerBefore[0] = Boarders[i]->Slots[players[0]].StartAnger;
            results.Records[index].AngerAfter[0] = Boarders[i]->Slots[players[0]].Anger;
            results.Records[index].AttackPoints[0] = Boarders[i]->Slots[players[0]].AttackPoints;
            results.Records[index].Relations[1] = RESULT_RELATION_SELF;
        } else {
            results.Records[index].Relations[0] =
                static_cast<tResultRelation>(Boarders[i]->Slots[players[0]].Relation);
            results.Records[index].AngerBefore[0] = Boarders[i]->Slots[players[0]].StartAnger;
            results.Records[index].AngerAfter[0] = Boarders[i]->Slots[players[0]].Anger;
            results.Records[index].AttackPoints[0] = Boarders[i]->Slots[players[0]].AttackPoints;
            results.Records[index].Relations[1] =
                static_cast<tResultRelation>(Boarders[i]->Slots[players[1]].Relation);
            results.Records[index].AngerBefore[1] = Boarders[i]->Slots[players[1]].StartAnger;
            results.Records[index].AngerAfter[1] = Boarders[i]->Slots[players[1]].Anger;
            results.Records[index].AttackPoints[1] = Boarders[i]->Slots[players[1]].AttackPoints;
        }
        if (gGameData.Roster.Mode != kGameModePracticeFreeride) {
            if (i == players[0]) {
                gGameData.updateRiderRecords(gGameData.getRiderId(gGameData.getSlotId(0)), stats,
                                         gGameData.Roster.Course);
            }
            if (gGameData.countPlayers() == 2 && i == players[1]) {
                gGameData.updateRiderRecords(gGameData.getRiderId(gGameData.getSlotId(1)), stats,
                                         gGameData.Roster.Course);
            }
        }
        order[i] = i;
        switch (roster->Mode) {
        case kGameModePracticeShowoff:
        case kGameModeCircuitShowoff:
            scores[i] = stats.TotalPoints;
            break;
        case kGameModeLesson:
            scores[i] = i;
            break;
        default:
            scores[i] = -score;
            break;
        }
    }
    if (roster->Mode == kGameModeCircuitRace) {
        gGameData.keepRiderRelations();
    }
    SORT_shell(NumberOfRidersAllocated, scores, order);
    for (i = 0; i < NumberOfRidersAllocated; i++) {
        results.Order[i] = order[Boarders[i]->Entry->Index];
        if (place >= 0) {
            Boarders[results.Order[i]]->RaceRanking = i;
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", startModeScripts__3cAI);
#ifdef SKIP_ASM
void cAI::startModeScripts()
{
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeFreeride:
    case kGameModeLesson:
    case kGameModeDemo:
    default:
        restartScript("FreerideMode");
        break;
    case kGameModePracticeKnockdown:
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModePracticeTimedRace:
    case kGameModeTest:
        restartScript("RaceMode");
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        restartScript("ShowoffMode");
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", setAIState__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::setAIState(tAIState state)
{
    if (state != CurrentAIState) {
        PreviousAIState = CurrentAIState;
        PreviousAIStateHandler = CurrentAIStateHandler;
        forceAIState(state);
    }
}
#endif

INCLUDE_ASM("ai/ai", forceAIState__3cAI8tAIState);
#ifdef SKIP_ASM
void cAI::forceAIState(tAIState state)
{
    switch (state) {
    case AIS_PreRace:
        CurrentAIState = AIS_PreRace;
        AIStateName = "PreRace";
        CurrentAIStateHandler = &PreRaceHandler;
        break;
    case AIS_StartRace:
        CurrentAIState = AIS_StartRace;
        AIStateName = "StartRace";
        CurrentAIStateHandler = &StartRaceHandler;
        break;
    case AIS_Countdown:
        CurrentAIState = AIS_Countdown;
        AIStateName = "Countdown";
        CurrentAIStateHandler = &CountdownHandler;
        break;
    case AIS_Race:
        CurrentAIState = AIS_Race;
        AIStateName = "Race";
        CurrentAIStateHandler = &RaceHandler;
        break;
    case AIS_EndRace:
        CurrentAIState = AIS_EndRace;
        AIStateName = "EndRace";
        CurrentAIStateHandler = &EndRaceHandler;
        break;
    case AIS_LoadLesson:
        CurrentAIState = AIS_LoadLesson;
        AIStateName = "LoadLesson";
        CurrentAIStateHandler = &LoadLessonHandler;
        break;
    case AIS_PreLesson:
        CurrentAIState = AIS_PreLesson;
        AIStateName = "PreLesson";
        CurrentAIStateHandler = &PreLessonHandler;
        break;
    case AIS_RestartLesson:
        CurrentAIState = AIS_RestartLesson;
        AIStateName = "RestartLesson";
        CurrentAIStateHandler = &RestartLessonHandler;
        break;
    case AIS_SelectLesson:
        CurrentAIState = AIS_SelectLesson;
        AIStateName = "SelectLesson";
        CurrentAIStateHandler = &SelectLessonHandler;
        break;
    case AIS_EndLesson:
        CurrentAIState = AIS_EndLesson;
        AIStateName = "EndLesson";
        CurrentAIStateHandler = &EndLessonHandler;
        break;
    case AIS_ReplayEndRace:
        CurrentAIState = AIS_ReplayEndRace;
        AIStateName = "ReplayEndRace";
        CurrentAIStateHandler = &ReplayEndRaceHandler;
        break;
    default:
        CurrentAIStateHandler = 0;
        AIStateName = 0;
        CurrentAIState = AIS_Null;
        break;
    }
}
#endif

INCLUDE_ASM("ai/ai", update__3cAI);
#ifdef SKIP_ASM
void cAI::update()
{
    if (PreviousAIState != CurrentAIState) {
        if (PreviousAIStateHandler != 0) {
            PreviousAIStateHandler->OnLoseState(*this);
        }
        CurrentAIStateHandler->OnGainState(*this);
        PreviousAIStateHandler = 0;
        PreviousAIState = CurrentAIState;
    }
    CurrentAIStateHandler->OnUpdate(*this);
    Tick++;
}
#endif

INCLUDE_ASM("ai/ai", writeToReplayFrame__3cAIP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAI::writeToReplayFrame(cBxReplayFrame* data)
{
    cAIState* state = this;
    state->StateSize = sizeof(cAIState);
    state->StateMarker = kStateMarker_AI;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAIState));
    data->writeSortIndices();
}
#endif

INCLUDE_ASM("ai/ai", readFromReplayFrame__3cAIP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAI::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAIState*>(this)), sizeof(cAIState));
    data->readSortIndices();
    tAIState state = CurrentAIState;
    forceAIState(PreviousAIState);
    PreviousAIStateHandler = CurrentAIStateHandler;
    forceAIState(state);
}
#endif

INCLUDE_ASM("ai/ai", hasCountdown__3cAI);
#ifdef SKIP_ASM
int cAI::hasCountdown()
{
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Course == kVenueUntracked) {
        return 0;
    }
    int mode = roster->Mode;
    return mode == kGameModePracticeRace || mode == kGameModePracticeTimedRace || mode == kGameModeCircuitRace ||
           mode == kGameModePracticeShowoff || mode == kGameModeCircuitShowoff || mode == kGameModePracticeKnockdown ||
           mode == kGameModeTest;
}
#endif

INCLUDE_ASM("ai/ai", resetAllEffects__3cAI);
#ifdef SKIP_ASM
void cAI::resetAllEffects()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Boarders[i]->resetEffects();
    }
}
#endif

INCLUDE_ASM("ai/ai", updateModelLoad__3cAI);
#ifdef SKIP_ASM
// Loads the riders' models one after the other, and shows the loading overlay meanwhile.
void cAI::updateModelLoad()
{
    if (IsLoading == 0) {
        return;
    }
    bool idle = true;
    bool busy = false;
    if (LoadingRider == -2) {
        LoadingRider = 0;
        tBoarderLoadFlags flags;
        flags.setForRace();
        LoadingSlot = BoarderLoad.startLoad(Boarders[LoadingRider], 1, flags);
    }
    if (LoadingSlot >= 0) {
        busy = true;
        if (!BoarderLoad.isLoaded(LoadingSlot)) {
            idle = false;
        } else if (LoadingRider >= 0) {
            BoarderLoad.finishLoad(LoadingSlot);
            BoarderLoad.cancel(LoadingSlot);
            LoadingRider++;
            if (LoadingRider < NumberOfRidersAllocated) {
                idle = false;
                tBoarderLoadFlags flags;
                flags.setForRace();
                LoadingSlot = BoarderLoad.startLoad(Boarders[LoadingRider], 1, flags);
            } else {
                LoadingRider = -1;
                LoadingSlot = -1;
            }
        }
    }
    int animations = gAnimBankMan.isLoaded();
    bool sounds = gpBXAudio->IsScriptLineReady();
    if (animations != 0 && idle && sounds) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayPopAsyncLoad, -1);
        if (busy && LoadingSlot >= 0) {
            BoarderLoad.isLoaded(LoadingSlot);
            BoarderLoad.finishLoad(LoadingSlot);
            BoarderLoad.cancel(LoadingSlot);
            LoadingSlot = -1;
        }
        IsLoading = 0;
    } else {
        cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayPopAsyncLoad, -1);
    }
}
#endif

INCLUDE_ASM("ai/ai", isBeginner__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
int cPreRaceHandler::isBeginner(cAI& ai)
{
    for (int i = 0; i < ai.NumberOfPlayersAllocated; i++) {
        if (gGameData.getRank(ai.Players[i]->Entry->SlotId) >= 8) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnGainState(cAI& ai)
{
    cAppMan::TheAppMan->Game->OverlayMan->hideAll();
    cAppMan::TheAppMan->Game->useOneView();
    if (ai.IsRestart) {
        State = kPreRace_EndScenes;
    } else if (ai.HasNewEntries) {
        State = kPreRace_CameraPreLoad;
        gWorldTriggerManager->MonitorTriggers(false, false);
        gWorldTriggerManager->MonitorTriggers(true, true);
    } else {
        State = kPreRace_LoadedScene;
        for (int i = 0; i < gGameData.countPlayers(); i++) {
            tPlayerSlot* slot = reinterpret_cast<tPlayerSlot*>(gGameData.getSlotIdPointer(i));
            gGameData.countRide(slot->Setup.Rider, gGameData.Roster.Course);
        }
        gWorldTriggerManager->MonitorTriggers(false, false);
    }
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
    if (!ai.hasCountdown()) {
        restartScript("NoCountdown");
    }
    ai.startModeScripts();
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnUpdate(cAI& ai)
{
    ai.updateModelLoad();
    if (State == kPreRace_CameraPreLoad) {
        cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
        cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
        State = kPreRace_PreLoading;
    }
    if (State == kPreRace_PreLoading && !ai.IsLoading) {
        State = kPreRace_LoadedScene;
    }
    if (State == kPreRace_LoadedScene) {
        if (gGameData.Roster.Modes[kRaceLoadMode_Loaded].View == RACEVIEW_NONE) {
            State = kPreRace_CourseScene;
        } else {
            gRaceLoadList.setMode(kRaceLoadMode_Loaded);
            if (ai.loadRaceSounds()) {
                State = kPreRace_LoadedSceneLoading;
            } else {
                State = kPreRace_LoadedSceneStart;
            }
        }
    }
    if (State == kPreRace_LoadedSceneLoading && !ai.IsLoading) {
        State = kPreRace_LoadedSceneStart;
    }
    if (State == kPreRace_LoadedSceneStart) {
        gWorldTriggerManager->MonitorTriggers(true, true);
        ai.startRaceView();
        State = kPreRace_LoadedScenePlaying;
    }
    if (State == kPreRace_LoadedScenePlaying) {
        if (!cAppMan::TheAppMan->Game->getView(0)->Camera->isScriptPlaying() || ai.checkSkip()) {
            State = kPreRace_CourseScene;
        }
    }
    if (State == kPreRace_CourseScene) {
        gWorldTriggerManager->MonitorTriggers(true, true);
        if (gGameData.Roster.Modes[kRaceLoadMode_Course].View == RACEVIEW_NONE) {
            State = kPreRace_GateScene;
        } else {
            gRaceLoadList.setMode(kRaceLoadMode_Course);
            if (ai.loadRaceSounds()) {
                State = kPreRace_CourseSceneLoading;
            } else {
                State = kPreRace_CourseSceneStart;
            }
        }
    }
    if (State == kPreRace_CourseSceneLoading && !ai.IsLoading) {
        State = kPreRace_CourseSceneStart;
    }
    if (State == kPreRace_CourseSceneStart) {
        ai.startRaceView();
        State = kPreRace_CourseScenePlaying;
    }
    if (State == kPreRace_CourseScenePlaying) {
        if (!cAppMan::TheAppMan->Game->getView(0)->Camera->isScriptPlaying()) {
            State = kPreRace_GateScene;
        } else if (ai.checkSkip()) {
            State = kPreRace_PutAtGate;
        }
    }
    if (State == kPreRace_GateScene) {
        if (gGameData.Roster.Modes[kRaceLoadMode_Gate].View == RACEVIEW_NONE) {
            State = kPreRace_PutAtGate;
        } else {
            for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
                ai.Boarders[i]->initAlways();
            }
            gRaceLoadList.setMode(kRaceLoadMode_Gate);
            if (ai.loadRaceSounds()) {
                State = kPreRace_GateSceneLoading;
            } else {
                State = kPreRace_GateSceneStart;
            }
        }
    }
    if (State == kPreRace_GateSceneLoading && !ai.IsLoading) {
        State = kPreRace_GateSceneStart;
    }
    if (State == kPreRace_GateSceneStart) {
        ai.startRaceView();
        State = kPreRace_GateScenePlaying;
    }
    if (State == kPreRace_GateScenePlaying) {
        if (!cAppMan::TheAppMan->Game->getView(0)->Camera->isScriptPlaying() || ai.checkSkip()) {
            State = kPreRace_PutAtGate;
        }
    }
    if (State == kPreRace_PutAtGate) {
        cAppMan::TheAppMan->TransitionMan->startRestore(1.0f);
        int countdown = ai.hasCountdown();
        for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
            ai.Boarders[i]->putAtGate(countdown);
        }
        if (ai.IsLoading) {
            State = kPreRace_PutAtGateLoading;
        } else if (isBeginner(ai)) {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayHelpRace, -1);
            State = kPreRace_Help;
        } else if (gGameData.Roster.Mode == kGameModePracticeFreeride) {
            State = kPreRace_EndScenes;
        } else {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayNextRace, -1);
            State = kPreRace_NextRace;
        }
    }
    if (State == kPreRace_PutAtGateLoading && !ai.IsLoading) {
        if (isBeginner(ai)) {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayHelpRace, -1);
            State = kPreRace_Help;
        } else if (gGameData.Roster.Mode == kGameModePracticeFreeride) {
            State = kPreRace_EndScenes;
        } else {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayNextRace, -1);
            State = kPreRace_NextRace;
        }
    }
    if (State == kPreRace_Help && ai.checkSkip()) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayHelpRace, -1);
        if (gGameData.Roster.Mode == kGameModePracticeFreeride) {
            State = kPreRace_EndScenes;
        } else {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayNextRace, -1);
            State = kPreRace_NextRace;
        }
    }
    if (State == kPreRace_NextRace && ai.checkSkip()) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayHelpRace, -1);
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayNextRace, -1);
        State = kPreRace_EndScenes;
    }
    if (State == kPreRace_EndScenes) {
        gpBXAudio->EndPreraceAmbience();
        gWorldTriggerManager->MonitorTriggers(true, false);
        if (ai.IsLoading) {
            State = kPreRace_EndScenesLoading;
        } else {
            State = kPreRace_StartRace;
        }
    }
    if (State == kPreRace_EndScenesLoading && !ai.IsLoading) {
        State = kPreRace_StartRace;
    }
    if (State == kPreRace_StartRace) {
        cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
        ai.stopScriptSpeech();
        int countdown = ai.hasCountdown();
        for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
            ai.Boarders[i]->putAtGate(countdown);
        }
        ai.startRace();
        State = kPreRace_Done;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    cAppMan::TheAppMan->Game->restoreViews();
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnGainState(cAI& ai)
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (replay) {
        replay->startRace();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnUpdate(cAI& ai)
{
    ai.setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnLoseState(cAI& ai)
{
    if (!ai.hasCountdown()) {
        restartScript("NoCountdown");
        ai.startModeScripts();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnGainState(cAI& ai)
{
    int countdown = ai.hasCountdown();
    if (countdown) {
        restartScript("StartCountdown");
        ai.startModeScripts();
        if (!ai.isLessonMode()) {
            ai.EventTimer = -300.0f; // goes up by 2 a tick, with a beep every 60
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayCountdown, -1);
        }
    }
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->waitAtGate(countdown);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnUpdate(cAI& ai)
{
    ai.EventTimer += 2.0f;
    if (ai.EventTimer >= 0.0f) {
        ai.setAIState(AIS_Race);
        if (ai.hasCountdown()) {
            restartScript("EndCountdown");
            ai.startModeScripts();
        }
        cReplay* replay = cAppMan::TheAppMan->Game->Replay;
        if (!replay || !replay->isPlayback()) {
            gpBXAudio->StartEvent();
        }
    } else {
        cReplay* replay = cAppMan::TheAppMan->Game->Replay;
        if (!replay || !replay->isPlayback()) {
            if (EA::Math::floatToInt(ai.EventTimer) % 60 == 0) {
                gpBXAudio->CountdownBeep();
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cRaceHandler::OnGainState(cAI& ai)
{
    int i;
    for (i = 5; i >= 0; i--) {
        ai.IsEyesViewHeld[i] = false;
    }
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode == kGameModePracticeShowoff || roster->Mode == kGameModeCircuitShowoff) {
        tVenueRecord* venue = &gVenueRecords[roster->Course];
        ai.EventTimer = venue->ShowoffTime / 100.0f;
    } else {
        ai.EventTimer = 0.0f;
    }
    for (i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->launchFromGate();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cRaceHandler::OnUpdate(cAI& ai)
{
    for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
        ai.Boarders[i]->updateBoost();
    }
    UpdateGroupAI(ai);
    UpdateRankingPlacement(ai);
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        ai.EventTimer -= 1.0f / 60.0f;
        bool expired = ai.EventTimer <= 0.0f;
        bool racing = false;
        if (expired) {
            ai.EventTimer = 0.0f;
            for (int i = 0; i < ai.NumberOfRidersAllocated; i++) {
                bool finished = ai.Boarders[i]->FinishTime >= 0;
                if (!finished) {
                    racing = true;
                }
                ai.Boarders[i]->doFinishEvent();
            }
        }
        if (racing) {
            gpBXAudio->SayTimeUp();
        }
    } else {
        ai.EventTimer += 1.0f / 60.0f;
    }
    if (!cAppMan::TheAppMan->Game->LessonMan) {
        int finished = 1;
        if (ai.NumberOfPlayersAllocated > 0) {
            for (int i = 0; i < ai.NumberOfPlayersAllocated && finished; i++) {
                finished = ai.Players[i]->hasFinishedWaiting();
            }
        } else {
            for (int i = 0; i < ai.NumberOfRidersAllocated && finished; i++) {
                finished = ai.Boarders[i]->hasFinishedWaiting();
            }
        }
        if (finished) {
            gpBXAudio->DuckToStream(0, 0.65f);
            ai.finishRace(-1);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", updateEyesView__3cAI);
#ifdef SKIP_ASM
#include "main/lessonman.h"
#include "replay/replay.h"

void cAI::updateEyesView()
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game->AI->CurrentAIState != AIS_Race || (game->Replay && game->Replay->isPlayback())) {
        return;
    }
    for (int i = 0; i < NumberOfPlayersAllocated; i++) {
        cPlayer* player = Players[i];
        if (IsEyesViewHeld[i] && player->Input->isExact(kIS_CameraReverse)) {
            player->getViewCamera()->setEyesView(1);
        } else {
            IsEyesViewHeld[i] = player->Input->isExactPressed(kIS_CameraReverse);
            player->getViewCamera()->setEyesView(0);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", endRaceGoOn__3cAI);
#ifdef SKIP_ASM
void cAI::endRaceGoOn()
{
    EndRaceHandler.goOn(*this);
}
#endif

INCLUDE_ASM("ai/ai", endRestartSameRace__3cAI);
#ifdef SKIP_ASM
void cAI::endRestartSameRace()
{
    EndRaceHandler.restartSameRace(*this);
}
#endif

INCLUDE_ASM("ai/ai", endRestart__3cAI);
#ifdef SKIP_ASM
void cAI::endRestart()
{
    EndRaceHandler.restart(*this);
}
#endif

INCLUDE_ASM("ai/ai", endWatchReplay__3cAI);
#ifdef SKIP_ASM
void cAI::endWatchReplay()
{
    EndRaceHandler.watchReplay(*this);
}
#endif

INCLUDE_ASM("ai/ai", restartSameRace__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::restartSameRace(cAI& ai)
{
    cAppMan::TheAppMan->Game->Replay->stopAutoReplay();
    Step = kEndRace_Restart;
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/ai", restart__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::restart(cAI& ai)
{
    cAppMan::TheAppMan->Game->Replay->stopAutoReplay();
    gGameData.clearAllNew();
    gGameData.setupRoster();
    restartRace(cAppMan::TheAppMan->Game);
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/ai", watchReplay__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::watchReplay(cAI& ai)
{
    cAppMan::TheAppMan->Game->Replay->stopAutoReplay();
    Step = kEndRace_WatchReplay;
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/ai", goOn__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::goOn(cAI& ai)
{
    Step = kEndRace_GoOn;
    cAppMan::TheAppMan->Game->Replay->stopAutoReplay();
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
    gGameData.chooseNextScreen();
    if (gGameData.NextScreen == NEXT_RACE) {
        restartRace(cAppMan::TheAppMan->Game);
    } else {
        cAppMan::TheAppMan->Game->IsLeaving = 1;
    }
}
#endif

#include "ui/replayoverlay.h"
#include "main/raceprogress.h"

INCLUDE_ASM("ai/ai", OnGainState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnGainState(cAI& ai)
{
    clearTargets(ai);
    cAppMan::TheAppMan->Game->showLeaderFirst();
    cAppMan::TheAppMan->Game->useOneView();
    gGameData.endRace();
    int player = gGameData.Roster.OpeningEntry;
    Step = kEndRace_RivalScene;
    FirstScene = kRaceLoadMode_None;
    SecondScene = kRaceLoadMode_None;
    // The rival who has gone after the player most, or whom the player has gone after most, if it was worth 3 points or more.
    int attacker = -1;
    int target = -1;
    int mostPoints = 2;
    int rival = 0;
    for (int i = 0; i < gGameData.Roster.Count; i++) {
        if (i != player) {
            if (ai.Boarders[i]->Slots[player].AttackPoints > mostPoints) {
                mostPoints = ai.Boarders[i]->Slots[player].AttackPoints;
                attacker = rival;
                target = -1;
            } else if (ai.Boarders[player]->Slots[i].AttackPoints > mostPoints) {
                mostPoints = ai.Boarders[player]->Slots[i].AttackPoints;
                attacker = -1;
                target = rival;
            }
            rival++;
        }
    }
    switch (attacker) {
    case 0:
        FirstScene = kRaceLoadMode_RivalVsPlayer0;
        break;
    case 1:
        FirstScene = kRaceLoadMode_RivalVsPlayer1;
        break;
    case 2:
        FirstScene = kRaceLoadMode_RivalVsPlayer2;
        break;
    case 3:
        FirstScene = kRaceLoadMode_RivalVsPlayer3;
        break;
    case 4:
        FirstScene = kRaceLoadMode_RivalVsPlayer4;
        break;
    }
    switch (target) {
    case 0:
        FirstScene = kRaceLoadMode_PlayerVsRival0;
        break;
    case 1:
        FirstScene = kRaceLoadMode_PlayerVsRival1;
        break;
    case 2:
        FirstScene = kRaceLoadMode_PlayerVsRival2;
        break;
    case 3:
        FirstScene = kRaceLoadMode_PlayerVsRival3;
        break;
    case 4:
        FirstScene = kRaceLoadMode_PlayerVsRival4;
        break;
    }
    cBoarder* rider = ai.Boarders[player];
    switch (gGameData.getRoster()->Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        if (getShowoffMedal(rider->RiderMetrix.Totals.TotalPoints, gGameData.Roster.Course) == kMedalNone) {
            SecondScene = kRaceLoadMode_Lose;
        } else {
            SecondScene = kRaceLoadMode_Win;
        }
        break;
    case kGameModePracticeTimedRace:
        if (rider->RaceRanking == 0
            && static_cast<float>(rider->FinishTime) < static_cast<float>(gGameData.getRoster()->TimeToBeat)) {
            SecondScene = kRaceLoadMode_Win;
        } else {
            SecondScene = kRaceLoadMode_Lose;
        }
        break;
    default:
        if (rider->RaceRanking < (gGameData.Roster.Count + 1) / 2) {
            SecondScene = kRaceLoadMode_Win;
        } else {
            SecondScene = kRaceLoadMode_Lose;
        }
        break;
    }
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode == kGameModeCircuitRace) {
        gGameData.addRaceTime(gGameData.getRiderId(gGameData.getSlotId(0)),
            roster->Course, rider->FinishTime);
    } else if (roster->Mode == kGameModeCircuitShowoff) {
        gGameData.addShowoffScore(gGameData.getRiderId(gGameData.getSlotId(0)),
            roster->Course, rider->RiderMetrix.Totals.TotalPoints);
    }
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayHUD, -1);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayPopFinish, -1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
    for (int i = 0; i < gGameData.Roster.Count; i++) {
        ai.Boarders[i]->stopRider();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnUpdate(cAI& ai)
{
    ai.EventTimer += 1.0f / 60.0f;
    ai.updateModelLoad();
    if (Step == kEndRace_RivalScene) {
        if (FirstScene == kRaceLoadMode_None || gGameData.Roster.Modes[FirstScene].View == RACEVIEW_NONE) {
            Step = kEndRace_ResultScene;
        } else {
            gRaceLoadList.setMode(FirstScene);
            if (ai.loadRaceSounds()) {
                Step = kEndRace_RivalSceneLoading;
            } else {
                Step = kEndRace_RivalSceneStart;
            }
        }
    }
    if (Step == kEndRace_RivalSceneLoading && !ai.IsLoading) {
        Step = kEndRace_RivalSceneStart;
    }
    if (Step == kEndRace_RivalSceneStart) {
        ai.startRaceView();
        Step = kEndRace_RivalScenePlaying;
    }
    if (Step == kEndRace_RivalScenePlaying) {
        if (!cAppMan::TheAppMan->Game->getView(0)->Camera->isScriptPlaying()) {
            Step = kEndRace_ResultScene;
        } else if (ai.checkSkip()) {
            Step = kEndRace_ShowResults;
        }
    }
    if (Step == kEndRace_ResultScene) {
        if (SecondScene == kRaceLoadMode_None || gGameData.Roster.Modes[SecondScene].View == RACEVIEW_NONE) {
            Step = kEndRace_ShowResults;
        } else {
            gRaceLoadList.setMode(SecondScene);
            if (ai.loadRaceSounds()) {
                Step = kEndRace_ResultSceneLoading;
            } else {
                Step = kEndRace_ResultSceneStart;
            }
        }
    }
    if (Step == kEndRace_ResultSceneLoading && !ai.IsLoading) {
        Step = kEndRace_ResultSceneStart;
    }
    if (Step == kEndRace_ResultSceneStart) {
        ai.startRaceView();
        Step = kEndRace_ResultScenePlaying;
    }
    if (Step == kEndRace_ResultScenePlaying) {
        if (!cAppMan::TheAppMan->Game->getView(0)->Camera->isScriptPlaying() || ai.checkSkip()) {
            Step = kEndRace_ShowResults;
        }
    }
    if (Step == kEndRace_ShowResults && !cAppMan::TheAppMan->Game->Replay->AutoReplay) {
        cReplayOverlay* overlay
            = cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay();
        if (!overlay->cBackdropOverlay::WasShown) {
            cAppMan::TheAppMan->TransitionMan->startRestore(1.0f);
            ai.stopScriptSpeech();
            if (gBeatenRecords[0].Rider >= 0) {
                cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayHiScoreRecord, -1);
            } else {
                int count = 0;
                tPrize* prizes = gPrizes;
                for (int i = 0; i < gNumPrizes; i++) {
                    if (prizes[i].Kind != PRIZE_KIND_MEDAL) {
                        count++;
                    }
                }
                if (count) {
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayUnlocked, -1);
                } else {
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayRaceResults, -1);
                }
            }
            cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
            cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("PreLoad", 1);
            if (ai.IsLoading) {
                Step = kEndRace_ResultsLoading;
            } else {
                Step = kEndRace_AutoReplay;
            }
        }
    }
    if (Step == kEndRace_ResultsLoading && !ai.IsLoading) {
        Step = kEndRace_AutoReplay;
    }
    if (Step == kEndRace_AutoReplay && !cAppMan::TheAppMan->Game->Replay->AutoReplay) {
        cAppMan::TheAppMan->Game->Replay->startAutoReplay();
    }
    if (Step == kEndRace_WatchReplay && !ai.IsLoading) {
        cOverlayMan* overlays = cAppMan::TheAppMan->Game->OverlayMan;
        overlays->hideOverlay(kOverlayRaceResults, -1);
        overlays->showOverlay(kOverlayReplay, -1);
        overlays->getReplayOverlay()->NextOverlay = kOverlayRaceResults;
        overlays->getReplayOverlay()->setState(1);
        cAppMan::TheAppMan->Game->getView(0)->Camera->stopScript(1);
        Step = kEndRace_AutoReplay;
    }
    if (Step == kEndRace_Restart) {
        if (ai.IsLoading) {
            return;
        }
        cAppMan::TheAppMan->Game->restart();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/ai", update__6cPreAI);
#ifdef SKIP_ASM
void cPreAI::update()
{
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        cAppMan::TheAppMan->Game->getRider(i)->expireAnimation();
    }
}
#endif

INCLUDE_ASM("ai/ai", update__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::update()
{
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        cBoarder* boarder = cAppMan::TheAppMan->Game->getRider(i);
        boarder->updateAnimation();
        if (boarder->Model.Loaded) {
            boarder->updateSkeleton();
        }
        boarder->updateCollideInfo();
        boarder->PrevGridCell = boarder->GridCell;
    }
    cAppMan::TheAppMan->Game->AI->updateEyesView();
}
#endif

INCLUDE_ASM("ai/ai", poseRiders__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::poseRiders()
{
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        cBoarder* boarder = cAppMan::TheAppMan->Game->getRider(i);
        if (boarder->Model.Loaded) {
            boarder->RiderAnim.setupAnimation();
            boarder->updateSkeleton();
        }
        boarder->updateCollideInfo();
        boarder->PrevGridCell = boarder->GridCell;
    }
    cAppMan::TheAppMan->Game->OverlapMan->sortEdges();
    cAppMan::TheAppMan->Game->OverlapMan->sortPairs();
}
#endif

INCLUDE_ASM("ai/ai", isLessonMode__3cAI);
#ifdef SKIP_ASM
bool cAI::isLessonMode()
{
    return gGameData.Roster.Mode == kGameModeLesson;
}
#endif

INCLUDE_ASM("ai/ai", getPlayerByPad__3cAIi);
#ifdef SKIP_ASM
cPlayer* cAI::getPlayerByPad(int pad)
{
    cPlayer* found = Players[0];
    for (int i = 0; i < NumberOfPlayersAllocated; i++) {
        if (Players[i]->Entry->SlotId == pad) {
            found = Players[i];
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("ai/ai", _GLOBAL_$I$init__3cAI);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Descriptive names: four more colours.
static tRGB Magenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB Purple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB Blue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB Navy = tRGB(0.0f, 0.0f, 0.5f);
#endif

// The rest is inline in ai/aimanager.h.
INCLUDE_ASM("ai/ai", _$_7cPostAI);

INCLUDE_ASM("ai/ai", __7cPostAIi);

INCLUDE_ASM("ai/ai", __tf7cPostAI);

INCLUDE_ASM("ai/ai", _$_6cPreAI);

INCLUDE_ASM("ai/ai", __6cPreAIi);

INCLUDE_ASM("ai/ai", __tf6cPreAI);

INCLUDE_ASM("ai/ai", func_00114BA8__3cAI);

INCLUDE_ASM("ai/ai", func_00114BB8__3cAI);

INCLUDE_ASM("ai/ai", func_00114BC8__3cAI);

INCLUDE_ASM("ai/ai", getEventTimer__3cAI);

INCLUDE_ASM("ai/ai", getAITick__3cAI);

INCLUDE_ASM("ai/ai", getAIStateName__3cAI);

INCLUDE_ASM("ai/ai", getAIState__3cAI);

INCLUDE_ASM("ai/ai", __3cAIi);

INCLUDE_ASM("ai/ai", __tf3cAI);

INCLUDE_ASM("ai/ai", _$_3cAI);

INCLUDE_ASM("ai/ai", __tf15cEndRaceHandler);

INCLUDE_ASM("ai/ai", __tf12cRaceHandler);

INCLUDE_ASM("ai/ai", __tf17cStartRaceHandler);

INCLUDE_ASM("ai/ai", __tf17cCountdownHandler);

INCLUDE_ASM("ai/ai", __tf15cPreRaceHandler);

INCLUDE_ASM("ai/ai", OnLoseState__15cAIStateHandlerR3cAI);

INCLUDE_ASM("ai/ai", __tf15cAIStateHandler);

INCLUDE_ASM("ai/ai", keepRiderRelations__9cGameData);

INCLUDE_ASM("ai/ai", __builtin_delete);

INCLUDE_ASM("ai/ai", __tf8cAIState);

INCLUDE_ASM("ai/ai", OnUpdate__21cReplayEndRaceHandlerR3cAI);

INCLUDE_ASM("ai/ai", OnGainState__21cReplayEndRaceHandlerR3cAI);

INCLUDE_ASM("ai/ai", func_00115048);

INCLUDE_ASM("ai/ai", OnUpdate__20cSelectLessonHandlerR3cAI);

INCLUDE_ASM("ai/ai", OnLoseState__20cSelectLessonHandlerR3cAI);

INCLUDE_ASM("ai/ai", OnGainState__20cSelectLessonHandlerR3cAI);

INCLUDE_ASM("ai/ai", __tf20cSelectLessonHandler);
