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
#include "math/eamath.h"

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
    Driver = kDriver_Player;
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
        input->Air.Unknown5 = static_cast<int>(Input->getAxis(kISAxis_Turn) * scale);
        input->Air.Unknown1 = Input->isExactPressed(kIS_Antic);
        input->Air.Unknown2 = Input->isExact(kIS_Antic);
        input->Air.Unknown0 = Input->isExactPressed(kIS_Reset);
        input->Air.Unknown3 = Input->isAny(kIS_Boost);
        input->Air.Unknown4 = Input->isAnyPressed(kIS_Boost);
        input->Air.Unknown17 = static_cast<int>(Input->getAxis(kISAxis_Brake) * scale);
        input->Air.Unknown11 = static_cast<int>(Input->getAxis(kISAxis_Crouch) * scale);
        if (Input->isExact(kIS_ShoveLeft)) {
            input->Air.Unknown23 = axisDirection(-1.0f);
        } else if (Input->isExact(kIS_ShoveRight)) {
            input->Air.Unknown23 = axisDirection(1.0f);
        } else {
            input->Air.Unknown23 = axisDirection(Input->getAxis(kISAxis_ShoveSide));
        }
        input->Air.Unknown25 = axisDirection(Input->getAxis(kISAxis_ShoveFwd));
        cPlayerState::Unknown08 = 0x1A;
        break;
    }
    case CS_Railslide: {
        float scale = 31.0f;
        updateSpeedScale();
        input->Air.Unknown5 = static_cast<int>(Input->getAxis(kISAxis_Turn) * scale);
        input->Air.Unknown11 = static_cast<int>(Input->getAxis(kISAxis_Crouch) * scale);
        input->Air.Unknown17 = static_cast<int>(Input->getAxis(kISAxis_RailSpin) * scale);
        input->Air.Unknown1 = Input->isExactPressed(kIS_Antic);
        input->Air.Unknown2 = Input->isExact(kIS_Antic);
        input->Air.Unknown0 = Input->isExactPressed(kIS_Reset);
        input->Air.Unknown3 = Input->isAny(kIS_RailSpinMode);
        input->Air.Unknown4 = Input->isAny(kIS_Boost);
        break;
    }
    case CS_Prewind: {
        float scale = 31.0f;
        input->Air.Unknown17 = static_cast<int>(Input->getAxis(kISAxis_PrewindTurn) * scale);
        input->Air.Unknown5 = static_cast<int>(Input->getAxis(kISAxis_PrewindSpin) * scale);
        input->Air.Unknown11 = static_cast<int>(Input->getAxis(kISAxis_PrewindFlip) * scale);
        input->Air.Unknown0 = Input->isExactPressed(kIS_Reset);
        input->Air.Unknown1 = Input->isExact(kIS_Antic);
        input->Air.Unknown2 = Input->isExact(kIS_AnticAbort);
        input->Air.Unknown3 = Input->isAny(kIS_Boost);
        input->Air.Unknown4 = Input->isAny(kIS_PrewindTurnMode);
        break;
    }
    case CS_Jump:
        input->Air.Unknown1 = Input->isExact(kIS_Antic);
        input->Air.Unknown0 = Input->isExactPressed(kIS_Reset);
        break;
    case CS_Spin:
        input->Spin.Unknown8 = Input->isExactPressed(kIS_Reset);
        input->Spin.Unknown9 = Input->isAny(kIS_Tweak);
        input->Spin.Unknown10 = Input->isAny(kIS_LateSpinMode);
        input->Spin.Unknown12 = axisDirection(Input->getAxis(kISAxis_Spin));
        input->Spin.Unknown14 = axisDirection(Input->getAxis(kISAxis_Flip));
        input->Spin.Unknown16 = axisDirection(Input->getAxis(kISAxis_LateSpin));
        input->Spin.Unknown18 = axisDirection(Input->getAxis(kISAxis_LateFlip));
        input->Spin.Unknown20 = axisDirection(Input->getAxis(kISAxis_AirTurn));
        input->Spin.Unknown22 = axisDirection(Input->getAxis(kISAxis_AirTilt));
        input->Spin.Unknown0 = 0x1A;
        input->Spin.Unknown11 = Input->isExact(kIS_RandomGrab);
        if (Input->isExact(kIS_ShoveLeft)) {
            input->Spin.Unknown24 = axisDirection(-1.0f);
        } else if (Input->isExact(kIS_ShoveRight)) {
            input->Spin.Unknown24 = axisDirection(1.0f);
        } else {
            input->Spin.Unknown24 = axisDirection(Input->getAxis(kISAxis_ShoveSide));
        }
        input->Spin.Unknown26 = axisDirection(Input->getAxis(kISAxis_ShoveFwd));
        if (!input->Spin.Unknown11) {
            if (Input->isExact(kIS_CanadianBacon)) {
                input->Spin.Unknown0 = 0;
            }
            if (Input->isExact(kIS_ChickenSalad)) {
                input->Spin.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Crail)) {
                input->Spin.Unknown0 = 2;
            }
            if (Input->isExact(kIS_Cross)) {
                input->Spin.Unknown0 = 3;
            }
            if (Input->isExact(kIS_Experimental)) {
                input->Spin.Unknown0 = 4;
            }
            if (Input->isExact(kIS_FlyingSquirrel)) {
                input->Spin.Unknown0 = 5;
            }
            if (Input->isExact(kIS_Indy)) {
                input->Spin.Unknown0 = 6;
            }
            if (Input->isExact(kIS_Iguana)) {
                input->Spin.Unknown0 = 7;
            }
            if (Input->isExact(kIS_Japan)) {
                input->Spin.Unknown0 = 8;
            }
            if (Input->isExact(kIS_Lein)) {
                input->Spin.Unknown0 = 9;
            }
            if (Input->isExact(kIS_Melancholy)) {
                input->Spin.Unknown0 = 10;
            }
            if (Input->isExact(kIS_Method)) {
                input->Spin.Unknown0 = 11;
            }
            if (Input->isExact(kIS_Mute)) {
                input->Spin.Unknown0 = 12;
            }
            if (Input->isExact(kIS_Nosegrab)) {
                input->Spin.Unknown0 = 13;
            }
            if (Input->isExact(kIS_Nuclear)) {
                input->Spin.Unknown0 = 14;
            }
            if (Input->isExact(kIS_RoastBeef)) {
                input->Spin.Unknown0 = 15;
            }
            if (Input->isExact(kIS_Rocket)) {
                input->Spin.Unknown0 = 16;
            }
            if (Input->isExact(kIS_Seatbelt)) {
                input->Spin.Unknown0 = 17;
            }
            if (Input->isExact(kIS_Skunk)) {
                input->Spin.Unknown0 = 18;
            }
            if (Input->isExact(kIS_Slob)) {
                input->Spin.Unknown0 = 19;
            }
            if (Input->isExact(kIS_Spaghetti)) {
                input->Spin.Unknown0 = 20;
            }
            if (Input->isExact(kIS_Stiffy)) {
                input->Spin.Unknown0 = 21;
            }
            if (Input->isExact(kIS_Stalefish)) {
                input->Spin.Unknown0 = 22;
            }
            if (Input->isExact(kIS_Stalemaskey)) {
                input->Spin.Unknown0 = 23;
            }
            if (Input->isExact(kIS_SwissCheese)) {
                input->Spin.Unknown0 = 24;
            }
            if (Input->isExact(kIS_Tailgrab)) {
                input->Spin.Unknown0 = 25;
            }
        }
        break;
    case CS_NaturalAir: {
        float scale = 31.0f;
        input->Prewind.Unknown1 = Input->isExactPressed(kIS_Reset);
        input->Prewind.Unknown8 = static_cast<int>(Input->getAxis(kISAxis_Turn) * scale);
        input->Prewind.Unknown14 = static_cast<int>(Input->getAxis(kISAxis_PrewindSpin) * scale);
        input->Prewind.Unknown20 = static_cast<int>(Input->getAxis(kISAxis_PrewindFlip) * scale);
        input->Prewind.Unknown2 = static_cast<int>(Input->getAxis(kISAxis_Crouch) * scale);
        if (Input->isExact(kIS_ShoveLeft)) {
            input->Prewind.Unknown26 = axisDirection(-1.0f);
        } else if (Input->isExact(kIS_ShoveRight)) {
            input->Prewind.Unknown26 = axisDirection(1.0f);
        } else {
            input->Prewind.Unknown26 = axisDirection(Input->getAxis(kISAxis_ShoveSide));
        }
        input->Prewind.Unknown28 = axisDirection(Input->getAxis(kISAxis_ShoveFwd));
        cPlayerState::Unknown08 = 0x1A;
        if (Input->isExact(kIS_RandomGrab)) {
            input->Prewind.Unknown0 = 1;
        } else {
            if (Input->isExact(kIS_CanadianBacon)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_ChickenSalad)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Crail)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Cross)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Experimental)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_FlyingSquirrel)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Indy)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Iguana)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Japan)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Lein)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Melancholy)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Method)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Mute)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Nosegrab)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Nuclear)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_RoastBeef)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Rocket)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Seatbelt)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Skunk)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Slob)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Spaghetti)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Stiffy)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Stalefish)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Stalemaskey)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_SwissCheese)) {
                input->Prewind.Unknown0 = 1;
            }
            if (Input->isExact(kIS_Tailgrab)) {
                input->Prewind.Unknown0 = 1;
            }
        }
        break;
    }
    case CS_Wipeout: {
        float scale = 31.0f;
        input->Ground.Unknown1 = static_cast<int>(Input->getAxis(kISAxis_AirTurn) * scale);
        input->Ground.Unknown7 = static_cast<int>(Input->getAxis(kISAxis_AirTilt) * scale);
        input->Ground.Unknown0 = Input->isExactPressed(kIS_Reset);
        break;
    }
    case CS_WipeoutRecover:
        input->Ground.Unknown0 = Input->isExactPressed(kIS_Reset);
        break;
    case CS_GateAnticipate:
    case CS_GateLaunch:
    case CS_SitAndWait:
        input->Rail.Unknown0 = static_cast<int>(Input->getAxis(kISAxis_GateRock) * 31.0f);
        break;
    case CS_LessonWait:
        input->Ground.Unknown0 = Input->isAnyPressed(kIS_LessonWait);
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

INCLUDE_ASM("ai/player", setInput__7cPlayerP6cInput);
#ifdef SKIP_ASM
// Sets up the player's pad from a button map file, and the rumble with it.
void cPlayer::setInput(cInput* input)
{
    // Every combination of the shoulder buttons, in the order of the button map's grabs.
    int buttons[] = {
        PAD_LSHIFT2,
        PAD_RSHIFT,
        PAD_RSHIFT2,
        PAD_LSHIFT,
        PAD_RSHIFT | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT2,
        PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT,
        PAD_RSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT | PAD_RSHIFT2,
        PAD_RSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_SHOULDERS,
        0,
    };
    cPadConfigParser parser;

    Input = input;
    if (parser.loadFile(Entry->PadConfig)) {
        int (*row)[4] = kTrickInputs[Entry->TrickSet][Entry->BoardKind];
        for (int i = 0; buttons[i] != 0; i++) {
            Input->setButtons(row[i][0], parser.getBoolGrabButtons(i), parser.getBoolGrabOthers(i));
        }
        setMappedButtons(Input, parser, kIS_Antic);
        setMappedButtons(Input, parser, kIS_AnticAbort);
        setMappedButtons(Input, parser, kIS_Boost);
        setMappedButtons(Input, parser, kIS_CameraToggle);
        setMappedButtons(Input, parser, kIS_CameraReverse);
        setMappedButtons(Input, parser, kIS_Tweak);
        setMappedButtons(Input, parser, kIS_LateSpinMode);
        setMappedButtons(Input, parser, kIS_RailSpinMode);
        setMappedButtons(Input, parser, kIS_PrewindTurnMode);
        setMappedButtons(Input, parser, kIS_RandomGrab);
        setMappedButtons(Input, parser, kIS_Reset);
        setMappedButtons(Input, parser, kIS_ShoveLeft);
        setMappedButtons(Input, parser, kIS_ShoveRight);
        setMappedButtons(Input, parser, kIS_LessonWait);
        setMappedAxis(Input, parser, kISAxis_Brake);
        setMappedAxis(Input, parser, kISAxis_Crouch);
        setMappedAxis(Input, parser, kISAxis_Spin);
        setMappedAxis(Input, parser, kISAxis_Flip);
        setMappedAxis(Input, parser, kISAxis_Turn);
        setMappedAxis(Input, parser, kISAxis_ShoveSide);
        setMappedAxis(Input, parser, kISAxis_ShoveFwd);
        setMappedAxis(Input, parser, kISAxis_RailSpin);
        setMappedAxis(Input, parser, kISAxis_LateSpin);
        setMappedAxis(Input, parser, kISAxis_LateFlip);
        setMappedAxis(Input, parser, kISAxis_AirTurn);
        setMappedAxis(Input, parser, kISAxis_AirTilt);
        setMappedAxis(Input, parser, kISAxis_PrewindTurn);
        setMappedAxis(Input, parser, kISAxis_PrewindSpin);
        setMappedAxis(Input, parser, kISAxis_PrewindFlip);
        setMappedAxis(Input, parser, kISAxis_GateRock);
        row = kTrickInputs[Entry->TrickSet][riderBoard(Entry->Rider, 0).Kind];
        for (int j = 0; buttons[j] != 0; j++) {
            Input->setShownButtons(row[j][0], parser.getBoolGrabButtons(j));
        }
        setMappedShownButtons(Input, parser, kIS_Antic);
        setMappedShownButtons(Input, parser, kIS_AnticAbort);
        setMappedShownButtons(Input, parser, kIS_Boost);
        setMappedShownButtons(Input, parser, kIS_CameraToggle);
        setMappedShownButtons(Input, parser, kIS_CameraReverse);
        setMappedShownButtons(Input, parser, kIS_Tweak);
        setMappedShownButtons(Input, parser, kIS_LateSpinMode);
        setMappedShownButtons(Input, parser, kIS_RailSpinMode);
        setMappedShownButtons(Input, parser, kIS_PrewindTurnMode);
        setMappedShownButtons(Input, parser, kIS_RandomGrab);
        setMappedShownButtons(Input, parser, kIS_Reset);
        setMappedShownButtons(Input, parser, kIS_ShoveLeft);
        setMappedShownButtons(Input, parser, kIS_ShoveRight);
        setMappedShownButtons(Input, parser, kIS_LessonWait);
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
        float amount = slot.XYDist * fCos(slot.Theta - PathHeading + EA::Math::kPi);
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

INCLUDE_ASM("ai/player", __tf7cPlayer);

INCLUDE_ASM("ai/player", func_001536C8__Fv);

INCLUDE_ASM("ai/player", func_001536D0__Fv);

INCLUDE_ASM("ai/player", func_001536D8__Fv);

INCLUDE_ASM("ai/player", func_001536E0__Fv);

INCLUDE_ASM("ai/player", func_001536E8__Fv);

INCLUDE_ASM("ai/player", func_001536F0__Fv);

INCLUDE_ASM("ai/player", func_001536F8);

INCLUDE_ASM("ai/player", func_00153718);

INCLUDE_ASM("ai/player", __tf12cPlayerState);
