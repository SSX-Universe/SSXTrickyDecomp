#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "ai/player.h"
#include "ai/ai.h"
#include "input/input.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "_Unknown/tu_00169E38.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "ui/overlayman.h"
#include "realmem.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// The inputs of the tricks: three tables for each value of a roster entry's Unknown5C, with rows of four values.
#endif

INCLUDE_ASM("ai/player", __7cPlayerii);
#ifdef SKIP_ASM
cPlayer::cPlayer(int bucket) : cBoarderHandler(bucket)
{
    ReplayCache = 0;
    Unknown87C = 0;
    if (cAppMan::TheAppMan->Unknown730->Unknown40) {
        ReplayCache = cAppMan::TheAppMan->Unknown730->Unknown40->addCache();
        Unknown87C = cAppMan::TheAppMan->Unknown730->Unknown40->addSnapShot(cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C);
    }
    Unknown41C = tUnknown41C_1;
}
#endif

INCLUDE_ASM("ai/player", _$_7cPlayer);
#ifdef SKIP_ASM
cPlayer::~cPlayer()
{
    if (ReplayCache) {
        cAppMan::TheAppMan->Unknown730->Unknown40->removeCache(ReplayCache);
    }
    if (Unknown87C) {
        cAppMan::TheAppMan->Unknown730->Unknown40->removeSnapShot(Unknown87C);
    }
    delete Unknown874;
}
#endif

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
    /* 0x0 */ eControlState Unknown0; // the rider's Unknown428
    /* 0x4 */ eMotionState Unknown4; // the rider's Unknown424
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
        record->Unknown0 = Unknown428;
        record->Unknown4 = Unknown424;
    } else if (cAppMan::TheAppMan->Unknown730->Unknown38->func_001A77A8() &&
               (!cAppMan::TheAppMan->Unknown730->Unknown40 || !cAppMan::TheAppMan->Unknown730->Unknown40->AutoReplay)) {
        if (Unknown428 == CS_Spin) {
            input->Spin.Unknown0 = 0x1A;
        }
        return;
    }
    if (cAppMan::TheAppMan->Unknown730->LessonMan) {
        cAppMan::TheAppMan->Unknown730->LessonMan->showPose();
    }
    switch (Unknown428) {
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
        input->Air.Unknown5 = static_cast<int>(Unknown870->getAxis(4) * scale);
        input->Air.Unknown1 = Unknown870->isExactPressed(0x1B);
        input->Air.Unknown2 = Unknown870->isExact(0x1B);
        input->Air.Unknown0 = Unknown870->isExactPressed(0x25);
        input->Air.Unknown3 = Unknown870->isAny(0x1D);
        input->Air.Unknown4 = Unknown870->isAnyPressed(0x1D);
        input->Air.Unknown17 = static_cast<int>(Unknown870->getAxis(0) * scale);
        input->Air.Unknown11 = static_cast<int>(Unknown870->getAxis(1) * scale);
        if (Unknown870->isExact(0x26)) {
            input->Air.Unknown23 = axisDirection(-1.0f);
        } else if (Unknown870->isExact(0x27)) {
            input->Air.Unknown23 = axisDirection(1.0f);
        } else {
            input->Air.Unknown23 = axisDirection(Unknown870->getAxis(5));
        }
        input->Air.Unknown25 = axisDirection(Unknown870->getAxis(6));
        cPlayerState::Unknown08 = 0x1A;
        break;
    }
    case CS_Railslide: {
        float scale = 31.0f;
        updateSpeedScale();
        input->Air.Unknown5 = static_cast<int>(Unknown870->getAxis(4) * scale);
        input->Air.Unknown11 = static_cast<int>(Unknown870->getAxis(1) * scale);
        input->Air.Unknown17 = static_cast<int>(Unknown870->getAxis(7) * scale);
        input->Air.Unknown1 = Unknown870->isExactPressed(0x1B);
        input->Air.Unknown2 = Unknown870->isExact(0x1B);
        input->Air.Unknown0 = Unknown870->isExactPressed(0x25);
        input->Air.Unknown3 = Unknown870->isAny(0x22);
        input->Air.Unknown4 = Unknown870->isAny(0x1D);
        break;
    }
    case CS_Prewind: {
        float scale = 31.0f;
        input->Air.Unknown17 = static_cast<int>(Unknown870->getAxis(12) * scale);
        input->Air.Unknown5 = static_cast<int>(Unknown870->getAxis(13) * scale);
        input->Air.Unknown11 = static_cast<int>(Unknown870->getAxis(14) * scale);
        input->Air.Unknown0 = Unknown870->isExactPressed(0x25);
        input->Air.Unknown1 = Unknown870->isExact(0x1B);
        input->Air.Unknown2 = Unknown870->isExact(0x1C);
        input->Air.Unknown3 = Unknown870->isAny(0x1D);
        input->Air.Unknown4 = Unknown870->isAny(0x23);
        break;
    }
    case CS_Jump:
        input->Air.Unknown1 = Unknown870->isExact(0x1B);
        input->Air.Unknown0 = Unknown870->isExactPressed(0x25);
        break;
    case CS_Spin:
        input->Spin.Unknown8 = Unknown870->isExactPressed(0x25);
        input->Spin.Unknown9 = Unknown870->isAny(0x20);
        input->Spin.Unknown10 = Unknown870->isAny(0x21);
        input->Spin.Unknown12 = axisDirection(Unknown870->getAxis(2));
        input->Spin.Unknown14 = axisDirection(Unknown870->getAxis(3));
        input->Spin.Unknown16 = axisDirection(Unknown870->getAxis(8));
        input->Spin.Unknown18 = axisDirection(Unknown870->getAxis(9));
        input->Spin.Unknown20 = axisDirection(Unknown870->getAxis(10));
        input->Spin.Unknown22 = axisDirection(Unknown870->getAxis(11));
        input->Spin.Unknown0 = 0x1A;
        input->Spin.Unknown11 = Unknown870->isExact(0x24);
        if (Unknown870->isExact(0x26)) {
            input->Spin.Unknown24 = axisDirection(-1.0f);
        } else if (Unknown870->isExact(0x27)) {
            input->Spin.Unknown24 = axisDirection(1.0f);
        } else {
            input->Spin.Unknown24 = axisDirection(Unknown870->getAxis(5));
        }
        input->Spin.Unknown26 = axisDirection(Unknown870->getAxis(6));
        if (!input->Spin.Unknown11) {
            if (Unknown870->isExact(0)) {
                input->Spin.Unknown0 = 0;
            }
            if (Unknown870->isExact(1)) {
                input->Spin.Unknown0 = 1;
            }
            if (Unknown870->isExact(2)) {
                input->Spin.Unknown0 = 2;
            }
            if (Unknown870->isExact(3)) {
                input->Spin.Unknown0 = 3;
            }
            if (Unknown870->isExact(4)) {
                input->Spin.Unknown0 = 4;
            }
            if (Unknown870->isExact(5)) {
                input->Spin.Unknown0 = 5;
            }
            if (Unknown870->isExact(6)) {
                input->Spin.Unknown0 = 6;
            }
            if (Unknown870->isExact(7)) {
                input->Spin.Unknown0 = 7;
            }
            if (Unknown870->isExact(8)) {
                input->Spin.Unknown0 = 8;
            }
            if (Unknown870->isExact(9)) {
                input->Spin.Unknown0 = 9;
            }
            if (Unknown870->isExact(10)) {
                input->Spin.Unknown0 = 10;
            }
            if (Unknown870->isExact(11)) {
                input->Spin.Unknown0 = 11;
            }
            if (Unknown870->isExact(12)) {
                input->Spin.Unknown0 = 12;
            }
            if (Unknown870->isExact(13)) {
                input->Spin.Unknown0 = 13;
            }
            if (Unknown870->isExact(14)) {
                input->Spin.Unknown0 = 14;
            }
            if (Unknown870->isExact(15)) {
                input->Spin.Unknown0 = 15;
            }
            if (Unknown870->isExact(16)) {
                input->Spin.Unknown0 = 16;
            }
            if (Unknown870->isExact(17)) {
                input->Spin.Unknown0 = 17;
            }
            if (Unknown870->isExact(18)) {
                input->Spin.Unknown0 = 18;
            }
            if (Unknown870->isExact(19)) {
                input->Spin.Unknown0 = 19;
            }
            if (Unknown870->isExact(20)) {
                input->Spin.Unknown0 = 20;
            }
            if (Unknown870->isExact(21)) {
                input->Spin.Unknown0 = 21;
            }
            if (Unknown870->isExact(22)) {
                input->Spin.Unknown0 = 22;
            }
            if (Unknown870->isExact(23)) {
                input->Spin.Unknown0 = 23;
            }
            if (Unknown870->isExact(24)) {
                input->Spin.Unknown0 = 24;
            }
            if (Unknown870->isExact(25)) {
                input->Spin.Unknown0 = 25;
            }
        }
        break;
    case CS_NaturalAir: {
        float scale = 31.0f;
        input->Prewind.Unknown1 = Unknown870->isExactPressed(0x25);
        input->Prewind.Unknown8 = static_cast<int>(Unknown870->getAxis(4) * scale);
        input->Prewind.Unknown14 = static_cast<int>(Unknown870->getAxis(13) * scale);
        input->Prewind.Unknown20 = static_cast<int>(Unknown870->getAxis(14) * scale);
        input->Prewind.Unknown2 = static_cast<int>(Unknown870->getAxis(1) * scale);
        if (Unknown870->isExact(0x26)) {
            input->Prewind.Unknown26 = axisDirection(-1.0f);
        } else if (Unknown870->isExact(0x27)) {
            input->Prewind.Unknown26 = axisDirection(1.0f);
        } else {
            input->Prewind.Unknown26 = axisDirection(Unknown870->getAxis(5));
        }
        input->Prewind.Unknown28 = axisDirection(Unknown870->getAxis(6));
        cPlayerState::Unknown08 = 0x1A;
        if (Unknown870->isExact(0x24)) {
            input->Prewind.Unknown0 = 1;
        } else {
            if (Unknown870->isExact(0)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(1)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(2)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(3)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(4)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(5)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(6)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(7)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(8)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(9)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(10)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(11)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(12)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(13)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(14)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(15)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(16)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(17)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(18)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(19)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(20)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(21)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(22)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(23)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(24)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Unknown870->isExact(25)) {
                input->Prewind.Unknown0 = 1;
            }
        }
        break;
    }
    case CS_Wipeout: {
        float scale = 31.0f;
        input->Ground.Unknown1 = static_cast<int>(Unknown870->getAxis(10) * scale);
        input->Ground.Unknown7 = static_cast<int>(Unknown870->getAxis(11) * scale);
        input->Ground.Unknown0 = Unknown870->isExactPressed(0x25);
        break;
    }
    case CS_WipeoutRecover:
        input->Ground.Unknown0 = Unknown870->isExactPressed(0x25);
        break;
    case CS_GateAnticipate:
    case CS_GateLaunch:
    case CS_SitAndWait:
        input->Rail.Unknown0 = static_cast<int>(Unknown870->getAxis(15) * 31.0f);
        break;
    case CS_LessonWait:
        input->Ground.Unknown0 = Unknown870->isAnyPressed(0x28);
        break;
    case CS_ResetWait:
        break;
    }
    if (cAppMan::TheAppMan->Unknown730->LessonMan) {
        cAppMan::TheAppMan->Unknown730->LessonMan->func_0014B8A8(input);
        cAppMan::TheAppMan->Unknown730->LessonMan->restorePad();
    }
    if (ReplayCache && !ReplayCache->updateControlCmd(*reinterpret_cast<tControlCmd*>(input))) {
        return;
    }
    if (record) {
        record->Unknown8 = *input;
    }
    if (Unknown428 == CS_Spin) {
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
    cInputParserUnknown parser;

    Unknown870 = input;
    if (parser.loadFile(Unknown464->Unknown6C)) {
        int (*row)[4] = kTrickInputs[Unknown464->Unknown5C][Unknown464->Unknown44];
        for (int i = 0; buttons[i] != 0; i++) {
            Unknown870->setButtons(row[i][0], parser.func_0017A128(i), parser.func_0017A138(i));
        }
        Unknown870->setButtons(27, parser.func_0017A018(0), parser.func_0017A028(0));
        Unknown870->setButtons(28, parser.func_0017A018(1), parser.func_0017A028(1));
        Unknown870->setButtons(29, parser.func_0017A018(2), parser.func_0017A028(2));
        Unknown870->setButtons(30, parser.func_0017A018(3), parser.func_0017A028(3));
        Unknown870->setButtons(31, parser.func_0017A018(4), parser.func_0017A028(4));
        Unknown870->setButtons(32, parser.func_0017A018(5), parser.func_0017A028(5));
        Unknown870->setButtons(33, parser.func_0017A018(6), parser.func_0017A028(6));
        Unknown870->setButtons(34, parser.func_0017A018(7), parser.func_0017A028(7));
        Unknown870->setButtons(35, parser.func_0017A018(8), parser.func_0017A028(8));
        Unknown870->setButtons(36, parser.func_0017A018(9), parser.func_0017A028(9));
        Unknown870->setButtons(37, parser.func_0017A018(10), parser.func_0017A028(10));
        Unknown870->setButtons(38, parser.func_0017A018(11), parser.func_0017A028(11));
        Unknown870->setButtons(39, parser.func_0017A018(12), parser.func_0017A028(12));
        Unknown870->setButtons(40, parser.func_0017A018(13), parser.func_0017A028(13));
        Unknown870->setAxis(0, parser.func_0017A108(0), parser.func_0017A118(0));
        Unknown870->setAxis(1, parser.func_0017A108(1), parser.func_0017A118(1));
        Unknown870->setAxis(2, parser.func_0017A108(2), parser.func_0017A118(2));
        Unknown870->setAxis(3, parser.func_0017A108(3), parser.func_0017A118(3));
        Unknown870->setAxis(4, parser.func_0017A108(4), parser.func_0017A118(4));
        Unknown870->setAxis(5, parser.func_0017A108(5), parser.func_0017A118(5));
        Unknown870->setAxis(6, parser.func_0017A108(6), parser.func_0017A118(6));
        Unknown870->setAxis(7, parser.func_0017A108(7), parser.func_0017A118(7));
        Unknown870->setAxis(8, parser.func_0017A108(8), parser.func_0017A118(8));
        Unknown870->setAxis(9, parser.func_0017A108(9), parser.func_0017A118(9));
        Unknown870->setAxis(10, parser.func_0017A108(10), parser.func_0017A118(10));
        Unknown870->setAxis(11, parser.func_0017A108(11), parser.func_0017A118(11));
        Unknown870->setAxis(12, parser.func_0017A108(12), parser.func_0017A118(12));
        Unknown870->setAxis(13, parser.func_0017A108(13), parser.func_0017A118(13));
        Unknown870->setAxis(14, parser.func_0017A108(14), parser.func_0017A118(14));
        Unknown870->setAxis(15, parser.func_0017A108(15), parser.func_0017A118(15));
        row = kTrickInputs[Unknown464->Unknown5C][riderBoard(Unknown464->Unknown38, 0).Unknown08];
        for (int j = 0; buttons[j] != 0; j++) {
            Unknown870->func_00179850(row[j][0], parser.func_0017A128(j));
        }
        Unknown870->func_00179850(27, parser.func_0017A018(0));
        Unknown870->func_00179850(28, parser.func_0017A018(1));
        Unknown870->func_00179850(29, parser.func_0017A018(2));
        Unknown870->func_00179850(30, parser.func_0017A018(3));
        Unknown870->func_00179850(31, parser.func_0017A018(4));
        Unknown870->func_00179850(32, parser.func_0017A018(5));
        Unknown870->func_00179850(33, parser.func_0017A018(6));
        Unknown870->func_00179850(34, parser.func_0017A018(7));
        Unknown870->func_00179850(35, parser.func_0017A018(8));
        Unknown870->func_00179850(36, parser.func_0017A018(9));
        Unknown870->func_00179850(37, parser.func_0017A018(10));
        Unknown870->func_00179850(38, parser.func_0017A018(11));
        Unknown870->func_00179850(39, parser.func_0017A018(12));
        Unknown870->func_00179850(40, parser.func_0017A018(13));
    }
    Unknown874 = new ("Vibration", 0) cUnknown150A70(Unknown870->Pad);
}
#endif

INCLUDE_ASM("ai/player", updateSpeedScale__7cPlayer);
#ifdef SKIP_ASM
// Descriptive name: a value kept inside a range, as in tu_0015F060.cpp and ai/computer.cpp.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
// Changes the rider's speed by how close the rider of the slot in use is, and in which direction.
void cPlayer::updateSpeedScale()
{
    float scale = 1.0f;
    if (Unknown100 >= 0) {
        tAIUnknownSlot& slot = Slots[Unknown100];
        float amount = slot.XYDist * fCos(slot.Theta - PathHeading + 3.1415927f);
        if (amount < Unknown104) {
            scale += (amount - Unknown104) / Unknown104;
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
    int count = AIPath->getEventsInRange(Unknown340, PathParam + distance, &events,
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
    if (cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->isPlayback()) {
        return;
    }
    Unknown874->addHit(a, b);
}
#endif

INCLUDE_ASM("ai/player", rumble__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::rumble(float amount)
{
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (!replay || !replay->isPlayback()) {
        Unknown874->addAmount(amount);
    }
}
#endif

INCLUDE_ASM("ai/player", update__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::update()
{
    cBoarder::update();
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (!replay || !replay->isPlayback()) {
        Unknown874->update();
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

INCLUDE_ASM("ai/player", _GLOBAL_$I$__7cPlayerii);

INCLUDE_ASM("ai/player", func_00153538__7cPlayeri);
#ifdef SKIP_ASM
cUnknown193A78* cPlayer::func_00153538(int index)
{
    if (Unknown87C) {
        return Unknown87C->Unknown08[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/player", func_00153558__7cPlayeri);
#ifdef SKIP_ASM
bool cPlayer::func_00153558(int index)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown08[index];
        return slot && slot->Unknown00;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/player", func_00122D68__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_00122D68()
{
    if (Unknown87C) {
        Unknown87C->func_001932E8();
    }
}
#endif

INCLUDE_ASM("ai/player", func_00122D70__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_00122D70()
{
    if (Unknown87C) {
        Unknown87C->func_00193448();
    }
}
#endif

INCLUDE_ASM("ai/player", func_00122D80__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_00122D80(float value)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown04;
        if (slot && value != 0.0f) {
            slot->Unknown10 = value;
        }
    }
}
#endif

INCLUDE_ASM("ai/player", func_00122D88__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_00122D88(float value)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown04;
        if (slot && value != 0.0f) {
            slot->Unknown0C = value;
        }
    }
}
#endif

INCLUDE_ASM("ai/player", func_00122D90__7cPlayeri);
#ifdef SKIP_ASM
void cPlayer::func_00122D90(int value)
{
    if (Unknown87C) {
        Unknown87C->func_00193370(value);
    }
}
#endif

INCLUDE_ASM("ai/player", getInput__7cPlayer);
#ifdef SKIP_ASM
cInput* cPlayer::getInput()
{
    return Unknown870;
}
#endif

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
