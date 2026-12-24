// Descriptive file name (the real one isn't known).
// The rider's type info and inline functions are in ai/boarder in the original. No #pragma interface here: in retail the units
// that include this header have cBoarderCache's type name,
// and those with a class derived from cBoarder have copies of its functions.
#ifndef AI_BOARDER_H
#define AI_BOARDER_H

#include "ai/boarderanim.h"
#include "ai/boarderstate.h"
#include "ai/riderscore.h"
#include "intersect/worldboarder.h"
#include "path/pathsys.h"
#include "object/broadphasebox.h"
#include "ai/boardermodel.h"
#include "ai/boardercache.h"

class cBoarderHandler;
class cBxCamera;
union tComputerInput;
struct tAIUnknownWipeOut;

// A matrix of the rider at 0x5760, unnamed: his constructor runs one for each of its rows. Size 0x40.
struct tAIUnknown5760 {
    /* 0x00 */ t4Vector Rows[4];
};

// Descriptive names: a place and a velocity, or how fast the two change.
struct tFlight {
    tFlight() {}
    tFlight(const t4Vector& place, const t4Vector& velocity) : Place(place), Velocity(velocity) {}
    tFlight operator+(const tFlight& other) const { return tFlight(Place + other.Place, Velocity + other.Velocity); }
    tFlight operator*(float scale) const { return tFlight(Place * scale, Velocity * scale); }
    tFlight operator/(float divisor) const { return tFlight(Place / divisor, Velocity / divisor); }

    /* 0x00 */ t4Vector Place;
    /* 0x10 */ t4Vector Velocity;
};

// Descriptive name: the acceleration of the fall, weaker on the way up. An inline function, like getDrag: retail's copy of
// cBoarder::getFlightChange (0x122C38) takes the velocity's address first.
inline t4Vector getGravity(const t4Vector& velocity)
{
    return t4Vector(0.0f, 0.0f, velocity.Vector.Z > 0.0f ? -850.2414f : -1900.8359f, 0.0f);
}

// Descriptive name: the drag, in the ground plane only.
inline t4Vector getDrag(const t4Vector& velocity)
{
    return t4Vector(velocity.Vector.X * -0.20002478f, velocity.Vector.Y * -0.20002478f, 0.0f, 0.0f);
}

// The rider's second base (RTTI name "13cBoarderState", type-info function 0x123278), the object at 0x10 of the
// rider (the state constructor 0x122F10 and the rider's own code reach its members as this+0x10+offset). Its
// RTTI base is cReplayRecordHeader (size 0x450 and marker 0xDEADBEF8 when written). 0x460 bytes: the rider's own
// members start at 0x470. The members keep the names of their offset in the rider (the offset
// comment is the one in the state), as the units that read them through a cBoarder do.
class cBoarderState : public cReplayRecordHeader {
public:
    // No constructor is declared: retail's cBoarder constructor calls the compiler's own instead of having it in line.
    // Descriptive name: the point a distance ahead of the rider, the way he moves.
    t4Vector getAhead(float distance) const { return Position + distance * !Velocity; }
    // Descriptive name.
    int getPlace() const { return RaceRanking; }
    // SSX 3's name (cRider::getVelocity).
    const t4Vector& getVelocity() const { return Velocity; }

    // Descriptive name: The density of the snow that falls around the rider.
    /* 0x008 */ float SnowDensity; // the density of the snow falling around the rider
    /* 0x00C */ float BoostPowerBar;
    /* 0x010 */ int Unknown20;
    /* 0x014 */ float UberStateSec;
    /* 0x018 */ int Unknown28;
    // Descriptive name: The tick a good reaction was scheduled at, -1 for none.
    /* 0x01C */ int GoodReactionTick;
    // Descriptive name: The tick a bad reaction was scheduled at, -1 for none.
    /* 0x020 */ int BadReactionTick;
    /* 0x024 */ float Unknown34;
    /* 0x028 */ int ViewIndex;
    /* 0x02C */ int Unknown3C;
    /* 0x030 */ tOpponentInfo Slots[6];
    /* 0x0F0 */ int Unknown100;
    /* 0x0F4 */ float LoCheckOffset; // cComputer compares how far another rider is ahead with it
    /* 0x0F8 */ float HiCheckOffset; // the same, the upper one of the two
    /* 0x0FC */ int PrevRanking; // the RaceRanking the audio was last told
    /* 0x100 */ int RaceRanking;
    // Descriptive name: The laps he still has to ride, 0 on a course without laps.
    /* 0x104 */ int LapsLeft;
    /* 0x108 */ bool PissedOff; // whether he is angry (startAnger)
    // Descriptive name: The tick his anger at another rider last started or was renewed.
    /* 0x10C */ int AngerStartTick;
    /* 0x110 */ int PissedAIIndex; // the slot in use
    /* 0x114 */ tAngerLevel PissedOffType;
    /* 0x118 */ bool Unknown128;
    /* 0x11C */ float TimeWarp;
    /* 0x120 */ float BoostWarp;
    /* 0x124 */ float SpeedBoostSec;
    /* 0x128 */ float Unknown138;
    /* 0x12C */ int Unknown13C;
    // Descriptive name: The rider's position.
    /* 0x130 */ t4Vector Position; // 16-byte aligned: the state starts at 0x10 of the rider, not at 4
    /* 0x140 */ t4Vector Velocity;
    /* 0x150 */ float DigForce; // read by the audio (GetDigForce)
    /* 0x154 */ float Unknown164;
    /* 0x158 */ float Unknown168;
    // Descriptive name: The cell of the course's grid he is in.
    /* 0x15C */ int GridCell;
    // Descriptive name: The quaternion that turns the rider, from which the three axes are made.
    /* 0x160 */ tquat Rotation; // the rotation
    // Descriptive name: The rider's forward axis, the rotation applied to the y axis.
    /* 0x170 */ t4Vector Forward;
    // Descriptive name: The rider's side axis, the rotation applied to the x axis.
    /* 0x180 */ t4Vector Side;
    // Descriptive name: The rider's up axis, the rotation applied to the z axis.
    /* 0x190 */ t4Vector Up;
    // Descriptive name: The angle of the rider's forward direction in the ground plane, in radians.
    /* 0x1A0 */ float Heading; // the angle of Forward in the ground plane; passed to cBoarder::putAt
    /* 0x1A4 */ bool IsRidingFakie;
    /* 0x1A8 */ bool IsGoofyStance;
    /* 0x1AC */ float SnowOffset;
    /* 0x1B0 */ float KneeOffset;
    /* 0x1B4 */ float TerminalVelocity; // the fastest the rider may go now
    /* 0x1B8 */ float Unknown1C8;
    /* 0x1BC */ float ChatterMag; // how far the board chatters (SSX 3's ChatterMag)
    // Descriptive name: The spin's angle, in radians.
    /* 0x1C0 */ float SpinAngle; // the spin's angle, in radians
    // Descriptive name: The flip's angle, in radians.
    /* 0x1C4 */ float FlipAngle; // the flip's
    // Descriptive name: How far the rider leans, in radians.
    /* 0x1C8 */ float LeanAngle; // how far the rider leans, in radians
    /* 0x1CC */ eRailslideMode RailslideMode;
    /* 0x1D0 */ float Unknown1E0; // the direction func_00127918 was given
    /* 0x1D4 */ int Unknown1E4;
    /* 0x1D8 */ int Unknown1E8;
    /* 0x1DC */ int Unknown1EC;
    /* 0x1E0 */ tBoarderValue Unknown1F0;
    /* 0x1EC */ tBoarderValue Brake;
    /* 0x1F8 */ tBoarderValue Crouch;
    /* 0x204 */ tBoarderValue Lean; // X is scaled by 127 for audio (GetLeanAmount)
    /* 0x210 */ tBoarderValue PrewindSpin;
    /* 0x21C */ tBoarderValue PrewindFlip;
    /* 0x228 */ tBoarderValue GateRock;
    /* 0x234 */ tBoarderValue Unknown244;
    /* 0x240 */ tBoarderValue Unknown250;
    /* 0x24C */ tBoarderValue Unknown25C;
    /* 0x258 */ tBoarderValue AnimLean;
    /* 0x264 */ float AirAdjTargetLR; // what AirAdjRotLR goes to
    /* 0x268 */ float AirAdjTargetFB; // what AirAdjRotFB goes to
    /* 0x26C */ float AirAdjRotLR;
    /* 0x270 */ float AirAdjRotFB;
    /* 0x274 */ tBoarderValue Unknown284;
    /* 0x280 */ int SurfaceType; // the rider's surface type (cBXAudio::Surface)
    /* 0x284 */ float PowderDepth1G;
    /* 0x288 */ float PowderDepth3G;
    /* 0x28C */ int Unknown29C;
    /* 0x290 */ t4Vector GroundNormal;
    /* 0x2A0 */ t4Vector Unknown2B0;
    /* 0x2B0 */ t4Vector DampGroundNormal;
    /* 0x2C0 */ t4Vector SurfacePos;
    // Descriptive name: The hit type the line under the board returned last.
    /* 0x2D0 */ eHitType HitType;
    /* 0x2D4 */ float NormalDivergence;
    /* 0x2D8 */ char Unknown2E8[8];
    /* 0x2E0 */ t4Vector LastImpactNormal;
    /* 0x2F0 */ float AirBounceyFactor;
    /* 0x2F4 */ int Unknown304;
    /* 0x2F8 */ float Unknown308;
    /* 0x2FC */ float Unknown30C;
    /* 0x300 */ int Unknown310;
    /* 0x304 */ char Unknown314[0xC];
    /* 0x310 */ t4Vector SlipDir; // dotted with Unknown150 by the audio (GetSlipSpeed)
    /* 0x320 */ t4Vector DigDir;
    /* 0x330 */ float PrevPathParam;
    /* 0x334 */ float PathParam;
    /* 0x338 */ float PathDistXY; // how far Unknown140 is from the AI path
    /* 0x33C */ char Unknown34C[4];
    /* 0x340 */ t4Vector PathPos; // the nearest point on the AI path
    /* 0x350 */ t4Vector IntersectPos;
    /* 0x360 */ float PathHeading; // the direction from Unknown350 to Unknown360
    /* 0x364 */ float DistanceLeft;
    /* 0x368 */ float MinDistanceLeft; // the lowest Unknown374 so far
    /* 0x36C */ float Unknown37C;
    /* 0x370 */ float TotalPathDistance;
    // Descriptive name: The path event types he was in on the frame before, one bit each.
    /* 0x374 */ int PrevEventMask; // a mask of the event types the rider is in
    // Descriptive name: The path event types he is in, one bit each, filled by getEventsInRange.
    /* 0x378 */ int EventMask; // the mask cPath::getEventsInRange fills
    /* 0x37C */ char Unknown38C[4];
    /* 0x380 */ tPathIntersectInfo AIPathIntersect; // on the AI path
    /* 0x3A0 */ tPathIntersectInfo TrackPathIntersect; // on the event path
    /* 0x3C0 */ t3Matrix Unknown3D0; // two bones of the rider relative to the first one of 0x4498
    /* 0x3E4 */ t3Matrix Unknown3F4;
    // Descriptive name: The race time at the finish in hundredths of a second, negative until the rider has finished.
    /* 0x408 */ int FinishTime;
    /* 0x40C */ tRiderDriver Driver; // who steers the rider
    // Descriptive name: The kind of board the rider has, from the roster entry.
    /* 0x410 */ tBoardKind BoardKind;
    // Descriptive name: a getter because cBoarderAnim::onUpdateASYNC_RAIL doesn't match with the member itself.
    tBoardKind getBoardKind() const { return BoardKind; }
    /* 0x414 */ eMotionState MotionState; // the evidence for the enum is cComputer::checkForReset (0x139C20-0x139C30)
    /* 0x418 */ eControlState ControlState;
    // Descriptive name. An inline, as retail compares MotionState with two numbers one after the other
    // (update), which GCC makes a range test for the member itself.
    int getUnknown424() const { return MotionState; }
    // Descriptive name: The cell of the course's grid he was in before.
    /* 0x41C */ int PrevGridCell;
    /* 0x420 */ tGridCell Unknown430;
    /* 0x438 */ float Unknown448;
    // Descriptive name: The alpha the black fade over his view is drawn with.
    /* 0x43C */ float FadeAlpha; // the alpha cBlackFadeOverlay draws with
    /* 0x440 */ t3Vector Unknown450;
    /* 0x44C */ char Unknown45C[4];
    /* 0x450 */ int AIIndex;
    // Descriptive name: The rider's entry in the race's roster.
    /* 0x454 */ tRosterEntry* Entry;
    /* 0x458 */ char Unknown468[8];
};

// A rider (what the game's rider list holds). RTTI name "8cBoarder" (type-info function 0x122EB0, vtable
// 0x367640); Tricky's boarder is SSX 3's cRider. Its RTTI bases are cBoarderCache (the vtable pointer at offset
// 0, vtable 0x3676F0, destructor 0x122FF8) and cBoarderState at 0x10 (a cReplayRecordHeader).
class cBoarder : public cBoarderCache, public cBoarderState {
public:
    cBoarder();
    virtual ~cBoarder();
    virtual void update();
    virtual void initAlways();
    void func_00122EA8() { FinishTime = 0; }
    bool isPastFinishLine() { return FinishTime >= 0; }
    // Descriptive name: his finish time in hundredths of a second, below 0 until he finishes.
    int getFinishTime() { return FinishTime; }
    // Descriptive name: whether he is in another grid cell than on the tick before.
    bool hasChangedGridCell() { return PrevGridCell != GridCell; }
    // Descriptive name: keeps the grid cell he is in as the one of the tick before.
    void savePrevGridCell() { PrevGridCell = GridCell; }
    // Descriptive name: forgets the grid cell he was in on the tick before.
    void clearPrevGridCell() { PrevGridCell = -1; }
    virtual void getControlCmd(tComputerInput*) {}
    int func_00122E48() { return Driver; }
    int func_00122E40() { return BoardKind; }
    int getMotionState() { return MotionState; }
    eControlState getControlState() { return ControlState; }
    virtual void flagEventPathEvent(tPathEventNode* event);
    // Descriptive name: shakes the player's pad when he hits a surface, by the speed into it.
    virtual void rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    // Descriptive name: shakes the player's pad by an amount.
    virtual void rumble(float value);
    // Descriptive name: how skilled the rider is, 1 being the most.
    virtual float getSkill() { return 1.0f; }
    void setViewIndex(int value) { ViewIndex = value; }
    int getViewIndex() { return ViewIndex; }
    // The direction of a vector with half as much again of its height. Nothing calls it.
    t4Vector func_00122D98(const t4Vector& vector)
    {
        return !(vector + t4Vector(0.0f, 0.0f, vector.Vector.Z * 0.5f, 0.0f));
    }
    // Descriptive names: mark a highlight for the replay, and how good it is; only a player does it.
    virtual void beginHighlight(int type) {}
    virtual void setTrickScore(float score) {}
    virtual void setWipeoutScore(float score) {}
    virtual void func_00122D78() {}
    virtual void endHighlight() {}
    virtual void clearHighlights() {}
    virtual void func_00122D60() {}
    // Descriptive name: whether the board's sounds are silent.
    int getBoardSoundsMuted() { return BoardSoundsMuted; }
    // Descriptive name: sets the handle of the sound of sliding.
    void setWipeoutSlideHandle(int value) { mWipeoutSlideHandle = value; }
    // Descriptive name: the handle of the sound of sliding.
    int getWipeoutSlideHandle() { return mWipeoutSlideHandle; }
    // Descriptive name: sets the volume of the sound of sliding.
    void setWipeoutSlideVol(int value) { WipeoutSlideVol = value; }
    // Descriptive name: the volume of the sound of sliding.
    int getWipeoutSlideVol() { return WipeoutSlideVol; }
    // Descriptive name: the value between two others, by an amount out of 255.
    float mixByte(float from, float to, unsigned char amount) { return from + amount * (to - from) * (1.0f / 255.0f); }
    bool func_00122CE0(int type) { return type != 6 && type != 10; }
    // Descriptive name: the change of a rider in the air. Drag on the horizontal velocity, and a weaker gravity while rising
    // (what SSX 3's cAirPredictor::simOneTick does in one step). In line four times in predictFlight.
    void getFlightChange(const tFlight& flight, tFlight& change)
    {
        t4Vector gravity = getGravity(flight.Velocity);
        t4Vector drag = getDrag(flight.Velocity);
        change.Place = flight.Velocity;
        change.Velocity = gravity + drag;
    }
    // Descriptive name: moves the rider's animations on by a frame.
    void updateAnimation();
    // Descriptive name: ends the rider's finished animations.
    void expireAnimation();
    void func_00129628();
    void updateCollideInfo();
    // Descriptive name: starts the sounds of the world near each view, once for all riders.
    void updateWorldSounds();
    void checkOpponentCollisions();
    void func_00129500();
    // Descriptive name: puts the rider back on his path, near the others when he is far behind.
    void resetToPath(float time);
    // Descriptive name: the turn that makes the rider stand on the predicted landing and look along his way.
    void getAirTurn(t4Vector& axis, float& angle);
    bool doOpponentCollision(cBoarder* other, tOpponentInfo* slot, const t4Vector& direction, float impulse);
    void doBump(const t4Vector& normal, int arg);
    void turnFromCollision(const t4Vector& normal);
    void checkObjectCollisions();
    void doObjectCollision(struct tInstanceRecord* inst, const tAIUnknownWipeOut& hit, const struct tIntersectInfo& info,
                       float depth);
    void checkRailBoardCollisions();
    // Descriptive name: pushes the rider's spheres out of the terrain, and whether they hit it.
    bool checkTerrainCollision();
    void func_00126540(const tAIUnknownWipeOut& hit, const t4Vector& normal, float speed);
    // Descriptive name: adds how far a hit's normal turned from the last one, and keeps it.
    void addNormalDivergence(const t4Vector& vector);
    // Descriptive name: flies a place and a velocity on for a time, as a rider in the air.
    // The order of the parameters comes from the order in which retail loads the registers in cAirPredictor.
    void predictFlight(float time, t4Vector& position, t4Vector& velocity, int fine);
    void moveFromCollision(const t4Vector& offset);
    // Descriptive name: finds the surface under the board, with its type and normal.
    bool updateGround(); // whether there is ground under the board
    void setupLean(float value);
    // Descriptive name: updates how far the grab is tweaked.
    bool updateTweak(bool start, int tweak);
    void setupRailBalance(float value);
    void setupCrouchBrake(float first, float second);
    // Descriptive name: moves the crouch towards a value, unless the rider brakes.
    void moveCrouch(float value);
    // Descriptive name: moves the brake towards a value, unless the rider crouches; mirrors it when the lean changes
    // side.
    void moveBrake(float value);
    // Descriptive name: starts the spin that was wound up as he jumps.
    void leavePrewind();
    // Descriptive name: plays the animation for the flip or spin that's being wound up.
    void playPrewindAnim();
    // Descriptive name: plays the jump animation, by the stance on a rail.
    void playJumpAnim();
    void func_00127918(float x, float y);
    void func_00127D08();
    // Descriptive name: plays the bad reaction animation once its time has come.
    void playBadReaction();
    // Descriptive name: plays the good reaction animation once its time has come.
    void playGoodReaction();
    void func_00128470();
    void applyJumpPop(float value);
    // Descriptive name: turns the rider to the direction of the start.
    void resetOrientation();
    void rotateOrientation(const t4Vector& axis, float angle);
    void updateOrientationImplicit();
    void func_0012AE18(float value);
    // Descriptive name: whether the rider lands on his feet; gives the board's angles off the direction and the
    // surface.
    bool checkLanding(const t4Vector& normal, float& angle, float& turn);
    void func_0012BEE0();
    // Descriptive name: lets a rider who waits at the gate start.
    void launchFromGate();
    // Descriptive name: puts the rider in the state that waits for the start.
    void waitAtGate(int flag);
    void setControlState(eControlState state);
    // Descriptive name: gives the rider his number and his roster entry.
    void setEntry(int count, tRosterEntry* entry);
    float getTotalPathDistance();
    bool func_0011F430();
    // Descriptive name: silences the board's sounds, or lets them come back over five steps.
    void setBoardSoundsMuted(int value);
    // Descriptive name: the steps left until the board's sounds are at their full volume; takes one off.
    int takeBoardSoundStep();
    // Descriptive name: shortens the rider's speed boost to a time, if it is longer.
    void limitSpeedBoost(float value);
    void func_0011E930(float value);
    // Descriptive name: sets the event path and the AI path he follows and forgets the place on them.
    void setPaths(cEventPath* first, cAIPath* second);
    // Descriptive name: asks for the good reaction animation, or calls it off.
    void scheduleGoodReaction(int flag, float value);
    void doFinishEvent();
    void flagEventPathCheckpoint(int amount);
    // Descriptive name: works out which cell of the course's grid he is in.
    void updateGridCell();
    void setupBoostWarp(bool first, bool second);
    // Descriptive name: how many ticks the rider is ahead of the next one, or behind the first.
    int getLead();
    // Descriptive name: whether the rider's time is good enough for the course's table of bests.
    bool isRecord();
    // Descriptive name: asks for the bad reaction animation, or calls it off.
    void scheduleBadReaction(int flag);
    // Descriptive name: forgets the rider's sprays, trails and streamers.
    void resetEffects();
    void setMotionState(int arg);
    void func_00116A88(int flag);
    // Descriptive name: counts a wipeout for the rider's score.
    void recordWipeout();
    // Descriptive name: counts a rider he knocked down and fills his boost bar.
    void awardKnockdown();
    // Descriptive name: stops the rider's animation and takes him out of the race at its end.
    void stopRider();
    // Descriptive name: puts the rider back at the gate to wait for the lesson.
    void putAtLessonGate();
    void func_0011E958(float value);
    void flagEventAddPoints(int points);
    // Descriptive name: the camera of his view, or none without a view.
    cBxCamera* getViewCamera();
    void putAt(const t4Vector& position, const t4Vector& vector, int flag, float value, float arg);
    // Descriptive name: whether the rider has finished and stood behind the line for four seconds.
    int hasFinishedWaiting();
    int func_0011D9E0();
    bool func_0011F488();
    void updateTimeWarp(float value);
    void flagEventBoostPowerUp(float value);
    // Descriptive name: puts the rider at his place at the start gate.
    void putAtGate(int arg);
    void flagEventTrickMultiplier(float value);
    // Descriptive name: gives the rider more time in a showoff, with its sound.
    void flagEventTimeBonus(float value);
    bool func_0011CAC0();
    int func_0011D3D8();
    // Descriptive name: picks one of the rider's fifteen grabs at random.
    int chooseRandomGrab();
    float getMass();
    float getStartGateHorizOffset();
    float getStartGateKneeOffset();
    // Descriptive name: his finish time, or the race clock so far, in hundredths of a second.
    int getRaceTime();
    // Descriptive name: another rider bumped this one: counts it and raises the anger at a player by 9.
    void flagEventBump(cBoarder* other);
    // Descriptive name: another rider hit this one hard: counts it and raises the anger at a player by 15.
    void flagEventHardBump(cBoarder* other);
    // Descriptive name: another rider knocked this one down: counts it and raises the anger at a player by 30.
    void flagEventKnockdown(cBoarder* other);
    // Descriptive name: makes the rider go after another one, from a player who has bumped him too often.
    void startAnger(cBoarder* other);
    // Descriptive name: lowers the anger at the rider he goes after, by what has happened (a tAngerCooling).
    void coolAnger(int reason);
    // Descriptive name: ends going after another rider when it has lasted six seconds without contact.
    void updateAnger();
    float getDistanceLeft();
    // Descriptive name: works out anew how the rider feels about another one from their contacts in the race.
    void updateRelation(cBoarder* other);
    // Descriptive name: picks now and then how the rider leans, from his speed and direction.
    void updateHairAnim();
    void flagEventWipeout(const tAIUnknownWipeOut& wipeOut);
    // Descriptive name: the rider's finish time, or before the finish an estimate from the distance he has done (near
    // estimateFinishTick of SSX 3).
    int estimateFinishTime();
    void func_00116A18(int flag);
    // Descriptive name: starts to put the rider back at a distance of the course.
    void startReset(float first, float second);
    // Descriptive name: sends the rider into the reset control and the static motion, with the three values the reset
    // uses.
    void startReset(float first, float second, int third);
    void updateAIPath();
    void updateTrackPath();
    void checkTrackPathSwitch(int leave);
    void func_00118C08(float ahead);
    // Descriptive name: puts the rider at his place by a start position.
    void putAtStart(const t4Matrix& start);
    void checkAIPathSwitch(int arg);
    // Descriptive name: puts the rider at his place on the AI path, at a height above the ground and in the path's
    // direction.
    void putAtPath(float value, int arg);
    // Descriptive name: puts the rider on the path at a distance of the course.
    void putAtDistance(float first, float second, int third);
    // Descriptive name: puts the rider on the path at a distance from another rider.
    void putNearRider(float first, float second, int index);
    void updateBoost();
    // Descriptive name: empties the rider's animations.
    void initAnimation();
    /* 0x000 */ // vtable pointer (cBoarderCache's)
    /* 0x010 */ // cBoarderState (0x460 bytes; 16-byte aligned)
    /* 0x470 */ cBoarderSphereTree Unknown470;
    /* 0x6E0 */ t4vect Unknown6E0[2]; // the corners the box at 0x700 is set to
    // Descriptive name: The rider's box in the broad phase of the collisions.
    /* 0x700 */ cBroadPhaseBox BroadPhaseBox; // its edges follow Unknown6E0
    // Descriptive names: what cBXAudio last chose the board's sounds for.
    /* 0x788 */ int SoundMotionState; // a MotionState
    /* 0x78C */ int Unknown78C; // set with it, never read
    /* 0x790 */ int GlideSurface; // the kind of surface of the gliding sound
    /* 0x794 */ int CarveSurface; // and of the carving sound
    /* 0x798 */ float LastLandSpeed; // the landing and wipeout sounds take their volume from it
    // Descriptive name: The rider's model: its skeletons, its parts and their meshes.
    /* 0x79C */ cBoarderModel Model;
    /* 0x46C0 */ cBoarderAnim RiderAnim;
    /* 0x4838 */ cBoarderTextures Unknown4838;
    // Descriptive name: The matrix that places the board in the world.
    /* 0x4A60 */ t4Matrix BoardMatrix;
    // Descriptive name: The matrix that places the rider in the world.
    /* 0x4AA0 */ t4Matrix RiderMatrix;
    // Descriptive name: The bone matrices the sphere tree uses until the model has its own, all set to the identity.
    /* 0x4AE0 */ t4Matrix DefaultBones[50];
    /* 0x5760 */ tAIUnknown5760 Unknown5760;
    /* 0x57A0 */ cEventPath* TrackPath;
    /* 0x57A4 */ cAIPath* AIPath;
    /* 0x57A8 */ char Unknown57A8[8];
    /* 0x57B0 */ cAirPredictor AirPredictor;
    /* 0x5820 */ cRiderMetrix RiderMetrix;
    /* 0x5AE0 */ cBoarderHandler* Unknown5AE0;
    /* 0x5AE4 */ int BoardSoundsMuted; // set while wiped out
    /* 0x5AE8 */ int mWipeoutSlideHandle;
    /* 0x5AEC */ int WipeoutSlideVol; // of the sound with mWipeoutSlideHandle, 0 to 127
    /* 0x5AF0 */ int BoardSoundSteps; // from 5 to 0 as the board's sounds come back: they are divided by it
    /* 0x5AF4 */ char Unknown5AF4[0xC];
};

#endif /* AI_BOARDER_H */
