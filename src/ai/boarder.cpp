// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "common.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "ui/resultsoverlay.h"
#include "main/lessonman.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "math/eamath.h"
#include "math/quat.h"
#include "ai/aiworld.h"
#include "camera/bxcamera.h"
#include "path/pathsys.h"
#include "main/riderstats.h"
#include "intersect/intersect.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
static tRGB BoarderMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names; nothing in the file uses these four
static tRGB BoarderPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB BoarderBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB BoarderNavy = tRGB(0.0f, 0.0f, 0.5f);
#include "ui/overlaydefaults.h"
#include "world/coursedata.h"
#endif

INCLUDE_ASM("ai/boarder", __8cBoarder);
#ifdef SKIP_ASM
cBoarder::cBoarder()
{
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector velocity(0.0f, 0.0f, 0.0f, 0.0f);
    Position = position;
    Velocity = velocity;
    AirPredictor.setRider(this);
    LaunchAmount = 0.0f;
    SphereTree.setBones(DefaultBones);
    Opacity = 1.0f;
    ViewIndex = -1;
    mWipeoutSlideHandle = -1;
    Unknown3C = 0;
    FadeAlpha = 0;
    BoardSoundsMuted = 0;
    BoardSoundSteps = 0;
}
#endif

INCLUDE_ASM("ai/boarder", _$_8cBoarder);
#ifdef SKIP_ASM
cBoarder::~cBoarder()
{
    dropModel(1);
}
#endif

INCLUDE_ASM("ai/boarder", dropModel__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::dropModel(int dropAnimations)
{
    Model.reset();
    if (dropAnimations) {
        RiderAnim.reset();
    }
}
#endif

INCLUDE_ASM("ai/boarder", setEntry__8cBoarderiP12tRosterEntry);
#ifdef SKIP_ASM
void cBoarder::setEntry(int index, tRosterEntry* entry)
{
    AIIndex = index;
    BoardKind = entry->BoardKind;
    Entry = entry;
    IsGoofyStance = entry->IsGoofy;
}
#endif

INCLUDE_ASM("ai/boarder", createModelBanks__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::createModelBanks(int isSmall)
{
    if (isSmall) {
        Model.createBanks(330000, 5000);
    } else {
        Model.createBanks(600000, 20000);
    }
}
#endif

INCLUDE_ASM("ai/boarder", initAlways__8cBoarder);
#ifdef SKIP_ASM
// Puts the rider at the start of their path and resets them.
void cBoarder::initAlways()
{
    LastImpactNormal = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Opacity = 1.0f;
    LoCheckOffset = 0.0f;
    HiCheckOffset = 0.0f;
    NormalDivergence = 0.0f;
    AirBounceyFactor = 0.0f;
    IsResetFree = 0;
    LeanAngle = 0;
    SurfaceChanged = 0;
    PrevEventMask = 0;
    EventMask = 0;
    RailBoardTolScale.set(1.0f);
    scheduleGoodReaction(0, 0.0f);
    scheduleBadReaction(0);
    RiderAnim.reset();
    for (int i = 0; i < 50; i++) {
        DefaultBones[i] = t4Matrix::Identity;
    }
    SphereTree.setBones(Model.Parts[kModelPart_Body] ? Model.Parts[kModelPart_Body]->Matrices : 0);
    SphereTree.init(Entry->Scale);
    GroundHint.Clear();
    MotionState = MS_None;
    ControlState = CS_None;

    t4Vector direction = AIPath->getPathHeading(0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    t4Vector position = t4Vector(AIPath->Start, 1.0f) + getStartGateHorizOffset() * direction;
    putAt(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (Model.isLoaded()) {
        updateSkeleton();
    }
    setMotionState(MS_Static);
    setControlState(CS_Void);
    CurGrab = kIS_NoGrab;
    TweakState = kTweak_None;
    GrabHoldTicks = 0;
    SnowDensity = cAppMan::TheAppMan->Game->SnowDensity;
    for (int i = 0; i < 6; i++) {
        Slots[i].CollideTick = 0;
        Slots[i].PunchTick = 0;
        Slots[i].XYDist = 1e10f;
        Slots[i].Theta = 0.0f;
        Slots[i].StartAnger = Slots[i].Anger = Entry->Opinions[i].Anger;
        Slots[i].MaxAnger = Entry->Opinions[i].MaxAnger;
        Slots[i].AngerLimit = Entry->Opinions[i].AngerLimit;
        Slots[i].Relation = Entry->Opinions[i].Relation;
        Slots[i].Annoyance = 0;
        Slots[i].NumBumps = 0;
        Slots[i].NumHardBumps = 0;
        Slots[i].NumKnockdowns = 0;
        Slots[i].AttackPoints = 0;
    }

    const tSurfData* surface = &cAppMan::TheAppMan->Game->SnowCache->SurfData[eST_Snow_Packed];
    SurfaceType = eST_Snow_Packed;
    ChatterMag = 0;
    PissedOff = false;
    PowderDepth1G = surface->PowderDepth1G;
    PowderDepth3G = surface->PowderDepth3G;
    SurfacePos = Position;
    IsRidingFakie = Entry->IsGoofy;
    GridCell = -1;
    PrevGridCell = -1;
    PrevRanking = -1;
    tRaceRoster* roster = gGameData.getRoster();
    RaceRanking = 0;
    TimeWarp = 1.0f;
    BoostWarp = 0.0f;
    CheckID = -1;
    StartPos = t3Vector(Position.Vector.X, Position.Vector.Y, Position.Vector.Z);
    SpeedBoostSec = 0.0f;
    TrickBoostSec = 0.0f;
    HasTrickBoost = 0;
    RideHeight = 0.0f;
    GroundAmount = 0.0f;
    ForwardDistance = 0.0f;
    WalkTurn = 0.0f;
    DistanceLeft = MinDistanceLeft = TrackPath->BaseDistanceLeft;
    PathPos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    LapDistanceLeft = 0.0f;
    IntersectPos = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    FinishTime = -1;
    if (roster->Course == kVenueTokyoMegaplex) {
        for (int i = 0; i < gPaths.NumTrackPaths; i++) {
            cEventPath* path = &gPaths.TrackPaths[i];
            tPathEventNode* event = path->findEvent(PE_Lap);
            if (event) {
                LapDistanceLeft = path->BaseDistanceLeft - event->ParamStart;
                break;
            }
        }
        LapsLeft = 4; // one goes off each time the rider crosses the line
    } else {
        LapsLeft = 0;
    }
    updateTrackPath();
    TotalPathDistance = DistanceLeft;
    if (roster->Course == kVenueTokyoMegaplex) {
        TotalPathDistance += gPaths.getMainPath()->BaseDistanceLeft * 3.0f;
    }
    NumCheckpoints = 0;
    BoostPowerBar = Entry->StartBoost;
    UberStateSec = 0.0f;
    NextUberTrick = BXrand() & 3;
    AirPredictor.reset();
    RiderMetrix.evReset();
    RiderMetrix.reset();
    RailslideMode = kRSM_None;
    RiderMetrix.setRider(this);
}
#endif

INCLUDE_ASM("ai/boarder", getDistanceLeft__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getDistanceLeft()
{
    if (LapsLeft == 0) {
        return DistanceLeft;
    }
    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
    if (lapLength <= 0.0f) {
        lapLength = 1.0f;
    }
    if (DistanceLeft < LapDistanceLeft) {
        return LapsLeft * lapLength + DistanceLeft;
    }
    return (LapsLeft - 1) * lapLength + DistanceLeft;
}
#endif

INCLUDE_ASM("ai/boarder", initAnimation__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::initAnimation()
{
    cBoarderAnim* animation = &RiderAnim;
    animation->Rider = this;
    animation->reset();
}
#endif

INCLUDE_ASM("ai/boarder", updateAnimation__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateAnimation()
{
    RiderAnim.updateAnimation(1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", expireAnimation__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::expireAnimation()
{
    RiderAnim.expireAnimation();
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
    if (!Model.Loaded) {
        return;
    }
    if (!cAppMan::TheAppMan->Game->isPaused()) {
        ForwardDistance += Velocity * Forward * (TimeWarp / 60.0f);
        // Everything that moves towards a target goes on by one frame.
        AirCycle.update();
        Brake.update();
        Crouch.update();
        Lean.update();
        AnimLean.update();
        PrewindSpin.update();
        PrewindFlip.update();
        LeanOffset.update();
        BoostPulse.update();
        BoostPulseHold.update();
        RailBoardTolScale.update();
        AirAdjRotFB = rateslide(AirAdjRotFB, AirAdjTargetFB, 1.0f / 12.0f);
        AirAdjRotLR = rateslide(AirAdjRotLR, AirAdjTargetLR, 1.0f / 12.0f);

        const tSurfData* surface = &cAppMan::TheAppMan->Game->SnowCache->SurfData[SurfaceType];
        float target = 0.0f;
        if (MotionState == MS_Ground) {
            target = surface->RideHeight;
        }
        RideHeight = rateslide(RideHeight, target, 100.0f / 60.0f);
        float angle = 0.0f;
        if (BoardKind != kBoard_Alpine && MotionState != MS_Static) {
            angle = EA::Math::fATan2(getZAxis(BoardMatrix) * Side, getZAxis(BoardMatrix) * Forward);
        }
        WalkTurn = rateslide(WalkTurn, angle, deg2rad(3));
        PowderDepth1G = rateslide(PowderDepth1G, surface->PowderDepth1G, 100.0f / 60.0f);
        PowderDepth3G = rateslide(PowderDepth3G, surface->PowderDepth3G, 100.0f / 60.0f);
        target = 0.0f;
        if (MotionState == MS_Ground) {
            target = 1.0f;
        }
        GroundAmount = rateslide(GroundAmount, target, 0.1f / 60.0f);

        SpeedBoostSec -= 1.0f / 60.0f;
        if (SpeedBoostSec <= 0.0f) {
            SpeedBoostSec = 0.0f;
        }
        TrickBoostSec -= 1.0f / 60.0f;
        if (TrickBoostSec <= 0.0f) {
            TrickBoostSec = 0.0f;
        }
        Handler->resolveMotion();

        // The top speed depends on the boost. After a boost it goes back by 3.47 a frame; in the air there is none.
        float speed = ~Velocity;
        float allowed = speed;
        if (MotionState != MS_Air) {
            float limit = 2788.8394f;
            if (SpeedBoostSec > 0.0f) {
                limit = 3347.2222f;
            } else if (BoostWarp > 0.0f) {
                if (BoostPowerBar > kBoostLevelHigh) {
                    limit = 3347.2222f;
                } else if (BoostPowerBar > kBoostLevelMedium) {
                    limit = 3072.1418f;
                } else if (BoostPowerBar > 0.0f) {
                    limit = 2932.43f;
                }
            }
            float slower = TerminalVelocity - 3.472222f;
            if (limit < slower) {
                TerminalVelocity = slower;
            } else {
                TerminalVelocity = limit;
            }
            if (TerminalVelocity < speed) {
                Velocity *= TerminalVelocity / speed;
                allowed = TerminalVelocity;
            }
        }
        RiderMetrix.addSpeed(allowed);

        if (cAppMan::TheAppMan->Game->AI->CurrentAIState == AIS_Race) {
            PrevEventMask = EventMask;
            EventMask = 0;
            updateTrackPath();
            updateAIPath();
        }
        float density = cAppMan::TheAppMan->Game->SnowDensity;
        if (EventMask & (1 << PE_Tunnel)) {
            density = 0.0f;
        }
        SnowDensity = rateslide(SnowDensity, density, 1.0f / 120.0f);

        tControlCmd cmd;
        getControlCmd(&cmd);
        Handler->updateControl(cmd);
        // A rider who is stuck, thrown about between surfaces or fallen out of the course goes back to the path.
        LastImpactNormal *= 0.98f;
        NormalDivergence *= 0.95603746f;
        if (NormalDivergence > 4.492007f) {
            IsResetFree = 1;
            resetToPath(kResetHeight);
            NormalDivergence = 0.0f;
        }
        AirBounceyFactor *= 0.9782825f;
        if (AirBounceyFactor > 12.002146f) {
            IsResetFree = 1;
            resetToPath(kResetHeight);
            AirBounceyFactor = 0.0f;
        }
        if (Position.Vector.Z < gCourseData.Resolver.RefMan.Table->BBoxMin[2] - 10000.0f) {
            IsResetFree = 1;
            resetToPath(kResetHeight);
        }
        RiderMetrix.update();
        if (ControlState != CS_ResetWait) {
            updateHairAnim();
        }
        int aiState = cAppMan::TheAppMan->Game->AI->CurrentAIState;
        if (aiState >= AIS_Countdown && aiState != AIS_EndRace) {
            checkOpponentCollisions();
        }
        updateAnger();
        updateLeanOffset();
    }
    Handler->cBoarderRender::update();
}
#endif

INCLUDE_ASM("ai/boarder", writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBoarderState& state = *this;
    state.StateSize = kStateSize;
    state.StateMarker = kStateMarker_Boarder;
    frame->write(reinterpret_cast<const char*>(&state), kStateSize);
    int version[2];
    version[0] = 1;
    frame->write(reinterpret_cast<const char*>(version), sizeof(version));
    RiderAnim.writeToReplayFrame(frame);
    AirPredictor.writeToReplayFrame(frame);
    RiderMetrix.writeToReplayFrame(frame);
    cAirMotion::writeToReplayFrame(frame);
    cGroundMotion::writeToReplayFrame(frame);
    cRailSlideMotion::writeToReplayFrame(frame);
    cWipeOutMotion::writeToReplayFrame(frame);
    cWipeOutRecoverMotion::writeToReplayFrame(frame);
    cBumpControl::writeToReplayFrame(frame);
    cCruiseControl::writeToReplayFrame(frame);
    cFinishLineControl::writeToReplayFrame(frame);
    cGateAnticipateControl::writeToReplayFrame(frame);
    cLandNormalControl::writeToReplayFrame(frame);
    cNaturalAirControl::writeToReplayFrame(frame);
    cPrewindControl::writeToReplayFrame(frame);
    cRailSlideControl::writeToReplayFrame(frame);
    cSpinControl::writeToReplayFrame(frame);
    cResetWaitControl::writeToReplayFrame(frame);
    short index[2];
    index[0] = gPaths.getTrackPathIndex(TrackPath);
    index[1] = gPaths.getAIPathIndex(AIPath);
    frame->write(reinterpret_cast<const char*>(index), sizeof(index));
}
#endif

INCLUDE_ASM("ai/boarder", readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::readFromReplayFrame(cBxReplayFrame* frame)
{
    cBoarderState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), kStateSize);
    int version[2];
    frame->read(reinterpret_cast<char*>(version), sizeof(version));
    RiderAnim.readFromReplayFrame(frame);
    AirPredictor.readFromReplayFrame(frame);
    RiderMetrix.readFromReplayFrame(frame);
    tIntHint& hint = GroundHint;
    hint.mPatch = getGroupPatch(&gCourseData.Resolver.RefMan, hint.GroupIndex, hint.INodeIndex, hint.PatchIndex);
    cAirMotion::readFromReplayFrame(frame);
    cGroundMotion::readFromReplayFrame(frame);
    cRailSlideMotion::readFromReplayFrame(frame);
    cWipeOutMotion::readFromReplayFrame(frame);
    cWipeOutRecoverMotion::readFromReplayFrame(frame);
    cBumpControl::readFromReplayFrame(frame);
    cCruiseControl::readFromReplayFrame(frame);
    cFinishLineControl::readFromReplayFrame(frame);
    cGateAnticipateControl::readFromReplayFrame(frame);
    cLandNormalControl::readFromReplayFrame(frame);
    cNaturalAirControl::readFromReplayFrame(frame);
    cPrewindControl::readFromReplayFrame(frame);
    cRailSlideControl::readFromReplayFrame(frame);
    cSpinControl::readFromReplayFrame(frame);
    cResetWaitControl::readFromReplayFrame(frame);
    short index[2];
    frame->read(reinterpret_cast<char*>(index), sizeof(index));
    TrackPath = &gPaths.TrackPaths[index[0]];
    AIPath = &gPaths.AIPaths[index[1]];
}
#endif

INCLUDE_ASM("ai/boarder", setPaths__8cBoarderP10cEventPathP7cAIPath);
#ifdef SKIP_ASM
void cBoarder::setPaths(cEventPath* trackPath, cAIPath* aiPath)
{
    TrackPath = trackPath;
    AIPath = aiPath;
    PathParam = 0;
    PrevPathParam = 0;
    PathDistXY = 0;
    AIPathIntersect.NodeID = -1;
    TrackPathIntersect.NodeID = -1;
}
#endif

INCLUDE_ASM("ai/boarder", updateAIPath__8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: how far ahead on the path the rider looks for the way to go.
static const float kPathLookAhead = 800.0f;

void cBoarder::updateAIPath()
{
    // Where the rider is on the path, and the point ahead that they ride to.
    PrevPathParam = PathParam;
    PathParam = AIPath->intersectPath(Position, &PathPos, &PathDistXY, &AIPathIntersect);
    IntersectPos = AIPath->getPathPos(PathParam + kPathLookAhead, 0);
    // Look for another path once a second when they are far from this one, and at a fork. Near its end they have to take one.
    if (FinishTime < 0) {
        if (PathDistXY > 500.0f && cAppMan::TheAppMan->Game->AI->Tick % 60 == 0) {
            checkAIPathSwitch(0);
        } else if (AIPath->getLength() - 200.0f < PathParam) {
            checkAIPathSwitch(1);
        } else if (AIPath->isForkInPath(PrevPathParam, PathParam)) {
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
    float along = TrackPath->intersectPath(Position, &nearest, &distance, &TrackPathIntersect);
    DistanceLeft = TrackPath->BaseDistanceLeft - along;
    // The smallest distance left so far starts again when the rider begins a new lap.
    if (LapsLeft > 0) {
        cEventPath* path = gPaths.getMainPath();
        if (DistanceLeft - MinDistanceLeft > path->BaseDistanceLeft * 0.5f) {
            MinDistanceLeft = DistanceLeft;
        }
    }
    // The events the rider has passed since the last frame.
    tPathEventNode** events;
    int count;
    if (DistanceLeft < MinDistanceLeft) {
        count = TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, &events, &EventMask, 0);
        MinDistanceLeft = DistanceLeft;
    } else {
        count = TrackPath->getEventsInRange(MinDistanceLeft, MinDistanceLeft, &events, &EventMask, 0);
    }
    // Is another path nearer? Checked once a second far away from this one, and at its end and its forks.
    if (FinishTime < 0) {
        cEventPath* previous = TrackPath;
        if (distance > 500.0f && cAppMan::TheAppMan->Game->AI->Tick % 60 == 0) {
            checkTrackPathSwitch(0);
        } else if (TrackPath->getLength() - 200.0f < along) {
            checkTrackPathSwitch(1);
        } else if (TrackPath->isForkInPath(MinDistanceLeft, DistanceLeft)) {
            checkTrackPathSwitch(0);
        }
        if (TrackPath != previous) {
            EventMask = 0;
            TrackPathIntersect.NodeID = -1;
            along = TrackPath->intersectPath(Position, &nearest, &distance, &TrackPathIntersect);
            DistanceLeft = TrackPath->BaseDistanceLeft - along;
            if (DistanceLeft < MinDistanceLeft) {
                count += TrackPath->getEventsInRange(MinDistanceLeft, DistanceLeft, &events, &EventMask, count);
                MinDistanceLeft = DistanceLeft;
            }
        }
    }
    // Tell the rider about those events, and about the ones that have ended.
    int found = 0;
    int i;
    for (i = 0; i < count; i++) {
        found |= 1 << events[i]->Type;
        flagEventPathEvent(events[i]);
    }
    for (i = 0; i < 32; i++) {
        if (((~found & PrevEventMask) >> i) & 1) {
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
// Picks the event path that fits where the rider is and heads for. With leave set, they must change paths.
void cBoarder::checkTrackPathSwitch(int leave)
{
    t4Vector position = getAhead(kPathLookAhead);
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
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (paths[i] == TrackPath && fabsf(paths[i]->BaseDistanceLeft - DistanceLeft - along) > 1600.0f) {
            TrackPathIntersect.NodeID = -1;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + kPathLookAhead, 0);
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
// Picks the AI path that fits where the rider is and heads for. With leave set, they must change paths. A computer rider also
// looks at the paths' attributes and wants 0, 50 or 100, by the race and how it goes.
void cBoarder::checkAIPathSwitch(int leave)
{
    t4Vector position = getAhead(kPathLookAhead);
    cAIPath* paths[6];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cAIPath* found = 0;
    int wanted = 50;
    if (Driver == kDriver_Computer) {
        if (BoardKind == kBoard_Alpine) {
            if (RaceRanking == 0) {
                wanted = 0;
            } else if (BoostPowerBar < 0.0f) {
                wanted = 100;
            }
        } else if (BoardKind == kBoard_BX) {
            if (BoostPowerBar < 0.10337617f) {
                wanted = 100;
            } else if (RaceRanking == 2 || RaceRanking == 3) {
                wanted = 0;
            }
        } else {
            if (BoostPowerBar < 0.31186903f) {
                wanted = 100;
            } else if (RaceRanking == 3 || RaceRanking == 4) {
                wanted = 0;
            }
        }
        float skill = getSkill();
        unsigned int chance = _AIrand() % 100;
        if (chance > static_cast<unsigned int>(skill * 100.0f)) {
            wanted = 50;
        }
    }
    int count = gPaths.getNearAIPaths(position, paths, 6, 0);
    for (int i = 0; i < count; i++) {
        if (paths[i] == AIPath && leave) {
            continue;
        }
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (along > paths[i]->getLength() - 200.0f) {
            continue;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + kPathLookAhead, 0);
        t4Vector away = Position - nearest;
        float total = away * away + ahead * ahead;
        if (Driver == kDriver_Computer) {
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
        AIPathIntersect.NodeID = -1;
        PathParam = found->intersectPath(Position, &PathPos, &PathDistXY, &AIPathIntersect);
        IntersectPos = AIPath->getPathPos(PathParam + kPathLookAhead, 0);
        PrevPathParam = PathParam;
    }
}
#endif

INCLUDE_ASM("ai/boarder", chooseResetPath__8cBoarderf);
#ifdef SKIP_ASM
// Follows the AI path to a distance ahead of the rider, changing to another one when that fits better.
void cBoarder::chooseResetPath(float ahead)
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
        t4Vector direction = AIPath->getPathHeading(length);
        t4Vector end = AIPath->getPathPos(length, 0);
        position = end + direction * (ahead - (length - PathParam));
    }
    int count = gPaths.getNearResetPaths(position, paths, 6);
    for (int i = 0; i < count; i++) {
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (paths[i]->getLength() - 200.0f < along) {
            continue;
        }
        t4Vector onward = position - paths[i]->getPathPos(along + kPathLookAhead, 0);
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
        AIPathIntersect.NodeID = -1;
    }
    PathParam = AIPath->intersectPath(position, &PathPos, &PathDistXY, &AIPathIntersect);
    IntersectPos = AIPath->getPathPos(PathParam + kPathLookAhead, 0);
    PrevPathParam = PathParam;
}
#endif

INCLUDE_ASM("ai/boarder", resetToPath__8cBoarderf);
#ifdef SKIP_ASM
// Puts the rider back on their path, near the others when far behind.
void cBoarder::resetToPath(float height)
{
    if (FinishTime >= 0 || !isResetPermitted(AIPath, PathParam)) {
        return;
    }
    if (Driver == kDriver_Player) {
        gpBXAudio->PlayReset(this);
    }
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode == kGameModePracticeKnockdown) {
        // As far ahead as the others have left to go on average.
        if (gGameData.Roster.Count >= 2) {
            float sum = -DistanceLeft;
            for (int i = 0; i < roster->Count; i++) {
                sum += cAppMan::TheAppMan->Game->getRider(i)->DistanceLeft;
            }
            startReset(sum / (roster->Count - 1), height);
            return;
        }
    } else if (gGameData.Roster.Count >= 2 && DistanceLeft > 10000.0f && roster->Course != kVenueTokyoMegaplex &&
               (roster->Mode == kGameModePracticeRace || roster->Mode == kGameModePracticeTimedRace ||
                roster->Mode == kGameModeCircuitRace)) {
        // The faster the rider next in the ranking goes, the further ahead a player is put.
        int place = RaceRanking >= roster->Count - 1 ? RaceRanking - 1 : RaceRanking + 1;
        float speed = 0.0f;
        for (int i = 0; i < roster->getCount(); i++) {
            // Looked up twice, as in the original.
            cBoarder* other = cAppMan::TheAppMan->getGame()->getRider(i);
            if (cAppMan::TheAppMan->getGame()->getRider(i)->getPlace() == place) {
                speed = ~other->getVelocity();
                break;
            }
        }
        if (Entry->SlotId < 0) {
            speed = 0.0f;
        }
        Handler->ResetHeight = height;
        Handler->cResetWaitControlState::Unknown14 = -1;
        Handler->ResetAhead = speed * 0.8003195f;
        setMotionState(MS_Static);
        setControlState(CS_ResetWait);
        return;
    }
    Handler->ResetHeight = height;
    Handler->cResetWaitControlState::Unknown14 = -1;
    Handler->ResetAhead = 0.0f;
    setMotionState(MS_Static);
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
// Descriptive name: another rider near the place this one is put at, and the plane along that rider's way.
struct tNearRider {
    /* 0x00 */ cBoarder* Rider;
    /* 0x10 */ t4Vector Side; // to the side of the way, in the ground plane
    /* 0x20 */ float Distance;
    /* 0x24 */ int IsPassed; // whether the place was moved away from that rider already
    /* 0x28 */ float Gap; // how far the place is from the way, to one side or the other
    /* 0x2C */ int Direction; // to which side the place was moved
};

// Puts the rider in place on the AI path, height above the ground and in the path's direction. With avoid, beside the
// riders within 1,000 units: 200 to the side of each one's way.
void cBoarder::putAtPath(float height, int avoid)
{
    PathPos = AIPath->getResetPos(PathParam);
    t4Vector direction = AIPath->getPathHeading(PathParam);
    float heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    if (avoid) {
        // The riders near the place, each as the line they ride along.
        tNearRider riders[6];
        int count = 0;
        tRaceRoster* roster = gGameData.getRoster();
        for (int i = 0; i < roster->Count; i++) {
            cBoarder* other = cAppMan::TheAppMan->Game->getRider(i);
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
            // Each time round moves the place away from the nearest way it is too close to, to one side of it.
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
                // To the nearer side, or to the other one (-1) when that would lead back towards a rider passed before.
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
            // Take the new place, unless it's too far away or behind a wall: then further back on the path.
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
                    if (way * direction > 0.866f /* 30 degrees */) {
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
    // They start with 30 km/h along the path.
    direction.Vector.X *= kph2cps(30);
    direction.Vector.Y *= kph2cps(30);
    direction.Vector.Z = 0.0f;
    if (!hasAllUberTricks()) {
        UberStateSec = 0.0f;
    }
    putAt(PathPos, direction, 0, heading, height);
    if (ViewIndex >= 0) {
        cAppMan::TheAppMan->Game->getView(ViewIndex)->Camera->restartActiveView();
    }
}
#endif

INCLUDE_ASM("ai/boarder", startReset__8cBoarderff);
#ifdef SKIP_ASM
void cBoarder::startReset(float ahead, float height)
{
    if (FinishTime < 0 && isResetPermitted(AIPath, PathParam)) {
        if (ahead < 0.0f) {
            ahead = 0.0f;
        }
        Handler->ResetHeight = height;
        Handler->ResetAhead = ahead;
        Handler->cResetWaitControlState::Unknown14 = -1;
        setMotionState(MS_Static);
        setControlState(CS_ResetWait);
    }
}
#endif

INCLUDE_ASM("ai/boarder", startReset__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::startReset(float ahead, float height, int unknown14)
{
    if (FinishTime < 0 && isResetPermitted(AIPath, PathParam)) {
        Handler->cResetWaitControlState::Unknown14 = unknown14;
        Handler->ResetAhead = ahead;
        Handler->ResetHeight = height;
        setMotionState(MS_Static);
        setControlState(CS_ResetWait);
    }
}
#endif

INCLUDE_ASM("ai/boarder", putAtDistance__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::putAtDistance(float distanceLeft, float height, int avoid)
{
    t4Vector position;
    TrackPath = gPaths.findTrackPathAt(&position, distanceLeft);
    float best = 1e37f;
    cAIPath* paths[6];
    int count = gPaths.getNearResetPaths(position, paths, 6);
    t4Vector nearest;
    float distance;
    for (int i = 0; i < count; i++) {
        float along = paths[i]->intersectPath(position, &nearest, &distance);
        if (distance < best) {
            best = distance;
            AIPath = paths[i];
            PathDistXY = distance;
            PathParam = along;
            PrevPathParam = along;
            PathPos = nearest;
            AIPathIntersect.NodeID = -1;
        }
    }
    IntersectPos = AIPath->getPathPos(PathParam + kPathLookAhead, 0);
    PathHeading = EA::Math::fATan2(IntersectPos.Vector.Y - PathPos.Vector.Y, IntersectPos.Vector.X - PathPos.Vector.X);
    TrackPathIntersect.NodeID = -1;
    AIPathIntersect.NodeID = -1;
    DistanceLeft =
        TrackPath->BaseDistanceLeft - TrackPath->intersectPath(PathPos, &nearest, &distance, &TrackPathIntersect);
    if (LapsLeft > 0) {
        float length = gPaths.getMainPath()->BaseDistanceLeft;
        float ahead = DistanceLeft - MinDistanceLeft;
        if (ahead < 0.0f || ahead > length * 0.5f) {
            MinDistanceLeft = DistanceLeft;
        }
    }
    putAtPath(height, avoid);
}
#endif

INCLUDE_ASM("ai/boarder", putNearRider__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::putNearRider(float behind, float height, int index)
{
    float distanceLeft = cAppMan::TheAppMan->Game->getRider(index)->DistanceLeft + behind;
    if (distanceLeft < 0.0f) {
        distanceLeft = 0.0f;
    }
    putAtDistance(distanceLeft, height, 1);
}
#endif

INCLUDE_ASM("ai/boarder", putAtStart__8cBoarderRC8t4Matrix);
#ifdef SKIP_ASM
// Puts the rider in place by a start position: 300 units to the side of it, ahead of it or both.
void cBoarder::putAtStart(const t4Matrix& start)
{
    t4Vector position;
    position = t4Vector(start.Rows[3]);
    t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
    if (AIIndex == 0) {
        offset = t4Vector(-1.0f, 0.0f, 0.0f, 0.0f);
    } else if (AIIndex == 1) {
        offset = t4Vector(-1.0f, 1.0f, 0.0f, 0.0f);
    } else if (AIIndex == 2) {
        offset = t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    } else if (AIIndex == 3) {
        offset = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    } else if (AIIndex == 4) {
        offset = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
    }
    offset = start * offset * 300.0f;
    position += offset;
    t4Vector direction = start * t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    putAt(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (ViewIndex >= 0) {
        (cAppMan::TheAppMan->Game->Views + ViewIndex)->Camera->restartView();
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
    if (((EventMask & ~PrevEventMask) >> event->Type) & 1) {
        if (cAppMan::TheAppMan->Game->LessonMan) {
            // A lesson hears only of its own events and of the finish line.
            if (event->Type == PE_LessonEvent) {
                cAppMan::TheAppMan->Game->LessonMan->onEvent(event->Arg);
            }
            if (event->Type == PE_FinishLine) {
                cAppMan::TheAppMan->Game->LessonMan->onFinishLine();
            }
            return;
        }
        // What changes the race: the finish, a lap, a checkpoint.
        if (event->Type == PE_FinishLine && LapsLeft == 0) {
            doFinishEvent();
        }
        if (event->Type == PE_Lap && LapsLeft > 0) {
            RiderMetrix.showLapsLeft(LapsLeft);
            LapsLeft--;
        }
        if (event->Type == PE_Checkpoint && FinishTime < 0) {
            gpBXAudio->SayCheckpoint(this);
            flagEventPathCheckpoint(event->Arg);
        }
        if (isEventNew(PrevEventMask, EventMask, event->Type)) {
            if (event->Type == PE_Checkpoint) {
                gpBXAudio->SayCheckpoint(this);
                gpBXAudio->SayRankingChange(this, PrevRanking, RaceRanking);
                PrevRanking = RaceRanking;
            }
            // Music and the announcer only for the rider the view is on.
            if (cAppMan::TheAppMan->Game->isFocusRider(AIIndex)) {
                switch (event->Type) {
                case PE_MusicStart:
                    gpBXAudio->MUSIC_Event(RACE_MUSIC_START);
                    break;
                case 9: // not known, nor is the music's event 9
                    gpBXAudio->MUSIC_Event(9);
                    break;
                case PE_FinishCheer:
                    if (LapsLeft == 0) {
                        gpBXAudio->MUSIC_Event(RACE_MUSIC_FINISH);
                        gpBXAudio->CheerFinish(this);
                    }
                    break;
                case PE_ShortcutStart1:
                    gpBXAudio->SayShortcutStart(this, 0);
                    break;
                case PE_ShortcutStart2:
                    gpBXAudio->SayShortcutStart(this, 1);
                    break;
                case PE_ShortcutComplete:
                    gpBXAudio->SayShortcutComplete(this, 0);
                    break;
                case PE_BigJump:
                    gpBXAudio->SayPathBigJump(this);
                    break;
                case PE_FinishLine:
                    if (LapsLeft == 0) {
                        gpBXAudio->MUSIC_Event(RACE_MUSIC_FINISH);
                    }
                    break;
                }
            }
            if (isEventNew(PrevEventMask, EventMask, event->Type)) {
                gpBXAudio->RiderMusicEvent(this, reinterpret_cast<int*>(&event->Type), 1);
            }
        }
    }
    if (isEventOver(PrevEventMask, EventMask, event->Type)) {
        gpBXAudio->RiderMusicEvent(this, reinterpret_cast<int*>(&event->Type), 0);
    }
    // Sounds that last as long as the rider is in the event.
    if (event->Type == PE_Tunnel) {
        if (isEventNew(PrevEventMask, EventMask, event->Type)) {
            gpBXAudio->RequestTunnelAmbience(kTunnelSound_Tunnel);
        } else if (isEventOver(PrevEventMask, EventMask, event->Type)) {
            gpBXAudio->StopTunnelAmbience();
        }
    }
    if (event->Type == PE_SmallRiver) {
        if (isEventNew(PrevEventMask, EventMask, event->Type)) {
            gpBXAudio->RequestTunnelAmbience(kTunnelSound_SmallRiver);
        } else if (isEventOver(PrevEventMask, EventMask, event->Type)) {
            gpBXAudio->StopTunnelAmbience();
        }
    }
    if (event->Type == PE_TrackAmbience) {
        if (isEventNew(PrevEventMask, EventMask, event->Type)) {
            gpBXAudio->RequestTunnelAmbience(kTunnelSound_Track);
        } else if (isEventOver(PrevEventMask, EventMask, event->Type)) {
            gpBXAudio->StopTunnelAmbience();
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", rumbleOnHit__8cBoarderRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarder::rumbleOnHit(const t4Vector& position, const t4Vector& velocity, const t4Vector& normal)
{
    Handler->addTrail(position, velocity, normal);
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
    resetHandlerEffects(Handler);
}
#endif

INCLUDE_ASM("ai/boarder", launchFromGate__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::launchFromGate()
{
    if (ControlState == CS_GateAnticipate) {
        setControlState(CS_GateLaunch);
    }
}
#endif

INCLUDE_ASM("ai/boarder", waitAtGate__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::waitAtGate(int countdown)
{
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayHUD, -1);
    if (countdown) {
        setControlState(CS_GateAnticipate);
    } else {
        setControlState(CS_SitAndWait);
    }
}
#endif

INCLUDE_ASM("ai/boarder", putAtGate__8cBoarderi);
#ifdef SKIP_ASM
// Descriptive name: turns the rider's sequences to an angle.
static inline void setDirection(cBoarderAnim* sequences, bool fakie, float angle)
{
    sequences->HeadingOffset = minradian(angle);
    sequences->IsFlipped = fakie;
}

// Descriptive name.
static inline t4Matrix* getMatrices(cBoarderModelPart* bones)
{
    return bones ? bones->Matrices : 0;
}

void cBoarder::putAtGate(int countdown)
{
    initAlways();
    RiderAnim.play(kAID_RL_BASECYCLEFAST, 0, PLAY_FROM_START);
    RiderAnim.updateAnimation(1.0f);
    t4Matrix matrix = t4Matrix::Identity;
    Model.poseBoard(&matrix);
    Model.poseBody(&matrix);
    t4Matrix* bones = getMatrices(Model.Parts[kModelPart_Body]);
    t4Matrix* base = getMatrices(Model.Parts[kModelPart_Board]);
    t3Matrix rotation = as3Matrix(base[0]);
    rotation.transpose();
    FootRotation0 = rotation * as3Matrix(bones[kRiderJoint_Foot0]);
    FootRotation1 = rotation * as3Matrix(bones[kRiderJoint_Foot1]);
    RiderAnim.reset();
    IsRidingFakie = Entry->IsGoofy;
    setDirection(&RiderAnim, IsRidingFakie, IsRidingFakie ? EA::Math::kPi : 0.0f);
    if (countdown) {
        RiderAnim.play(kAID_G_GATESTART, 0, PLAY_FROM_START);
        GateRock.clear();
        KneeOffset = getStartGateKneeOffset();
    } else {
        RiderAnim.play(kAID_SG_FREERIDEAMBIENT, 0, PLAY_FROM_START);
        KneeOffset = 0.0f;
    }
    if (Entry->AnimRider == RIDER_LUTHER || Entry->AnimRider == RIDER_MARISOL) {
        RiderAnim.play(kAID_CYCLEFWD, 0, PLAY_FROM_START);
    } else {
        RiderAnim.play(kAID_CYCLESTILL, 0, PLAY_FROM_START);
    }
}
#endif

INCLUDE_ASM("ai/boarder", stopRider__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::stopRider()
{
    RiderAnim.reset();
    setControlState(CS_Void);
    setMotionState(MS_Static);
}
#endif

INCLUDE_ASM("ai/boarder", putAtLessonGate__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::putAtLessonGate()
{
    setControlState(CS_LessonWait);
    putAtGate(0);
}
#endif

INCLUDE_ASM("ai/boarder", flagEventBoostPowerUp__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventBoostPowerUp(float power)
{
    float amount = power * scaleAbility(Entry->Stats[kAbility_Trick], 0.35966223f, 0.9787758f);
    setTrickScore(amount);
    if (BoostPowerBar < 0.85f && BoostPowerBar + amount >= 1.0f) {
        gpBXAudio->StartTurboUseCheck(this);
    }
    BoostPowerBar += amount;
    BoostPowerBar = bracket(0.0f, BoostPowerBar, 1.0f);
    if (BoostPowerBar == 1.0f && 0.0f < power) {
        float previous = UberStateSec;
        UberStateSec = 20.0f;
        if (previous <= 0.0f) {
            NextUberTrick = (NextUberTrick + 1) % 4;
        }
        gpBXAudio->MaxPowerEvent(this);
        if (previous <= 0.0f) {
            gpBXAudio->StartUberBeat(this);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateBoost__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateBoost()
{
    if (MotionState == MS_Air && UberStateSec > 0.0f && UberStateSec <= 1.0f / 60.0f) {
        UberStateSec = 1.0f / 60.0f;
    } else {
        UberStateSec -= 1.0f / 60.0f;
        if (UberStateSec < 0.0f) {
            UberStateSec = 0.0f;
        }
    }
    if (hasAllUberTricks()) {
        BoostPowerBar = 1.0f;
        UberStateSec = 1.0f;
    } else if (FinishTime < 0 && BoostPowerBar != 0.0f) {
        BoostPowerBar -= scaleAbility(Entry->Stats[kAbility_BoostKeep], -15.210359f, 15.483508f) * 9.166667e-06f;
        if (BoostPowerBar < 0.0f) {
            BoostPowerBar = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", __15cBoarderHandleris);
#ifdef SKIP_ASM
cBoarderHandler::cBoarderHandler(short bucket) : cBxSortObjNode(bucket, ATYPE_BOARDER)
{
    Handler = this;
    BroadPhaseBox.setOwner(this);
    BroadPhaseBox.setBox(BoxCorners);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&BroadPhaseBox);
}
#endif

INCLUDE_ASM("ai/boarder", _setMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::_setMotionState(int state)
{
    if (state != MotionState) {
        loseMotionState(state);
        int previous = MotionState;
        MotionState = static_cast<eMotionState>(state);
        gainMotionState(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", loseMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::loseMotionState(int next)
{
    switch (MotionState) {
    case MS_None:
        break;
    case MS_Air:
        cAirMotion::loseFocus(next);
        break;
    case MS_Ground:
        cGroundMotion::loseFocus(next);
        break;
    case MS_Railslide:
        cRailSlideMotion::loseFocus(next);
        break;
    case MS_Static:
        break;
    case MS_Wipeout:
        cWipeOutMotion::loseFocus(next);
        break;
    case MS_WipeoutRecover:
        cWipeOutRecoverMotion::loseFocus(next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", gainMotionState__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::gainMotionState(int previous)
{
    switch (MotionState) {
    case MS_None:
        break;
    case MS_Air:
        cAirMotion::gainFocus(previous);
        break;
    case MS_Ground:
        cGroundMotion::gainFocus(previous);
        break;
    case MS_Railslide:
        cRailSlideMotion::gainFocus(previous);
        break;
    case MS_Static:
        break;
    case MS_Wipeout:
        cWipeOutMotion::gainFocus(previous);
        break;
    case MS_WipeoutRecover:
        cWipeOutRecoverMotion::gainFocus(previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", resolveMotion__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::resolveMotion()
{
    switch (MotionState) {
    case MS_None:
        break;
    case MS_Air:
        cAirMotion::resolve();
        break;
    case MS_Ground:
        cGroundMotion::resolve();
        break;
    case MS_Railslide:
        cRailSlideMotion::resolve();
        break;
    case MS_Static:
        cStaticMotion::resolve();
        break;
    case MS_Wipeout:
        cWipeOutMotion::resolve();
        break;
    case MS_WipeoutRecover:
        cWipeOutRecoverMotion::resolve();
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", _setControlState__15cBoarderHandler13eControlState);
#ifdef SKIP_ASM
void cBoarderHandler::_setControlState(eControlState state)
{
    if (state != ControlState) {
        loseControlState(state);
        eControlState previous = ControlState;
        ControlState = state;
        gainControlState(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", loseControlState__15cBoarderHandler13eControlState);
#ifdef SKIP_ASM
void cBoarderHandler::loseControlState(eControlState next)
{
    switch (ControlState) {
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
    switch (ControlState) {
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
    switch (ControlState) {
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
    if (ViewIndex != -1) {
        return getCamera(ViewIndex);
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011CAC0__8cBoarder);
#ifdef SKIP_ASM
// Nothing calls it.
bool cBoarder::func_0011CAC0()
{
    if (Entry != 0) {
        return Entry->Unknown66 == -1;
    }
    return true;
}
#endif

INCLUDE_ASM("ai/boarder", putAt__8cBoarderRC8t4VectorT1iff);
#ifdef SKIP_ASM
// Puts the rider at a place, with a velocity, a heading and a height above the ground. With isStill set they only stand there,
// as the cameras' scenes need it: off the path, without control and with their animation going on.
void cBoarder::putAt(const t4Vector& position, const t4Vector& velocity, int isStill, float heading, float height)
{
    Position = position;
    Velocity = velocity;
    TerminalVelocity = 0.0f;
    scheduleGoodReaction(0, 0.0f);
    scheduleBadReaction(0);
    resetOrientation();
    rotateOrientation(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), heading);
    SpinAngle = 0.0f;
    FlipAngle = 0.0f;
    Brake.clear();
    Crouch.clear();
    Lean.clear();
    PrewindSpin.clear();
    PrewindFlip.clear();
    LeanOffset.clear();
    AirCycle.clear();
    GateRock.clear();
    BoostPulse.clear();
    BoostPulseHold.clear();
    RailslideMode = kRSM_None;
    AnimLean.clear();
    GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    AirAdjTargetLR = 0.0f;
    AirAdjTargetFB = 0.0f;
    AirAdjRotLR = 0.0f;
    AirAdjRotFB = 0.0f;
    if (isStill) {
        DistanceLeft = MinDistanceLeft = -1.0f;
        TrackPathIntersect.NodeID = -1;
        LapsLeft = 0;
    } else {
        t4Vector below = position;
        t4Vector above = position;
        above.Vector.Z += 200.0f;
        below.Vector.Z -= height + 200.0f;
        tIntersectInfo info;
        cWorldLine line(below, above, 0.0f, kIntPrecision_High);
        if (terrainIntersect(&gCourseData, &line, &info, &GroundHint) > 0.0f) {
            Position = info.Ipos;
            GroundNormal = info.Inorm;
            t4Vector axis = GroundNormal % Up;
            float sine = ~axis;
            if (sine > 0.00001f) {
                axis /= sine;
                if (sine > 0.99999f) {
                    sine = 0.99999f;
                }
                // How far the ground leans.
                float angle = -EA::Math::fASin(sine);
                rotateOrientation(axis, angle);
            }
        }
    }
    DigDir = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    DampGroundNormal = GroundNormal;
    Position.Vector.Z += height;
    AirPredictor.reset();
    if (!isStill) {
        RiderAnim.reset();
    }
    IsRidingFakie = Entry->IsGoofy;
    RiderAnim.setHeadingOffset(IsRidingFakie ? EA::Math::kPi : 0.0f);
    RiderAnim.setIsFlipped(IsRidingFakie);
    if (isStill) {
        setMotionState(MS_Static);
        setControlState(CS_Void);
    } else if (height > 0.0f) {
        setMotionState(MS_Air);
        setControlState(CS_NaturalAir);
        RiderAnim.play(kAID_J_AIRT2S, 0, PLAY_FROM_START);
        AirPredictor.startLaunchIntoAir();
        TweakState = kTweak_Dropped;
    } else {
        updateGround();
        setMotionState(MS_Ground);
        setControlState(CS_Cruise);
    }
    updateCollideInfo();
    if (IsResetFree) {
        RiderMetrix.evReset();
        IsResetFree = 0;
    } else {
        flagEventBoostPowerUp(RiderMetrix.evReset());
    }
    Handler->cBoarderRender::HandStreamer.clear();
    Handler->setAborted(false);
    Handler->cBoarderRender::BoardStreamer.clear();
    endHighlight();
    if (isStill && Model.Loaded) {
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateTimeWarp__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::updateTimeWarp(float warp)
{
    const float kStep = 0.008446341f;
    if (warp + kStep < TimeWarp) {
        warp = TimeWarp - kStep;
    } else if (TimeWarp < warp - kStep) {
        warp = TimeWarp + kStep;
    }
    TimeWarp = warp;
}
#endif

INCLUDE_ASM("ai/boarder", setupBoostWarp__8cBoarderbb);
#ifdef SKIP_ASM
void cBoarder::setupBoostWarp(bool isHeld, bool isPressed)
{
    float strength;
    if (isHeld && BoostPowerBar > 0.0f) {
        if (BoostWarp == 0.0f) {
            cReplay* replay = cAppMan::TheAppMan->Game->Replay;
            if (!replay || !replay->isPlayback()) {
                gpBXAudio->TurboOn(this, isPressed);
            }
            if (isPressed) {
                strength = BoostPowerBar > kBoostLevelHigh ? 0.7499248f
                    : (BoostPowerBar > kBoostLevelMedium ? 0.55031186f : 0.6500709f);
                BoostPulse.RateSlide(strength, 2.1442268f);
                BoostPulseHold.set(1.0f);
            }
        }
        if (BoostPowerBar > kBoostLevelHigh) {
            BoostWarp = 1.0f;
            strength = 0.7499248f;
        } else if (BoostPowerBar > kBoostLevelMedium) {
            BoostWarp = 0.6013535f;
            strength = 0.55031186f;
        } else {
            BoostWarp = 0.2500284f;
            strength = 0.6500709f;
        }
        if (!hasAllUberTricks()) {
            BoostPowerBar -= 0.0007501507f;
        }
        // The pulse holds its full strength for a moment, then it dies away.
        if (strength <= BoostPulse.X) {
            if (BoostPulseHold.X == 1.0f) {
                BoostPulseHold.TimeSlide(0.0f, 0.06430332f);
            } else if (BoostPulseHold.X <= 0.0f) {
                BoostPulse.RateSlide(0.0f, 1.5258708f);
            }
        }
    } else {
        cReplay* replay = cAppMan::TheAppMan->Game->Replay;
        if (!replay || !replay->isPlayback()) {
            if (isHeld && isPressed) {
                gpBXAudio->TurboDeny(this);
            }
            if (BoostWarp > 0.0f) {
                gpBXAudio->TurboOff(this);
            }
        }
        BoostWarp = 0.0f;
        BoostPulse.RateSlide(0.0f, 1.5258708f);
    }
}
#endif

INCLUDE_ASM("ai/boarder", chooseRandomGrab__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::chooseRandomGrab()
{
    int (*row)[kNumTrickCols] = kTrickInputs[Entry->TrickSet][Entry->BoardKind];
    return row[_AIrand() % kNumTrickRows][kTrickCol_Input];
}
#endif

INCLUDE_ASM("ai/boarder", chooseBasicGrab__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::chooseBasicGrab()
{
    int (*row)[kNumTrickCols] = kTrickInputs[Entry->TrickSet][Entry->BoardKind];
    return row[_AIrand() & 3][kTrickCol_Input];
}
#endif

// Descriptive name.
static inline int clamp(int x, int low, int high)
{
    return x < low ? low : (high < x ? high : x);
}

// Descriptive names: the number of the grid cell at a column and row, both kept inside the grid, and the cell at a place.
// cAIWorld::requestGroupsAround has the first in line too.
static inline int getCell(const cCourseRefMan& man, int x, int y)
{
    x = clamp(x, 0, man.Table->TGroupWidth - 1);
    y = clamp(y, 0, man.Table->TGroupHeigth - 1);
    return y * man.Table->TGroupWidth + x;
}

static inline int getCellAt(const cCourseRefMan& man, float x, float y)
{
    tPS2TGroupData* table = man.Table;
    return getCell(man, EA::Math::floatToInt((x - table->BBoxMin[0] + table->TGroupSize) / table->TGroupSize) - 1,
        EA::Math::floatToInt((y - table->BBoxMin[1] + table->TGroupSize) / table->TGroupSize) - 1);
}

INCLUDE_ASM("ai/boarder", updateGridCell__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateGridCell()
{
    GridCell = getCellAt(gCourseData.Resolver.RefMan, Position.Vector.X, Position.Vector.Y);
}
#endif

INCLUDE_ASM("ai/boarder", updateHairAnim__8cBoarder);
#ifdef SKIP_ASM
// Every 18 ticks, picks how the rider's hair moves from their speed and the direction they move in.
void cBoarder::updateHairAnim()
{
    if (ControlState == CS_Void) {
        return;
    }
    int phase = cAppMan::TheAppMan->Game->AI->Tick % 18;
    float speed = ~Velocity;
    if (phase != 0) {
        return;
    }
    int id;
    if (speed < kph2cps(5)) {
        id = kAID_CYCLESTILL;
        if (Entry->AnimRider == RIDER_LUTHER || Entry->AnimRider == RIDER_MARISOL) {
            int current = RiderAnim.getCurrentAnimID(kSEQR_Body);
            if (current == kAID_SG_FREERIDEAMBIENT || current == kAID_SG_FREERIDEGU || current == kAID_G_GATE2BASE ||
                current == kAID_G_GATESTART) {
                id = kAID_CYCLEFWD;
            }
        }
    } else {
        float forward = Velocity * RiderMatrix.getYAxis();
        if (speed < kph2cps(30)) {
            id = forward < 0.0f ? kAID_CYCLEBWD : kAID_CYCLEFWD;
        } else {
            float side = Velocity * RiderMatrix.getXAxis();
            float up = Velocity * RiderMatrix.getZAxis();
            float sideSize = EA::Math::fAbs(side);
            float upSize = EA::Math::fAbs(up);
            if (sideSize < upSize && upSize > kph2cps(22)) {
                id = up < 0.0f ? kAID_CYCLEUP : kAID_CYCLEDOWN;
            } else if (sideSize > kph2cps(15)) {
                id = side < 0.0f ? kAID_CYCLELEFT : kAID_CYCLERIGHT;
            } else {
                id = forward < 0.0f ? kAID_CYCLEBWDFAST : kAID_CYCLEFWDFAST;
            }
        }
    }
    if (id != RiderAnim.getCurrentAnimID(kSEQR_Hair)) {
        RiderAnim.play(id, 0, PLAY_FROM_START);
    }
}
#endif

INCLUDE_ASM("ai/boarder", getMass__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getMass()
{
    float scale = Entry->Weight * scaleAbility(Entry->Stats[kAbility_Collision], 2.1457789f, 0.79599f);
    return BoostWarp * 7.999995f * scale + scale;
}
#endif

INCLUDE_ASM("ai/boarder", flagEventWipeout__8cBoarderRC12tCollideInfo);
#ifdef SKIP_ASM
// Starts a wipe-out: the unbanked trick points are lost.
void cBoarder::flagEventWipeout(const tCollideInfo& wipeOut)
{
    cRiderMetrix* tricks = &RiderMetrix;
    float trickPower = tricks->getCurTrickPower();
    if (trickPower > 0.0f && UberStateSec > 0.0f && !hasAllUberTricks()) {
        BoostPowerBar = BoostPowerBar < kBoostLevelHigh ? BoostPowerBar : kBoostLevelHigh;
        UberStateSec = 0.0f;
    }
    gpBXAudio->Wipeout(this, trickPower);
    Handler->Hit = wipeOut;
    setControlState(CS_Wipeout);
    setMotionState(MS_Wipeout);
    beginHighlight(kHighlight_Wipeout);
    setWipeoutScore(~wipeOut.Reflect);
    tricks->CurTrickAirTicks = -1;
}
#endif

INCLUDE_ASM("ai/boarder", hasFinishedWaiting__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::hasFinishedWaiting()
{
    int result = 0;
    if (FinishTime >= 0 && ControlState == CS_FinishLine) {
        result = Handler->isFinishWaitOver() != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", hasReacted__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::hasReacted()
{
    int result = 0;
    if (FinishTime >= 0) {
        if (ControlState == CS_Void || (ControlState == CS_FinishLine && Handler->isReactionDone())) {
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
    if (FinishTime < 0) {
        FinishTime = cAppMan::TheAppMan->Game->AI->EventTimer * 100.0f;
        if ((gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) &&
            FinishTime == 0) {
            RiderMetrix.ScoreIsZero = 1;
        }
        if (ViewIndex >= 0) {
            cGame* game = cAppMan::TheAppMan->Game;
            if (game->LessonMan == 0) {
                cReplay* replay = game->Replay;
                if (!replay || !replay->isPlayback()) {
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayPopFinish, ViewIndex);
                }
            }
        }
    }
}
#endif

// Descriptive name: the part of v along n.
static inline t4Vector along(const t4Vector& v, const t4Vector& n) { return v * n * n; }

INCLUDE_ASM("ai/boarder", getAirTurn__8cBoarderR8t4VectorRf);
#ifdef SKIP_ASM
// The turn that takes the rider's rotation to the one that stands on the landing AirPredictor expects and looks along the
// velocity, forwards or backwards, whichever is the smaller turn.
void cBoarder::getAirTurn(t4Vector& axis, float& angle)
{
    bool isTurning = AirPredictor.GuessLandSurface != 6 && AirPredictor.GuessLandSurface != eST_Rock_WipeOut;
    if (!isTurning) {
        angle = 0.0f;
        return;
    }
    t4Vector up =
        !(AirPredictor.GuessLandNormal + t4Vector(0.0f, 0.0f, AirPredictor.GuessLandNormal.Vector.Z * 0.5f, 0.0f));
    tquat rotation;
    tquat other;
    identity(rotation);
    rotation.prerotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), up);
    t4Vector forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    other = rotation;
    t4Vector direction = !(Forward - along(Forward, up));
    t4Vector turn = forward % direction;
    // First upright on the landing, then turned about its normal until the rider looks where they do now.
    float sine = ~turn;
    float between;
    if (sine > 0.0001f) {
        turn /= sine;
        if (sine > 0.99999f) {
            sine = 0.99999f;
        }
        if (forward * direction < 0.0f) {
            between = EA::Math::kPi - EA::Math::fASin(sine);
        } else {
            between = EA::Math::fASin(sine);
        }
        rotation.prerotate(turn, between);
    } else if (forward * direction < 0.0f) {
        rotation.prerotate(up, EA::Math::kPi);
    }
    rotation = multiply(Rotation.invert(), rotation);
    rotation.getAngleAxis(angle, axis);
    // The same, but landing with the other end of the board in front. An alpine board can't ride backwards.
    if (BoardKind != kBoard_Alpine) {
        float otherAngle;
        t4Vector otherAxis;
        if (sine > 0.0001f) {
            between -= EA::Math::kPi;
            other.prerotate(turn, between);
        } else if (forward * direction > 0.0f) {
            other.prerotate(up, EA::Math::kPi);
        }
        other = multiply(Rotation.invert(), other);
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
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        flagEventBoostPowerUp(RiderMetrix.evAddPoints(points));
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventTrickMultiplier__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventTrickMultiplier(float multiplier)
{
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        if (MotionState == MS_Air || MotionState == MS_Railslide) {
            RiderMetrix.evCollectMultiplier(multiplier);
        }
    }
    if (Driver == kDriver_Player) {
        gpBXAudio->PlayMultiplierSound(multiplier);
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventPathCheckpoint__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::flagEventPathCheckpoint(int bonusSeconds)
{
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        if (FinishTime >= 0) {
            debug_printf("Check Point past finish\n");
            return;
        }
        NumCheckpoints++;
        for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
            cBoarder* other = cAppMan::TheAppMan->Game->getRider(i);
            if (other != this && other->NumCheckpoints >= NumCheckpoints) {
                return;
            }
        }
        float seconds = bonusSeconds;
        RiderMetrix.evCheckpoint(1, seconds);
        cAppMan::TheAppMan->Game->AI->EventTimer += seconds;
    } else if (gGameData.Roster.Mode == kGameModePracticeRace || gGameData.Roster.Mode == kGameModeCircuitRace) {
        int lead = getLead();
        RiderMetrix.evCheckpoint(0, lead);
    }
    gpBXAudio->SayCheckpoint(this);
}
#endif

INCLUDE_ASM("ai/boarder", flagEventTimeBonus__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::flagEventTimeBonus(float seconds)
{
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        RiderMetrix.addTimeBonus(seconds);
        cAppMan::TheAppMan->Game->AI->EventTimer += seconds;
    }
    gpBXAudio->PlayTimeBonusSound(seconds);
}
#endif

INCLUDE_ASM("ai/boarder", extendSpeedBoost__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::extendSpeedBoost(float seconds)
{
    SpeedBoostSec = seconds < SpeedBoostSec ? SpeedBoostSec : seconds;
}
#endif

INCLUDE_ASM("ai/boarder", extendTrickBoost__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::extendTrickBoost(float seconds)
{
    TrickBoostSec = seconds < TrickBoostSec ? TrickBoostSec : seconds;
    HasTrickBoost = 1;
}
#endif

INCLUDE_ASM("ai/boarder", addShowoffBoost__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::addShowoffBoost(float power)
{
    if (gGameData.Roster.Mode == kGameModePracticeShowoff || gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        flagEventBoostPowerUp(power);
    }
}
#endif

INCLUDE_ASM("ai/boarder", recordWipeout__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::recordWipeout()
{
    RiderMetrix.evWipeout(gGameData.Roster.Mode == kGameModePracticeKnockdown);
}
#endif

INCLUDE_ASM("ai/boarder", awardKnockdown__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::awardKnockdown()
{
    RiderMetrix.evFrag();
    flagEventBoostPowerUp(1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", getStartGateKneeOffset__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getStartGateKneeOffset()
{
    return Entry->Scale * -100.0f + 75.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getStartGateHorizOffset__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getStartGateHorizOffset()
{
    return Entry->Scale * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/boarder", getTotalPathDistance__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::getTotalPathDistance()
{
    return TotalPathDistance;
}
#endif

INCLUDE_ASM("ai/boarder", getRaceTime__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getRaceTime()
{
    int time = FinishTime;
    if (time < 0) {
        time = cAppMan::TheAppMan->Game->AI->EventTimer * 100.0f;
    }
    if (time < 0) {
        return 0;
    }
    return time;
}
#endif

INCLUDE_ASM("ai/boarder", flagEventBump__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::flagEventBump(cBoarder* other)
{
    int index = other->AIIndex;
    tRosterEntry* entry = other->Entry;
    Slots[index].NumBumps++;
    if (entry->SlotId >= 0 && Entry->SlotId < 0) {
        Slots[index].Annoyance += 9;
        if (Slots[index].Annoyance >= Slots[index].AngerLimit) {
            Slots[index].Annoyance = Slots[index].AngerLimit;
        }
        if (Slots[index].Annoyance == Slots[index].AngerLimit) {
            startAnger(other);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventHardBump__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::flagEventHardBump(cBoarder* other)
{
    int index = other->AIIndex;
    tRosterEntry* entry = other->Entry;
    Slots[index].NumHardBumps++;
    if (entry->SlotId >= 0) {
        if (Entry->SlotId < 0) {
            Slots[index].Annoyance += 15;
            if (Slots[index].Annoyance >= Slots[index].AngerLimit) {
                Slots[index].Annoyance = Slots[index].AngerLimit;
            }
            if (Slots[index].Annoyance == Slots[index].AngerLimit) {
                startAnger(other);
            }
        }
    } else if (Entry->SlotId >= 0) {
        if (other->PissedOff && other->PissedAIIndex == AIIndex) {
            other->coolAnger(kAngerCooling_HardBump);
        }
        other->Slots[AIIndex].AttackPoints += 1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", flagEventKnockdown__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::flagEventKnockdown(cBoarder* other)
{
    int index = other->AIIndex;
    tRosterEntry* entry = other->Entry;
    Slots[index].NumKnockdowns++;
    if (entry->SlotId >= 0) {
        if (Entry->SlotId < 0) {
            Slots[index].Annoyance += 30;
            if (Slots[index].Annoyance >= Slots[index].AngerLimit) {
                Slots[index].Annoyance = Slots[index].AngerLimit;
            }
            if (Slots[index].Annoyance == Slots[index].AngerLimit) {
                startAnger(other);
            }
        }
    } else if (Entry->SlotId >= 0) {
        if (other->PissedOff && other->PissedAIIndex == AIIndex) {
            other->coolAnger(kAngerCooling_Knockdown);
        }
        other->Slots[AIIndex].AttackPoints += 2;
    }
}
#endif

INCLUDE_ASM("ai/boarder", startAnger__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::startAnger(cBoarder* other)
{
    if (!PissedOff) {
        PissedOff = true;
        HasGivenUpAnger = false;
        AngerStartTick = cAppMan::TheAppMan->Game->AI->Tick;
        PissedAIIndex = other->AIIndex;
    } else if (PissedAIIndex == other->AIIndex) {
        AngerStartTick = cAppMan::TheAppMan->Game->AI->Tick;
        HasGivenUpAnger = false;
    } else {
        coolAnger(kAngerCooling_GaveUp);
        PissedOff = true;
        HasGivenUpAnger = false;
        AngerStartTick = cAppMan::TheAppMan->Game->AI->Tick;
        PissedAIIndex = other->AIIndex;
    }
    if (Slots[PissedAIIndex].Anger >= 80.98926f) {
        PissedOffType = kAnger_High;
        gpBXAudio->SayRiderAngry(this, other);
        Slots[PissedAIIndex].AttackPoints += 3;
    } else if (Slots[PissedAIIndex].Anger >= 60.0f) {
        PissedOffType = kAnger_Medium;
        Slots[PissedAIIndex].AttackPoints += 2;
    } else {
        PissedOffType = kAnger_Low;
        Slots[PissedAIIndex].AttackPoints += 1;
    }
    if (Slots[PissedAIIndex].Relation == RELATION_FRIEND) {
        PissedOffType = kAnger_Low;
    }
    Slots[PissedAIIndex].Anger += 15;
    if (Slots[PissedAIIndex].Anger > Slots[PissedAIIndex].MaxAnger) {
        Slots[PissedAIIndex].Anger = Slots[PissedAIIndex].MaxAnger;
    }
    Slots[PissedAIIndex].Annoyance = 0;
}
#endif

INCLUDE_ASM("ai/boarder", coolAnger__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::coolAnger(int reason)
{
    if (PissedOff) {
        switch (reason) {
        case kAngerCooling_GaveUp:
            HasGivenUpAnger = true;
            Slots[PissedAIIndex].Annoyance -= 15;
            break;
        case kAngerCooling_HardBump:
            Slots[PissedAIIndex].Annoyance -= 45;
            break;
        case kAngerCooling_Knockdown: {
            int annoyance = Slots[PissedAIIndex].Annoyance;
            int half = annoyance / 2;
            int lower = annoyance - 45;
            if (half > 45) {
                lower = annoyance - half;
            }
            Slots[PissedAIIndex].Annoyance = lower;
            break;
        }
        }
        if (Slots[PissedAIIndex].Annoyance < 0) {
            Slots[PissedAIIndex].Annoyance = 0;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateAnger__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateAnger()
{
    if (PissedOff && PissedOffType == kAnger_Medium && !HasGivenUpAnger
        && AngerStartTick + 360.44952f < cAppMan::TheAppMan->Game->AI->Tick) {
        coolAnger(kAngerCooling_GaveUp);
    }
}
#endif

INCLUDE_ASM("ai/boarder", updateRelation__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateRelation(cBoarder* other)
{
    int index = other->AIIndex;
    float bumps = Slots[index].NumBumps;
    float hardBumps = Slots[index].NumHardBumps;
    float knockdowns = Slots[index].NumKnockdowns;
    float startAnger = Slots[index].StartAnger;
    float anger = Slots[index].Anger;
    float total = bumps + hardBumps + knockdowns;
    // The harder the contacts were on average, the more of the change in the race is kept; without any, none.
    if (total != 0.0f) {
        Slots[index].Anger = startAnger + (bumps + hardBumps * 2.0f + knockdowns * 3.0f) / (total * 3.0f) * (anger - startAnger);
    } else {
        Slots[index].Anger = startAnger;
    }
}
#endif

INCLUDE_ASM("ai/boarder", getLead__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::getLead()
{
    int count = cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated;
    for (int i = 0; i < count; i++) {
        cBoarder* other = cAppMan::TheAppMan->Game->getRider(i);
        if ((RaceRanking == 0 && other->RaceRanking == 1) || (RaceRanking > 0 && other->RaceRanking == 0)) {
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
            int ownTime = getRaceTime();
            return static_cast<int>(rate * (otherRemaining - remaining)) + ownTime - other->getRaceTime();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", estimateFinishTime__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::estimateFinishTime()
{
    if (FinishTime >= 0) {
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
    tRecordTable* records = gGameData.getRecords(kRecordList_Race, gGameData.Roster.Course);
    return estimateFinishTime() < records->Entries[records->Count - 1].Value;
}
#endif

INCLUDE_ASM("ai/boarder", scheduleGoodReaction__8cBoarderif);
#ifdef SKIP_ASM
void cBoarder::scheduleGoodReaction(int isWanted, float amount)
{
    if (isWanted) {
        GoodReactionTick = cAppMan::TheAppMan->Game->AI->Tick;
        GoodReactionAmount = amount;
        BadReactionTick = -1;
    } else {
        GoodReactionTick = -1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", scheduleBadReaction__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::scheduleBadReaction(int isWanted)
{
    if (isWanted) {
        GoodReactionTick = -1;
        BadReactionTick = cAppMan::TheAppMan->Game->AI->Tick;
    } else {
        BadReactionTick = -1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", hasAllUberTricks__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::hasAllUberTricks()
{
    return RiderMetrix.Totals.NumUberTricks >= 6;
}
#endif

INCLUDE_ASM("ai/boarder", setBoardSoundsMuted__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::setBoardSoundsMuted(int isMuted)
{
    if (BoardSoundsMuted != isMuted) {
        BoardSoundsMuted = isMuted;
        if (!isMuted) {
            BoardSoundSteps = 5;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", takeBoardSoundStep__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::takeBoardSoundStep()
{
    if (BoardSoundSteps > 0) {
        return BoardSoundSteps--;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", isHoldingTrick__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::isHoldingTrick()
{
    if (GrabHoldTicks > 0) {
        return true;
    }
    if (TweakState != kTweak_Uber) {
        return false;
    }
    return RiderAnim.getCurrentAnimFramePercent(kSEQR_Body) >= 0.5f;
}
#endif

INCLUDE_ASM("ai/boarder", _GLOBAL_$I$__8cBoarder);

INCLUDE_ASM("ai/boarder", setControlState__8cBoarder13eControlState);

INCLUDE_ASM("ai/boarder", setMotionState__8cBoarderi);

INCLUDE_ASM("ai/boarder", update__15cBoarderHandler);

INCLUDE_ASM("ai/boarder", render__15cBoarderHandler);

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

INCLUDE_ASM("ai/boarder", getFlightChange__8cBoarderRC7tFlightR7tFlight);

INCLUDE_ASM("ai/boarder", isLandableSurface__8cBoarderi);

INCLUDE_ASM("ai/boarder", mixByte__8cBoarderffUc);

INCLUDE_ASM("ai/boarder", getWipeoutSlideVol__8cBoarder);

INCLUDE_ASM("ai/boarder", setWipeoutSlideVol__8cBoarderi);

INCLUDE_ASM("ai/boarder", getWipeoutSlideHandle__8cBoarder);

INCLUDE_ASM("ai/boarder", setWipeoutSlideHandle__8cBoarderi);

INCLUDE_ASM("ai/boarder", getBoardSoundsMuted__8cBoarder);

INCLUDE_ASM("ai/boarder", func_00122D60__8cBoarder);

INCLUDE_ASM("ai/boarder", clearHighlights__8cBoarder);

INCLUDE_ASM("ai/boarder", endHighlight__8cBoarder);

INCLUDE_ASM("ai/boarder", func_00122D78__8cBoarder);

INCLUDE_ASM("ai/boarder", setWipeoutScore__8cBoarderf);

INCLUDE_ASM("ai/boarder", setTrickScore__8cBoarderf);

INCLUDE_ASM("ai/boarder", beginHighlight__8cBoarderi);

INCLUDE_ASM("ai/boarder", getRaisedDirection__8cBoarderRC8t4Vector);

INCLUDE_ASM("ai/boarder", getViewIndex__8cBoarder);

INCLUDE_ASM("ai/boarder", setViewIndex__8cBoarderi);

INCLUDE_ASM("ai/boarder", getSkill__8cBoarder);

INCLUDE_ASM("ai/boarder", getControlState__8cBoarder);

INCLUDE_ASM("ai/boarder", getMotionState__8cBoarder);

INCLUDE_ASM("ai/boarder", getBoardNumber__8cBoarder);

INCLUDE_ASM("ai/boarder", getDriver__8cBoarder);

INCLUDE_ASM("ai/boarder", getControlCmd__8cBoarderP11tControlCmd);

INCLUDE_ASM("ai/boarder", clearPrevGridCell__8cBoarder);

INCLUDE_ASM("ai/boarder", savePrevGridCell__8cBoarder);

INCLUDE_ASM("ai/boarder", hasChangedGridCell__8cBoarder);

INCLUDE_ASM("ai/boarder", getFinishTime__8cBoarder);

INCLUDE_ASM("ai/boarder", isPastFinishLine__8cBoarder);

INCLUDE_ASM("ai/boarder", clearFinishTime__8cBoarder);

INCLUDE_RODATA("ai/boarder", D_00367C40);

INCLUDE_ASM("ai/boarder", __tf8cBoarder);

INCLUDE_ASM("ai/boarder", __13cBoarderState);

INCLUDE_ASM("ai/boarder", getInputRecord__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FD0__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FD8__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FE0__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FE8__13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00122FF0__13cBoarderCache);

INCLUDE_ASM("ai/boarder", _$_13cBoarderCache);

INCLUDE_RODATA("ai/boarder", D_00367C60);

INCLUDE_ASM("ai/boarder", __tf13cBoarderCache);

INCLUDE_ASM("ai/boarder", createBanks__13cBoarderModelii);

INCLUDE_ASM("ai/boarder", setBox__14cBroadPhaseBoxP6t4vect);

INCLUDE_ASM("ai/boarder", _$_12cRiderMetrix);

INCLUDE_ASM("ai/boarder", _$_13cAirPredictor);

INCLUDE_ASM("ai/boarder", setValue__13tBoarderValuef);

INCLUDE_ASM("ai/boarder", func_001230F0);

INCLUDE_ASM("ai/boarder", func_001231C0);

INCLUDE_ASM("ai/boarder", func_001231D8);

INCLUDE_ASM("ai/boarder", func_00123208);

INCLUDE_ASM("ai/boarder", func_00123238);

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
