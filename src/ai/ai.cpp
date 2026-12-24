#ifdef SKIP_ASM
#pragma implementation "ai.h"
#pragma implementation "aimanager.h"
#endif
#include "common.h"
#include "ai/ai.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "input/input.h"
#include "ai/computer.h"
#include "ai/player.h"
#ifdef SKIP_ASM
#include "ai/boarder.h"
#include "main/gamedata.h"
#include "ssort.h"
#endif
#include "realmem.h"
#include "ai/animbank.h"
#include "ui/overlayman.h"
#include "bx/appman.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "sound/icepick/worldtriggermanager.h"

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
    UnknownDC = 0;
    UnknownE0 = 0;
    Unknown4F8 = 0;
    Unknown4FC = -1;
    Unknown500 = -1;
    for (int i = 3; i >= 0; i--) {
        Unknown6C[i] = 0;
    }
    InitPlayers();
}
#endif

INCLUDE_ASM("ai/ai", func_00110980__3cAI);
#ifdef SKIP_ASM
void cAI::func_00110980()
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
    int* list = D_0032EDC0.getSounds(&count);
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
    const char* list = D_0032EDC0.getViewName();
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript(list, 1);
    startSqueeze(cAppMan::TheAppMan->Unknown72C, 1.0f);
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
            int buttons = pad->Unknown10 & ~pad->Unknown0C;
            pad->Unknown2C = 0;
            if (cAppMan::TheAppMan->Unknown58 == kLanguageJapanese) {
                if (buttons & 0xC0) {
                    pressed = 1;
                    pad->Unknown0C |= pad->Unknown10 & 0xC0;
                }
            } else {
                if (buttons & 0x880) {
                    pressed = 1;
                    pad->Unknown0C |= pad->Unknown10 & 0x880;
                }
            }
            break;
        }
    }
    if (pressed) {
        func_00110980();
        cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    }
    return pressed;
}
#endif

INCLUDE_ASM("ai/ai", InitPlayers__3cAI);
#ifdef SKIP_ASM
// Creates the pads' inputs, a player or a computer rider for each entry of the roster, and starts the models' loading.
void cAI::InitPlayers()
{
    Unknown7C = Unknown80 = Unknown84 = Unknown88 = 0;
    for (int i = 0; i < 4; i++) {
        Unknown6C[i] = new ("Controller", 0) cInput;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    for (int i = 0; i < roster->Count; i++) {
        tAIUnknownEntry* entry = &roster->Entries[i];
        if (entry->Unknown65 < 0) {
            Unknown9C[Unknown80] = new ("Computer", 0x80000000) cComputer(8);
            Unknown9C[Unknown80]->func_00116A88(0);
            Unknown9C[Unknown80]->setEntry(Unknown88, entry);
            Boarders[Unknown88++] = Unknown9C[Unknown80++];
        } else {
            Unknown6C[Unknown7C]->setDefaults(cAppMan::TheAppMan->Pads->GetPad(entry->Unknown65));
            Unknown8C[Unknown7C] = new ("Player", 0x80000000) cPlayer(8);
            Unknown8C[Unknown7C]->func_00116A88(0);
            Unknown8C[Unknown7C]->setEntry(Unknown88, entry);
            Unknown8C[Unknown7C]->setInput(Unknown6C[Unknown7C]);
            Boarders[Unknown88++] = Unknown8C[Unknown7C++];
        }
    }
    AsyncFile1.func_0023BE90("data/char/texps2.big", 0x10);
    AsyncFile0.func_0023BE90("data/char/mdlps2.big", 0x10);
    Unknown124.func_00201C10(&AsyncFile0, 0, &AsyncFile1);
}
#endif

INCLUDE_ASM("ai/ai", isPadInUse__3cAIi);
#ifdef SKIP_ASM
int cAI::isPadInUse(int arg)
{
    if (cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->Loaded) {
        return arg == D_0032E5EC;
    }
    tAIUnknownTable* table = &D_0032B390;
    int i = 0;
    if (Unknown88 > 0) {
        do {
            tAIUnknownEntry* entry = &table->Roster.Entries[i];
            if (entry->Unknown65 == arg) {
                return 1;
            }
            i++;
        } while (i < Unknown88);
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
    for (int i = 0; i < Unknown88; i++) {
        delete Boarders[i];
        Unknown8C[i] = 0;
        Unknown9C[i] = 0;
        UnknownB4[i] = 0;
        Boarders[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (Unknown6C[i]) {
            delete Unknown6C[i];
        }
        Unknown6C[i] = 0;
    }
    AsyncFile1.func_0023BEA0();
    AsyncFile0.func_0023BEA0();
    D_003211A8.reset();
}
#endif


INCLUDE_ASM("ai/ai", func_00111108__3cAIii);
#ifdef SKIP_ASM
void func_0023D4C8(unsigned int seed);
int checkAllClasses();

void cAI::func_00111108(int load, int restart)
{
    cAppMan::TheAppMan->Unknown730->Unknown38->hideAll();
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    Unknown4F8 = 0;
    Tick = 0;
    Unknown4FC = -1;
    Unknown08 = 0.0f;
    PreviousAIState = AIS_Null;
    PreviousAIStateHandler = 0;
    CurrentAIState = AIS_Null;
    CurrentAIStateHandler = 0;
    AIStateName = 0;
    if (load) {
        for (int i = 0; i < roster->Count; i++) {
            Boarders[i]->func_00116A18(1);
        }
        if (restart) {
            Unknown4FC = -2;
            Unknown4F8 = 1;
            if (!UnknownE0 && !UnknownDC) {
                for (int i = 0; i < roster->Count; i++) {
                    Unknown124.createTextures(Boarders[i], 1);
                }
            }
        } else {
            for (int i = 0; i < roster->Count; i++) {
                tUnknown201A98 options;
                options.func_00201A98();
                if (UnknownE0 || UnknownDC) {
                    Unknown124.loadBoarder(Boarders[i], 1, options);
                } else {
                    Unknown124.loadBoarder(Boarders[i], 0, options);
                }
            }
        }
    }
    func_0023D4C8(roster->Unknown324);
    cEventPath* path = gPaths.getMainPath();
    int offset = (6 - Unknown88) / 2;
    for (int i = 0; i < Unknown88; i++) {
        Boarders[i]->func_00122D68();
        Boarders[i]->setPaths(path, gPaths.getStartPath(i + offset));
        Boarders[i]->initAlways();
        cBxCamera* camera = Boarders[i]->getViewCamera();
        if (camera) {
            camera->setRider(Boarders[i]);
        }
    }
    for (int j = 5; j >= 0; j--) {
        UnknownE4[j] = 0;
    }
    if (isLessonMode()) {
        if (load && !restart) {
            D_003211A8.loadMode(2, 1, 0, 0);
        }
        setAIState(AIS_LoadLesson);
    } else {
        checkAllClasses();
        if (load) {
            D_003211A8.reset();
            D_0032EDC0.setup(D_0032B390.getRoster());
            int count;
            int* list = D_0032EDC0.getAnimations(&count);
            D_003211A8.loadMode(1, restart ^ 1, list, count);
        }
        setAIState(AIS_PreRace);
    }
    func_001128B8();
}
#endif

INCLUDE_ASM("ai/ai", restart__3cAI);
#ifdef SKIP_ASM
void cAI::restart()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    D_0032B390.getRoster()->Unknown324 = BXrand();
    UnknownDC = 1;
    UnknownE0 = 0;
    func_00111108(0, 0);
}
#endif


INCLUDE_ASM("ai/ai", func_00111560__3cAI);
#ifdef SKIP_ASM
void cAI::func_00111560()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(0xD);
    gBucketMan.purgeBucket(4);
    D_0032B390.getRoster()->Unknown324 = BXrand();
    UnknownE0 = 1;
    UnknownDC = 0;
    cBxObjNode* node;
    while ((node = gBucketMan.first(8)) != 0) {
        gBucketMan.remove(node);
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    int numComputer = 0;
    int numHuman = 0;
    for (int i = 0; i < roster->Count; i++) {
        tAIUnknownEntry* entry = &roster->Entries[i];
        if (entry->Unknown65 < 0) {
            Unknown9C[numComputer]->setEntry(i, entry);
            Boarders[i] = Unknown9C[numComputer++];
        } else {
            Unknown8C[numHuman]->setEntry(i, entry);
            Boarders[i] = Unknown8C[numHuman++];
        }
        gBucketMan.add(Boarders[i]->Unknown5AE0, 8);
    }
    func_00111108(1, 1);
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
void cAI::finishRace(int arg)
{
    if (cAppMan::TheAppMan->Unknown730->Unknown40) {
        cAppMan::TheAppMan->Unknown730->Unknown40->endReplay();
        if (cAppMan::TheAppMan->Unknown730->Unknown40->Loaded) {
            setAIState(AIS_ReplayEndRace);
            return;
        }
    }
    rankRiders(arg);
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
    tAIUnknown3264& results = *D_0032B390.getResults();
    int i;
    int order[6];
    int scores[6];
    int players[2]; // the riders the players steer
    players[1] = players[0] = -1;
    int count = 0;
    tAIUnknownRoster* roster = &D_0032B390.Roster;
    if (roster->Unknown320 == kGameMode4 || roster->Unknown320 == kGameMode2) {
        for (i = 0; i < Unknown88; i++) {
            for (int j = 0; j < Unknown88; j++) {
                if (i != j) {
                    Boarders[i]->updateRelation(Boarders[j]);
                }
            }
        }
        for (i = 0; i < Unknown88; i++) {
            if (Boarders[i]->Unknown41C == tUnknown41C_1) {
                players[count++] = i;
            }
        }
        if (count == 2 && D_0032B390.findEntry(0) != players[0]) {
            int other = players[0];
            players[0] = players[1];
            players[1] = other;
        }
    } else if (roster->Unknown320 == kGameMode5 || roster->Unknown320 == kGameMode3 ||
               roster->Unknown320 == kGameMode7) {
        for (int j = 0; j < D_0032B390.countPlayers(); j++) {
            players[j] = D_0032B390.findEntry(j);
        }
    }

    int next = 0; // the next of the times to give out
    for (i = 0; i < Unknown88; i++) {
        int score = 50000;
        cBoarder* rider = Boarders[i];
        // The same record, by two names.
        tAIUnknown3294& stats = reinterpret_cast<tAIUnknown3294&>(rider->Unknown5820.Unknown74);
        if (place >= 0) {
            int times[6] = {30000, 32000, 34000, 36000, 38000, 40000};
            tAIUnknownRoster* roster = D_0032B390.getRoster();
            if (roster->Unknown320 == kGameMode5 || roster->Unknown320 == kGameMode3) {
                if (roster->Unknown320 == kGameMode3 && roster->Unknown31C == kVenuePipedream) {
                    if (place == 0) {
                        stats.Unknown7C = 800000;
                    } else if (place == 1) {
                        stats.Unknown7C = 500000;
                    } else if (place == 2) {
                        stats.Unknown7C = 250000;
                    } else {
                        stats.Unknown7C = 0;
                    }
                } else {
                    if (D_0032B390.getRoster()->Unknown31C == kVenueGaribaldi) {
                        if (place == 0) {
                            stats.Unknown7C = 55000;
                        } else if (place == 1) {
                            stats.Unknown7C = 40000;
                        } else if (place == 2) {
                            stats.Unknown7C = 25000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueSnowdream) {
                        if (place == 0) {
                            stats.Unknown7C = 95000;
                        } else if (place == 1) {
                            stats.Unknown7C = 65000;
                        } else if (place == 2) {
                            stats.Unknown7C = 35000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueElysiumAlps) {
                        if (place == 0) {
                            stats.Unknown7C = 225000;
                        } else if (place == 1) {
                            stats.Unknown7C = 150000;
                        } else if (place == 2) {
                            stats.Unknown7C = 75000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueMesablanca) {
                        if (place == 0) {
                            stats.Unknown7C = 225000;
                        } else if (place == 1) {
                            stats.Unknown7C = 150000;
                        } else if (place == 2) {
                            stats.Unknown7C = 75000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueMerquryCity) {
                        if (place == 0) {
                            stats.Unknown7C = 275000;
                        } else if (place == 1) {
                            stats.Unknown7C = 175000;
                        } else if (place == 2) {
                            stats.Unknown7C = 125000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueTokyoMegaplex) {
                        if (place == 0) {
                            stats.Unknown7C = 350000;
                        } else if (place == 1) {
                            stats.Unknown7C = 225000;
                        } else if (place == 2) {
                            stats.Unknown7C = 100000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueAlohaIceJam) {
                        if (place == 0) {
                            stats.Unknown7C = 175000;
                        } else if (place == 1) {
                            stats.Unknown7C = 115000;
                        } else if (place == 2) {
                            stats.Unknown7C = 75000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                    if (D_0032B390.getRoster()->Unknown31C == kVenueAlaska) {
                        if (place == 0) {
                            stats.Unknown7C = 500000;
                        } else if (place == 1) {
                            stats.Unknown7C = 300000;
                        } else if (place == 2) {
                            stats.Unknown7C = 150000;
                        } else {
                            stats.Unknown7C = 0;
                        }
                    }
                }
            } else if (rider->Unknown464->Unknown65 < 0) {
                if (place == next) {
                    next++;
                }
                score = times[next++];
            } else if (roster->Unknown320 == kGameMode7) {
                score = rider->getRaceTime();
            } else {
                score = times[place];
            }
        } else if (rider->Unknown418 >= 0 || rider->Unknown464->Unknown65 < 0) {
            score = rider->func_0011F2A0();
        } else {
            rider->Unknown418 = 0;
        }
        int index = rider->Unknown464->Index;
        results.Unknown18[index] = score;
        results.Unknown30[index] = stats;
        if (count == 1) {
            if (i == players[0]) {
                results.Unknown30[index].Unknown9C[0] = tUnknown9C_3;
                results.Unknown30[index].Unknown9C[1] = tUnknown9C_3;
            } else {
                results.Unknown30[index].Unknown9C[0] =
                    static_cast<tUnknown9C>(Boarders[i]->Slots[players[0]].Unknown15);
                results.Unknown30[index].UnknownA4[0] = Boarders[i]->Slots[players[0]].Unknown14;
                results.Unknown30[index].UnknownAC[0] = Boarders[i]->Slots[players[0]].Unknown10;
                results.Unknown30[index].UnknownB4[0] = Boarders[i]->Slots[players[0]].Unknown1C;
                results.Unknown30[index].Unknown9C[1] = tUnknown9C_3;
            }
        } else if (i == players[0]) {
            results.Unknown30[index].Unknown9C[0] = tUnknown9C_3;
            results.Unknown30[index].Unknown9C[1] =
                static_cast<tUnknown9C>(Boarders[i]->Slots[players[1]].Unknown15);
            results.Unknown30[index].UnknownA4[1] = Boarders[i]->Slots[players[1]].Unknown14;
            results.Unknown30[index].UnknownAC[1] = Boarders[i]->Slots[players[1]].Unknown10;
            results.Unknown30[index].UnknownB4[1] = Boarders[i]->Slots[players[1]].Unknown1C;
        } else if (i == players[1]) {
            results.Unknown30[index].Unknown9C[0] =
                static_cast<tUnknown9C>(Boarders[i]->Slots[players[0]].Unknown15);
            results.Unknown30[index].UnknownA4[0] = Boarders[i]->Slots[players[0]].Unknown14;
            results.Unknown30[index].UnknownAC[0] = Boarders[i]->Slots[players[0]].Unknown10;
            results.Unknown30[index].UnknownB4[0] = Boarders[i]->Slots[players[0]].Unknown1C;
            results.Unknown30[index].Unknown9C[1] = tUnknown9C_3;
        } else {
            results.Unknown30[index].Unknown9C[0] =
                static_cast<tUnknown9C>(Boarders[i]->Slots[players[0]].Unknown15);
            results.Unknown30[index].UnknownA4[0] = Boarders[i]->Slots[players[0]].Unknown14;
            results.Unknown30[index].UnknownAC[0] = Boarders[i]->Slots[players[0]].Unknown10;
            results.Unknown30[index].UnknownB4[0] = Boarders[i]->Slots[players[0]].Unknown1C;
            results.Unknown30[index].Unknown9C[1] =
                static_cast<tUnknown9C>(Boarders[i]->Slots[players[1]].Unknown15);
            results.Unknown30[index].UnknownA4[1] = Boarders[i]->Slots[players[1]].Unknown14;
            results.Unknown30[index].UnknownAC[1] = Boarders[i]->Slots[players[1]].Unknown10;
            results.Unknown30[index].UnknownB4[1] = Boarders[i]->Slots[players[1]].Unknown1C;
        }
        if (D_0032B390.Roster.Unknown320 != kGameMode1) {
            if (i == players[0]) {
                D_0032B390.updateRiderRecords(D_0032B390.getRiderId(D_0032B390.getSlotId(0)), stats,
                                         D_0032B390.Roster.Unknown31C);
            }
            if (D_0032B390.countPlayers() == 2 && i == players[1]) {
                D_0032B390.updateRiderRecords(D_0032B390.getRiderId(D_0032B390.getSlotId(1)), stats,
                                         D_0032B390.Roster.Unknown31C);
            }
        }
        order[i] = i;
        switch (roster->Unknown320) {
        case kGameMode3:
        case kGameMode5:
            scores[i] = stats.Unknown7C;
            break;
        case kGameMode6:
            scores[i] = i;
            break;
        default:
            scores[i] = -score;
            break;
        }
    }
    if (roster->Unknown320 == kGameMode4) {
        D_0032B390.keepRiderRelations();
    }
    SORT_shell(Unknown88, scores, order);
    for (i = 0; i < Unknown88; i++) {
        results.Unknown00[i] = order[Boarders[i]->Unknown464->Index];
        if (place >= 0) {
            Boarders[results.Unknown00[i]]->Unknown110 = i;
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", startModeScripts__3cAI);
#ifdef SKIP_ASM
// Passes the name of the game mode the current mode number (D_0032DE8C) belongs to.
void cAI::startModeScripts()
{
    switch (D_0032DE8C) {
    case 1:
    case 6:
    case 8:
    default:
        restartScript("FreerideMode");
        break;
    case 0:
    case 2:
    case 4:
    case 7:
    case 9:
        restartScript("RaceMode");
        break;
    case 3:
    case 5:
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
    state->StateSize = 0x18;
    state->StateMarker = 0xDEADBEF1;
    data->write(reinterpret_cast<const char*>(state), 0x18);
    data->writeSortIndices();
}
#endif

INCLUDE_ASM("ai/ai", readFromReplayFrame__3cAIP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAI::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAIState*>(this)), 0x18);
    data->readSortIndices();
    tAIState state = CurrentAIState;
    forceAIState(PreviousAIState);
    PreviousAIStateHandler = CurrentAIStateHandler;
    forceAIState(state);
}
#endif

INCLUDE_ASM("ai/ai", func_00112848__3cAI);
#ifdef SKIP_ASM
int cAI::func_00112848()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown31C == 7) {
        return 0;
    }
    int mode = roster->Unknown320;
    return mode == 2 || mode == 7 || mode == 4 || mode == 3 || mode == 5 || mode == 0 || mode == 9;
}
#endif

INCLUDE_ASM("ai/ai", func_001128B8__3cAI);
#ifdef SKIP_ASM
void cAI::func_001128B8()
{
    for (int i = 0; i < Unknown88; i++) {
        Boarders[i]->resetEffects();
    }
}
#endif

INCLUDE_ASM("ai/ai", updateModelLoad__3cAI);
#ifdef SKIP_ASM
// Loads the riders' models one after the other, and shows the loading overlay meanwhile.
void cAI::updateModelLoad()
{
    if (Unknown4F8 == 0) {
        return;
    }
    bool idle = true;
    bool busy = false;
    if (Unknown4FC == -2) {
        Unknown4FC = 0;
        tUnknown201A98 flags;
        flags.func_00201A98();
        Unknown500 = Unknown124.startLoad(Boarders[Unknown4FC], 1, flags);
    }
    if (Unknown500 >= 0) {
        busy = true;
        if (!Unknown124.isLoaded(Unknown500)) {
            idle = false;
        } else if (Unknown4FC >= 0) {
            Unknown124.finishLoad(Unknown500);
            Unknown124.cancel(Unknown500);
            Unknown4FC++;
            if (Unknown4FC < Unknown88) {
                idle = false;
                tUnknown201A98 flags;
                flags.func_00201A98();
                Unknown500 = Unknown124.startLoad(Boarders[Unknown4FC], 1, flags);
            } else {
                Unknown4FC = -1;
                Unknown500 = -1;
            }
        }
    }
    int animations = D_003211A8.isLoaded();
    bool sounds = gpBXAudio->IsScriptLineReady();
    if (animations != 0 && idle && sounds) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(8, -1);
        if (busy && Unknown500 >= 0) {
            Unknown124.isLoaded(Unknown500);
            Unknown124.finishLoad(Unknown500);
            Unknown124.cancel(Unknown500);
            Unknown500 = -1;
        }
        Unknown4F8 = 0;
    } else {
        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(8, -1);
    }
}
#endif

INCLUDE_ASM("ai/ai", isBeginner__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
int cPreRaceHandler::isBeginner(cAI& ai)
{
    for (int i = 0; i < ai.Unknown7C; i++) {
        if (D_0032B390.getRank(ai.Unknown8C[i]->Unknown464->Unknown65) >= 8) {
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
    cAppMan::TheAppMan->Unknown730->Unknown38->hideAll();
    cAppMan::TheAppMan->Unknown730->useOneView();
    if (ai.UnknownDC) {
        State = 18;
    } else if (ai.UnknownE0) {
        State = 0;
        gWorldTriggerManager->MonitorTriggers(false, false);
        gWorldTriggerManager->MonitorTriggers(true, true);
    } else {
        State = 2;
        for (int i = 0; i < D_0032B390.countPlayers(); i++) {
            tAIUnknownTableSlot* slot = reinterpret_cast<tAIUnknownTableSlot*>(D_0032B390.func_00164318(i));
            D_0032B390.func_00167010(slot->Unknown1C.Unknown00, D_0032B390.Roster.Unknown31C);
        }
        gWorldTriggerManager->MonitorTriggers(false, false);
    }
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
    if (!ai.func_00112848()) {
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
    if (State == 0) {
        cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
        cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
        State = 1;
    }
    if (State == 1 && !ai.Unknown4F8) {
        State = 2;
    }
    if (State == 2) {
        if (D_0032B390.Roster.Modes[0].View == 0x39) {
            State = 6;
        } else {
            D_0032EDC0.setMode(0);
            if (ai.loadRaceSounds()) {
                State = 3;
            } else {
                State = 4;
            }
        }
    }
    if (State == 3 && !ai.Unknown4F8) {
        State = 4;
    }
    if (State == 4) {
        gWorldTriggerManager->MonitorTriggers(true, true);
        ai.startRaceView();
        State = 5;
    }
    if (State == 5) {
        if (!cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->func_00175E50() || ai.checkSkip()) {
            State = 6;
        }
    }
    if (State == 6) {
        gWorldTriggerManager->MonitorTriggers(true, true);
        if (D_0032B390.Roster.Modes[1].View == 0x39) {
            State = 10;
        } else {
            D_0032EDC0.setMode(1);
            if (ai.loadRaceSounds()) {
                State = 7;
            } else {
                State = 8;
            }
        }
    }
    if (State == 7 && !ai.Unknown4F8) {
        State = 8;
    }
    if (State == 8) {
        ai.startRaceView();
        State = 9;
    }
    if (State == 9) {
        if (!cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->func_00175E50()) {
            State = 0xA;
        } else if (ai.checkSkip()) {
            State = 0xE;
        }
    }
    if (State == 10) {
        if (D_0032B390.Roster.Modes[2].View == 0x39) {
            State = 14;
        } else {
            for (int i = 0; i < ai.Unknown88; i++) {
                ai.Boarders[i]->initAlways();
            }
            D_0032EDC0.setMode(2);
            if (ai.loadRaceSounds()) {
                State = 11;
            } else {
                State = 12;
            }
        }
    }
    if (State == 11 && !ai.Unknown4F8) {
        State = 12;
    }
    if (State == 12) {
        ai.startRaceView();
        State = 13;
    }
    if (State == 13) {
        if (!cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->func_00175E50() || ai.checkSkip()) {
            State = 14;
        }
    }
    if (State == 0xE) {
        cAppMan::TheAppMan->Unknown72C->func_001FF4C8(1.0f);
        int countdown = ai.func_00112848();
        for (int i = 0; i < ai.Unknown88; i++) {
            ai.Boarders[i]->putAtGate(countdown);
        }
        if (ai.Unknown4F8) {
            State = 0xF;
        } else if (isBeginner(ai)) {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x12, -1);
            State = 0x10;
        } else if (D_0032B390.Roster.Unknown320 == 1) {
            State = 0x12;
        } else {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(3, -1);
            State = 0x11;
        }
    }
    if (State == 0xF && !ai.Unknown4F8) {
        if (isBeginner(ai)) {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x12, -1);
            State = 0x10;
        } else if (D_0032B390.Roster.Unknown320 == 1) {
            State = 0x12;
        } else {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(3, -1);
            State = 0x11;
        }
    }
    if (State == 0x10 && ai.checkSkip()) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x12, -1);
        if (D_0032B390.Roster.Unknown320 == 1) {
            State = 0x12;
        } else {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(3, -1);
            State = 0x11;
        }
    }
    if (State == 0x11 && ai.checkSkip()) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x12, -1);
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(3, -1);
        State = 0x12;
    }
    if (State == 0x12) {
        gpBXAudio->func_00214E08();
        gWorldTriggerManager->MonitorTriggers(true, false);
        if (ai.Unknown4F8) {
            State = 0x13;
        } else {
            State = 0x14;
        }
    }
    if (State == 0x13 && !ai.Unknown4F8) {
        State = 0x14;
    }
    if (State == 0x14) {
        cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
        ai.func_00110980();
        int countdown = ai.func_00112848();
        for (int i = 0; i < ai.Unknown88; i++) {
            ai.Boarders[i]->putAtGate(countdown);
        }
        ai.startRace();
        State = 0x15;
    }
}
#endif

INCLUDE_ASM("ai/ai", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    restoreViews(cAppMan::TheAppMan->Unknown730);
}
#endif

INCLUDE_ASM("ai/ai", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnGainState(cAI& ai)
{
    cReplay* net = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (net) {
        net->startRace();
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
    if (!ai.func_00112848()) {
        restartScript("NoCountdown");
        ai.startModeScripts();
    }
}
#endif

INCLUDE_RODATA("ai/ai", D_00364620);

INCLUDE_RODATA("ai/ai", D_00364628);

INCLUDE_ASM("ai/ai", OnGainState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnGainState(cAI& ai)
{
    int skip = ai.func_00112848();
    if (skip) {
        restartScript("StartCountdown");
        ai.startModeScripts();
        if (!ai.isLessonMode()) {
            ai.Unknown08 = -300.0f;
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(4, -1);
        }
    }
    for (int i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->func_0011A7D0(skip);
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnUpdate(cAI& ai)
{
    ai.Unknown08 = ai.Unknown08 + 2.0f;
    if (ai.Unknown08 >= 0.0f) {
        ai.setAIState(AIS_Race);
        if (ai.func_00112848()) {
            restartScript("EndCountdown");
            ai.startModeScripts();
        }
        cReplay* net = cAppMan::TheAppMan->Unknown730->Unknown40;
        if (!net || !net->isPlayback()) {
            gpBXAudio->func_00215288();
        }
    } else {
        cReplay* net = cAppMan::TheAppMan->Unknown730->Unknown40;
        if (!net || !net->isPlayback()) {
            if (EA::Math::floatToInt(ai.Unknown08) % 60 == 0) {
                gpBXAudio->func_00216930();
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
        ai.UnknownE4[i] = 0;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 3 || roster->Unknown320 == 5) {
        ai.Unknown08 = (gVenueRecords + roster->Unknown31C)->Unknown0C / 100.0f;
    } else {
        ai.Unknown08 = 0.0f;
    }
    for (i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->func_0011A7B0();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__12cRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cRaceHandler::OnUpdate(cAI& ai)
{
    for (int i = 0; i < ai.Unknown88; i++) {
        ai.Boarders[i]->updateBoost();
    }
    func_00115A80(ai);
    func_00115100(ai);
    if (D_0032B390.Roster.Unknown320 == 3 || D_0032B390.Roster.Unknown320 == 5) {
        ai.Unknown08 -= 1.0f / 60.0f;
        bool expired = ai.Unknown08 <= 0.0f;
        bool racing = false;
        if (expired) {
            ai.Unknown08 = 0.0f;
            for (int i = 0; i < ai.Unknown88; i++) {
                bool finished = ai.Boarders[i]->Unknown418 >= 0;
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
        ai.Unknown08 += 1.0f / 60.0f;
    }
    if (!cAppMan::TheAppMan->Unknown730->LessonMan) {
        int finished = 1;
        if (ai.Unknown7C > 0) {
            for (int i = 0; i < ai.Unknown7C && finished; i++) {
                finished = ai.Unknown8C[i]->func_0011D998();
            }
        } else {
            for (int i = 0; i < ai.Unknown88 && finished; i++) {
                finished = ai.Boarders[i]->func_0011D998();
            }
        }
        if (finished) {
            gpBXAudio->func_0021D610(0, 0.65f);
            ai.finishRace(-1);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00113A88__3cAI);
#ifdef SKIP_ASM
#include "main/lessonman.h"
#include "replay/replay.h"

void cAI::func_00113A88()
{
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game->Unknown1C->CurrentAIState != AIS_Race || (game->Unknown40 && game->Unknown40->isPlayback())) {
        return;
    }
    for (int i = 0; i < Unknown7C; i++) {
        cPlayer* player = Unknown8C[i];
        if (UnknownE4[i] && player->Unknown870->isExact(31)) {
            player->getViewCamera()->func_001776F0(1);
        } else {
            UnknownE4[i] = player->Unknown870->isExactPressed(31);
            player->getViewCamera()->func_001776F0(0);
        }
    }
}
#endif

INCLUDE_ASM("ai/ai", func_00113BB0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BB0()
{
    EndRaceHandler.goOn(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_00113BC0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BC0()
{
    EndRaceHandler.func_00113BF0(*this);
}
#endif

INCLUDE_ASM("ai/ai", endRestart__3cAI);
#ifdef SKIP_ASM
void cAI::endRestart()
{
    EndRaceHandler.restart(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_00113BE0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BE0()
{
    EndRaceHandler.func_00113CE8(*this);
}
#endif

INCLUDE_ASM("ai/ai", func_00113BF0__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113BF0(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown40->stopAutoReplay();
    Unknown04 = kEndRaceStep11;
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/ai", restart__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::restart(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown40->stopAutoReplay();
    D_0032B390.func_00161840();
    D_0032B390.setupRoster();
    func_00180B58(cAppMan::TheAppMan->Unknown730);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/ai", func_00113CE8__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113CE8(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown40->stopAutoReplay();
    Unknown04 = kEndRaceStep12;
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/ai", goOn__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::goOn(cAI& ai)
{
    Unknown04 = kEndRaceStep14;
    cAppMan::TheAppMan->Unknown730->Unknown40->stopAutoReplay();
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
    D_0032B390.func_00163AB0();
    if (D_0032B390.Unknown3260 == 4) {
        func_00180B58(cAppMan::TheAppMan->Unknown730);
    } else {
        cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
    }
}
#endif

#include "ui/replayoverlay.h"
#include "_Unknown/tu_0016B9A0.h"

extern int D_0032ECA0;

INCLUDE_ASM("ai/ai", OnGainState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnGainState(cAI& ai)
{
    clearTargets(ai);
    cAppMan::TheAppMan->Unknown730->showLeaderFirst();
    cAppMan::TheAppMan->Unknown730->useOneView();
    D_0032B390.endRace();
    int player = D_0032B390.Roster.Unknown918;
    Unknown04 = kEndRaceStep0;
    Unknown08 = kRaceLoadModeNone;
    Unknown0C = kRaceLoadModeNone;
    int by = -1;
    int to = -1;
    int most = 2;
    int other = 0;
    for (int i = 0; i < D_0032B390.Roster.Count; i++) {
        if (i != player) {
            if (ai.Boarders[i]->Slots[player].Unknown1C > most) {
                most = ai.Boarders[i]->Slots[player].Unknown1C;
                by = other;
                to = -1;
            } else if (ai.Boarders[player]->Slots[i].Unknown1C > most) {
                most = ai.Boarders[player]->Slots[i].Unknown1C;
                by = -1;
                to = other;
            }
            other++;
        }
    }
    switch (by) {
    case 0:
        Unknown08 = kRaceLoadMode10;
        break;
    case 1:
        Unknown08 = kRaceLoadMode11;
        break;
    case 2:
        Unknown08 = kRaceLoadMode12;
        break;
    case 3:
        Unknown08 = kRaceLoadMode13;
        break;
    case 4:
        Unknown08 = kRaceLoadMode14;
        break;
    }
    switch (to) {
    case 0:
        Unknown08 = kRaceLoadMode5;
        break;
    case 1:
        Unknown08 = kRaceLoadMode6;
        break;
    case 2:
        Unknown08 = kRaceLoadMode7;
        break;
    case 3:
        Unknown08 = kRaceLoadMode8;
        break;
    case 4:
        Unknown08 = kRaceLoadMode9;
        break;
    }
    cBoarder* rider = ai.Boarders[player];
    switch (D_0032B390.getRoster()->Unknown320) {
    case 3:
    case 5:
        if (getShowoffMedal(rider->Unknown5820.Unknown74.Unknown7C, D_0032B390.Roster.Unknown31C) == 3) {
            Unknown0C = kRaceLoadMode4;
        } else {
            Unknown0C = kRaceLoadMode3;
        }
        break;
    case 7:
        if (rider->Unknown110 == 0
            && static_cast<float>(rider->Unknown418) < static_cast<float>(D_0032B390.getRoster()->Unknown32C)) {
            Unknown0C = kRaceLoadMode3;
        } else {
            Unknown0C = kRaceLoadMode4;
        }
        break;
    default:
        if (rider->Unknown110 < (D_0032B390.Roster.Count + 1) / 2) {
            Unknown0C = kRaceLoadMode3;
        } else {
            Unknown0C = kRaceLoadMode4;
        }
        break;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 4) {
        D_0032B390.func_00166FA0(D_0032B390.getRiderId(D_0032B390.getSlotId(0)),
            roster->Unknown31C, rider->Unknown418);
    } else if (roster->Unknown320 == 5) {
        D_0032B390.func_00166FE0(D_0032B390.getRiderId(D_0032B390.getSlotId(0)),
            roster->Unknown31C, rider->Unknown5820.Unknown74.Unknown7C);
    }
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(7, -1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
    for (int i = 0; i < D_0032B390.Roster.Count; i++) {
        ai.Boarders[i]->func_0011AFA8();
    }
}
#endif

INCLUDE_ASM("ai/ai", OnUpdate__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnUpdate(cAI& ai)
{
    ai.Unknown08 += 1.0f / 60.0f;
    ai.updateModelLoad();
    if (Unknown04 == kEndRaceStep0) {
        if (Unknown08 == kRaceLoadModeNone || D_0032B390.Roster.Modes[Unknown08].View == 0x39) {
            Unknown04 = kEndRaceStep4;
        } else {
            D_0032EDC0.setMode(Unknown08);
            if (ai.loadRaceSounds()) {
                Unknown04 = kEndRaceStep1;
            } else {
                Unknown04 = kEndRaceStep2;
            }
        }
    }
    if (Unknown04 == kEndRaceStep1 && !ai.Unknown4F8) {
        Unknown04 = kEndRaceStep2;
    }
    if (Unknown04 == kEndRaceStep2) {
        ai.startRaceView();
        Unknown04 = kEndRaceStep3;
    }
    if (Unknown04 == kEndRaceStep3) {
        if (!cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->func_00175E50()) {
            Unknown04 = kEndRaceStep4;
        } else if (ai.checkSkip()) {
            Unknown04 = kEndRaceStep8;
        }
    }
    if (Unknown04 == kEndRaceStep4) {
        if (Unknown0C == kRaceLoadModeNone || D_0032B390.Roster.Modes[Unknown0C].View == 0x39) {
            Unknown04 = kEndRaceStep8;
        } else {
            D_0032EDC0.setMode(Unknown0C);
            if (ai.loadRaceSounds()) {
                Unknown04 = kEndRaceStep5;
            } else {
                Unknown04 = kEndRaceStep6;
            }
        }
    }
    if (Unknown04 == kEndRaceStep5 && !ai.Unknown4F8) {
        Unknown04 = kEndRaceStep6;
    }
    if (Unknown04 == kEndRaceStep6) {
        ai.startRaceView();
        Unknown04 = kEndRaceStep7;
    }
    if (Unknown04 == kEndRaceStep7) {
        if (!cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->func_00175E50() || ai.checkSkip()) {
            Unknown04 = kEndRaceStep8;
        }
    }
    if (Unknown04 == kEndRaceStep8 && !cAppMan::TheAppMan->Unknown730->Unknown40->AutoReplay) {
        cReplayOverlay* overlay
            = reinterpret_cast<cReplayOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getReplayOverlay());
        if (!overlay->cBackdropOverlay::Unknown18) {
            cAppMan::TheAppMan->Unknown72C->func_001FF4C8(1.0f);
            ai.func_00110980();
            if (D_0032ECA0 >= 0) {
                cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(2, -1);
            } else {
                int count = 0;
                tAIUnknown335400* prizes = gPrizes;
                for (int i = 0; i < gNumPrizes; i++) {
                    if (prizes[i].Unknown04 != 7) {
                        count++;
                    }
                }
                if (count) {
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0xD, -1);
                } else {
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(1, -1);
                }
            }
            cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
            cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
            if (ai.Unknown4F8) {
                Unknown04 = kEndRaceStep9;
            } else {
                Unknown04 = kEndRaceStep10;
            }
        }
    }
    if (Unknown04 == kEndRaceStep9 && !ai.Unknown4F8) {
        Unknown04 = kEndRaceStep10;
    }
    if (Unknown04 == kEndRaceStep10 && !cAppMan::TheAppMan->Unknown730->Unknown40->AutoReplay) {
        cAppMan::TheAppMan->Unknown730->Unknown40->startAutoReplay();
    }
    if (Unknown04 == kEndRaceStep12 && !ai.Unknown4F8) {
        cOverlayMan* overlays = cAppMan::TheAppMan->Unknown730->Unknown38;
        overlays->hideOverlay(1, -1);
        overlays->showOverlay(9, -1);
        reinterpret_cast<cReplayOverlay*>(overlays->getReplayOverlay())->NextOverlay = 1;
        reinterpret_cast<cReplayOverlay*>(overlays->getReplayOverlay())->setState(1);
        cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
        Unknown04 = kEndRaceStep10;
    }
    if (Unknown04 == kEndRaceStep11) {
        if (ai.Unknown4F8) {
            return;
        }
        cAppMan::TheAppMan->Unknown730->restart();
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
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
        cAppMan::TheAppMan->Unknown730->getRider(i)->expireAnimation();
    }
}
#endif

INCLUDE_ASM("ai/ai", update__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::update()
{
    int i = 0;
    if (i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88) {
        do {
            cBoarder* boarder = cAppMan::TheAppMan->Unknown730->getRider(i);
            boarder->updateAnimation();
            if (boarder->Unknown79C.Unknown3F14) {
                boarder->func_00129628();
            }
            boarder->updateCollideInfo();
            boarder->Unknown42C = boarder->Unknown16C;
            i++;
        } while (i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88);
    }
    cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113A88();
}
#endif

INCLUDE_ASM("ai/ai", poseRiders__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::poseRiders()
{
    int i = 0;
    if (i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88) {
        do {
            cBoarder* boarder = cAppMan::TheAppMan->Unknown730->getRider(i);
            if (boarder->Unknown79C.Unknown3F14) {
                boarder->Unknown46C0.setupAnimation();
                boarder->func_00129628();
            }
            boarder->updateCollideInfo();
            boarder->Unknown42C = boarder->Unknown16C;
            i++;
        } while (i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88);
    }
    cAppMan::TheAppMan->Unknown730->Unknown30->sortEdges();
    cAppMan::TheAppMan->Unknown730->Unknown30->sortPairs();
}
#endif

INCLUDE_ASM("ai/ai", isLessonMode__3cAI);
#ifdef SKIP_ASM
bool cAI::isLessonMode()
{
    return D_0032DE8C == 6;
}
#endif

INCLUDE_ASM("ai/ai", getPlayerByPad__3cAIi);
#ifdef SKIP_ASM
cPlayer* cAI::getPlayerByPad(int arg)
{
    cPlayer* found = Unknown8C[0];
    for (int i = 0; i < Unknown7C; i++) {
        if (Unknown8C[i]->Unknown464->Unknown65 == arg) {
            found = Unknown8C[i];
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("ai/ai", _GLOBAL_$I$_$_6cPreAI);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Four more colours that only this file's static initialiser uses (descriptive names).
static tRGB Magenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB Purple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB Blue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB Navy = tRGB(0.0f, 0.0f, 0.5f);
#endif

// The rest is inline in ai/aimanager.h.
INCLUDE_ASM("ai/ai", _$_7cPostAI);

INCLUDE_ASM("ai/ai", __7cPostAIi);

INCLUDE_RODATA("ai/ai", _vt$7cPostAI);

INCLUDE_RODATA("ai/ai", _vt$6cPreAI);

INCLUDE_RODATA("ai/ai", _vt$3cAI);

INCLUDE_RODATA("ai/ai", _vt$15cEndRaceHandler);

INCLUDE_RODATA("ai/ai", _vt$12cRaceHandler);

INCLUDE_RODATA("ai/ai", _vt$17cStartRaceHandler);

INCLUDE_RODATA("ai/ai", _vt$17cCountdownHandler);

INCLUDE_RODATA("ai/ai", _vt$15cPreRaceHandler);

INCLUDE_ASM("ai/ai", __tf7cPostAI);

INCLUDE_ASM("ai/ai", _$_6cPreAI);

INCLUDE_ASM("ai/ai", __6cPreAIi);

INCLUDE_ASM("ai/ai", __tf6cPreAI);

INCLUDE_ASM("ai/ai", func_00114BA8__3cAI);

INCLUDE_ASM("ai/ai", func_00114BB8__3cAI);

INCLUDE_ASM("ai/ai", func_00114BC8__3cAI);

INCLUDE_ASM("ai/ai", func_00114BE0__3cAI);

INCLUDE_ASM("ai/ai", func_00114BE8__3cAI);

INCLUDE_ASM("ai/ai", func_00114BF0__3cAI);

INCLUDE_ASM("ai/ai", func_00114BF8__3cAI);

INCLUDE_ASM("ai/ai", __3cAIi);

INCLUDE_ASM("ai/ai", __tf3cAI);

INCLUDE_ASM("ai/ai", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
}
#endif

INCLUDE_RODATA("ai/ai", D_00364930);

INCLUDE_RODATA("ai/ai", D_00364940);

INCLUDE_ASM("ai/ai", __tf15cEndRaceHandler);

INCLUDE_ASM("ai/ai", __tf12cRaceHandler);

INCLUDE_ASM("ai/ai", __tf17cStartRaceHandler);

INCLUDE_ASM("ai/ai", __tf17cCountdownHandler);

INCLUDE_RODATA("ai/ai", D_003649B0);

INCLUDE_ASM("ai/ai", __tf15cPreRaceHandler);

INCLUDE_ASM("ai/ai", OnLoseState__15cAIStateHandlerR3cAI);

INCLUDE_ASM("ai/ai", __tf15cAIStateHandler);

INCLUDE_ASM("ai/ai", keepRiderRelations__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::keepRiderRelations()
{
    keepRelations(&Unknown320C, Roster.Count, Roster.Entries);
}
#endif

INCLUDE_ASM("ai/ai", __builtin_delete);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void operator delete(void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("ai/ai", _vt$21cReplayEndRaceHandler);

INCLUDE_RODATA("ai/ai", _vt$20cSelectLessonHandler);

INCLUDE_ASM("ai/ai", __tf8cAIState);

void cReplayEndRaceHandler::OnUpdate(cAI& ai)
{
}

INCLUDE_ASM("ai/ai", OnGainState__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/ai", func_00115048);

void cSelectLessonHandler::OnUpdate(cAI& ai)
{
}

void cSelectLessonHandler::OnLoseState(cAI& ai)
{
}

INCLUDE_ASM("ai/ai", OnGainState__20cSelectLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cSelectLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/ai", __tf20cSelectLessonHandler);
