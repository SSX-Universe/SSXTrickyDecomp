#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "input/input.h"
#include "input/padcache.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "ui/resultsoverlay.h"
#include "ai/player.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "main/lessonman.h"
#include "main/memcard.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "main/riderstats.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "ui/overlayman.h"
#include "realmem.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// The inputs of the tricks: three tables for each value of a roster entry's TrickSet, with rows of four values.
#endif

INCLUDE_ASM("ai/player", __10cPadRumbleP10cPadDevice);
#ifdef SKIP_ASM
cPadRumble::cPadRumble(cPadDevice* pad)
{
    Pad = pad;
    Unknown4 = 0.0f;
}
#endif

INCLUDE_ASM("ai/player", addHit__10cPadRumbleRC8t4VectorT1);
#ifdef SKIP_ASM
// A hit against a surface: the faster it is, the longer the small motor runs.
void cPadRumble::addHit(const t4Vector& velocity, const t4Vector& normal)
{
    float level = bracket(0.0f, velocity * normal * -1.3888888f, 2.0f);
    if (level > 0.3f && !(cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->isPlayback())) {
        Pad->setSmallMotor(1, static_cast<int>(bracket(0.02f, level * 1.6666666f, 0.1f) * 60.0f));
    }
    if (Unknown4 < level) {
        Unknown4 = level;
    }
}
#endif

INCLUDE_ASM("ai/player", addAmount__10cPadRumblef);
#ifdef SKIP_ASM
void cPadRumble::addAmount(float amount)
{
    if (amount > 0.5f && !(cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->isPlayback())) {
        Pad->setSmallMotor(1, static_cast<int>(bracket(0.02f, amount * 1.6666666f, 0.1f) * 60.0f));
    }
    Unknown4 = bracket(Unknown4, amount + 0.8f, 2.0f);
}
#endif

INCLUDE_ASM("ai/player", update__10cPadRumble);
#ifdef SKIP_ASM
void cPadRumble::update()
{
    if (Unknown4 > 0.0f && !(cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->isPlayback())) {
        Pad->setLargeMotor(2, Unknown4 > 1.0f ? 1.0f : Unknown4);
        Unknown4 = Unknown4 * 0.98333335f - 0.025f;
        if (Unknown4 <= 0.0f) {
            Pad->setLargeMotor(-1, 0.0f);
        }
    } else {
        Pad->setLargeMotor(-1, 0.0f);
    }
}
#endif

INCLUDE_ASM("ai/player", __7cPlayerii);
#ifdef SKIP_ASM
cPlayer::cPlayer(int bucket) : cBoarderHandler(bucket)
{
    ReplayCache = 0;
    Unknown87C = 0;
    if (cAppMan::TheAppMan->Game->Replay) {
        ReplayCache = cAppMan::TheAppMan->Game->Replay->addCache();
        Unknown87C =
            cAppMan::TheAppMan->Game->Replay->addSnapShot(cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated);
    }
    Unknown41C = tUnknown41C_1;
}
#endif

INCLUDE_ASM("ai/player", _$_7cPlayer);
#ifdef SKIP_ASM
cPlayer::~cPlayer()
{
    if (ReplayCache) {
        cAppMan::TheAppMan->Game->Replay->removeCache(ReplayCache);
    }
    if (Unknown87C) {
        cAppMan::TheAppMan->Game->Replay->removeSnapShot(Unknown87C);
    }
    delete Vibration;
}
#endif

INCLUDE_RODATA("ai/player", D_0036F0A0);

INCLUDE_ASM("ai/player", getControlCmd__7cPlayerP14tComputerInput);
#ifdef SKIP_ASM
// The input word of a frame, as each of the rider's control states packs it. ai/computer.cpp has the
// computer riders' view of the same word.
union tComputerInput {
    struct {
        unsigned int Unknown0 : 1;
        int Unknown1 : 6;
        int Unknown7 : 6;
        unsigned int Unknown13 : 19;
    } Ground;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        int Unknown23 : 2;
        int Unknown25 : 2;
        unsigned int Unknown27 : 5;
    } Air;
    struct {
        int Unknown0 : 6;
        unsigned int Unknown6 : 26;
    } Rail;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        int Unknown2 : 6;
        int Unknown8 : 6;
        int Unknown14 : 6;
        int Unknown20 : 6;
        int Unknown26 : 2;
        int Unknown28 : 2;
        unsigned int Unknown30 : 2;
    } Prewind;
    struct {
        unsigned int Unknown0 : 8;
        unsigned int Unknown8 : 1;
        unsigned int Unknown9 : 1;
        unsigned int Unknown10 : 1;
        unsigned int Unknown11 : 1;
        int Unknown12 : 2;
        int Unknown14 : 2;
        int Unknown16 : 2;
        int Unknown18 : 2;
        int Unknown20 : 2;
        int Unknown22 : 2;
        int Unknown24 : 2;
        int Unknown26 : 2;
        unsigned int Unknown28 : 4;
    } Spin;
};

// Descriptive name: the control state and input of one frame, for whoever asks the rider for them. Size 0xC.
struct tBoarderInputRecord {
    /* 0x0 */ eControlState Unknown0; // the rider's ControlState
    /* 0x4 */ eMotionState Unknown4; // the rider's MotionState
    /* 0x8 */ tComputerInput Unknown8;
};

// Descriptive name: the direction of an axis that is over half way out: -1, 0 or 1.
static inline int axisDirection(float value)
{
    return value < -0.5f ? -1 : (0.5f < value ? 1 : 0);
}

// Reads the pad into the frame's input word, for the control state the rider is in (SSX 3's getControlCmd).
void cPlayer::getControlCmd(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tComputerInput));
    tBoarderInputRecord* record = reinterpret_cast<tBoarderInputRecord*>(func_00122FC8());
    if (record) {
        MEM_fill(record, 0, sizeof(tBoarderInputRecord));
        record->Unknown0 = ControlState;
        record->Unknown4 = MotionState;
    } else if (cAppMan::TheAppMan->Game->OverlayMan->isInputBlocked() &&
               (!cAppMan::TheAppMan->Game->Replay || !cAppMan::TheAppMan->Game->Replay->AutoReplay)) {
        if (ControlState == CS_Spin) {
            input->Spin.Unknown0 = 0x1A;
        }
        return;
    }
    if (cAppMan::TheAppMan->Game->LessonMan) {
        cAppMan::TheAppMan->Game->LessonMan->showPose();
    }
    switch (ControlState) {
    case CS_Void:
        break;
    case CS_Bump:
    case CS_Cruise:
    case CS_ChangeFakie:
    case CS_FakieCruise:
    case CS_Gate2Base:
    case CS_LandHard:
    case CS_LandNormal:
    case CS_GetupFromSit: {
        float scale = 31.0f;
        updateSpeedScale();
        input->Air.Unknown5 = static_cast<int>(Input->getAxis(4) * scale);
        input->Air.Unknown1 = Input->isExactPressed(0x1B);
        input->Air.Unknown2 = Input->isExact(0x1B);
        input->Air.Unknown0 = Input->isExactPressed(0x25);
        input->Air.Unknown3 = Input->isAny(0x1D);
        input->Air.Unknown4 = Input->isAnyPressed(0x1D);
        input->Air.Unknown17 = static_cast<int>(Input->getAxis(0) * scale);
        input->Air.Unknown11 = static_cast<int>(Input->getAxis(1) * scale);
        if (Input->isExact(0x26)) {
            input->Air.Unknown23 = axisDirection(-1.0f);
        } else if (Input->isExact(0x27)) {
            input->Air.Unknown23 = axisDirection(1.0f);
        } else {
            input->Air.Unknown23 = axisDirection(Input->getAxis(5));
        }
        input->Air.Unknown25 = axisDirection(Input->getAxis(6));
        cPlayerState::Unknown08 = 0x1A;
        break;
    }
    case CS_Railslide: {
        float scale = 31.0f;
        updateSpeedScale();
        input->Air.Unknown5 = static_cast<int>(Input->getAxis(4) * scale);
        input->Air.Unknown11 = static_cast<int>(Input->getAxis(1) * scale);
        input->Air.Unknown17 = static_cast<int>(Input->getAxis(7) * scale);
        input->Air.Unknown1 = Input->isExactPressed(0x1B);
        input->Air.Unknown2 = Input->isExact(0x1B);
        input->Air.Unknown0 = Input->isExactPressed(0x25);
        input->Air.Unknown3 = Input->isAny(0x22);
        input->Air.Unknown4 = Input->isAny(0x1D);
        break;
    }
    case CS_Prewind: {
        float scale = 31.0f;
        input->Air.Unknown17 = static_cast<int>(Input->getAxis(12) * scale);
        input->Air.Unknown5 = static_cast<int>(Input->getAxis(13) * scale);
        input->Air.Unknown11 = static_cast<int>(Input->getAxis(14) * scale);
        input->Air.Unknown0 = Input->isExactPressed(0x25);
        input->Air.Unknown1 = Input->isExact(0x1B);
        input->Air.Unknown2 = Input->isExact(0x1C);
        input->Air.Unknown3 = Input->isAny(0x1D);
        input->Air.Unknown4 = Input->isAny(0x23);
        break;
    }
    case CS_Jump:
        input->Air.Unknown1 = Input->isExact(0x1B);
        input->Air.Unknown0 = Input->isExactPressed(0x25);
        break;
    case CS_Spin:
        input->Spin.Unknown8 = Input->isExactPressed(0x25);
        input->Spin.Unknown9 = Input->isAny(0x20);
        input->Spin.Unknown10 = Input->isAny(0x21);
        input->Spin.Unknown12 = axisDirection(Input->getAxis(2));
        input->Spin.Unknown14 = axisDirection(Input->getAxis(3));
        input->Spin.Unknown16 = axisDirection(Input->getAxis(8));
        input->Spin.Unknown18 = axisDirection(Input->getAxis(9));
        input->Spin.Unknown20 = axisDirection(Input->getAxis(10));
        input->Spin.Unknown22 = axisDirection(Input->getAxis(11));
        input->Spin.Unknown0 = 0x1A;
        input->Spin.Unknown11 = Input->isExact(0x24);
        if (Input->isExact(0x26)) {
            input->Spin.Unknown24 = axisDirection(-1.0f);
        } else if (Input->isExact(0x27)) {
            input->Spin.Unknown24 = axisDirection(1.0f);
        } else {
            input->Spin.Unknown24 = axisDirection(Input->getAxis(5));
        }
        input->Spin.Unknown26 = axisDirection(Input->getAxis(6));
        if (!input->Spin.Unknown11) {
            if (Input->isExact(0)) {
                input->Spin.Unknown0 = 0;
            }
            if (Input->isExact(1)) {
                input->Spin.Unknown0 = 1;
            }
            if (Input->isExact(2)) {
                input->Spin.Unknown0 = 2;
            }
            if (Input->isExact(3)) {
                input->Spin.Unknown0 = 3;
            }
            if (Input->isExact(4)) {
                input->Spin.Unknown0 = 4;
            }
            if (Input->isExact(5)) {
                input->Spin.Unknown0 = 5;
            }
            if (Input->isExact(6)) {
                input->Spin.Unknown0 = 6;
            }
            if (Input->isExact(7)) {
                input->Spin.Unknown0 = 7;
            }
            if (Input->isExact(8)) {
                input->Spin.Unknown0 = 8;
            }
            if (Input->isExact(9)) {
                input->Spin.Unknown0 = 9;
            }
            if (Input->isExact(10)) {
                input->Spin.Unknown0 = 10;
            }
            if (Input->isExact(11)) {
                input->Spin.Unknown0 = 11;
            }
            if (Input->isExact(12)) {
                input->Spin.Unknown0 = 12;
            }
            if (Input->isExact(13)) {
                input->Spin.Unknown0 = 13;
            }
            if (Input->isExact(14)) {
                input->Spin.Unknown0 = 14;
            }
            if (Input->isExact(15)) {
                input->Spin.Unknown0 = 15;
            }
            if (Input->isExact(16)) {
                input->Spin.Unknown0 = 16;
            }
            if (Input->isExact(17)) {
                input->Spin.Unknown0 = 17;
            }
            if (Input->isExact(18)) {
                input->Spin.Unknown0 = 18;
            }
            if (Input->isExact(19)) {
                input->Spin.Unknown0 = 19;
            }
            if (Input->isExact(20)) {
                input->Spin.Unknown0 = 20;
            }
            if (Input->isExact(21)) {
                input->Spin.Unknown0 = 21;
            }
            if (Input->isExact(22)) {
                input->Spin.Unknown0 = 22;
            }
            if (Input->isExact(23)) {
                input->Spin.Unknown0 = 23;
            }
            if (Input->isExact(24)) {
                input->Spin.Unknown0 = 24;
            }
            if (Input->isExact(25)) {
                input->Spin.Unknown0 = 25;
            }
        }
        break;
    case CS_NaturalAir: {
        float scale = 31.0f;
        input->Prewind.Unknown1 = Input->isExactPressed(0x25);
        input->Prewind.Unknown8 = static_cast<int>(Input->getAxis(4) * scale);
        input->Prewind.Unknown14 = static_cast<int>(Input->getAxis(13) * scale);
        input->Prewind.Unknown20 = static_cast<int>(Input->getAxis(14) * scale);
        input->Prewind.Unknown2 = static_cast<int>(Input->getAxis(1) * scale);
        if (Input->isExact(0x26)) {
            input->Prewind.Unknown26 = axisDirection(-1.0f);
        } else if (Input->isExact(0x27)) {
            input->Prewind.Unknown26 = axisDirection(1.0f);
        } else {
            input->Prewind.Unknown26 = axisDirection(Input->getAxis(5));
        }
        input->Prewind.Unknown28 = axisDirection(Input->getAxis(6));
        cPlayerState::Unknown08 = 0x1A;
        if (Input->isExact(0x24)) {
            input->Prewind.Unknown0 = 1;
        } else {
            if (Input->isExact(0)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(1)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(2)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(3)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(4)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(5)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(6)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(7)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(8)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(9)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(10)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(11)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(12)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(13)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(14)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(15)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(16)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(17)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(18)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(19)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(20)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(21)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(22)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(23)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(24)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(25)) {
                input->Prewind.Unknown0 = 1;
            }
        }
        break;
    }
    case CS_Wipeout: {
        float scale = 31.0f;
        input->Ground.Unknown1 = static_cast<int>(Input->getAxis(10) * scale);
        input->Ground.Unknown7 = static_cast<int>(Input->getAxis(11) * scale);
        input->Ground.Unknown0 = Input->isExactPressed(0x25);
        break;
    }
    case CS_WipeoutRecover:
        input->Ground.Unknown0 = Input->isExactPressed(0x25);
        break;
    case CS_GateAnticipate:
    case CS_GateLaunch:
    case CS_SitAndWait:
        input->Rail.Unknown0 = static_cast<int>(Input->getAxis(15) * 31.0f);
        break;
    case CS_LessonWait:
        input->Ground.Unknown0 = Input->isAnyPressed(0x28);
        break;
    case CS_ResetWait:
        break;
    }
    if (cAppMan::TheAppMan->Game->LessonMan) {
        cAppMan::TheAppMan->Game->LessonMan->stepTrickInput(input);
        cAppMan::TheAppMan->Game->LessonMan->restorePad();
    }
    if (ReplayCache && !ReplayCache->updateControlCmd(*reinterpret_cast<tControlCmd*>(input))) {
        return;
    }
    if (record) {
        record->Unknown8 = *input;
    }
    if (ControlState == CS_Spin) {
        if (input->Spin.Unknown11) {
            if (cPlayerState::Unknown08 == 0x1A) {
                cPlayerState::Unknown08 = func_0011D3D8();
            }
            input->Spin.Unknown0 = cPlayerState::Unknown08;
        } else {
            cPlayerState::Unknown08 = 0x1A;
        }
        input->Spin.Unknown11 = 0;
    }
}
#endif

INCLUDE_RODATA("ai/player", D_0036F118);

INCLUDE_ASM("ai/player", setInput__7cPlayerP6cInput);
#ifdef SKIP_ASM
// Sets up the player's pad from a button map file, and the rumble with it.
void cPlayer::setInput(cInput* input)
{
    int buttons[] = { 0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
                      0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0 };
    cPadConfigParser parser;

    Input = input;
    if (parser.loadFile(Entry->PadConfig)) {
        int (*row)[4] = kTrickInputs[Entry->TrickSet][Entry->BoardKind];
        for (int i = 0; buttons[i] != 0; i++) {
            Input->setButtons(row[i][0], parser.getBoolGrabFirst(i), parser.getBoolGrabSecond(i));
        }
        Input->setButtons(27, parser.getBoolFirst(0), parser.getBoolSecond(0));
        Input->setButtons(28, parser.getBoolFirst(1), parser.getBoolSecond(1));
        Input->setButtons(29, parser.getBoolFirst(2), parser.getBoolSecond(2));
        Input->setButtons(30, parser.getBoolFirst(3), parser.getBoolSecond(3));
        Input->setButtons(31, parser.getBoolFirst(4), parser.getBoolSecond(4));
        Input->setButtons(32, parser.getBoolFirst(5), parser.getBoolSecond(5));
        Input->setButtons(33, parser.getBoolFirst(6), parser.getBoolSecond(6));
        Input->setButtons(34, parser.getBoolFirst(7), parser.getBoolSecond(7));
        Input->setButtons(35, parser.getBoolFirst(8), parser.getBoolSecond(8));
        Input->setButtons(36, parser.getBoolFirst(9), parser.getBoolSecond(9));
        Input->setButtons(37, parser.getBoolFirst(10), parser.getBoolSecond(10));
        Input->setButtons(38, parser.getBoolFirst(11), parser.getBoolSecond(11));
        Input->setButtons(39, parser.getBoolFirst(12), parser.getBoolSecond(12));
        Input->setButtons(40, parser.getBoolFirst(13), parser.getBoolSecond(13));
        Input->setAxis(0, parser.getAnalogFirst(0), parser.getAnalogSecond(0));
        Input->setAxis(1, parser.getAnalogFirst(1), parser.getAnalogSecond(1));
        Input->setAxis(2, parser.getAnalogFirst(2), parser.getAnalogSecond(2));
        Input->setAxis(3, parser.getAnalogFirst(3), parser.getAnalogSecond(3));
        Input->setAxis(4, parser.getAnalogFirst(4), parser.getAnalogSecond(4));
        Input->setAxis(5, parser.getAnalogFirst(5), parser.getAnalogSecond(5));
        Input->setAxis(6, parser.getAnalogFirst(6), parser.getAnalogSecond(6));
        Input->setAxis(7, parser.getAnalogFirst(7), parser.getAnalogSecond(7));
        Input->setAxis(8, parser.getAnalogFirst(8), parser.getAnalogSecond(8));
        Input->setAxis(9, parser.getAnalogFirst(9), parser.getAnalogSecond(9));
        Input->setAxis(10, parser.getAnalogFirst(10), parser.getAnalogSecond(10));
        Input->setAxis(11, parser.getAnalogFirst(11), parser.getAnalogSecond(11));
        Input->setAxis(12, parser.getAnalogFirst(12), parser.getAnalogSecond(12));
        Input->setAxis(13, parser.getAnalogFirst(13), parser.getAnalogSecond(13));
        Input->setAxis(14, parser.getAnalogFirst(14), parser.getAnalogSecond(14));
        Input->setAxis(15, parser.getAnalogFirst(15), parser.getAnalogSecond(15));
        row = kTrickInputs[Entry->TrickSet][riderBoard(Entry->Rider, 0).Unknown08];
        for (int j = 0; buttons[j] != 0; j++) {
            Input->func_00179850(row[j][0], parser.getBoolGrabFirst(j));
        }
        Input->func_00179850(27, parser.getBoolFirst(0));
        Input->func_00179850(28, parser.getBoolFirst(1));
        Input->func_00179850(29, parser.getBoolFirst(2));
        Input->func_00179850(30, parser.getBoolFirst(3));
        Input->func_00179850(31, parser.getBoolFirst(4));
        Input->func_00179850(32, parser.getBoolFirst(5));
        Input->func_00179850(33, parser.getBoolFirst(6));
        Input->func_00179850(34, parser.getBoolFirst(7));
        Input->func_00179850(35, parser.getBoolFirst(8));
        Input->func_00179850(36, parser.getBoolFirst(9));
        Input->func_00179850(37, parser.getBoolFirst(10));
        Input->func_00179850(38, parser.getBoolFirst(11));
        Input->func_00179850(39, parser.getBoolFirst(12));
        Input->func_00179850(40, parser.getBoolFirst(13));
    }
    Vibration = new ("Vibration", 0) cPadRumble(Input->Pad);
}
#endif

INCLUDE_ASM("ai/player", updateSpeedScale__7cPlayer);
#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range, as in ai/boarderanim.cpp and ai/computer.cpp.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
// Changes the rider's speed by how close the rider of the slot in use is, and in which direction.
void cPlayer::updateSpeedScale()
{
    float scale = 1.0f;
    if (Unknown100 >= 0) {
        tOpponentInfo& slot = Slots[Unknown100];
        float amount = slot.XYDist * fCos(slot.Theta - PathHeading + 3.1415927f);
        if (amount < LoCheckOffset) {
            scale += (amount - LoCheckOffset) / LoCheckOffset;
            scale *= 1.0940528f;
        }
    }
    updateTimeWarp(clamp(scale, 1.0f, 1.1657194f));
}
#endif

INCLUDE_ASM("ai/player", isEventAhead__7cPlayerif);
#ifdef SKIP_ASM
bool cPlayer::isEventAhead(int type, float distance)
{
    tPathEventNode** events;
    int typeMask = 0;
    int count = AIPath->getEventsInRange(PrevPathParam, PathParam + distance, &events,
                                                       &typeMask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == type) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/player", rumbleOnHit__7cPlayerRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cPlayer::rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    cBoarder::rumbleOnHit(position, a, b);
    if (cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->isPlayback()) {
        return;
    }
    Vibration->addHit(a, b);
}
#endif

INCLUDE_ASM("ai/player", rumble__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::rumble(float amount)
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (!replay || !replay->isPlayback()) {
        Vibration->addAmount(amount);
    }
}
#endif

INCLUDE_ASM("ai/player", update__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::update()
{
    cBoarder::update();
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (!replay || !replay->isPlayback()) {
        Vibration->update();
    }
}
#endif

INCLUDE_ASM("ai/player", writeToReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    cPlayerState* state = this;
    state->StateSize = sizeof(cPlayerState);
    state->StateMarker = 0xDEADBF11;
    data->write(reinterpret_cast<const char*>(state), sizeof(cPlayerState));
}
#endif

INCLUDE_ASM("ai/player", readFromReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(static_cast<cPlayerState*>(this)), sizeof(cPlayerState));
}
#endif

INCLUDE_ASM("ai/player", _GLOBAL_$I$__10cPadRumbleP10cPadDevice);

INCLUDE_ASM("ai/player", func_00153538__7cPlayeri);

INCLUDE_ASM("ai/player", func_00153558__7cPlayeri);

INCLUDE_ASM("ai/player", func_00122D68__7cPlayer);

INCLUDE_ASM("ai/player", func_00122D70__7cPlayer);

INCLUDE_ASM("ai/player", func_00122D80__7cPlayerf);

INCLUDE_ASM("ai/player", func_00122D88__7cPlayerf);

INCLUDE_ASM("ai/player", func_00122D90__7cPlayeri);

INCLUDE_ASM("ai/player", getInput__7cPlayer);

INCLUDE_RODATA("ai/player", _vt$7cPlayer$8cBoarder);

INCLUDE_RODATA("ai/player", _vt$7cPlayer);

INCLUDE_ASM("ai/player", __tf7cPlayer);

INCLUDE_ASM("ai/player", func_001536C8__Fv);
#ifdef SKIP_ASM
// No reference to this function or to the next one is known.
int func_001536C8()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/player", func_001536D0__Fv);
#ifdef SKIP_ASM
int func_001536D0()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/player", func_001536D8__Fv);
#ifdef SKIP_ASM
void func_001536D8()
{
}
#endif

INCLUDE_ASM("ai/player", func_001536E0__Fv);
#ifdef SKIP_ASM
void func_001536E0()
{
}
#endif

INCLUDE_ASM("ai/player", func_001536E8__Fv);
#ifdef SKIP_ASM
void func_001536E8()
{
}
#endif

INCLUDE_ASM("ai/player", func_001536F0__Fv);
#ifdef SKIP_ASM
void func_001536F0()
{
}
#endif

INCLUDE_ASM("ai/player", func_001536F8);

INCLUDE_ASM("ai/player", func_00153718);

INCLUDE_RODATA("ai/player", D_0036F2F8);

INCLUDE_ASM("ai/player", __tf12cPlayerState);
