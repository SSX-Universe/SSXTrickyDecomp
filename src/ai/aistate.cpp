#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ai.h"
#pragma implementation "aimanager.h"
#endif
#include "ai/ai.h"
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
    D_00337C58->Unknown730->Unknown38->func_001A7758();
    D_00337C58->Unknown730->func_00181D60();
    if (ai.UnknownDC) {
        State = 18;
    } else if (ai.UnknownE0) {
        State = 0;
        gWorldTriggerManager->MonitorTriggers(false, false);
        gWorldTriggerManager->MonitorTriggers(true, true);
    } else {
        State = 2;
        for (int i = 0; i < D_0032B390.func_00164288(); i++) {
            tAIUnknownTableSlot* slot = reinterpret_cast<tAIUnknownTableSlot*>(D_0032B390.func_00164318(i));
            D_0032B390.func_00167010(slot->Unknown1C.Unknown00, D_0032B390.Roster.Unknown31C);
        }
        gWorldTriggerManager->MonitorTriggers(false, false);
    }
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
    if (!ai.func_00112848()) {
        func_0013BAD8("NoCountdown");
    }
    ai.func_00112550();
}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnUpdate(cAI& ai)
{
    ai.func_00112920();
    if (State == 0) {
        D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
        D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
        State = 1;
    }
    if (State == 1 && !ai.Unknown4F8) {
        State = 2;
    }
    if (State == 2) {
        if (D_0032B390.Roster.Modes[0].View == 0x39) {
            State = 6;
        } else {
            D_0032EDC0.func_001699A0(0);
            if (ai.func_001109B0()) {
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
        ai.func_00110A40();
        State = 5;
    }
    if (State == 5) {
        if (!D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175E50() || ai.func_00110AB8()) {
            State = 6;
        }
    }
    if (State == 6) {
        gWorldTriggerManager->MonitorTriggers(true, true);
        if (D_0032B390.Roster.Modes[1].View == 0x39) {
            State = 10;
        } else {
            D_0032EDC0.func_001699A0(1);
            if (ai.func_001109B0()) {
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
        ai.func_00110A40();
        State = 9;
    }
    if (State == 9) {
        if (!D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175E50()) {
            State = 0xA;
        } else if (ai.func_00110AB8()) {
            State = 0xE;
        }
    }
    if (State == 10) {
        if (D_0032B390.Roster.Modes[2].View == 0x39) {
            State = 14;
        } else {
            for (int i = 0; i < ai.Unknown88; i++) {
                ai.Boarders[i]->func_00116AB8();
            }
            D_0032EDC0.func_001699A0(2);
            if (ai.func_001109B0()) {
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
        ai.func_00110A40();
        State = 13;
    }
    if (State == 13) {
        if (!D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175E50() || ai.func_00110AB8()) {
            State = 14;
        }
    }
    if (State == 0xE) {
        D_00337C58->Unknown72C->func_001FF4C8(1.0f);
        int countdown = ai.func_00112848();
        for (int i = 0; i < ai.Unknown88; i++) {
            ai.Boarders[i]->func_0011A840(countdown);
        }
        if (ai.Unknown4F8) {
            State = 0xF;
        } else if (func_00112AF0(ai)) {
            D_00337C58->Unknown730->Unknown38->func_001A7848(0x12, -1);
            State = 0x10;
        } else if (D_0032B390.Roster.Unknown320 == 1) {
            State = 0x12;
        } else {
            D_00337C58->Unknown730->Unknown38->func_001A7848(3, -1);
            State = 0x11;
        }
    }
    if (State == 0xF && !ai.Unknown4F8) {
        if (func_00112AF0(ai)) {
            D_00337C58->Unknown730->Unknown38->func_001A7848(0x12, -1);
            State = 0x10;
        } else if (D_0032B390.Roster.Unknown320 == 1) {
            State = 0x12;
        } else {
            D_00337C58->Unknown730->Unknown38->func_001A7848(3, -1);
            State = 0x11;
        }
    }
    if (State == 0x10 && ai.func_00110AB8()) {
        D_00337C58->Unknown730->Unknown38->func_001A7860(0x12, -1);
        if (D_0032B390.Roster.Unknown320 == 1) {
            State = 0x12;
        } else {
            D_00337C58->Unknown730->Unknown38->func_001A7848(3, -1);
            State = 0x11;
        }
    }
    if (State == 0x11 && ai.func_00110AB8()) {
        D_00337C58->Unknown730->Unknown38->func_001A7860(0x12, -1);
        D_00337C58->Unknown730->Unknown38->func_001A7860(3, -1);
        State = 0x12;
    }
    if (State == 0x12) {
        D_00343050->func_00214E08();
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
        D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
        ai.func_00110980();
        int countdown = ai.func_00112848();
        for (int i = 0; i < ai.Unknown88; i++) {
            ai.Boarders[i]->func_0011A840(countdown);
        }
        ai.func_00111708();
        State = 0x15;
    }
}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    func_00181D50(D_00337C58->Unknown730);
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnGainState(cAI& ai)
{
    cReplay* net = D_00337C58->Unknown730->Unknown40;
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
        func_0013BAD8("NoCountdown");
        ai.func_00112550();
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
        func_0013BAD8("StartCountdown");
        ai.func_00112550();
        if (!ai.func_001148D0()) {
            ai.Unknown08 = -300.0f;
            D_00337C58->Unknown730->Unknown38->func_001A7848(4, -1);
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
            func_0013BAD8("EndCountdown");
            ai.func_00112550();
        }
        cReplay* net = D_00337C58->Unknown730->Unknown40;
        if (!net || !net->isPlayback()) {
            D_00343050->func_00215288();
        }
    } else {
        cReplay* net = D_00337C58->Unknown730->Unknown40;
        if (!net || !net->isPlayback()) {
            if (EA::Math::floatToInt(ai.Unknown08) % 60 == 0) {
                D_00343050->func_00216930();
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
        ai.Unknown08 = (D_00332F28 + roster->Unknown31C)->Unknown0C / 100.0f;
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
        ai.Boarders[i]->func_0011B1F8();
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
                ai.Boarders[i]->func_0011DA40();
            }
        }
        if (racing) {
            D_00343050->func_00234058();
        }
    } else {
        ai.Unknown08 += 1.0f / 60.0f;
    }
    if (!D_00337C58->Unknown730->LessonMan) {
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
            D_00343050->func_0021D610(0, 0.65f);
            ai.func_00111738(-1);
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
    cGame* game = D_00337C58->Unknown730;
    if (game->Unknown1C->CurrentAIState != AIS_Race || (game->Unknown40 && game->Unknown40->isPlayback())) {
        return;
    }
    for (int i = 0; i < Unknown7C; i++) {
        cPlayer* player = Unknown8C[i];
        if (UnknownE4[i] && player->Unknown870->func_00179758(31)) {
            player->func_0011CA88()->func_001776F0(1);
        } else {
            UnknownE4[i] = player->Unknown870->func_001797A8(31);
            player->func_0011CA88()->func_001776F0(0);
        }
    }
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BB0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BB0()
{
    EndRaceHandler.func_00113D58(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BC0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BC0()
{
    EndRaceHandler.func_00113BF0(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BD0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BD0()
{
    EndRaceHandler.func_00113C60(*this);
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
    D_00337C58->Unknown730->Unknown40->stopAutoReplay();
    Unknown04 = kEndRaceStep11;
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113C60__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113C60(cAI& ai)
{
    D_00337C58->Unknown730->Unknown40->stopAutoReplay();
    D_0032B390.func_00161840();
    D_0032B390.func_00163980();
    func_00180B58(D_00337C58->Unknown730);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113CE8__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113CE8(cAI& ai)
{
    D_00337C58->Unknown730->Unknown40->stopAutoReplay();
    Unknown04 = kEndRaceStep12;
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113D58__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113D58(cAI& ai)
{
    Unknown04 = kEndRaceStep14;
    D_00337C58->Unknown730->Unknown40->stopAutoReplay();
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
    D_0032B390.func_00163AB0();
    if (D_0032B390.Unknown3260 == 4) {
        func_00180B58(D_00337C58->Unknown730);
    } else {
        D_00337C58->Unknown730->Unknown54 = 1;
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
    func_00115A30(ai);
    D_00337C58->Unknown730->func_00180848();
    D_00337C58->Unknown730->func_00181D60();
    D_0032B390.func_00164FC0();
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
        if (func_0016BAA8(rider->Unknown5820.Unknown74.Unknown7C, D_0032B390.Roster.Unknown31C) == 3) {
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
        D_0032B390.func_00166FA0(D_0032B390.func_00164330(D_0032B390.func_00166580(0)),
            roster->Unknown31C, rider->Unknown418);
    } else if (roster->Unknown320 == 5) {
        D_0032B390.func_00166FE0(D_0032B390.func_00164330(D_0032B390.func_00166580(0)),
            roster->Unknown31C, rider->Unknown5820.Unknown74.Unknown7C);
    }
    D_00337C58->Unknown730->Unknown38->func_001A7860(0, -1);
    D_00337C58->Unknown730->Unknown38->func_001A7860(7, -1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
    D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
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
    ai.func_00112920();
    if (Unknown04 == kEndRaceStep0) {
        if (Unknown08 == kRaceLoadModeNone || D_0032B390.Roster.Modes[Unknown08].View == 0x39) {
            Unknown04 = kEndRaceStep4;
        } else {
            D_0032EDC0.func_001699A0(Unknown08);
            if (ai.func_001109B0()) {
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
        ai.func_00110A40();
        Unknown04 = kEndRaceStep3;
    }
    if (Unknown04 == kEndRaceStep3) {
        if (!D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175E50()) {
            Unknown04 = kEndRaceStep4;
        } else if (ai.func_00110AB8()) {
            Unknown04 = kEndRaceStep8;
        }
    }
    if (Unknown04 == kEndRaceStep4) {
        if (Unknown0C == kRaceLoadModeNone || D_0032B390.Roster.Modes[Unknown0C].View == 0x39) {
            Unknown04 = kEndRaceStep8;
        } else {
            D_0032EDC0.func_001699A0(Unknown0C);
            if (ai.func_001109B0()) {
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
        ai.func_00110A40();
        Unknown04 = kEndRaceStep7;
    }
    if (Unknown04 == kEndRaceStep7) {
        if (!D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175E50() || ai.func_00110AB8()) {
            Unknown04 = kEndRaceStep8;
        }
    }
    if (Unknown04 == kEndRaceStep8 && !D_00337C58->Unknown730->Unknown40->AutoReplay) {
        cReplayOverlay* overlay
            = reinterpret_cast<cReplayOverlay*>(D_00337C58->Unknown730->Unknown38->func_001A7BE0());
        if (!overlay->cBackdropOverlay::Unknown18) {
            D_00337C58->Unknown72C->func_001FF4C8(1.0f);
            ai.func_00110980();
            if (D_0032ECA0 >= 0) {
                D_00337C58->Unknown730->Unknown38->func_001A7848(2, -1);
            } else {
                int count = 0;
                tAIUnknown335400* prizes = D_00335400;
                for (int i = 0; i < D_003353F8; i++) {
                    if (prizes[i].Unknown04 != 7) {
                        count++;
                    }
                }
                if (count) {
                    D_00337C58->Unknown730->Unknown38->func_001A7848(0xD, -1);
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A7848(1, -1);
                }
            }
            D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
            D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175DE0("PreLoad", 1);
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
    if (Unknown04 == kEndRaceStep10 && !D_00337C58->Unknown730->Unknown40->AutoReplay) {
        D_00337C58->Unknown730->Unknown40->startAutoReplay();
    }
    if (Unknown04 == kEndRaceStep12 && !ai.Unknown4F8) {
        cOverlayMan* overlays = D_00337C58->Unknown730->Unknown38;
        overlays->func_001A7860(1, -1);
        overlays->func_001A7848(9, -1);
        reinterpret_cast<cReplayOverlay*>(overlays->func_001A7BE0())->Unknown440 = 1;
        reinterpret_cast<cReplayOverlay*>(overlays->func_001A7BE0())->func_001EF990(1);
        D_00337C58->Unknown730->func_00181D40(0)->Unknown10->func_00175EB8(1);
        Unknown04 = kEndRaceStep10;
    }
    if (Unknown04 == kEndRaceStep11) {
        if (ai.Unknown4F8) {
            return;
        }
        D_00337C58->Unknown730->func_00180A10();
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
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        D_00337C58->Unknown730->func_001814A8(i)->func_00117190();
    }
}
#endif

INCLUDE_ASM("ai/aistate", update__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::update()
{
    int i = 0;
    if (i < D_00337C58->Unknown730->Unknown1C->Unknown88) {
        do {
            cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(i);
            boarder->func_00117180();
            if (boarder->Unknown79C.Unknown3F14) {
                boarder->func_00129628();
            }
            boarder->func_00126748();
            boarder->Unknown42C = boarder->Unknown16C;
            i++;
        } while (i < D_00337C58->Unknown730->Unknown1C->Unknown88);
    }
    D_00337C58->Unknown730->Unknown1C->func_00113A88();
}
#endif

INCLUDE_ASM("ai/aistate", func_001147F8__7cPostAI);
#ifdef SKIP_ASM
void cPostAI::func_001147F8()
{
    int i = 0;
    if (i < D_00337C58->Unknown730->Unknown1C->Unknown88) {
        do {
            cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(i);
            if (boarder->Unknown79C.Unknown3F14) {
                boarder->Unknown46C0.func_0015F7C8();
                boarder->func_00129628();
            }
            boarder->func_00126748();
            boarder->Unknown42C = boarder->Unknown16C;
            i++;
        } while (i < D_00337C58->Unknown730->Unknown1C->Unknown88);
    }
    D_00337C58->Unknown730->Unknown30->func_0014FE18();
    D_00337C58->Unknown730->Unknown30->func_00150428();
}
#endif


INCLUDE_ASM("ai/aistate", func_001148D0__3cAI);
#ifdef SKIP_ASM
bool cAI::func_001148D0()
{
    return D_0032DE8C == 6;
}
#endif

INCLUDE_ASM("ai/aistate", func_001148E8__3cAIi);
#ifdef SKIP_ASM
cPlayer* cAI::func_001148E8(int arg)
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
