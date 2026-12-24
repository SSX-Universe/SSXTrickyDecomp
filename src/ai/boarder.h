// Descriptive file name (the real one isn't known).
// The rider's type info and inline functions are in ai/boarder in the original. No #pragma interface here: in retail the units
// that include this header have cBoarderCache's type name,
// and those with a class derived from cBoarder have copies of its functions.
#ifndef AI_BOARDER_H
#define AI_BOARDER_H

#include "ai/boardermodel.h"
#include "ai/boarderanim.h"
#include "ai/boarderstate.h"
#include "ai/riderscore.h"
#include "intersect/worldboarder.h"
#include "path/pathsys.h"
#include "object/broadphasebox.h"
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

// A rider (what the game's rider list holds). RTTI name "8cBoarder" (type-info function 0x122EB0, vtable
// 0x367640); Tricky's boarder is SSX 3's cRider. Its RTTI bases are cBoarderCache (the vtable pointer at offset
// 0, vtable 0x3676F0, destructor 0x122FF8) and cBoarderState at 0x10 (a cReplayRecordHeader); the members of
// both are listed here as the rider's own for now.
class cBoarder : public cBoarderCache, public cBoarderState {
public:
    // Descriptive name: the point a distance ahead of the rider, the way he moves. In line in functions 0x118610 and 0x118830:
    // written in place, they drop to 83.9% and 97.6%.
    t4Vector getAhead(float distance) const { return Position + distance * !Velocity; }
    // Descriptive name. Inline in resetToPath: in place it falls from 100% to 46.9%.
    int getPlace() const { return RaceRanking; }
    // SSX 3's name (cRider::getVelocity). Inline in resetToPath, with the same numbers.
    const t4Vector& getVelocity() const { return Velocity; }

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
    int func_00122E48() { return Unknown41C; }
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
    virtual void func_00122D90(int) {}
    virtual void func_00122D88(float) {}
    virtual void func_00122D80(float) {}
    virtual void func_00122D78() {}
    virtual void func_00122D70() {}
    virtual void func_00122D68() {}
    virtual void func_00122D60() {}
    int func_00122D58() { return Unknown5AE4; }
    void func_00122D50(int value) { mWipeoutSlideHandle = value; }
    int func_00122D48() { return mWipeoutSlideHandle; }
    void func_00122D40(int value) { Unknown5AEC = value; }
    int func_00122D38() { return Unknown5AEC; }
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
    void func_0011F440(int value);
    int func_0011F468();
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
    // Descriptive name: lowers the anger at the rider he goes after, by what has happened.
    void coolAnger(int which);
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
    // the motion type the sound last started with (cBXAudio::BeginRiderSound, MotionState's value)
    /* 0x788 */ int Unknown788;
    /* 0x78C */ int Unknown78C; // the same
    /* 0x790 */ int Unknown790; // the surface type the sound last started with
    /* 0x794 */ int Unknown794; // the same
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
    /* 0x5AE4 */ int Unknown5AE4;
    /* 0x5AE8 */ int mWipeoutSlideHandle;
    /* 0x5AEC */ int Unknown5AEC;
    /* 0x5AF0 */ int Unknown5AF0;
    /* 0x5AF4 */ char Unknown5AF4[0xC];
};

#endif /* AI_BOARDER_H */
