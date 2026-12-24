// Descriptive file name (the real one isn't known).
#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "ai/aiworld.h"
#include "camera/camera.h"
#include "path/pathsys.h"
#include "main/lessonman.h"
#include "_Unknown/tu_00169E38.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
static tRGB BoarderMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names; nothing in the file uses these four
static tRGB BoarderPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB BoarderBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB BoarderNavy = tRGB(0.0f, 0.0f, 0.5f);
#include "ui/overlaydefaults.h"
#endif

union tComputerInput {
    unsigned int Word;
};

// An unnamed table: three groups of 15 records of four words for each of the entries' Unknown5C.
bool isResetPermitted(cAIPath* arg, float value);

void* getGroupPatch(cAIUnknownRefMan* man, int group, int node, int patch);
// Unnamed functions of the rider's controls and handlers: they write and read what they keep at the address
// they are given to a replay frame.
// The controls' own functions the handler dispatches to by state, with the control object they work on.

INCLUDE_ASM("ai/boarder", __8cBoarder);
#ifdef SKIP_ASM
cBoarder::cBoarder()
{
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector velocity(0.0f, 0.0f, 0.0f, 0.0f);
    Position = position;
    Velocity = velocity;
    AirPredictor.setRider(this);
    Unknown1C8 = 0.0f;
    Unknown470.setBones(Unknown4AE0);
    Unknown448 = 1.0f;
    Unknown38 = -1;
    Unknown5AE8 = -1;
    Unknown3C = 0;
    Unknown44C = 0;
    Unknown5AE4 = 0;
    Unknown5AF0 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", _$_8cBoarder);
#ifdef SKIP_ASM
cBoarder::~cBoarder()
{
    func_00116A18(1);
}
#endif

INCLUDE_ASM("ai/boarder", func_00116A18__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00116A18(int flag)
{
    Unknown79C.func_002070A8();
    if (flag) {
        Unknown46C0.reset();
    }
}
#endif

INCLUDE_ASM("ai/boarder", setEntry__8cBoarderiP15tAIUnknownEntry);
#ifdef SKIP_ASM
void cBoarder::setEntry(int count, tAIUnknownEntry* entry)
{
    Unknown460 = count;
    Unknown420 = entry->Unknown44;
    Unknown464 = entry;
    Unknown1B8 = entry->Unknown40;
}
#endif

INCLUDE_ASM("ai/boarder", func_00116A88__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00116A88(int flag)
{
    if (flag) {
        Unknown79C.func_00123060(0x50910, 0x1388);
    } else {
        Unknown79C.func_00123060(0x927C0, 0x4E20);
    }
}
#endif

INCLUDE_ASM("ai/boarder", initAlways__8cBoarder);
#ifdef SKIP_ASM
// 96.5%, see doc/problematic_functions.md
// Puts the rider at the start of his path and resets him.
void cBoarder::initAlways()
{
    Unknown2F0 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Unknown448 = 1.0f;
    Unknown104 = 0.0f;
    Unknown108 = 0.0f;
    Unknown2E4 = 0.0f;
    Unknown300 = 0.0f;
    Unknown304 = 0;
    LeanAngle = 0;
    Unknown29C = 0;
    Unknown384 = 0;
    Unknown388 = 0;
    Unknown284.set(1.0f);
    scheduleGoodReaction(0, 0.0f);
    scheduleBadReaction(0);
    Unknown46C0.reset();
    for (int i = 0; i < 50; i++) {
        Unknown4AE0[i] = t4Matrix::Identity;
    }
    Unknown470.setBones(Unknown79C.Unknown3CF8[0] ? Unknown79C.Unknown3CF8[0]->Unknown04 : 0);
    Unknown470.init(Unknown464->Unknown60);
    Unknown430.clear();
    Unknown424 = MS_None;
    Unknown428 = CS_None;

    t4Vector direction = AIPath->func_00197738(0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    t4Vector position = t4Vector(AIPath->Start, 1.0f) + getStartGateHorizOffset() * direction;
    putAt(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (Unknown79C.isLoaded()) {
        func_00129628();
    }
    setMotionState(4);
    setControlState(CS_Void);
    Unknown1E4 = 0x1A;
    Unknown1E8 = 0;
    Unknown1EC = 0;
    Unknown18 = cAppMan::TheAppMan->Unknown730->Unknown78;
    for (int i = 0; i < 6; i++) {
        Slots[i].Unknown08 = 0;
        Slots[i].Unknown0C = 0;
        Slots[i].XYDist = 1e10f;
        Slots[i].Theta = 0.0f;
        Slots[i].Unknown14 = Slots[i].Unknown10 = Unknown464->Unknown20[i].Unknown0;
        Slots[i].Unknown11 = Unknown464->Unknown20[i].Unknown1;
        Slots[i].Unknown12 = Unknown464->Unknown20[i].Unknown2;
        Slots[i].Unknown15 = Unknown464->Unknown20[i].Unknown3;
        Slots[i].Unknown13 = 0;
        Slots[i].Unknown16 = 0;
        Slots[i].Unknown18 = 0;
        Slots[i].Unknown1A = 0;
        Slots[i].Unknown1C = 0;
    }

    const tAIUnknown24* part = &cAppMan::TheAppMan->Unknown730->Unknown24->Unknown000[1];
    SurfaceType = 1;
    Unknown1CC = 0;
    Unknown118 = false;
    PowderDepth1G = part->PowderDepth1G;
    PowderDepth3G = part->PowderDepth3G;
    Unknown2D0 = Position;
    Unknown1B4 = Unknown464->Unknown40;
    Unknown16C = -1;
    Unknown42C = -1;
    Unknown10C = -1;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    Unknown110 = 0;
    Unknown12C = 1.0f;
    Unknown130 = 0.0f;
    Unknown100 = -1;
    Unknown450 = t3Vector(Position.Vector.X, Position.Vector.Y, Position.Vector.Z);
    SpeedBoostSec = 0.0f;
    Unknown138 = 0.0f;
    Unknown13C = 0;
    Unknown308 = 0.0f;
    Unknown30C = 0.0f;
    Unknown164 = 0.0f;
    Unknown168 = 0.0f;
    DistanceLeft = MinDistanceLeft = TrackPath->BaseDistanceLeft;
    PathPos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown37C = 0.0f;
    IntersectPos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown418 = -1;
    if (roster->Unknown31C == 8) {
        for (int i = 0; i < gPaths.NumTrackPaths; i++) {
            cEventPath* path = &gPaths.TrackPaths[i];
            tPathEventNode* event = path->findEvent(13);
            if (event) {
                Unknown37C = path->BaseDistanceLeft - event->ParamStart;
                break;
            }
        }
        Unknown114 = 4;
    } else {
        Unknown114 = 0;
    }
    updateTrackPath();
    Unknown380 = DistanceLeft;
    if (roster->Unknown31C == 8) {
        Unknown380 += gPaths.getMainPath()->BaseDistanceLeft * 3.0f;
    }
    Unknown20 = 0;
    Unknown1C = Unknown464->Unknown70;
    Unknown24 = 0.0f;
    Unknown28 = BXrand() & 3;
    AirPredictor.reset();
    Unknown5820.evReset();
    Unknown5820.reset();
    Unknown1DC = tUnknown1DC_0;
    Unknown5820.setUnknown24C(this);
}
#endif

INCLUDE_ASM("ai/boarder", getDistanceLeft__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getDistanceLeft()
{
    if (Unknown114 == 0) {
        return DistanceLeft;
    }
    float step = gPaths.getMainPath()->BaseDistanceLeft;
    if (step <= 0.0f) {
        step = 1.0f;
    }
    if (DistanceLeft < Unknown37C) {
        return Unknown114 * step + DistanceLeft;
    }
    return (Unknown114 - 1) * step + DistanceLeft;
}
#endif

INCLUDE_ASM("ai/boarder", initAnimation__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::initAnimation()
{
    cAIUnknown46C0* object = &Unknown46C0;
    object->Unknown24 = this;
    object->reset();
}
#endif

INCLUDE_ASM("ai/boarder", updateAnimation__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateAnimation()
{
    Unknown46C0.updateAnimation(1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", expireAnimation__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::expireAnimation()
{
    Unknown46C0.expireAnimation();
}
#endif

// The matrix's third row (a member of t4Matrix in SSX 3).
static inline t4Vector getZAxis(const t4Matrix& matrix)
{
    t4Vector axis;
    axis.Quad = matrix.Rows[2].Quad;
    return axis;
}

INCLUDE_ASM("ai/boarder", update__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::update()
{
    updateWorldSounds();
    if (!Unknown79C.Unknown3F14) {
        return;
    }
    if (!cAppMan::TheAppMan->Unknown730->isPaused()) {
        Unknown164 += Velocity * Unknown180 * (Unknown12C / 60.0f);
        Unknown1F0.update();
        Brake.update();
        Unknown208.update();
        Lean.update();
        Unknown268.update();
        Unknown220.update();
        Unknown22C.update();
        Unknown244.update();
        Unknown250.update();
        Unknown25C.update();
        Unknown284.update();
        Unknown280 = rateslide(Unknown280, Unknown278, 1.0f / 12.0f);
        Unknown27C = rateslide(Unknown27C, Unknown274, 1.0f / 12.0f);

        const tAIUnknown24* surface = &cAppMan::TheAppMan->Unknown730->Unknown24->Unknown000[SurfaceType];
        float target = 0.0f;
        if (Unknown424 == 2) {
            target = surface->Unknown28;
        }
        Unknown308 = rateslide(Unknown308, target, 100.0f / 60.0f);
        float angle = 0.0f;
        if (Unknown420 != 2 && Unknown424 != 4) {
            angle = EA::Math::fATan2(getZAxis(Unknown4A60) * Unknown190, getZAxis(Unknown4A60) * Unknown180);
        }
        Unknown168 = rateslide(Unknown168, angle, 0.05235988f);
        PowderDepth1G = rateslide(PowderDepth1G, surface->PowderDepth1G, 100.0f / 60.0f);
        PowderDepth3G = rateslide(PowderDepth3G, surface->PowderDepth3G, 100.0f / 60.0f);
        target = 0.0f;
        if (Unknown424 == 2) {
            target = 1.0f;
        }
        Unknown30C = rateslide(Unknown30C, target, 0.1f / 60.0f);

        SpeedBoostSec -= 1.0f / 60.0f;
        if (SpeedBoostSec <= 0.0f) {
            SpeedBoostSec = 0.0f;
        }
        Unknown138 -= 1.0f / 60.0f;
        if (Unknown138 <= 0.0f) {
            Unknown138 = 0.0f;
        }
        Unknown5AE0->resolveMotion();

        float speed = ~Velocity;
        float allowed = speed;
        if (Unknown424 != 1) {
            float limit = 2788.8394f;
            if (SpeedBoostSec > 0.0f) {
                limit = 3347.2222f;
            } else if (Unknown130 > 0.0f) {
                if (Unknown1C > 0.66599226f) {
                    limit = 3347.2222f;
                } else if (Unknown1C > 0.33362994f) {
                    limit = 3072.1418f;
                } else if (Unknown1C > 0.0f) {
                    limit = 2932.43f;
                }
            }
            float slower = Unknown1C4 - 3.472222f;
            if (limit < slower) {
                Unknown1C4 = slower;
            } else {
                Unknown1C4 = limit;
            }
            if (Unknown1C4 < speed) {
                Velocity *= Unknown1C4 / speed;
                allowed = Unknown1C4;
            }
        }
        Unknown5820.addSpeed(allowed);

        if (cAppMan::TheAppMan->Unknown730->Unknown1C->CurrentAIState == 4) {
            Unknown384 = Unknown388;
            Unknown388 = 0;
            updateTrackPath();
            updateAIPath();
        }
        float time = cAppMan::TheAppMan->Unknown730->Unknown78;
        if (Unknown388 & 0x4000) {
            time = 0.0f;
        }
        Unknown18 = rateslide(Unknown18, time, 1.0f / 120.0f);

        tComputerInput input;
        getControlCmd(&input);
        Unknown5AE0->updateControl(reinterpret_cast<const tControlCmd&>(input));
        Unknown2F0 *= 0.98f;
        Unknown2E4 *= 0.95603746f;
        if (Unknown2E4 > 4.492007f) {
            Unknown304 = 1;
            resetToPath(101.46069f);
            Unknown2E4 = 0.0f;
        }
        Unknown300 *= 0.9782825f;
        if (Unknown300 > 12.002146f) {
            Unknown304 = 1;
            resetToPath(101.46069f);
            Unknown300 = 0.0f;
        }
        if (Position.Vector.Z < gCourseData.Resolver.RefMan.Table->Unknown0C - 10000.0f) {
            Unknown304 = 1;
            resetToPath(101.46069f);
        }
        Unknown5820.update();
        if (Unknown428 != CS_ResetWait) {
            updateLeanAnim();
        }
        int state = cAppMan::TheAppMan->Unknown730->Unknown1C->CurrentAIState;
        if (state >= 3 && state != 5) {
            checkOpponentCollisions();
        }
        updateAnger();
        func_00129500();
    }
    Unknown5AE0->cBoarderRender::update();
}
#endif

INCLUDE_ASM("ai/boarder", writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *this;
    state.StateSize = 0x450;
    state.StateMarker = 0xDEADBEF8;
    data->write(reinterpret_cast<const char*>(&state), 0x450);
    int version[2];
    version[0] = 1;
    data->write(reinterpret_cast<const char*>(version), 8);
    Unknown46C0.writeToReplayFrame(data);
    AirPredictor.writeToReplayFrame(data);
    Unknown5820.writeToReplayFrame(data);
    cAirMotion::writeToReplayFrame(data);
    cGroundMotion::writeToReplayFrame(data);
    cRailSlideMotion::writeToReplayFrame(data);
    cWipeOutMotion::writeToReplayFrame(data);
    cWipeOutRecoverMotion::writeToReplayFrame(data);
    cBumpControl::writeToReplayFrame(data);
    cCruiseControl::writeToReplayFrame(data);
    cFinishLineControl::writeToReplayFrame(data);
    cGateAnticipateControl::writeToReplayFrame(data);
    cLandNormalControl::writeToReplayFrame(data);
    cNaturalAirControl::writeToReplayFrame(data);
    cPrewindControl::writeToReplayFrame(data);
    cRailSlideControl::writeToReplayFrame(data);
    cSpinControl::writeToReplayFrame(data);
    cResetWaitControl::writeToReplayFrame(data);
    short index[2];
    index[0] = gPaths.getTrackPathIndex(TrackPath);
    index[1] = gPaths.getAIPathIndex(AIPath);
    data->write(reinterpret_cast<const char*>(index), 4);
}
#endif

INCLUDE_ASM("ai/boarder", readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *this;
    data->read(reinterpret_cast<char*>(&state), 0x450);
    int version[2];
    data->read(reinterpret_cast<char*>(version), 8);
    Unknown46C0.readFromReplayFrame(data);
    AirPredictor.readFromReplayFrame(data);
    Unknown5820.readFromReplayFrame(data);
    tAIUnknownCell& cell = Unknown430;
    cell.Unknown00 = getGroupPatch(&gCourseData.Resolver.RefMan, cell.Unknown10, cell.Unknown12, cell.Unknown14);
    cAirMotion::readFromReplayFrame(data);
    cGroundMotion::readFromReplayFrame(data);
    cRailSlideMotion::readFromReplayFrame(data);
    cWipeOutMotion::readFromReplayFrame(data);
    cWipeOutRecoverMotion::readFromReplayFrame(data);
    cBumpControl::readFromReplayFrame(data);
    cCruiseControl::readFromReplayFrame(data);
    cFinishLineControl::readFromReplayFrame(data);
    cGateAnticipateControl::readFromReplayFrame(data);
    cLandNormalControl::readFromReplayFrame(data);
    cNaturalAirControl::readFromReplayFrame(data);
    cPrewindControl::readFromReplayFrame(data);
    cRailSlideControl::readFromReplayFrame(data);
    cSpinControl::readFromReplayFrame(data);
    cResetWaitControl::readFromReplayFrame(data);
    short index[2];
    data->read(reinterpret_cast<char*>(index), 4);
    TrackPath = &gPaths.TrackPaths[index[0]];
    AIPath = &gPaths.AIPaths[index[1]];
}
#endif

INCLUDE_ASM("ai/boarder", setPaths__8cBoarderP10cEventPathP7cAIPath);
#ifdef SKIP_ASM
void cBoarder::setPaths(cEventPath* first, cAIPath* second)
{
    TrackPath = first;
    AIPath = second;
    PathParam = 0;
    Unknown340 = 0;
    PathDistXY = 0;
    Unknown390.Unknown14 = -1;
    Unknown3B0.Unknown14 = -1;
}
#endif

INCLUDE_ASM("ai/boarder", updateAIPath__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateAIPath()
{
    Unknown340 = PathParam;
    PathParam = AIPath->func_00197478(Position, &PathPos, &PathDistXY, &Unknown390);
    IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
    if (Unknown418 < 0) {
        if (PathDistXY > 500.0f && cAppMan::TheAppMan->Unknown730->Unknown1C->Tick % 60 == 0) {
            checkAIPathSwitch(0);
        } else if (AIPath->getLength() - 200.0f < PathParam) {
            checkAIPathSwitch(1);
        } else if (AIPath->isForkInPath(Unknown340, PathParam)) {
            checkAIPathSwitch(0);
        }
    }
    PathHeading = EA::Math::fATan2(IntersectPos.Vector.Y - PathPos.Vector.Y, IntersectPos.Vector.X - PathPos.Vector.X);
}
#endif

INCLUDE_ASM("ai/boarder", updateTrackPath__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateTrackPath()
{
    t4Vector nearest(0.0f, 0.0f, 0.0f, 1.0f);
    float distance;
    float along = TrackPath->func_00197478(Position, &nearest, &distance, &Unknown3B0);
    DistanceLeft = TrackPath->BaseDistanceLeft - along;
    if (Unknown114 > 0) {
        cEventPath* path = gPaths.getMainPath();
        if (DistanceLeft - MinDistanceLeft > path->BaseDistanceLeft * 0.5f) {
            MinDistanceLeft = DistanceLeft;
        }
    }
    tPathEventNode** events;
    int count;
    if (DistanceLeft < MinDistanceLeft) {
        count = TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, &events, &Unknown388, 0);
        MinDistanceLeft = DistanceLeft;
    } else {
        count = TrackPath->getEventsInRange(MinDistanceLeft, MinDistanceLeft, &events, &Unknown388, 0);
    }
    if (Unknown418 < 0) {
        cEventPath* previous = TrackPath;
        if (distance > 500.0f && cAppMan::TheAppMan->Unknown730->Unknown1C->Tick % 60 == 0) {
            checkTrackPathSwitch(0);
        } else if (TrackPath->getLength() - 200.0f < along) {
            checkTrackPathSwitch(1);
        } else if (TrackPath->isForkInPath(MinDistanceLeft, DistanceLeft)) {
            checkTrackPathSwitch(0);
        }
        if (TrackPath != previous) {
            Unknown388 = 0;
            Unknown3B0.Unknown14 = -1;
            along = TrackPath->func_00197478(Position, &nearest, &distance, &Unknown3B0);
            DistanceLeft = TrackPath->BaseDistanceLeft - along;
            if (DistanceLeft < MinDistanceLeft) {
                count += TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, &events, &Unknown388, count);
                MinDistanceLeft = DistanceLeft;
            }
        }
    }
    int found = 0;
    int i;
    for (i = 0; i < count; i++) {
        found |= 1 << events[i]->Type;
        flagEventPathEvent(events[i]);
    }
    for (i = 0; i < 32; i++) {
        if (((~found & Unknown384) >> i) & 1) {
            tPathEventNode event;
            event.Type = static_cast<tPathEventType>(i);
            event.Arg = 0;
            flagEventPathEvent(&event);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", checkTrackPathSwitch__8cBoarderi);
#ifdef SKIP_ASM
// Picks the event path that fits where the rider is and where he is heading. With leave set, he must change paths.
void cBoarder::checkTrackPathSwitch(int leave)
{
    t4Vector position = getAhead(800.0f);
    cEventPath* paths[3];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cEventPath* found = TrackPath;
    int count = gPaths.getNearTrackPaths(position, paths, 3);
    for (int i = 0; i < count; i++) {
        if (leave && paths[i] == TrackPath) {
            continue;
        }
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (paths[i] == TrackPath && fabsf(paths[i]->BaseDistanceLeft - DistanceLeft - along) > 1600.0f) {
            Unknown3B0.Unknown14 = -1;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = Position - nearest;
        float total = away * away + ahead * ahead;
        if (total < best) {
            found = paths[i];
            best = total;
        }
    }
    TrackPath = found;
}
#endif

INCLUDE_ASM("ai/boarder", checkAIPathSwitch__8cBoarderi);
#ifdef SKIP_ASM
// Picks the AI path that fits where the rider is and where he is heading. With leave set, he must change paths. A computer
// rider also looks at the paths' attributes: he wants 0, 50 or 100, by the race and how he is doing.
void cBoarder::checkAIPathSwitch(int leave)
{
    t4Vector position = getAhead(800.0f);
    cAIPath* paths[6];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cAIPath* found = 0;
    int wanted = 50;
    if (Unknown41C == 0) {
        if (Unknown420 == 2) {
            if (Unknown110 == 0) {
                wanted = 0;
            } else if (Unknown1C < 0.0f) {
                wanted = 100;
            }
        } else if (Unknown420 == 0) {
            if (Unknown1C < 0.10337617f) {
                wanted = 100;
            } else if (Unknown110 == 2 || Unknown110 == 3) {
                wanted = 0;
            }
        } else {
            if (Unknown1C < 0.31186903f) {
                wanted = 100;
            } else if (Unknown110 == 3 || Unknown110 == 4) {
                wanted = 0;
            }
        }
        float skill = getSkill();
        unsigned int chance = func_0023D4D8() % 100;
        if (chance > static_cast<unsigned int>(skill * 100.0f)) {
            wanted = 50;
        }
    }
    int count = gPaths.getNearAIPaths(position, paths, 6, 0);
    for (int i = 0; i < count; i++) {
        if (paths[i] == AIPath && leave) {
            continue;
        }
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (along > paths[i]->getLength() - 200.0f) {
            continue;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = Position - nearest;
        float total = away * away + ahead * ahead;
        if (Unknown41C == 0) {
            int difference = paths[i]->PathAttributes - wanted;
            if (difference < 0) {
                difference = -difference;
            }
            total -= (100 - difference) * 23187.357f;
        }
        if (total < best) {
            found = paths[i];
            best = total;
            if (found == AIPath) {
                found = 0;
            }
        }
    }
    if (found) {
        AIPath = found;
        Unknown390.Unknown14 = -1;
        PathParam = found->func_00197478(Position, &PathPos, &PathDistXY, &Unknown390);
        IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
        Unknown340 = PathParam;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00118C08__8cBoarderf);
#ifdef SKIP_ASM
// Follows the AI path to a distance ahead of the rider, changing to another one when that fits better.
void cBoarder::func_00118C08(float ahead)
{
    cAIPath* paths[6];
    t4Vector nearest;
    t4Vector position;
    float distance;
    cAIPath* found = 0;
    float best = 1e37f;
    float length = AIPath->getLength();
    if (PathParam + ahead <= length) {
        position = AIPath->getPathPos(PathParam + ahead, 0);
    } else {
        t4Vector direction = AIPath->func_00197738(length);
        t4Vector end = AIPath->getPathPos(length, 0);
        position = end + direction * (ahead - (length - PathParam));
    }
    int count = gPaths.getNearResetPaths(position, paths, 6);
    for (int i = 0; i < count; i++) {
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (paths[i]->getLength() - 200.0f < along) {
            continue;
        }
        t4Vector onward = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = position - nearest;
        float total = away * away + onward * onward;
        if (total < best) {
            found = paths[i];
            best = total;
            if (found == AIPath) {
                found = 0;
            }
        }
    }
    if (found) {
        AIPath = found;
        Unknown390.Unknown14 = -1;
    }
    PathParam = AIPath->func_00197478(position, &PathPos, &PathDistXY, &Unknown390);
    IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
    Unknown340 = PathParam;
}
#endif

INCLUDE_ASM("ai/boarder", resetToPath__8cBoarderf);
#ifdef SKIP_ASM
// 99.28%, see doc/problematic_functions.md
// Puts the rider back on his path, near the others when he is far behind.
void cBoarder::resetToPath(float time)
{
    if (Unknown418 >= 0 || !isResetPermitted(AIPath, PathParam)) {
        return;
    }
    if (Unknown41C == 1) {
        gpBXAudio->PlayFinishLine(this);
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 0) {
        if (D_0032B390.Roster.Count >= 2) {
            float sum = -DistanceLeft;
            for (int i = 0; i < roster->Count; i++) {
                sum += cAppMan::TheAppMan->Unknown730->getRider(i)->DistanceLeft;
            }
            startReset(sum / (roster->Count - 1), time);
            return;
        }
    } else if (D_0032B390.Roster.Count >= 2 && DistanceLeft > 10000.0f && roster->Unknown31C != 8 &&
               (roster->Unknown320 == 2 || roster->Unknown320 == 7 || roster->Unknown320 == 4)) {
        int place = Unknown110 >= roster->Count - 1 ? Unknown110 - 1 : Unknown110 + 1;
        float speed = 0.0f;
        for (int i = 0; i < roster->getCount(); i++) {
            // Retail looks the rider up twice: it keeps the first result for the speed and tests the place of the second.
            // With other in the condition this gives 45.6%, with other inside the if 91.3%.
            cBoarder* other = cAppMan::TheAppMan->getGame()->getRider(i);
            if (cAppMan::TheAppMan->getGame()->getRider(i)->getPlace() == place) {
                speed = ~other->getVelocity();
                break;
            }
        }
        if (Unknown464->Unknown65 < 0) {
            speed = 0.0f;
        }
        Unknown5AE0->cResetWaitControlState::Unknown0C = time;
        Unknown5AE0->cResetWaitControlState::Unknown14 = -1;
        Unknown5AE0->cResetWaitControlState::Unknown10 = speed * 0.8003195f;
        setMotionState(4);
        setControlState(CS_ResetWait);
        return;
    }
    Unknown5AE0->cResetWaitControlState::Unknown0C = time;
    Unknown5AE0->cResetWaitControlState::Unknown14 = -1;
    Unknown5AE0->cResetWaitControlState::Unknown10 = 0.0f;
    setMotionState(4);
    setControlState(CS_ResetWait);
}
#endif

INCLUDE_ASM("ai/boarder", func_00119218__FPv);
#ifdef SKIP_ASM
// Nothing calls it.
void* func_00119218(void* object)
{
    return object;
}
#endif

INCLUDE_ASM("ai/boarder", putAtPath__8cBoarderfi);
#ifdef SKIP_ASM
// Descriptive name: another rider near the place this one is put at, and the plane along his way. Size 0x30.
struct tNearRider {
    /* 0x00 */ cBoarder* Rider;
    /* 0x10 */ t4Vector Side; // to the side of his way, in the ground plane
    /* 0x20 */ float Distance;
    /* 0x24 */ int IsPassed; // whether the place was moved away from him already
    /* 0x28 */ float Gap; // how far the place is from his way, to one side or the other
    /* 0x2C */ int Direction; // to which side the place was moved
};

// 98.4%, see doc/problematic_functions.md
// Puts the rider at his place on the AI path, height above the ground and in the path's direction. With avoid, beside the
// riders within 1,000 units: 200 to the side of each one's way.
void cBoarder::putAtPath(float height, int avoid)
{
    PathPos = AIPath->getResetPos(PathParam);
    t4Vector direction = AIPath->func_00197738(PathParam);
    float heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    if (avoid) {
        tNearRider riders[6];
        int count = 0;
        for (int i = 0; i < D_0032B390.Roster.Count; i++) {
            cBoarder* other = cAppMan::TheAppMan->Unknown730->getRider(i);
            if (other != this && ~(other->Position - PathPos) < 1000.0f) {
                riders[count].Rider = other;
                riders[count].IsPassed = 0;
                count++;
            }
        }
        if (count) {
            for (int i = 0; i < count; i++) {
                cBoarder* other = riders[i].Rider;
                t4Vector way = !other->Velocity;
                t4Vector across = way % t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
                t4Vector side = !across;
                riders[i].Side = side;
                riders[i].Distance = -(other->Position * side);
            }
            t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
            int isMoved = 0;
            int last = -1;
            while (true) {
                float nearest = 200.0f;
                int index = -1;
                for (int i = 0; i < count; i++) {
                    if (!riders[i].IsPassed) {
                        float gap = (PathPos + offset) * riders[i].Side + riders[i].Distance;
                        if (EA::Math::fAbs(gap) < 199.0f && EA::Math::fAbs(gap) < nearest) {
                            riders[i].Gap = gap;
                            nearest = EA::Math::fAbs(gap);
                            index = i;
                        }
                    }
                }
                if (index < 0) {
                    break;
                }
                int away = 1;
                for (int i = 0; i < count; i++) {
                    if (riders[i].IsPassed) {
                        float agreement;
                        if ((riders[index].Gap >= 0.0f && away > 0) || (riders[index].Gap < 0.0f && away < 0)) {
                            if (riders[i].Direction > 0) {
                                agreement = riders[i].Side * riders[index].Side;
                            } else {
                                agreement = (-1.0f * riders[i].Side) * riders[index].Side;
                            }
                        } else {
                            if (riders[i].Direction > 0) {
                                agreement = riders[i].Side * (-1.0f * riders[index].Side);
                            } else {
                                agreement = (-1.0f * riders[i].Side) * (-1.0f * riders[index].Side);
                            }
                        }
                        if (agreement <= 0.0f) {
                            away = -1;
                        }
                    }
                }
                float amount;
                if (riders[index].Gap >= 0.0f) {
                    if (away > 0) {
                        riders[index].Direction = 1;
                        amount = 200.0f - riders[index].Gap;
                    } else {
                        riders[index].Direction = -1;
                        amount = -(riders[index].Gap + 200.0f);
                    }
                } else {
                    if (away > 0) {
                        riders[index].Direction = -1;
                        amount = -(riders[index].Gap + 200.0f);
                    } else {
                        riders[index].Direction = 1;
                        amount = 200.0f - riders[index].Gap;
                    }
                }
                last = index;
                isMoved = 1;
                offset += amount * riders[last].Side;
                riders[last].IsPassed = 1;
            }
            if (isMoved) {
                bool isBlocked = false;
                if (~offset > 800.0f) {
                    isBlocked = true;
                }
                t4Vector up(0.0f, 0.0f, height, 0.0f);
                tIntersectInfo info;
                cWorldLine line(PathPos + up, PathPos + up + offset, 0.5f, kIntPrecision_Med);
                if (terrainIntersect(&gCourseData, &line, &info, 0) >= 0.0f) {
                    isBlocked = true;
                }
                if (!isBlocked) {
                    t4Vector way = !riders[last].Rider->Velocity;
                    if (way * direction > 0.866f) {
                        direction = way;
                        heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
                    }
                    PathPos += offset;
                } else {
                    putAtDistance(DistanceLeft + 500.0f, height, 0);
                }
            }
        }
    }
    direction.Vector.X *= 833.33331f;
    direction.Vector.Y *= 833.33331f;
    direction.Vector.Z = 0.0f;
    if (!func_0011F430()) {
        Unknown24 = 0.0f;
    }
    putAt(PathPos, direction, 0, heading, height);
    if (Unknown38 >= 0) {
        cAppMan::TheAppMan->Unknown730->func_00181D40(Unknown38)->Unknown10->func_00173A60();
    }
}
#endif

INCLUDE_ASM("ai/boarder", startReset__8cBoarderff);
#ifdef SKIP_ASM
void cBoarder::startReset(float first, float second)
{
    if (Unknown418 < 0 && isResetPermitted(AIPath, PathParam)) {
        if (first < 0.0f) {
            first = 0.0f;
        }
        Unknown5AE0->cResetWaitControlState::Unknown0C = second;
        Unknown5AE0->cResetWaitControlState::Unknown10 = first;
        Unknown5AE0->cResetWaitControlState::Unknown14 = -1;
        setMotionState(4);
        setControlState(CS_ResetWait);
    }
}
#endif

INCLUDE_ASM("ai/boarder", startReset__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::startReset(float first, float second, int third)
{
    if (Unknown418 < 0 && isResetPermitted(AIPath, PathParam)) {
        Unknown5AE0->cResetWaitControlState::Unknown14 = third;
        Unknown5AE0->cResetWaitControlState::Unknown10 = first;
        Unknown5AE0->cResetWaitControlState::Unknown0C = second;
        setMotionState(4);
        setControlState(CS_ResetWait);
    }
}
#endif

INCLUDE_ASM("ai/boarder", putAtDistance__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::putAtDistance(float first, float second, int third)
{
    t4Vector position;
    TrackPath = gPaths.func_001982D0(&position, first);
    float best = 1e37f;
    cAIPath* paths[6];
    int count = gPaths.getNearResetPaths(position, paths, 6);
    t4Vector nearest;
    float distance;
    for (int i = 0; i < count; i++) {
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (distance < best) {
            best = distance;
            AIPath = paths[i];
            PathDistXY = distance;
            PathParam = along;
            Unknown340 = along;
            PathPos = nearest;
            Unknown390.Unknown14 = -1;
        }
    }
    IntersectPos = AIPath->getPathPos(PathParam + 800.0f, 0);
    PathHeading = EA::Math::fATan2(IntersectPos.Vector.Y - PathPos.Vector.Y, IntersectPos.Vector.X - PathPos.Vector.X);
    Unknown3B0.Unknown14 = -1;
    Unknown390.Unknown14 = -1;
    DistanceLeft = TrackPath->BaseDistanceLeft - TrackPath->func_00197478(PathPos, &nearest, &distance, &Unknown3B0);
    if (Unknown114 > 0) {
        float length = gPaths.getMainPath()->BaseDistanceLeft;
        float ahead = DistanceLeft - MinDistanceLeft;
        if (ahead < 0.0f || ahead > length * 0.5f) {
            MinDistanceLeft = DistanceLeft;
        }
    }
    putAtPath(second, third);
}
#endif

INCLUDE_ASM("ai/boarder", putNearRider__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::putNearRider(float first, float second, int index)
{
    float value = cAppMan::TheAppMan->Unknown730->getRider(index)->DistanceLeft + first;
    if (value < 0.0f) {
        value = 0.0f;
    }
    putAtDistance(value, second, 1);
}
#endif

INCLUDE_ASM("ai/boarder", putAtStart__8cBoarderRC8t4Matrix);
#ifdef SKIP_ASM
// Puts the rider at his place by a start position: 300 units to the side of it, ahead of it or both.
void cBoarder::putAtStart(const t4Matrix& start)
{
    t4Vector position;
    position = t4Vector(start.Rows[3]);
    t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
    if (Unknown460 == 0) {
        offset = t4Vector(-1.0f, 0.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 1) {
        offset = t4Vector(-1.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 2) {
        offset = t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 3) {
        offset = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 4) {
        offset = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
    }
    offset = start * offset * 300.0f;
    position += offset;
    t4Vector direction = start * t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    putAt(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (Unknown38 >= 0) {
        (cAppMan::TheAppMan->Unknown730->Views + Unknown38)->Unknown10->restartView();
    }
}
#endif

// Descriptive name: whether an event of a type has begun since the previous mask.
static inline int isEventNew(int previous, int current, int type)
{
    return ((current & ~previous) >> type) & 1;
}

// Descriptive name: whether an event of a type has ended since the previous mask.
static inline int isEventOver(int previous, int current, int type)
{
    return ((~current & previous) >> type) & 1;
}

INCLUDE_RODATA("ai/boarder", D_00365FC0);

INCLUDE_ASM("ai/boarder", flagEventPathEvent__8cBoarderP14tPathEventNode);
#ifdef SKIP_ASM
void cBoarder::flagEventPathEvent(tPathEventNode* event)
{
    if (((Unknown388 & ~Unknown384) >> event->Type) & 1) {
        if (cAppMan::TheAppMan->Unknown730->LessonMan) {
            if (event->Type == 0x10) {
                cAppMan::TheAppMan->Unknown730->LessonMan->func_0014D928(event->Arg);
            }
            if (event->Type == 0xA) {
                cAppMan::TheAppMan->Unknown730->LessonMan->func_0014D930();
            }
            return;
        }
        if (event->Type == 0xA && Unknown114 == 0) {
            doFinishEvent();
        }
        if (event->Type == 0xD && Unknown114 > 0) {
            Unknown5820.showLapsLeft(Unknown114);
            Unknown114--;
        }
        if (event->Type == 0xC && Unknown418 < 0) {
            gpBXAudio->func_00233EE0(this);
            flagEventPathCheckpoint(event->Arg);
        }
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            if (event->Type == 0xC) {
                gpBXAudio->func_00233EE0(this);
                gpBXAudio->func_00233BA0(this, Unknown10C, Unknown110);
                Unknown10C = Unknown110;
            }
            if (cAppMan::TheAppMan->Unknown730->func_0017F1F0(Unknown460)) {
                switch (event->Type) {
                case 1:
                    gpBXAudio->MUSIC_Event(0);
                    break;
                case 9:
                    gpBXAudio->MUSIC_Event(9);
                    break;
                case 18:
                    if (Unknown114 == 0) {
                        gpBXAudio->MUSIC_Event(10);
                        gpBXAudio->func_0021E528(this);
                    }
                    break;
                case 19:
                    gpBXAudio->func_00234558(this, 0);
                    break;
                case 20:
                    gpBXAudio->func_00234558(this, 1);
                    break;
                case 21:
                    gpBXAudio->func_00234610(this, 0);
                    break;
                case 22:
                    gpBXAudio->func_00233740(this);
                    break;
                case 10:
                    if (Unknown114 == 0) {
                        gpBXAudio->MUSIC_Event(10);
                    }
                    break;
                }
            }
            if (isEventNew(Unknown384, Unknown388, event->Type)) {
                gpBXAudio->func_0021C0A0(this, reinterpret_cast<int*>(&event->Type), 1);
            }
        }
    }
    if (isEventOver(Unknown384, Unknown388, event->Type)) {
        gpBXAudio->func_0021C0A0(this, reinterpret_cast<int*>(&event->Type), 0);
    }
    if (event->Type == 0xE) {
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            gpBXAudio->func_0021D0B0(0);
        } else if (isEventOver(Unknown384, Unknown388, event->Type)) {
            gpBXAudio->StopTunnelAmbience();
        }
    }
    if (event->Type == 0x17) {
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            gpBXAudio->func_0021D0B0(1);
        } else if (isEventOver(Unknown384, Unknown388, event->Type)) {
            gpBXAudio->StopTunnelAmbience();
        }
    }
    if (event->Type == 0x18) {
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            gpBXAudio->func_0021D0B0(2);
        } else if (isEventOver(Unknown384, Unknown388, event->Type)) {
            gpBXAudio->StopTunnelAmbience();
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", rumbleOnHit__8cBoarderRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarder::rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Unknown5AE0->addTrail(position, a, b);
}
#endif

INCLUDE_ASM("ai/boarder", rumble__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::rumble(float)
{
}
#endif

INCLUDE_ASM("ai/boarder", resetEffects__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::resetEffects()
{
    resetHandlerEffects(Unknown5AE0);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A7B0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A7B0()
{
    if (Unknown428 == CS_GateAnticipate) {
        setControlState(CS_GateLaunch);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A7D0__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011A7D0(int flag)
{
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0, -1);
    if (flag) {
        setControlState(CS_GateAnticipate);
    } else {
        setControlState(CS_SitAndWait);
    }
}
#endif

INCLUDE_ASM("ai/boarder", putAtGate__8cBoarderi);
#ifdef SKIP_ASM
// Descriptive name: turns the rider's sequences to an angle. Inlined in retail: written in place, putAtGate drops to
// 99.8%, because the two stores no longer go through the saved address of the sequences.
static inline void setDirection(cAIUnknown46C0* sequences, bool fakie, float angle)
{
    sequences->Unknown020 = minradian(angle);
    sequences->Unknown014 = fakie;
}

// Descriptive name.
static inline t4Matrix* getMatrices(cUnknown205018* bones)
{
    return bones ? bones->Unknown04 : 0;
}

void cBoarder::putAtGate(int countdown)
{
    initAlways();
    Unknown46C0.play(0x1FF, 0, 5);
    Unknown46C0.updateAnimation(1.0f);
    t4Matrix matrix;
    matrix = t4Matrix::Identity;
    Unknown79C.poseBoard(&matrix);
    Unknown79C.poseBody(&matrix);
    t4Matrix* bones = getMatrices(Unknown79C.Unknown3CF8[0]);
    t4Matrix* base = getMatrices(Unknown79C.Unknown3CF8[1]);
    t3Matrix rotation = as3Matrix(base[0]);
    rotation.transpose();
    Unknown3D0 = rotation * as3Matrix(bones[15]);
    Unknown3F4 = rotation * as3Matrix(bones[18]);
    Unknown46C0.reset();
    Unknown1B4 = Unknown464->Unknown40;
    setDirection(&Unknown46C0, Unknown1B4, Unknown1B4 ? 3.1415927f : 0.0f);
    if (countdown) {
        Unknown46C0.play(0x1FC, 0, 5);
        Unknown238.clear();
        Unknown1C0 = getStartGateKneeOffset();
    } else {
        Unknown46C0.play(0, 0, 5);
        Unknown1C0 = 0.0f;
    }
    if (Unknown464->Unknown3C == 2 || Unknown464->Unknown3C == 0xB) {
        Unknown46C0.play(0x2F4, 0, 5);
    } else {
        Unknown46C0.play(0x2F0, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011AFA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011AFA8()
{
    Unknown46C0.reset();
    setControlState(CS_Void);
    setMotionState(4);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011AFE8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011AFE8()
{
    setControlState(CS_LessonWait);
    putAtGate(0);
}
#endif

INCLUDE_ASM("ai/boarder", flagEventBoostPowerUp__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventBoostPowerUp(float value)
{
    float amount = value * (Unknown464->Unknown0E[15] * 0.35966223f * (1.0f / 255.0f) + 0.9787758f);
    func_00122D88(amount);
    if (Unknown1C < 0.85f && Unknown1C + amount >= 1.0f) {
        gpBXAudio->func_002191C0(this);
    }
    Unknown1C += amount;
    Unknown1C = bracket(0.0f, Unknown1C, 1.0f);
    if (Unknown1C == 1.0f && 0.0f < value) {
        float previous = Unknown24;
        Unknown24 = 20.0f;
        if (previous <= 0.0f) {
            Unknown28 = (Unknown28 + 1) % 4;
        }
        gpBXAudio->func_0021DCE0(this);
        if (previous <= 0.0f) {
            gpBXAudio->func_0021C610(this);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateBoost__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateBoost()
{
    if (Unknown424 == 1 && Unknown24 > 0.0f && Unknown24 <= 1.0f / 60.0f) {
        Unknown24 = 1.0f / 60.0f;
    } else {
        Unknown24 -= 1.0f / 60.0f;
        if (Unknown24 < 0.0f) {
            Unknown24 = 0.0f;
        }
    }
    if (func_0011F430()) {
        Unknown1C = 1.0f;
        Unknown24 = 1.0f;
    } else if (Unknown418 < 0 && Unknown1C != 0.0f) {
        Unknown1C -= (Unknown464->Unknown0E[13] * -15.210359f * (1.0f / 255.0f) + 15.483508f) * 9.166667e-06f;
        if (Unknown1C < 0.0f) {
            Unknown1C = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", __15cBoarderHandleris);
#ifdef SKIP_ASM
cBoarderHandler::cBoarderHandler(short bucket) : cBxSortObjNode(bucket, 0x3EF)
{
    Unknown5AE0 = this;
    Unknown700.setOwner(this);
    Unknown700.func_00123098(Unknown6E0);
    cAppMan::TheAppMan->Unknown730->Unknown30->addBox(&Unknown700);
}
#endif

INCLUDE_ASM("ai/boarder", _setMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::_setMotionState(int state)
{
    if (state != Unknown424) {
        loseMotionState(state);
        int previous = Unknown424;
        Unknown424 = static_cast<eMotionState>(state);
        gainMotionState(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", loseMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::loseMotionState(int next)
{
    switch (Unknown424) {
    case 0:
        break;
    case 1:
        cAirMotion::loseFocus(next);
        break;
    case 2:
        cGroundMotion::loseFocus(next);
        break;
    case 3:
        cRailSlideMotion::loseFocus(next);
        break;
    case 4:
        break;
    case 5:
        cWipeOutMotion::loseFocus(next);
        break;
    case 6:
        cWipeOutRecoverMotion::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", gainMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::gainMotionState(int previous)
{
    switch (Unknown424) {
    case 0:
        break;
    case 1:
        cAirMotion::gainFocus(previous);
        break;
    case 2:
        cGroundMotion::gainFocus(previous);
        break;
    case 3:
        cRailSlideMotion::gainFocus(previous);
        break;
    case 4:
        break;
    case 5:
        cWipeOutMotion::gainFocus(previous);
        break;
    case 6:
        cWipeOutRecoverMotion::gainFocus(previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", resolveMotion__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::resolveMotion()
{
    switch (Unknown424) {
    case 0:
        break;
    case 1:
        cAirMotion::resolve();
        break;
    case 2:
        cGroundMotion::resolve();
        break;
    case 3:
        cRailSlideMotion::resolve();
        break;
    case 4:
        cStaticMotion::resolve();
        break;
    case 5:
        cWipeOutMotion::resolve();
        break;
    case 6:
        cWipeOutRecoverMotion::resolve();
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", _setControlState__15cBoarderHandler13eControlState);
#ifdef SKIP_ASM
void cBoarderHandler::_setControlState(eControlState state)
{
    if (state != Unknown428) {
        loseControlState(state);
        eControlState previous = Unknown428;
        Unknown428 = state;
        gainControlState(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", loseControlState__15cBoarderHandler13eControlState);
#ifdef SKIP_ASM
void cBoarderHandler::loseControlState(eControlState next)
{
    switch (Unknown428) {
    case CS_None:
        break;
    case CS_Bump:
        cBumpControl::loseFocus(next);
        break;
    case CS_Cruise:
        cCruiseControl::loseFocus(next);
        break;
    case CS_ChangeFakie:
        cChangeFakieControl::loseFocus(next);
        break;
    case CS_FakieCruise:
        cFakieCruiseControl::loseFocus(next);
        break;
    case CS_GateAnticipate:
        cGateAnticipateControl::loseFocus(next);
        break;
    case CS_Jump:
        cJumpControl::loseFocus(next);
        break;
    case CS_LandHard:
        cLandHardControl::loseFocus(next);
        break;
    case CS_LandNormal:
        cLandNormalControl::loseFocus(next);
        break;
    case CS_Prewind:
        cPrewindControl::loseFocus(next);
        break;
    case CS_Railslide:
        cRailSlideControl::loseFocus(next);
        break;
    case CS_Spin:
        cSpinControl::loseFocus(next);
        break;
    case CS_Wipeout:
        cWipeOutControl::loseFocus(next);
        break;
    case CS_WipeoutRecover:
        cWipeOutRecoverControl::loseFocus(next);
        break;
    case CS_ResetWait:
        cResetWaitControl::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", gainControlState__15cBoarderHandler13eControlState);
#ifdef SKIP_ASM
void cBoarderHandler::gainControlState(eControlState previous)
{
    switch (Unknown428) {
    case CS_None:
        break;
    case CS_Bump:
        cBumpControl::gainFocus(previous);
        break;
    case CS_Cruise:
        cCruiseControl::gainFocus(previous);
        break;
    case CS_ChangeFakie:
        cChangeFakieControl::gainFocus(previous);
        break;
    case CS_FinishLine:
        cFinishLineControl::gainFocus(previous);
        break;
    case CS_Gate2Base:
        cGate2BaseControl::gainFocus(previous);
        break;
    case CS_GateAnticipate:
        cGateAnticipateControl::gainFocus(previous);
        break;
    case CS_GateLaunch:
        cGateLaunchControl::gainFocus(previous);
        break;
    case CS_LandHard:
        cLandHardControl::gainFocus(previous);
        break;
    case CS_LandNormal:
        cLandNormalControl::gainFocus(previous);
        break;
    case CS_NaturalAir:
        cNaturalAirControl::gainFocus(previous);
        break;
    case CS_Prewind:
        cPrewindControl::gainFocus(previous);
        break;
    case CS_Railslide:
        cRailSlideControl::gainFocus(previous);
        break;
    case CS_Spin:
        cSpinControl::gainFocus(previous);
        break;
    case CS_Wipeout:
        cWipeOutControl::gainFocus(previous);
        break;
    case CS_LessonWait:
        cLessonWaitControl::gainFocus(previous);
        break;
    case CS_ResetWait:
        cResetWaitControl::gainFocus(previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateControl__15cBoarderHandlerRC11tControlCmd);
#ifdef SKIP_ASM
void cBoarderHandler::updateControl(const tControlCmd& cmd)
{
    switch (Unknown428) {
    case CS_None:
        break;
    case CS_Void:
        cVoidControl::update(cmd);
        break;
    case CS_Bump:
        cBumpControl::update(cmd);
        break;
    case CS_Cruise:
        cCruiseControl::update(cmd);
        break;
    case CS_ChangeFakie:
        cChangeFakieControl::update(cmd);
        break;
    case CS_FakieCruise:
        cFakieCruiseControl::update(cmd);
        break;
    case CS_FinishLine:
        cFinishLineControl::update(cmd);
        break;
    case CS_Gate2Base:
        cGate2BaseControl::update(cmd);
        break;
    case CS_GateAnticipate:
        cGateAnticipateControl::update(cmd);
        break;
    case CS_GateLaunch:
        cGateLaunchControl::update(cmd);
        break;
    case CS_Jump:
        cJumpControl::update(cmd);
        break;
    case CS_LandHard:
        cLandHardControl::update(cmd);
        break;
    case CS_LandNormal:
        cLandNormalControl::update(cmd);
        break;
    case CS_NaturalAir:
        cNaturalAirControl::update(cmd);
        break;
    case CS_Prewind:
        cPrewindControl::update(cmd);
        break;
    case CS_Railslide:
        cRailSlideControl::update(cmd);
        break;
    case CS_Spin:
        cSpinControl::update(cmd);
        break;
    case CS_SitAndWait:
        cSitAndWaitControl::update(cmd);
        break;
    case CS_GetupFromSit:
        cGetupFromSitControl::update(cmd);
        break;
    case CS_Wipeout:
        cWipeOutControl::update(cmd);
        break;
    case CS_WipeoutRecover:
        cWipeOutRecoverControl::update(cmd);
        break;
    case CS_LessonWait:
        cLessonWaitControl::update(cmd);
        break;
    case CS_ResetWait:
        cResetWaitControl::update(cmd);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", getViewCamera__8cBoarder);
#ifdef SKIP_ASM
cBxCamera* cBoarder::getViewCamera()
{
    if (Unknown38 != -1) {
        return getCamera(Unknown38);
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011CAC0__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011CAC0()
{
    if (Unknown464 != 0) {
        return Unknown464->Unknown66 == -1;
    }
    return true;
}
#endif

INCLUDE_ASM("ai/boarder", putAt__8cBoarderRC8t4VectorT1iff);
#ifdef SKIP_ASM
// Puts the rider at a place, with a velocity, a heading and a height above the ground.
void cBoarder::putAt(const t4Vector& position, const t4Vector& velocity, int flag, float heading, float height)
{
    Position = position;
    Velocity = velocity;
    Unknown1C4 = 0.0f;
    scheduleGoodReaction(0, 0.0f);
    scheduleBadReaction(0);
    resetOrientation();
    rotateOrientation(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), heading);
    SpinAngle = 0.0f;
    FlipAngle = 0.0f;
    Brake.clear();
    Unknown208.clear();
    Lean.clear();
    Unknown220.clear();
    Unknown22C.clear();
    Unknown244.clear();
    Unknown1F0.clear();
    Unknown238.clear();
    Unknown250.clear();
    Unknown25C.clear();
    Unknown1DC = tUnknown1DC_0;
    Unknown268.clear();
    GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    Unknown274 = 0.0f;
    Unknown278 = 0.0f;
    Unknown27C = 0.0f;
    Unknown280 = 0.0f;
    if (flag) {
        DistanceLeft = MinDistanceLeft = -1.0f;
        Unknown3B0.Unknown14 = -1;
        Unknown114 = 0;
    } else {
        t4Vector below = position;
        t4Vector above = position;
        above.Vector.Z += 200.0f;
        below.Vector.Z -= height + 200.0f;
        tIntersectInfo info;
        cWorldLine line(below, above, 0.0f, kIntPrecision_High);
        if (terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430)) > 0.0f) {
            Position = info.Ipos;
            GroundNormal = info.Inorm;
            t4Vector axis = GroundNormal % Unknown1A0;
            float sine = ~axis;
            if (sine > 0.00001f) {
                axis /= sine;
                if (sine > 0.99999f) {
                    sine = 0.99999f;
                }
                // How far the ground leans. Written in place, the call falls to 99.3%.
                float angle = -EA::Math::fASin(sine);
                rotateOrientation(axis, angle);
            }
        }
    }
    DigDir = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Unknown2C0 = GroundNormal;
    Position.Vector.Z += height;
    AirPredictor.reset();
    if (!flag) {
        Unknown46C0.reset();
    }
    Unknown1B4 = Unknown464->Unknown40;
    Unknown46C0.setHeadingOffset(Unknown1B4 ? 3.1415927f : 0.0f);
    Unknown46C0.setUnknown014(Unknown1B4);
    if (flag) {
        setMotionState(4);
        setControlState(CS_Void);
    } else if (height > 0.0f) {
        setMotionState(1);
        setControlState(CS_NaturalAir);
        Unknown46C0.play(0x223, 0, 5);
        AirPredictor.func_00123B10();
        Unknown1E8 = 3;
    } else {
        updateGround();
        setMotionState(2);
        setControlState(CS_Cruise);
    }
    updateCollideInfo();
    if (Unknown304) {
        Unknown5820.evReset();
        Unknown304 = 0;
    } else {
        flagEventBoostPowerUp(Unknown5820.evReset());
    }
    Unknown5AE0->cBoarderRender::Unknown020.clear();
    Unknown5AE0->cPrewindControl::setUnknown08(0);
    Unknown5AE0->cBoarderRender::Unknown200.clear();
    func_00122D70();
    if (flag && Unknown79C.Unknown3F14) {
        func_00129628();
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateTimeWarp__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::updateTimeWarp(float value)
{
    const float kStep = 0.008446341f;
    if (value + kStep < Unknown12C) {
        value = Unknown12C - kStep;
    } else if (Unknown12C < value - kStep) {
        value = Unknown12C + kStep;
    }
    Unknown12C = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D038__8cBoarderbb);
#ifdef SKIP_ASM
void cBoarder::func_0011D038(bool first, bool second)
{
    float limit;
    if (first && Unknown1C > 0.0f) {
        if (Unknown130 == 0.0f) {
            cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
            if (!replay || !replay->isPlayback()) {
                gpBXAudio->TurboOn(this, second);
            }
            if (second) {
                limit = Unknown1C > 0.66599226f ? 0.7499248f : (Unknown1C > 0.33362994f ? 0.55031186f : 0.6500709f);
                Unknown250.RateSlide(limit, 2.1442268f);
                Unknown25C.set(1.0f);
            }
        }
        if (Unknown1C > 0.66599226f) {
            Unknown130 = 1.0f;
            limit = 0.7499248f;
        } else if (Unknown1C > 0.33362994f) {
            Unknown130 = 0.6013535f;
            limit = 0.55031186f;
        } else {
            Unknown130 = 0.2500284f;
            limit = 0.6500709f;
        }
        if (!func_0011F430()) {
            Unknown1C -= 0.0007501507f;
        }
        if (limit <= Unknown250.X) {
            if (Unknown25C.X == 1.0f) {
                Unknown25C.TimeSlide(0.0f, 0.06430332f);
            } else if (Unknown25C.X <= 0.0f) {
                Unknown250.RateSlide(0.0f, 1.5258708f);
            }
        }
    } else {
        cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
        if (!replay || !replay->isPlayback()) {
            if (first && second) {
                gpBXAudio->func_002197D8(this);
            }
            if (Unknown130 > 0.0f) {
                gpBXAudio->TurboOff(this);
            }
        }
        Unknown130 = 0.0f;
        Unknown250.RateSlide(0.0f, 1.5258708f);
    }
}
#endif

INCLUDE_ASM("ai/boarder", chooseRandomGrab__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::chooseRandomGrab()
{
    int (*row)[4] = kTrickInputs[Unknown464->Unknown5C][Unknown464->Unknown44];
    return row[func_0023D4D8() % 15][0];
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D3D8__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D3D8()
{
    int (*row)[4] = kTrickInputs[Unknown464->Unknown5C][Unknown464->Unknown44];
    return row[func_0023D4D8() & 3][0];
}
#endif

// Descriptive name.
static inline int clamp(int x, int low, int high)
{
    return x < low ? low : (high < x ? high : x);
}

// Descriptive names: the number of the grid cell at a column and row, both kept inside the grid, and the cell at a place.
// cAIWorld::func_001160F8 has the first in line too.
static inline int getCell(const cAIUnknownRefMan& man, int x, int y)
{
    x = clamp(x, 0, man.Table->Unknown2C - 1);
    y = clamp(y, 0, man.Table->Unknown30 - 1);
    return y * man.Table->Unknown2C + x;
}

static inline int getCellAt(const cAIUnknownRefMan& man, float x, float y)
{
    cAIUnknownRefTable* table = man.Table;
    return getCell(man, EA::Math::floatToInt((x - table->Unknown04 + table->Unknown28) / table->Unknown28) - 1,
        EA::Math::floatToInt((y - table->Unknown08 + table->Unknown28) / table->Unknown28) - 1);
}

INCLUDE_ASM("ai/boarder", updateGridCell__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateGridCell()
{
    Unknown16C = getCellAt(gCourseData.Resolver.RefMan, Position.Vector.X, Position.Vector.Y);
}
#endif

INCLUDE_ASM("ai/boarder", updateLeanAnim__8cBoarder);
#ifdef SKIP_ASM
// Every 18 ticks, picks how the rider leans (the third animation layer) from his speed and the direction he moves in.
void cBoarder::updateLeanAnim()
{
    if (Unknown428 == CS_Void) {
        return;
    }
    int phase = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick % 18;
    float speed = ~Velocity;
    if (phase != 0) {
        return;
    }
    int id;
    if (speed < 138.88889f) {
        id = 0x2F0;
        if (Unknown464->Unknown3C == 2 || Unknown464->Unknown3C == 0xB) {
            int current = Unknown46C0.getCurrentAnimID(0);
            if (current == 0 || current == 0x1FE || current == 0x1FD || current == 0x1FC) {
                id = 0x2F4;
            }
        }
    } else {
        float forward = Velocity * Unknown4AA0.getYAxis();
        if (speed < 833.3333f) {
            id = forward < 0.0f ? 0x2F1 : 0x2F4;
        } else {
            float side = Velocity * Unknown4AA0.getXAxis();
            float up = Velocity * Unknown4AA0.getZAxis();
            float sideSize = EA::Math::fAbs(side);
            float upSize = EA::Math::fAbs(up);
            if (sideSize < upSize && upSize > 611.1111f) {
                id = up < 0.0f ? 0x2F8 : 0x2F3;
            } else if (sideSize > 416.66666f) {
                id = side < 0.0f ? 0x2F6 : 0x2F7;
            } else {
                id = forward < 0.0f ? 0x2F2 : 0x2F5;
            }
        }
    }
    if (id != Unknown46C0.getCurrentAnimID(2)) {
        Unknown46C0.play(id, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarder", getMass__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getMass()
{
    float scale = Unknown464->Unknown1E * (Unknown464->Unknown0E[4] * 2.1457789f * (1.0f / 255.0f) + 0.79599f);
    return Unknown130 * 7.999995f * scale + scale;
}
#endif

INCLUDE_ASM("ai/boarder", flagEventWipeout__8cBoarderRC17tAIUnknownWipeOut);
#ifdef SKIP_ASM
// Starts a wipe-out: the unbanked trick points are lost.
void cBoarder::flagEventWipeout(const tAIUnknownWipeOut& wipeOut)
{
    cAIUnknown5820* tricks = &Unknown5820;
    float value = tricks->getCurTrickPower();
    if (value > 0.0f && Unknown24 > 0.0f && !func_0011F430()) {
        Unknown1C = Unknown1C < 0.66599226f ? Unknown1C : 0.66599226f;
        Unknown24 = 0.0f;
    }
    gpBXAudio->Wipeout(this, value);
    Unknown5AE0->cWipeoutMotionState::WipeOut = wipeOut;
    setControlState(CS_Wipeout);
    setMotionState(5);
    func_00122D90(2);
    func_00122D80(~wipeOut.Velocity);
    tricks->Unknown44 = -1;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D998__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D998()
{
    int result = 0;
    if (Unknown418 >= 0 && Unknown428 == CS_FinishLine) {
        result = Unknown5AE0->func_001065C8() != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D9E0__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D9E0()
{
    int result = 0;
    if (Unknown418 >= 0) {
        if (Unknown428 == CS_Void || (Unknown428 == CS_FinishLine && Unknown5AE0->func_001065F0())) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", doFinishEvent__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::doFinishEvent()
{
    if (Unknown418 < 0) {
        Unknown418 = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown08 * 100.0f;
        if ((D_0032DE8C == 3 || D_0032DE8C == 5) && Unknown418 == 0) {
            Unknown5820.Unknown0C = 1;
        }
        if (Unknown38 >= 0) {
            cGame* game = cAppMan::TheAppMan->Unknown730;
            if (game->LessonMan == 0) {
                cReplay* replay = game->Unknown40;
                if (!replay || !replay->isPlayback()) {
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(7, Unknown38);
                }
            }
        }
    }
}
#endif

// Descriptive name: the part of v along n. Written in place the function drops to 99.3% (an address kept in a register);
// update has the same helper.
static inline t4Vector along(const t4Vector& v, const t4Vector& n) { return v * n * n; }

// Descriptive name: the product in line, where multiplyQuats is the real function.

INCLUDE_ASM("ai/boarder", getAirTurn__8cBoarderR8t4VectorRf);
#ifdef SKIP_ASM
// The turn that takes the rider's rotation to the one that stands on Unknown57B0's normal and looks along the
// velocity, forwards or backwards, whichever is the smaller turn.
void cBoarder::getAirTurn(t4Vector& axis, float& angle)
{
    bool isTurning = AirPredictor.Unknown40 != 6 && AirPredictor.Unknown40 != 10;
    if (!isTurning) {
        angle = 0.0f;
        return;
    }
    t4Vector up = !(AirPredictor.Unknown30 + t4Vector(0.0f, 0.0f, AirPredictor.Unknown30.Vector.Z * 0.5f, 0.0f));
    tquat rotation;
    tquat other;
    identity(rotation);
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), up);
    t4Vector forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    other = rotation;
    t4Vector direction = !(Unknown180 - along(Unknown180, up));
    t4Vector turn = forward % direction;
    float sine = ~turn;
    float between;
    if (sine > 0.0001f) {
        turn /= sine;
        if (sine > 0.99999f) {
            sine = 0.99999f;
        }
        if (forward * direction < 0.0f) {
            between = 3.1415927f - EA::Math::fASin(sine);
        } else {
            between = EA::Math::fASin(sine);
        }
        rotation.prerotate(turn, between);
    } else if (forward * direction < 0.0f) {
        rotation.prerotate(up, 3.1415927f);
    }
    rotation = multiply(Unknown170.invert(), rotation);
    rotation.getAngleAxis(angle, axis);
    if (Unknown420 != 2) {
        float otherAngle;
        t4Vector otherAxis;
        if (sine > 0.0001f) {
            between -= 3.1415927f;
            other.prerotate(turn, between);
        } else if (forward * direction > 0.0f) {
            other.prerotate(up, 3.1415927f);
        }
        other = multiply(Unknown170.invert(), other);
        other.getAngleAxis(otherAngle, otherAxis);
        if (EA::Math::fAbs(minradian(otherAngle)) < EA::Math::fAbs(minradian(angle))) {
            angle = otherAngle;
            axis = otherAxis;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventAddPoints__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::flagEventAddPoints(int points)
{
    switch (D_0032DE8C) {
    case 3:
    case 5:
        flagEventBoostPowerUp(Unknown5820.evAddPoints(points));
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventTrickMultiplier__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventTrickMultiplier(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        if (Unknown424 == 1 || Unknown424 == 3) {
            Unknown5820.evCollectMultiplier(value);
        }
    }
    if (Unknown41C == 1) {
        gpBXAudio->func_00219D70(value);
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventPathCheckpoint__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::flagEventPathCheckpoint(int amount)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        if (Unknown418 >= 0) {
            debug_printf("Check Point past finish\n");
            return;
        }
        Unknown20++;
        for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
            cBoarder* other = cAppMan::TheAppMan->Unknown730->getRider(i);
            if (other != this && other->Unknown20 >= Unknown20) {
                return;
            }
        }
        float value = amount;
        Unknown5820.func_00155C60(1, value);
        cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown08 += value;
    } else if (D_0032DE8C == 2 || D_0032DE8C == 4) {
        int points = getLead();
        Unknown5820.func_00155C60(0, points);
    }
    gpBXAudio->func_00233EE0(this);
}
#endif

INCLUDE_ASM("ai/boarder", flagEventTimeBonus__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventTimeBonus(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        Unknown5820.addTimeBonus(value);
        cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown08 += value;
    }
    gpBXAudio->func_00219FC0(value);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E910__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E910(float value)
{
    SpeedBoostSec = value < SpeedBoostSec ? SpeedBoostSec : value;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E930__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E930(float value)
{
    Unknown138 = value < Unknown138 ? Unknown138 : value;
    Unknown13C = 1;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E958__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E958(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        flagEventBoostPowerUp(value);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E988__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011E988()
{
    Unknown5820.evWipeout(D_0032DE8C == 0);
}
#endif

INCLUDE_ASM("ai/boarder", awardKnockdown__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::awardKnockdown()
{
    Unknown5820.evFrag();
    flagEventBoostPowerUp(1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", getStartGateKneeOffset__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getStartGateKneeOffset()
{
    return Unknown464->Unknown60 * -100.0f + 75.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getStartGateHorizOffset__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getStartGateHorizOffset()
{
    return Unknown464->Unknown60 * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getTotalPathDistance__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getTotalPathDistance()
{
    return Unknown380;
}
#endif

INCLUDE_ASM("ai/boarder", getRaceTime__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getRaceTime()
{
    int value = Unknown418;
    if (value < 0) {
        value = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown08 * 100.0f;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}
#endif

INCLUDE_ASM("ai/boarder", flagEventBump__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::flagEventBump(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown16++;
    if (entry->Unknown65 >= 0 && Unknown464->Unknown65 < 0) {
        Slots[index].Unknown13 += 9;
        if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
            Slots[index].Unknown13 = Slots[index].Unknown12;
        }
        if (Slots[index].Unknown13 == Slots[index].Unknown12) {
            startAnger(other);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventHardBump__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::flagEventHardBump(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown18++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown13 += 0xF;
            if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
                Slots[index].Unknown13 = Slots[index].Unknown12;
            }
            if (Slots[index].Unknown13 == Slots[index].Unknown12) {
                startAnger(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 && other->Unknown120 == Unknown460) {
            other->coolAnger(1);
        }
        other->Slots[Unknown460].Unknown1C += 1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventKnockdown__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::flagEventKnockdown(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown1A++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown13 += 0x1E;
            if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
                Slots[index].Unknown13 = Slots[index].Unknown12;
            }
            if (Slots[index].Unknown13 == Slots[index].Unknown12) {
                startAnger(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 && other->Unknown120 == Unknown460) {
            other->coolAnger(2);
        }
        other->Slots[Unknown460].Unknown1C += 2;
    }
}
#endif

INCLUDE_ASM("ai/boarder", startAnger__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::startAnger(cBoarder* other)
{
    if (!Unknown118) {
        Unknown118 = true;
        Unknown128 = false;
        Unknown11C = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick;
        Unknown120 = other->Unknown460;
    } else if (Unknown120 == other->Unknown460) {
        Unknown11C = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick;
        Unknown128 = false;
    } else {
        coolAnger(0);
        Unknown118 = true;
        Unknown128 = false;
        Unknown11C = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick;
        Unknown120 = other->Unknown460;
    }
    if (Slots[Unknown120].Unknown10 >= 80.98926f) {
        Unknown124 = kContactHard;
        gpBXAudio->func_002336B8(this, other);
        Slots[Unknown120].Unknown1C += 3;
    } else if (Slots[Unknown120].Unknown10 >= 60.0f) {
        Unknown124 = kContactMedium;
        Slots[Unknown120].Unknown1C += 2;
    } else {
        Unknown124 = kContactLight;
        Slots[Unknown120].Unknown1C += 1;
    }
    if (Slots[Unknown120].Unknown15 == 1) {
        Unknown124 = kContactLight;
    }
    Slots[Unknown120].Unknown10 += 0xF;
    if (Slots[Unknown120].Unknown10 > Slots[Unknown120].Unknown11) {
        Slots[Unknown120].Unknown10 = Slots[Unknown120].Unknown11;
    }
    Slots[Unknown120].Unknown13 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", coolAnger__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::coolAnger(int which)
{
    if (Unknown118) {
        switch (which) {
        case 0:
            Unknown128 = true;
            Slots[Unknown120].Unknown13 -= 0xF;
            break;
        case 1:
            Slots[Unknown120].Unknown13 -= 0x2D;
            break;
        case 2: {
            int value = Slots[Unknown120].Unknown13;
            int half = value / 2;
            int lower = value - 0x2D;
            if (half > 0x2D) {
                lower = value - half;
            }
            Slots[Unknown120].Unknown13 = lower;
            break;
        }
        }
        if (Slots[Unknown120].Unknown13 < 0) {
            Slots[Unknown120].Unknown13 = 0;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateAnger__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateAnger()
{
    if (Unknown118 && Unknown124 == kContactMedium && !Unknown128
        && Unknown11C + 360.44952f < cAppMan::TheAppMan->Unknown730->Unknown1C->Tick) {
        coolAnger(0);
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateRelation__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateRelation(cBoarder* other)
{
    int index = other->Unknown460;
    float first = Slots[index].Unknown16;
    float second = Slots[index].Unknown18;
    float third = Slots[index].Unknown1A;
    float low = Slots[index].Unknown14;
    float high = Slots[index].Unknown10;
    float total = first + second + third;
    if (total != 0.0f) {
        Slots[index].Unknown10 = low + (first + (second + second) + third * 3.0f) / (total * 3.0f) * (high - low);
    } else {
        Slots[index].Unknown10 = low;
    }
}
#endif

INCLUDE_ASM("ai/boarder", getLead__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getLead()
{
    int count = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88;
    for (int i = 0; i < count; i++) {
        cBoarder* other = cAppMan::TheAppMan->Unknown730->getRider(i);
        if ((Unknown110 == 0 && other->Unknown110 == 1) || (Unknown110 > 0 && other->Unknown110 == 0)) {
            float target = getTotalPathDistance();
            float otherRemaining = target - other->getDistanceLeft();
            float remaining = target - getDistanceLeft();
            float rate;
            if (remaining <= 0.0f) {
                if (otherRemaining <= 0.0f) {
                    return 0;
                }
                rate = other->getRaceTime() / otherRemaining;
            } else {
                rate = getRaceTime() / remaining;
            }
            int own = getRaceTime();
            return static_cast<int>(rate * (otherRemaining - remaining)) + own - other->getRaceTime();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F2A0__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011F2A0()
{
    if (Unknown418 >= 0) {
        return getRaceTime();
    }
    float target = getTotalPathDistance();
    float remaining = target - getDistanceLeft();
    if (remaining <= 0.0f) {
        return getRaceTime();
    }
    return getRaceTime() * target / remaining;
}
#endif

INCLUDE_ASM("ai/boarder", isRecord__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::isRecord()
{
    tAIUnknownCoursePart* part = D_0032B390.getRecords(0, D_0032B390.Roster.Unknown31C);
    return func_0011F2A0() < part->Entries[part->Count - 1].Unknown10;
}
#endif

INCLUDE_ASM("ai/boarder", scheduleGoodReaction__8cBoarderif);
#ifdef SKIP_ASM
void cBoarder::scheduleGoodReaction(int flag, float value)
{
    if (flag) {
        Unknown2C = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick;
        Unknown34 = value;
        Unknown30 = -1;
    } else {
        Unknown2C = -1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", scheduleBadReaction__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::scheduleBadReaction(int flag)
{
    if (flag) {
        Unknown2C = -1;
        Unknown30 = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick;
    } else {
        Unknown30 = -1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F430__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011F430()
{
    return Unknown5820.Unknown74.Unknown14 >= 6;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F440__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F440(int value)
{
    if (Unknown5AE4 != value) {
        Unknown5AE4 = value;
        if (!value) {
            Unknown5AF0 = 5;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F468__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011F468()
{
    if (Unknown5AF0 > 0) {
        return Unknown5AF0--;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F488__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011F488()
{
    if (Unknown1EC > 0) {
        return true;
    }
    if (Unknown1E8 != 4) {
        return false;
    }
    return Unknown46C0.getCurrentAnimFramePercent(0) >= 0.5f;
}
#endif

INCLUDE_ASM("ai/boarder", _GLOBAL_$I$__8cBoarder);

INCLUDE_ASM("ai/boarder", setControlState__8cBoarder13eControlState);
#ifdef SKIP_ASM
void cBoarder::setControlState(eControlState state)
{
    Unknown5AE0->_setControlState(state);
}
#endif

INCLUDE_ASM("ai/boarder", setMotionState__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::setMotionState(int arg)
{
    Unknown5AE0->_setMotionState(arg);
}
#endif

INCLUDE_ASM("ai/boarder", update__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::update()
{
    // Retail calls the rider's own update directly, not through the vtable.
    cBoarder::update();
}
#endif

INCLUDE_ASM("ai/boarder", render__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::render()
{
    renderEffects();
}
#endif

INCLUDE_RODATA("ai/boarder", D_003661F0);

INCLUDE_RODATA("ai/boarder", D_00366250);

INCLUDE_RODATA("ai/boarder", D_00366300);

INCLUDE_RODATA("ai/boarder", D_003663B0);

INCLUDE_RODATA("ai/boarder", D_00366460);

INCLUDE_RODATA("ai/boarder", D_00366510);

INCLUDE_RODATA("ai/boarder", D_003665C0);

INCLUDE_RODATA("ai/boarder", D_00366670);

INCLUDE_RODATA("ai/boarder", D_00366720);

INCLUDE_RODATA("ai/boarder", D_003667D0);

INCLUDE_RODATA("ai/boarder", D_00366880);

INCLUDE_RODATA("ai/boarder", D_00366930);

INCLUDE_RODATA("ai/boarder", D_003669E0);

INCLUDE_RODATA("ai/boarder", D_00366A90);

INCLUDE_RODATA("ai/boarder", D_00366B40);

INCLUDE_RODATA("ai/boarder", D_00366BF0);

INCLUDE_RODATA("ai/boarder", D_00366CA0);

INCLUDE_RODATA("ai/boarder", D_00366D50);

INCLUDE_RODATA("ai/boarder", D_00366E00);

INCLUDE_RODATA("ai/boarder", D_00366EB0);

INCLUDE_RODATA("ai/boarder", D_00366F60);

INCLUDE_RODATA("ai/boarder", D_00367010);

INCLUDE_RODATA("ai/boarder", D_003670C0);

INCLUDE_RODATA("ai/boarder", D_00367170);

INCLUDE_RODATA("ai/boarder", D_00367220);

INCLUDE_RODATA("ai/boarder", D_003672D0);

INCLUDE_RODATA("ai/boarder", D_00367380);

INCLUDE_RODATA("ai/boarder", D_00367430);

INCLUDE_RODATA("ai/boarder", D_003674E0);

INCLUDE_RODATA("ai/boarder", D_00367590);

INCLUDE_RODATA("ai/boarder", _vt$8cBoarder);

INCLUDE_RODATA("ai/boarder", _vt$13cBoarderCache);

INCLUDE_ASM("ai/boarder", __tf15cBoarderHandler);

INCLUDE_ASM("ai/boarder", _$_15cBoarderHandler);
#ifdef SKIP_ASM
cBoarderHandler::~cBoarderHandler()
{
}
#endif

INCLUDE_RODATA("ai/boarder", D_003677D8);

INCLUDE_ASM("ai/boarder", __tf22cWipeOutRecoverControl);

INCLUDE_ASM("ai/boarder", _$_22cWipeOutRecoverControl);

INCLUDE_RODATA("ai/boarder", D_003678F0);

INCLUDE_ASM("ai/boarder", __tf15cWipeOutControl);

INCLUDE_ASM("ai/boarder", _$_15cWipeOutControl);

INCLUDE_ASM("ai/boarder", __tf20cGetupFromSitControl);

INCLUDE_ASM("ai/boarder", _$_20cGetupFromSitControl);

INCLUDE_ASM("ai/boarder", __tf18cSitAndWaitControl);

INCLUDE_ASM("ai/boarder", _$_18cSitAndWaitControl);

INCLUDE_ASM("ai/boarder", __tf12cSpinControl);

INCLUDE_ASM("ai/boarder", _$_12cSpinControl);

INCLUDE_RODATA("ai/boarder", D_00367950);

INCLUDE_ASM("ai/boarder", __tf17cRailSlideControl);

INCLUDE_ASM("ai/boarder", _$_17cRailSlideControl);

INCLUDE_RODATA("ai/boarder", D_00367978);

INCLUDE_ASM("ai/boarder", __tf15cPrewindControl);

INCLUDE_ASM("ai/boarder", _$_15cPrewindControl);

INCLUDE_RODATA("ai/boarder", D_003679A0);

INCLUDE_ASM("ai/boarder", __tf18cNaturalAirControl);

INCLUDE_ASM("ai/boarder", _$_18cNaturalAirControl);

INCLUDE_RODATA("ai/boarder", D_003679C8);

INCLUDE_ASM("ai/boarder", __tf18cLandNormalControl);

INCLUDE_ASM("ai/boarder", _$_18cLandNormalControl);

INCLUDE_RODATA("ai/boarder", D_003679F0);

INCLUDE_ASM("ai/boarder", __tf16cLandHardControl);

INCLUDE_ASM("ai/boarder", _$_16cLandHardControl);

INCLUDE_ASM("ai/boarder", __tf12cJumpControl);

INCLUDE_ASM("ai/boarder", _$_12cJumpControl);

INCLUDE_ASM("ai/boarder", __tf18cGateLaunchControl);

INCLUDE_ASM("ai/boarder", _$_18cGateLaunchControl);

INCLUDE_ASM("ai/boarder", __tf22cGateAnticipateControl);

INCLUDE_ASM("ai/boarder", _$_22cGateAnticipateControl);

INCLUDE_RODATA("ai/boarder", D_00367A60);

INCLUDE_ASM("ai/boarder", __tf18cLessonWaitControl);

INCLUDE_ASM("ai/boarder", _$_18cLessonWaitControl);

INCLUDE_RODATA("ai/boarder", D_00367A88);

INCLUDE_ASM("ai/boarder", __tf17cGate2BaseControl);

INCLUDE_ASM("ai/boarder", _$_17cGate2BaseControl);

INCLUDE_ASM("ai/boarder", __tf17cResetWaitControl);

INCLUDE_ASM("ai/boarder", _$_17cResetWaitControl);

INCLUDE_RODATA("ai/boarder", D_00367AC8);

INCLUDE_ASM("ai/boarder", __tf18cFinishLineControl);

INCLUDE_ASM("ai/boarder", _$_18cFinishLineControl);

INCLUDE_RODATA("ai/boarder", D_00367AF0);

INCLUDE_ASM("ai/boarder", __tf19cFakieCruiseControl);

INCLUDE_ASM("ai/boarder", _$_19cFakieCruiseControl);

INCLUDE_ASM("ai/boarder", __tf19cChangeFakieControl);

INCLUDE_ASM("ai/boarder", _$_19cChangeFakieControl);

INCLUDE_ASM("ai/boarder", __tf14cCruiseControl);

INCLUDE_ASM("ai/boarder", _$_14cCruiseControl);

INCLUDE_RODATA("ai/boarder", D_00367B48);

INCLUDE_ASM("ai/boarder", __tf12cBumpControl);

INCLUDE_ASM("ai/boarder", _$_12cBumpControl);

INCLUDE_RODATA("ai/boarder", D_00367B68);

INCLUDE_ASM("ai/boarder", __tf12cVoidControl);

INCLUDE_ASM("ai/boarder", _$_12cVoidControl);

INCLUDE_ASM("ai/boarder", __tf21cWipeOutRecoverMotion);

INCLUDE_ASM("ai/boarder", _$_21cWipeOutRecoverMotion);

INCLUDE_RODATA("ai/boarder", D_00367BA0);

INCLUDE_ASM("ai/boarder", __tf14cWipeOutMotion);

INCLUDE_ASM("ai/boarder", _$_14cWipeOutMotion);

INCLUDE_RODATA("ai/boarder", D_00367BC8);

INCLUDE_ASM("ai/boarder", __tf13cStaticMotion);

INCLUDE_ASM("ai/boarder", _$_13cStaticMotion);

INCLUDE_ASM("ai/boarder", __tf16cRailSlideMotion);

INCLUDE_ASM("ai/boarder", _$_16cRailSlideMotion);

INCLUDE_RODATA("ai/boarder", D_00367C00);

INCLUDE_ASM("ai/boarder", __tf13cGroundMotion);

INCLUDE_ASM("ai/boarder", _$_13cGroundMotion);

INCLUDE_RODATA("ai/boarder", D_00367C20);

INCLUDE_ASM("ai/boarder", __tf10cAirMotion);

INCLUDE_ASM("ai/boarder", _$_10cAirMotion);

INCLUDE_ASM("ai/boarder", func_00122C38__FPvPC16tAIUnknownMotionP16tAIUnknownMotion);
#ifdef SKIP_ASM
// A position and a velocity, or how they change.
struct tAIUnknownMotion {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Vector Velocity;
};

// Descriptive name: the acceleration of the fall, weaker on the way up. An inline function, like getDrag: with either written
// in place func_00122C38 drops from 100% to 57.8%.
static inline t4Vector getGravity(const t4Vector& velocity)
{
    return t4Vector(0.0f, 0.0f, velocity.Vector.Z > 0.0f ? -850.2414f : -1900.8359f, 0.0f);
}

// Descriptive name: the drag, in the ground plane only.
static inline t4Vector getDrag(const t4Vector& velocity)
{
    return t4Vector(velocity.Vector.X * -0.20002478f, velocity.Vector.Y * -0.20002478f, 0.0f, 0.0f);
}

// How a falling rider's position and velocity change: gravity and drag. Nothing calls it.
void func_00122C38(void*, const tAIUnknownMotion* state, tAIUnknownMotion* change)
{
    t4Vector gravity = getGravity(state->Velocity);
    t4Vector drag = getDrag(state->Velocity);
    change->Position = state->Velocity;
    change->Velocity = gravity + drag;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122CE0__8cBoarderi);
#ifdef SKIP_ASM
bool cBoarder::func_00122CE0(int type)
{
    return type != 6 && type != 10;
}
#endif

INCLUDE_ASM("ai/boarder", mixByte__8cBoarderffUc);
#ifdef SKIP_ASM
float cBoarder::mixByte(float from, float to, unsigned char amount)
{
    return from + amount * (to - from) * (1.0f / 255.0f);
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D38__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D38()
{
    return Unknown5AEC;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D40__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D40(int value)
{
    Unknown5AEC = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D48()
{
    return Unknown5AE8;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D50__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D50(int value)
{
    Unknown5AE8 = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D58__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D58()
{
    return Unknown5AE4;
}
#endif

void func_00122D60()
{
}

void func_00122D68()
{
}

void func_00122D70()
{
}

void func_00122D78()
{
}

INCLUDE_ASM("ai/boarder", func_00122D80__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_00122D80(float)
{
}
#endif

void func_00122D88()
{
}

INCLUDE_ASM("ai/boarder", func_00122D90__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D90(int)
{
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D98__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// The direction of a vector with half as much again of its height. Nothing calls it.
t4Vector cBoarder::func_00122D98(const t4Vector& vector)
{
    return !(vector + t4Vector(0.0f, 0.0f, vector.Vector.Z * 0.5f, 0.0f));
}
#endif

INCLUDE_ASM("ai/boarder", getViewIndex__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getViewIndex()
{
    return Unknown38;
}
#endif

INCLUDE_ASM("ai/boarder", setViewIndex__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::setViewIndex(int value)
{
    Unknown38 = value;
}
#endif

INCLUDE_ASM("ai/boarder", getSkill__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getSkill()
{
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getControlState__8cBoarder);
#ifdef SKIP_ASM
eControlState cBoarder::getControlState()
{
    return Unknown428;
}
#endif

INCLUDE_ASM("ai/boarder", getMotionState__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getMotionState()
{
    return Unknown424;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E40__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E40()
{
    return Unknown420;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E48()
{
    return Unknown41C;
}
#endif

INCLUDE_ASM("ai/boarder", getControlCmd__8cBoarderP14tComputerInput);
#ifdef SKIP_ASM
void cBoarder::getControlCmd(tComputerInput*)
{
}
#endif

INCLUDE_ASM("ai/boarder", clearPrevGridCell__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::clearPrevGridCell()
{
    Unknown42C = -1;
}
#endif

INCLUDE_ASM("ai/boarder", savePrevGridCell__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::savePrevGridCell()
{
    Unknown42C = Unknown16C;
}
#endif

INCLUDE_ASM("ai/boarder", hasChangedGridCell__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::hasChangedGridCell()
{
    return Unknown42C != Unknown16C;
}
#endif

INCLUDE_ASM("ai/boarder", getFinishTime__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getFinishTime()
{
    return Unknown418;
}
#endif

INCLUDE_ASM("ai/boarder", isPastFinishLine__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::isPastFinishLine()
{
    return Unknown418 >= 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122EA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122EA8()
{
    Unknown418 = 0;
}
#endif

INCLUDE_RODATA("ai/boarder", D_00367C40);

INCLUDE_ASM("ai/boarder", __tf8cBoarder);

INCLUDE_ASM("ai/boarder", __13cBoarderState);
#ifdef SKIP_ASM
cBoarderState::cBoarderState()
{
}
#endif

INCLUDE_ASM("ai/boarder", func_00122FC8__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FD0__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FD8__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FE0__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FE8__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FF0__13cBoarderCache);

INCLUDE_ASM("ai/boarder", _$_13cBoarderCache);

INCLUDE_RODATA("ai/boarder", D_00367C60);

INCLUDE_ASM("ai/boarder", __tf13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00123060__13cAIUnknown79Cii);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00123060(int first, int second)
{
    First.create(first);
    Second.create(second);
}
#endif

INCLUDE_ASM("ai/boarder", func_00123098__14cBroadPhaseBoxP6t4vect);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00123098(t4vect* box)
{
    func_001507E8(this, box, box + 1);
}
#endif

INCLUDE_ASM("ai/boarder", _$_14cAIUnknown5820);

INCLUDE_ASM("ai/boarder", _$_13cAirPredictor);

INCLUDE_ASM("ai/boarder", setValue__13tBoarderValuef);
#ifdef SKIP_ASM
void tBoarderValue::setValue(float value)
{
    Y = 0.0f;
    Z = value;
    X = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_001230F0__FRC5tquatT0);
#ifdef SKIP_ASM
tquat func_001230F0(const tquat& a, const tquat& b)
{
    tquat result;
    result.W = a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z;
    result.X = a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y;
    result.Y = a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z;
    result.Z = a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X;
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", func_001231C0__5tquatffff);
#ifdef SKIP_ASM
tquat& tquat::func_001231C0(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
    return *this;
}
#endif

INCLUDE_ASM("ai/boarder", func_001231D8__FRC8t4Vectorf);
#ifdef SKIP_ASM
// Nothing calls it.
t4Vector func_001231D8(const t4Vector& vector, float scale)
{
    return vector * scale;
}
#endif

INCLUDE_ASM("ai/boarder", func_00123208__FRC6t3vectf);
#ifdef SKIP_ASM
t3Vector func_00123208(const t3vect& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
#endif

INCLUDE_ASM("ai/boarder", func_00123238__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00123238(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = offset > 0 && offset < gBlockMan.Size;
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("ai/boarder", __tf13cBoarderState);

INCLUDE_RODATA("ai/boarder", D_00367D68);

INCLUDE_ASM("ai/boarder", __tf15cAirMotionState);

INCLUDE_ASM("ai/boarder", __tf18cGroundMotionState);

INCLUDE_ASM("ai/boarder", __tf21cRailSlideMotionState);

INCLUDE_ASM("ai/boarder", __tf19cWipeoutMotionState);

INCLUDE_ASM("ai/boarder", __tf26cWipeOutRecoverMotionState);

INCLUDE_ASM("ai/boarder", __tf17cBumpControlState);

INCLUDE_ASM("ai/boarder", __tf19cCruiseControlState);

INCLUDE_ASM("ai/boarder", __tf23cFinishLineControlState);

INCLUDE_ASM("ai/boarder", __tf22cResetWaitControlState);

INCLUDE_ASM("ai/boarder", __tf23cLessonWaitControlState);

INCLUDE_ASM("ai/boarder", __tf27cGateAnticipateControlState);

INCLUDE_ASM("ai/boarder", __tf23cLandNormalControlState);

INCLUDE_ASM("ai/boarder", __tf23cNaturalAirControlState);

INCLUDE_ASM("ai/boarder", __tf20cPrewindControlState);

INCLUDE_ASM("ai/boarder", __tf22cRailSlideControlState);

INCLUDE_ASM("ai/boarder", __tf17cSpinControlState);

INCLUDE_ASM("ai/boarder", __tf19cReplayRecordHeader);
