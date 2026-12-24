#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ai.h"
#pragma implementation "aimanager.h"
#endif
#include "ai/ai.h"
#include "realmem.h"
#include "ai/player.h"
#include "input/input.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "ui/overlayman.h"
#include "sound/icepick/worldtriggermanager.h"

INCLUDE_ASM("ai/aistate", OnGainState__15cPreRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnUpdate__15cPreRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    restoreViews(cAppMan::TheAppMan->Unknown730);
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnGainState(cAI& ai)
{
    cReplay* net = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (net) {
        net->startRace();
    }
}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnUpdate(cAI& ai)
{
    ai.setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnLoseState(cAI& ai)
{
    if (!ai.func_00112848()) {
        restartScript("NoCountdown");
        ai.startModeScripts();
    }
}
#endif

INCLUDE_RODATA("ai/aistate", D_00364620);

INCLUDE_RODATA("ai/aistate", D_00364628);

INCLUDE_ASM("ai/aistate", OnGainState__17cCountdownHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnUpdate__17cCountdownHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnLoseState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__12cRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnUpdate__12cRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", func_00113A88__3cAI);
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

INCLUDE_ASM("ai/aistate", func_00113BB0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BB0()
{
    EndRaceHandler.goOn(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BC0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BC0()
{
    EndRaceHandler.func_00113BF0(*this);
}
#endif

INCLUDE_ASM("ai/aistate", endRestart__3cAI);
#ifdef SKIP_ASM
void cAI::endRestart()
{
    EndRaceHandler.restart(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BE0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BE0()
{
    EndRaceHandler.func_00113CE8(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BF0__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113BF0(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown40->stopAutoReplay();
    Unknown04 = kEndRaceStep11;
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", restart__15cEndRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", func_00113CE8__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113CE8(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown40->stopAutoReplay();
    Unknown04 = kEndRaceStep12;
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->stopScript(1);
    cAppMan::TheAppMan->Unknown730->func_00181D40(0)->Unknown10->startScript("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", goOn__15cEndRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnGainState__15cEndRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnUpdate__15cEndRaceHandlerR3cAI);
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

INCLUDE_ASM("ai/aistate", OnLoseState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/aistate", update__6cPreAI);
#ifdef SKIP_ASM
void cPreAI::update()
{
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
        cAppMan::TheAppMan->Unknown730->getRider(i)->expireAnimation();
    }
}
#endif

INCLUDE_ASM("ai/aistate", update__7cPostAI);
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

INCLUDE_ASM("ai/aistate", poseRiders__7cPostAI);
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

INCLUDE_ASM("ai/aistate", isLessonMode__3cAI);
#ifdef SKIP_ASM
bool cAI::isLessonMode()
{
    return D_0032DE8C == 6;
}
#endif

INCLUDE_ASM("ai/aistate", getPlayerByPad__3cAIi);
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

INCLUDE_ASM("ai/aistate", _GLOBAL_$I$_$_6cPreAI);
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
INCLUDE_ASM("ai/aistate", _$_7cPostAI);

INCLUDE_ASM("ai/aistate", __7cPostAIi);

INCLUDE_RODATA("ai/aistate", _vt$7cPostAI);

INCLUDE_RODATA("ai/aistate", _vt$6cPreAI);

INCLUDE_RODATA("ai/aistate", _vt$3cAI);

INCLUDE_RODATA("ai/aistate", _vt$15cEndRaceHandler);

INCLUDE_RODATA("ai/aistate", _vt$12cRaceHandler);

INCLUDE_RODATA("ai/aistate", _vt$17cStartRaceHandler);

INCLUDE_RODATA("ai/aistate", _vt$17cCountdownHandler);

INCLUDE_RODATA("ai/aistate", _vt$15cPreRaceHandler);

INCLUDE_ASM("ai/aistate", __tf7cPostAI);

INCLUDE_ASM("ai/aistate", _$_6cPreAI);

INCLUDE_ASM("ai/aistate", __6cPreAIi);

INCLUDE_ASM("ai/aistate", __tf6cPreAI);

INCLUDE_ASM("ai/aistate", func_00114BA8__3cAI);

INCLUDE_ASM("ai/aistate", func_00114BB8__3cAI);

INCLUDE_ASM("ai/aistate", func_00114BC8__3cAI);

INCLUDE_ASM("ai/aistate", func_00114BE0__3cAI);

INCLUDE_ASM("ai/aistate", func_00114BE8__3cAI);

INCLUDE_ASM("ai/aistate", func_00114BF0__3cAI);

INCLUDE_ASM("ai/aistate", func_00114BF8__3cAI);

INCLUDE_ASM("ai/aistate", __3cAIi);

INCLUDE_ASM("ai/aistate", __tf3cAI);

INCLUDE_ASM("ai/aistate", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
}
#endif

INCLUDE_RODATA("ai/aistate", D_00364930);

INCLUDE_RODATA("ai/aistate", D_00364940);

INCLUDE_ASM("ai/aistate", __tf15cEndRaceHandler);

INCLUDE_ASM("ai/aistate", __tf12cRaceHandler);

INCLUDE_ASM("ai/aistate", __tf17cStartRaceHandler);

INCLUDE_ASM("ai/aistate", __tf17cCountdownHandler);

INCLUDE_RODATA("ai/aistate", D_003649B0);

INCLUDE_ASM("ai/aistate", __tf15cPreRaceHandler);

INCLUDE_ASM("ai/aistate", OnLoseState__15cAIStateHandlerR3cAI);

INCLUDE_ASM("ai/aistate", __tf15cAIStateHandler);

INCLUDE_ASM("ai/aistate", keepRiderRelations__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::keepRiderRelations()
{
    keepRelations(&Unknown320C, Roster.Count, Roster.Entries);
}
#endif

INCLUDE_ASM("ai/aistate", __builtin_delete);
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

INCLUDE_RODATA("ai/aistate", _vt$21cReplayEndRaceHandler);

INCLUDE_RODATA("ai/aistate", _vt$20cSelectLessonHandler);

INCLUDE_ASM("ai/aistate", __tf8cAIState);

void cReplayEndRaceHandler::OnUpdate(cAI& ai)
{
}

INCLUDE_ASM("ai/aistate", OnGainState__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/aistate", func_00115048);

void cSelectLessonHandler::OnUpdate(cAI& ai)
{
}

void cSelectLessonHandler::OnLoseState(cAI& ai)
{
}

INCLUDE_ASM("ai/aistate", OnGainState__20cSelectLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cSelectLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/aistate", __tf20cSelectLessonHandler);
