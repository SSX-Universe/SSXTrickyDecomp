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

void func_0013BAD8(const char* name); // from object/scriptnode.h, whose types would add to this object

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
    D_00343050->StopAISpeech();
    D_00343050->PurgeScriptSpeech();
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
    D_00343050->InitScriptSpeech();
    for (int i = 0; i < count; i++) {
        D_00343050->QueueScriptLine(list[i]);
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
        func_0013BAD8("FreerideMode");
        break;
    case 0:
    case 2:
    case 4:
    case 7:
    case 9:
        func_0013BAD8("RaceMode");
        break;
    case 3:
    case 5:
        func_0013BAD8("ShowoffMode");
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
