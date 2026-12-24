#ifndef OBJECT_RAILMANNODE_H
#define OBJECT_RAILMANNODE_H

// The nodes that move and change the instances of a course: a script makes one, and it drives its instance until it expires.

#include "replay/recordheader.h"
#include "render/particle.h"
#include "common.h"
#include "math/matrix3.h"
#include "object/counternode.h"
#include "object/keyframeanim.h"
#include "ai/airefman.h"
#include "object/nodereplay.h"
#include "object/broadphasebox.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"
#include "math/vector2.h"
#include "object/materialrecord.h"
#include "object/rigidbody.h"
#include "string.h"
#include "video/videostreamman.h"

class cBoarder;
class cGridMesh;

// Descriptive names: what a script can tell the nodes (their signal methods), besides a tNodeSignal.
enum tTimerSignal { kTimerSignal_SetTime = 1 };
enum tRailSignal { kRailSignal_Off = 0, kRailSignal_On = 1 };
enum tBoostSignal { kBoostSignal_Restart = 1 };
enum tUVScrollSignal {
    kUVScrollSignal_SetSpeedU = 1,
    kUVScrollSignal_SetSpeedV = 2,
    kUVScrollSignal_SetTimeOn = 3,
    kUVScrollSignal_SetTimeOff = 4,
    kUVScrollSignal_SetU = 5,
    kUVScrollSignal_SetV = 6,
};
enum tTexFlipSignal {
    kTexFlipSignal_SetSpeed = 1,
    kTexFlipSignal_SetTexture = 2,
    kTexFlipSignal_NextTexture = 3,
    kTexFlipSignal_Show = 4,
};
enum tUVScrollTexFlipSignal {
    kUVScrollTexFlipSignal_SetSpeed = 21,
    kUVScrollTexFlipSignal_SetTexture = 22,
    kUVScrollTexFlipSignal_NextTexture = 23,
};
enum tCrackedSignal { kCrackedSignal_SetLife = 1, kCrackedSignal_SetStrength = 2 };
enum tParticleSignal { kParticleSignal_SetTime = 1 };

// Descriptive names: how long a boost lasts. With any other type it goes on while a rider touches it.
enum tBoostType { kBoost_Stays = 0, kBoost_Timed = 1 };

// Descriptive name: ticks from one hit until an instance answers the next.
enum { HIT_DELAY_TICKS = 30 };

// Descriptive names: the grid that a fence or a flag is bent on, one row after the other.
enum { GRID_COLUMNS = 8, GRID_ROWS = 2, GRID_VERTICES = GRID_COLUMNS * GRID_ROWS };

// Descriptive name: ticks the wave of a hit fence takes to the next one.
enum { FENCE_WAVE_TICKS = 4 };

// Descriptive names: which part of a fence bends. Any other type bends only its first row.
enum tFenceType { kFence_BothRows = 1 };

// Descriptive names: what becomes of an instance whose meshes flew away. With any other type its node expires when their
// time is up, and loseFocus leaves it dead.
enum tMeshAnimType { kMeshAnim_ReturnsOnLoseFocus = 1 };

// Descriptive names: the crowd's pictures, and how the people of a crowd box go through them.
enum {
    NUM_CROWD_TEXTURES = 16,
    NUM_CROWD_ANIMS = 4,
    NUM_CROWD_ANIM_FRAMES = 16,
    MAX_CROWD_BLOCKS = 16, // people in one box
    MAX_CROWD_EXCITEMENT = 7,
};

// Descriptive names: how many models with scrolling textures and how many switched rails are kept track of.
enum { MAX_UV_SCROLL_MODELS = 128, MAX_SWITCHED_RAILS = 128 };

// Descriptive names: bits of tRailResource::Flags. The high half is what a rail starts with.
enum tRailFlags { RAIL_ON = 0x1 }; // it can be ridden
enum { RAIL_START_SHIFT = 16, RAIL_START_FLAGS = 0xFFFF0000 };

// The words every script's node data starts with.
struct tMakeNodeData {
    /* 0x00 */ char Unknown00[0xC];
};

// What a script asks for to make a particle or emitter node.
struct tMakeParticleData : tMakeNodeData, tParticleData {
};

// Descriptive name: a rail whose state the rail manager keeps.
struct tRailInfo {
    /* 0x0 */ short Rail; // -1 when the slot is free
    /* 0x2 */ short IsOn;
};

// Descriptive name: a rail of the course. Size 0x28.
struct tRailResource {
    /* 0x00 */ char Unknown00[0x18];
    /* 0x18 */ int Flags; // tRailFlags
    /* 0x1C */ char Unknown1C[8];
    /* 0x24 */ int Unknown24; // from the script file
};
// Descriptive name: returns a rail by its index.
tRailResource* getRail(cCourseRefMan* man, int id);

// Descriptive name: loads the crowd's pictures and gives every crowd instance random ones.
void loadCrowdTextures();

// Descriptive name: the crowd's materials, one per picture of data/textures/crowd.ssh.
extern tMaterialRecord gCrowdMaterials[NUM_CROWD_TEXTURES];
// Descriptive name: set while the crowd's textures are loaded.
extern int gCrowdTexturesLoaded;
// Descriptive name: forgets the textures of the crowd's materials.
void clearCrowdTextures();

inline t4Vector operator-(const t4Vector& a) { return -1.0f * a; }

struct tMakeRollerData;

// What a roller node writes to the replay.
class cRollerNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float KineticEnergy; // smoothed
    /* 0x0C */ float Mass;
    /* 0x10 */ float Elast;
    /* 0x14 */ float ViscousDrag;
    /* 0x18 */ float ContactElastic;
    /* 0x1C */ float ContactFriction;
    /* 0x20 */ float StopContactSpeed;
    /* 0x24 */ float Life;
    /* 0x28 */ float HitFrequency;
    /* 0x30 */ t4Vector StateUnknown30;
    /* 0x40 */ t3Matrix InvBodyMOI;
    /* 0x64 */ char StateUnknown64[0xC];
    /* 0x70 */ t4Vector COMOffset; // the centre of mass, from the instance's origin
    /* 0x80 */ int IsIdle; // it lies still
    /* 0x84 */ char StateUnknown84[0xC];
};

// What a roller starts with to roll.
struct tMakeRollerData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Mass;
    /* 0x10 */ float Elast;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float VelocityX; // with no velocity the hit sets it off
    /* 0x1C */ float VelocityY;
    /* 0x20 */ float VelocityZ;
};

// An instance that rolls away when it is hit, as barrels and signs do.
class cRollerNode : public cControllerNode, public cRigidBody, private cRollerNodeState {
public:
    cRollerNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                const tIntersectInfo* end, tMakeRollerData* data);
    cRollerNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRollerNode();
    virtual void update();
    virtual void render();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    void expire(const bool runscript);
    virtual void loseFocus() { delete this; }
    bxSphereTree* getSphereTree() { return &SphTree; }
    float getMass() { return Mass; }
    float getElast() { return Elast; }
    virtual int isIdle() { return IsIdle; }
    virtual void goIdle() { IsIdle = 1; }
    virtual void wakeUp() { IsIdle = 0; }
    // Descriptive name: sends the object off with a velocity, spinning.
    void launch(t4Vector& velocity);
    // A rider hit it and sets it off.
    void Collision(const tCollideInfo* info, const tIntersectInfo* intersect);
    tPose getBodyPose();                      // where the instance is
    void updateMOI(); // turns the inverse inertia with the body
    void translateMe(const t4Vector& offset); // moves the body, its spheres and its box
    void collide();                       // the hits with the terrain and the instances
    // Descriptive name: bounces off another instance, and tells its node about the hit.
    void collideNode(cControllerNode* node);
    // Descriptive name: starts it rolling: takes its energy and runs the instance's script.
    void startRolling(cBoarder* rider); // 0 when no rider did it
    // Descriptive name: bounces off another roller node and sets that one off.
    void collideRoller(cRollerNode* other);

    /* 0x150 */ bxSphereTree SphTree; // its collision spheres
    /* 0x2A0 */ t4Vector BoxMin; // the box around them
    /* 0x2B0 */ t4Vector BoxMax;
    /* 0x2C0 */ cBroadPhaseBox OverlapBox;
};

// What a timer node writes to the replay.
class cTimerNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Life; // ticks until it expires
    /* 0x0C */ int Time; // ticks until the script runs
};

// What a script asks for to make a timer node.
struct tMakeTimerData : tMakeNodeData {
    /* 0x0C */ float Life; // seconds
    /* 0x10 */ float Time; // seconds
};

// Runs the instance's script when a time is up.
class cTimerNode : public cControllerNode, private cTimerNodeState {
public:
    virtual ~cTimerNode() {}
    cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data);
    cTimerNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
};

// What a rail node writes to the replay.
class cRailNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int StateRail; // the id of the rail it switches (-1 for none)
    /* 0x0C */ int StateTime; // timer ticks until it expires
    /* 0x10 */ bool StateEnable; // whether it switches the rail on or off
};

// What a script asks for to make a rail node.
struct tMakeRailData : tMakeNodeData {
    /* 0x0C */ short Rail;
    /* 0x0E */ char Unknown0E[2];
    /* 0x10 */ int Enable;
    /* 0x14 */ float Time; // seconds
};

// Switches a rail on or off, and gives it its own state back in the end.
class cRailNode : public cControllerNode, private cRailNodeState {
public:
    cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data);
    cRailNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailNode();
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void signal(int signal, float arg);
    // Descriptive name: turns the rail on.
    void enableRail();
    // Descriptive name: turns the rail off.
    void disableRail();
    void writeToReplayFrame(cBxReplayFrame* data);
};

// What a boost node writes to the replay.
class cBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector Boost; // the direction it pushes
    /* 0x20 */ float MaxSpeed; // no faster than this along the push
    /* 0x24 */ float Drag; // how fast it gets a rider there
    /* 0x28 */ int BoostTime; // timer ticks
    /* 0x2C */ int Time;
    /* 0x30 */ int Type; // a tBoostType
    /* 0x34 */ char StateUnknown34[0xC];
};

// What a script asks for to make a boost node.
struct tMakeBoostData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ short Type;
    /* 0x10 */ float BoostTime;
    /* 0x14 */ float Drag;
    /* 0x18 */ float MaxSpeed;
    /* 0x1C */ float BoostX;
    /* 0x20 */ float BoostY;
    /* 0x24 */ float BoostZ;
};

// Pushes the riders who touch the instance.
class cBoostNode : public cControllerNode, public cBoostNodeState {
public:
    cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data);
    cBoostNode(const int bucket, cBxReplayFrame* data);
    ~cBoostNode();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
    virtual void boostStart() {}
    virtual void boostEnd() {}
    virtual void update();

    /* 0x70 */ cBroadPhaseBox OverlapBox;
};

class cLapBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector Boost; // the direction it pushes
    /* 0x20 */ float StateMaxSpeed;
    /* 0x24 */ float StateDrag;
    /* 0x28 */ short LapsLeft[6]; // for each rider; -1 once the last lap's boost is over
    /* 0x34 */ short IsBoosted[6]; // whether each rider was pulled to the middle
};

// What a script asks for to make a lap boost node.
struct tMakeLapBoostData : tMakeNodeData {
    /* 0x0C */ float Drag;
    /* 0x10 */ float MaxSpeed; // in metres a second
    /* 0x14 */ float BoostX;
    /* 0x18 */ float BoostY;
    /* 0x1C */ float BoostZ;
};

// Carries the riders over the lap line.
class cLapBoostNode : public cControllerNode, private cLapBoostNodeState {
public:
    cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data);
    cLapBoostNode(const int bucket, cBxReplayFrame* data);
    ~cLapBoostNode();
    void expire(const bool runscript);
    virtual void loseFocus();
    virtual void update();
    virtual void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ cBroadPhaseBox OverlapBox;
};

// What a random boost node writes to the replay.
class cRandomBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector OtherBoost; // the push lies between this one and Boost
    /* 0x20 */ t4Vector Directions[6]; // the one picked for each rider
    /* 0x80 */ char IsTouching[6]; // whether each rider is in the node
    /* 0x86 */ char StateUnknown86[0xA];
};

// What a script asks for to make a random boost node .
struct tMakeRandomBoostData : tMakeBoostData {
    /* 0x28 */ float OtherBoostX;
    /* 0x2C */ float OtherBoostY;
    /* 0x30 */ float OtherBoostZ;
};

// A boost in a random direction, another one for each rider.
class cRandomBoostNode : public cBoostNode, private cRandomBoostNodeState {
public:
    virtual ~cRandomBoostNode() {}
    cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data);
    cRandomBoostNode(const int bucket, cBxReplayFrame* data);
    virtual void boostStart();
    virtual void boostEnd();
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
};

// Descriptive names: how a rider entered the tube of a lap boost node.
enum tTubeEnd {
    kTubeEnd_Low = 0,
    kTubeEnd_HighBehind = 1, // more than 10 m above its floor, behind its middle
    kTubeEnd_HighInFront = 2,
};

// Descriptive name: how each rider entered the tube, a tTubeEnd.
extern int gTubeEnds[6];

// What a tube-end boost node writes to the replay.
class cTubeEndBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector EndBoosts[3]; // the push for each tTubeEnd
    /* 0x40 */ t4Vector Directions[6]; // each rider's
    /* 0xA0 */ float EndSpeeds[3];
    /* 0xAC */ char IsTouching[6]; // whether each rider is in the node
    /* 0xB2 */ char StateUnknownB2[0xE];
};

// What a script asks for to make a tube-end boost node.
struct tMakeTubeEndBoostData : tMakeBoostData {
    /* 0x28 */ float EndBoosts[3][3]; // X, Y and Z for each tTubeEnd
    /* 0x4C */ float EndSpeeds[3]; // in metres a second
};

// The boost out of the tube, by how the rider entered it.
class cTubeEndBoostNode : public cBoostNode, private cTubeEndBoostNodeState {
public:
    virtual ~cTubeEndBoostNode() {}
    // Descriptive name: sets how a rider entered the tube.
    static void setTubeEnd(int index, int value) { gTubeEnds[index] = value; }
    cTubeEndBoostNode(const int bucket, tInstanceRecord* inst, tMakeTubeEndBoostData* data);
    cTubeEndBoostNode(const int bucket, cBxReplayFrame* data);
    virtual void boostStart();
    virtual void boostEnd();
    void writeToReplayFrame(cBxReplayFrame* data);
    virtual void applyBoost(cBoarder* rider);
};

class cZBoostNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector Boost; // the direction it pushes
    /* 0x20 */ float StateMaxSpeed;
    /* 0x24 */ float StateDrag;
    /* 0x28 */ char StateUnknown28[4];
    /* 0x2C */ float Height; // where it lifts the riders to
    /* 0x30 */ float Tolerance; // from this far below on they are put at the height
    /* 0x34 */ char IsLifted[6]; // whether each rider is being lifted
    /* 0x3A */ char StateUnknown3A[6];
};

// What a script asks for to make a Z boost node.
struct tMakeZBoostData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Drag;
    /* 0x10 */ float MaxSpeed;
    /* 0x14 */ float BoostX;
    /* 0x18 */ float BoostY;
    /* 0x1C */ float BoostZ;
    /* 0x20 */ float Height;
    /* 0x24 */ float Tolerance;
};

// Lifts the riders who touch the instance to a height.
class cZBoostNode : public cControllerNode, private cZBoostNodeState {
public:
    cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data);
    cZBoostNode(const int bucket, cBxReplayFrame* data);
    ~cZBoostNode();
    virtual void update();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x70 */ cBroadPhaseBox OverlapBox;
};

// What a UV scroll node writes to the replay.
class cUVScrollNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Type; // a tUVScrollType
    /* 0x0C */ int Life; // ticks until it expires
    /* 0x10 */ t2Vector UV; // how far it has scrolled
    /* 0x18 */ float Time; // seconds since it last started or stopped
    /* 0x1C */ bool On; // whether it is scrolling
    /* 0x20 */ int ScriptDelay; // ticks until a hit starts the script again
};

// What a script asks for to make a UV scroll node.
struct tMakeUVScrollData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type; // a tUVScrollType
    /* 0x10 */ float ScrollU;
    /* 0x14 */ float ScrollV;
    /* 0x18 */ float TimeOn;
    /* 0x1C */ float TimeOff;
    /* 0x20 */ float Life; // seconds
};

// Descriptive names: how a texture scrolls.
enum tUVScrollType {
    kUVScroll_Smooth = 1, // back and forth, speeding up and slowing down
    kUVScroll_BackAndForth = 2, // it turns round each time; any other type goes on the same way
};

// Descriptive names: whether a scrolled model has been drawn. The match needs an enum here.
enum tUVScrollDrawn { kUVScrollNotDrawn, kUVScrollDrawn };

// Descriptive name: a model that scroll nodes share.
struct tUVScrollModelUse {
    /* 0x0 */ tModelRecord* Model; // 0 for a free entry
    /* 0x4 */ int Count;
    /* 0x8 */ tUVScrollDrawn Drawn;
};
// Descriptive name: the models of the scroll nodes.
extern tUVScrollModelUse gUVScrollModelUses[MAX_UV_SCROLL_MODELS];

// Scrolls the textures of an instance.
class cUVScrollNode : public cControllerNode, private cUVScrollNodeState {
public:
    cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data);
    cUVScrollNode(const int bucket, cBxReplayFrame* data);
    virtual ~cUVScrollNode();
    virtual void onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    virtual void update();
    // Descriptive name: takes the scroll speeds and times from the script data and counts the model's strips.
    void readScrollData();
    // Descriptive name: finds or takes the model's slot in the table that keeps a model from being scrolled twice a
    // frame.
    void findModelSlot();
    void render();
    // Descriptive name: draws the instance with its scrolled UVs and a texture flip's materials.
    void renderTexFlip(tTexFlipMaterialBlockRecord* materials, int flag);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    // Descriptive name: empties the table of the scrolled models.
    static void clearUVScrollModels() { MEM_fill(gUVScrollModelUses, 0, sizeof(gUVScrollModelUses)); }
    // Descriptive name: marks every scrolled model as not yet drawn this frame.
    static void clearUVScrollDrawn()
    {
        for (int i = 0; i < MAX_UV_SCROLL_MODELS; i++) {
            gUVScrollModelUses[i].Drawn = kUVScrollNotDrawn;
        }
    }

    /* 0x50 */ tMakeUVScrollData* ScrollData;
    /* 0x54 */ t2Vector UVScroll; // the speed
    /* 0x5C */ float TimeOn; // seconds
    /* 0x60 */ float TimeOff;
    /* 0x64 */ int NumContexts; // of the model's meshes: how many offsets it is drawn with
    /* 0x68 */ int ModelUseSlot; // the slot of the instance's model in gUVScrollModelUses (-1 for none)
};

// Flips through the textures of an instance.
class cTexFlip {
public:
    cTexFlip();
    virtual ~cTexFlip() {}
    // Descriptive name: makes the instance's own materials, whose textures can be flipped.
    void init(tInstanceRecord* inst, int texIndex);
    void setupMaterialRecords();
    int getNumTextures() const { return NumTexFlipMaterials; }
    // Descriptive name: picks the texture to show, a random one for a negative index.
    void setTexIndex(int index);
    // Descriptive name: draws the instance with this flip's materials, when it is in view.
    void render();

    /* 0x000 */ tInstanceRecord* Instance;
    /* 0x004 */ int TexIndex;
    /* 0x008 */ int NumMaterials;
    /* 0x00C */ int NumTexFlipMaterials;
    /* 0x010 */ tTexFlipMaterialBlockRecord MaterialBlock;
};

class cTexFlipNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Type; // a tTexFlipType
    /* 0x0C */ int Life; // ticks until it expires
    /* 0x10 */ float Time; // the next texture comes at 1
    /* 0x14 */ float Speed; // textures a tick
    /* 0x18 */ float BaseSpeed; // the speed the script asked for
    /* 0x1C */ int TexIndex;
    /* 0x20 */ int Dir; // 0 for forwards
    /* 0x24 */ int ScriptDelay; // ticks until a hit starts the script again
    /* 0x28 */ int IsRandom; // each texture is picked at random
};

// Descriptive names: when the next texture comes.
enum tTexFlipType {
    kTexFlip_Even = 0, // after the same time each
    kTexFlip_Wait = 1, // after a random time; goes on as a flicker
    kTexFlip_Flicker = 2, // after six frames; goes on as a wait
};

// What a script asks for to make a texture flip node.
struct tMakeTexFlipData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int StartId; // below zero for a random one; -2 to pick them all at random
    /* 0x10 */ int Dir;
    /* 0x14 */ float Speed; // textures a second
    /* 0x18 */ float Life; // seconds
    /* 0x1C */ int Type; // a tTexFlipType
};

// Flips through the textures of an instance.
class cTexFlipNode : public cControllerNode, private cTexFlipNodeState {
public:
    virtual ~cTexFlipNode() {}
    virtual void onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data);
    cTexFlipNode(const int bucket, cBxReplayFrame* data);
    virtual void update();
    virtual void render();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x58 */ cTexFlip TexFlip;
    /* 0x2D0 */ bool IsShown;
};

// What a UV scroll and texture flip node writes to the replay.
class cUVScrollTexFlipNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int FlipType; // a tTexFlipType
    /* 0x0C */ int FlipDir; // 0 for forwards
    /* 0x10 */ int TexIndex;
    /* 0x14 */ float FlipTime; // the next texture comes at 1
    /* 0x18 */ float FlipSpeed; // textures a tick
    /* 0x1C */ float BaseFlipSpeed; // the speed the script asked for
    /* 0x20 */ int IsRandom; // each texture is picked at random
};

// What a script asks for to make one that scrolls and flips.
struct tMakeUVScrollTexFlipData : tMakeUVScrollData {
    /* 0x24 */ int StartId; // below zero for a random one; -2 to pick them all at random
    /* 0x28 */ float FlipSpeed; // textures a second
    /* 0x2C */ int FlipType;
    /* 0x30 */ int FlipDir;
};

// Scrolls and flips the textures of an instance.
class cUVScrollTexFlipNode : private cUVScrollTexFlipNodeState, public cUVScrollNode {
public:
    virtual ~cUVScrollTexFlipNode() {}
    virtual void update();
    void render();
    void signal(int signal, float arg);
    cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data);
    cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x90 */ cTexFlip TexFlip;
    /* 0x308 */ int Unknown308;
    /* 0x30C */ char Unknown30C[0x24];
};

// What a fence node writes to the replay.
class cFenceNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Force;
    /* 0x0C */ float ForceMax;
    /* 0x10 */ float ForceStep;
    /* 0x14 */ int NextPropTime; // timer ticks until the wave reaches the next fence
    /* 0x18 */ int PrevPropTime;
};

// What a script asks for to make a fence node.
struct tMakeFenceData : tMakeNodeData {
    /* 0x0C */ int Type;
    /* 0x10 */ float Flexibility;
};

// Bends a fence that something hit; the wave goes on through the fences next to it.
class cFenceNode : public cControllerNode, private cFenceNodeState {
public:
    virtual ~cFenceNode();
    cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, const tCollideInfo* collide);
    cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, bool next, float force);
    cFenceNode(const int bucket, cBxReplayFrame* data);
    void setupFence();
    void update();
    void makeNeighbour(tInstanceRecord* pInst, bool bNext);
    void neighbourCollide(bool bNext, float force);
    void updateGrid();
    void render();
    virtual void onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    void setForce(float force);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x48 */ int Type; // a tFenceType
    /* 0x4C */ float Flexibility;
    /* 0x50 */ tMakeFenceData* FenceData;
    /* 0x54 */ cGridMesh* GridMesh;
    /* 0x58 */ t3Vector Verts[GRID_VERTICES]; // the grid's vertices
    /* 0x118 */ t2Vector GridUVs[GRID_VERTICES]; // the grid's texture coordinates
    /* 0x198 */ t3Vector GridNormal; // the grid's normal
    /* 0x1A4 */ t3Vector DrawScale; // the scale it is drawn with
    /* 0x1B0 */ tInstanceRecord* NextInstance;
    /* 0x1B4 */ tInstanceRecord* PrevInstance;
};

// What a flag node writes to the replay.
class cFlagNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Life; // ticks until it expires
};

// What a script asks for to make a flag.
struct tMakeFlagData : tMakeNodeData {
    /* 0x0C */ int Type;
    /* 0x10 */ float WaveSpeed; // waves per second; -1 for a random value
    /* 0x14 */ float WaveHeight; // the wave's height; -1 for a random value
    /* 0x18 */ float Time; // in seconds
};

// Waves a flag.
class cFlagNode : public cControllerNode, private cFlagNodeState {
public:
    virtual ~cFlagNode();
    cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data);
    cFlagNode(const int bucket, cBxReplayFrame* data);
    void update();
    // Descriptive name: reads the wave from the script data and builds the flag's grid.
    void setupFlag();
    // Descriptive name: bends the flag's grid into a wave that grows towards the free end.
    void updateGrid();
    void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x38 */ int Type; // from the script data: 0 when the first column is the fixed one
    /* 0x3C */ float PhaseStep; // added to the phase each tick
    /* 0x40 */ float WaveHeight;
    /* 0x44 */ float Phase; // the wave's, 0 to 1
    /* 0x48 */ tMakeFlagData* FlagData;
    /* 0x4C */ cGridMesh* GridMesh;
    /* 0x50 */ t3Vector GridVertices[GRID_VERTICES]; // at rest
    /* 0x110 */ t2Vector GridUVs[GRID_VERTICES]; // the grid's texture coordinates
    /* 0x190 */ t3Vector DrawScale; // the scale it is drawn with
};

// What a cracked node writes to the replay.
class cCrackedNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Life; // ticks until it expires
    /* 0x0C */ int HitDelay; // ticks until the next hit counts
    /* 0x10 */ float Strength; // it breaks at 0
};

// What a script asks for to make a cracked node.
struct tMakeCrackedData : tMakeNodeData {
    /* 0x0C */ float Time; // seconds
    /* 0x10 */ float Strength; // in km/h of the hits it takes
};

// Cracked ice that breaks when the riders have hit it hard enough.
class cCrackedNode : public cControllerNode, private cCrackedNodeState {
public:
    cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tCollideInfo* collide);
    cCrackedNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCrackedNode() {}
    virtual void update();
    virtual void render();
    virtual void onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end);
    // Descriptive name: wears the ice out by the force of a hit.
    void applyHit(const tCollideInfo* collide);
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);
    void expire(const bool runscript);
    void loseFocus();

    /* 0x40 */ cTexFlip TexFlip;
};

// What a script asks for to make a debounce node.
struct tMakeDebounceData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ float Time;
};

// Keeps an instance from being hit again for a while.
class cDebounceNode : public cControllerNode {
public:
    virtual ~cDebounceNode() {}
    cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data);
    cDebounceNode(const int bucket, cBxReplayFrame* data);
    void update();
    void loseFocus();
    void expire(const bool runscript);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Life; // timer ticks left; expires at 0
};

// Descriptive name: the chance of 256 that a crowd block pauses, by how excited the crowd is.
extern unsigned int kCrowdPauseChance[MAX_CROWD_EXCITEMENT + 1];
// Descriptive name: the crowd materials of the four animations.
extern int kCrowdAnimMaterials[NUM_CROWD_ANIMS][NUM_CROWD_ANIM_FRAMES];

// Descriptive name: the materials the crowd is drawn with, one for each block.
struct tCrowdBoxMaterialBlock {
    // Descriptive name: gives a block its material. The match needs it.
    void setMaterial(int i, tMaterialRecord* material) { Materials[i] = material; }

    /* 0x00 */ int NumMaterials;
    /* 0x04 */ tMaterialRecord* Materials[MAX_CROWD_BLOCKS];
};

class cCrowdBoxNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int NumRows;
    /* 0x0C */ int NumColumns;
    /* 0x10 */ int Excitement; // 0 to 7: how the pictures change (kCrowdPauseChance)
};

// What a script asks for to make a crowd box node.
struct tMakeCrowdBoxData {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int NumRows;
    /* 0x14 */ int NumColumns;
};

// A block of spectators, whose pictures change with the riders near it.
class cCrowdBoxNode : public cControllerNode, private cCrowdBoxNodeState {
public:
    virtual ~cCrowdBoxNode() {}
    virtual void update();
    cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data);
    cCrowdBoxNode(const int bucket, cBxReplayFrame* data);
    // Descriptive name: gives every person of the box a random picture and place in the cheer.
    void initMaterials();
    // Descriptive name: moves every person of the box on by a picture, by how loud the crowd is.
    void updateMaterials();
    void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x40 */ tCrowdBoxMaterialBlock Materials;
    /* 0x84 */ int AnimFrames[MAX_CROWD_BLOCKS]; // where each block is in its animation; below zero while it pauses
    /* 0xC4 */ int Anims[MAX_CROWD_BLOCKS]; // the animation of each block
};

class cMeshAnimNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int StateLife; // ticks left
};
// What a script asks for to throw an instance's meshes about.
struct tMakeMeshAnimData {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Type;
    /* 0x10 */ float Drag;
    /* 0x14 */ float Life; // seconds
    /* 0x18 */ float VelX;
    /* 0x1C */ float VelY;
    /* 0x20 */ float VelZ;
    /* 0x24 */ float DisperseX;
    /* 0x28 */ float DisperseY;
    /* 0x2C */ float DisperseZ;
    /* 0x30 */ float VelScale;
};
// Throws the meshes of an instance about, as pieces of something broken.
class cMeshAnimNode : public cControllerNode, private cMeshAnimNodeState {
public:
    cMeshAnimNode(const int bucket, tInstanceRecord* inst, tMakeMeshAnimData* data, const tCollideInfo* collide,
                  cControllerNode* parent);
    cMeshAnimNode(const int bucket, cBxReplayFrame* data);
    virtual ~cMeshAnimNode();
    virtual void update();
    virtual void render();
    void loseFocus();
    void writeToReplayFrame(cBxReplayFrame* data);
    void init();

    /* 0x038 */ tquat Qrot[MAX_MODEL_MESHES]; // the rotation of each mesh
    /* 0x1C0 */ t4Vector Axis[MAX_MODEL_MESHES]; // what it spins about
    /* 0x340 */ float Angle[MAX_MODEL_MESHES]; // how far it spins each tick, in radians
    /* 0x3A0 */ t4Vector Disperse;
    /* 0x3B0 */ t4Vector InitVel;
    /* 0x3C0 */ t4Vector Pos[MAX_MODEL_MESHES];
    /* 0x540 */ t4Vector Vel[MAX_MODEL_MESHES]; // per tick
    /* 0x6C0 */ t4Matrix* LightPlace; // where its light is taken, if not at the instance; always 0
    /* 0x6C4 */ int Type; // a tMeshAnimType
    /* 0x6C8 */ float Drag;
    /* 0x6CC */ int MeshActive; // whether the meshes still move and draw
    /* 0x6D0 */ int WasInView; // set once it has been in view; always drawn from then on
};

class cTrickTriggerNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ int StateUnknown08;
    /* 0x0C */ int PointsNeeded;
    /* 0x10 */ int StartPoints; // what the rider had when the node was made
    /* 0x14 */ int RiderIndex;
    /* 0x18 */ int StateUnknown18;
    /* 0x1C */ int Life; // ticks until it expires once the script ran
};

// What a script asks for to make a trick trigger node.
struct tMakeTrickTriggerData : tMakeNodeData {
    /* 0x0C */ short Unknown0C;
    /* 0x10 */ int PointsNeeded;
    /* 0x14 */ float Time; // seconds
};

// Runs the instance's script when a rider has made enough points inside it.
class cTrickTriggerNode : public cControllerNode, public cTrickTriggerNodeState {
public:
    cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data, cBoarder* rider);
    cTrickTriggerNode(const int bucket, cBxReplayFrame* data);
    ~cTrickTriggerNode();
    virtual void update();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x4C */ cBoarder* Rider; // 0 once the script ran
    /* 0x50 */ cBroadPhaseBox OverlapBox;
};

// Particles that belong to an instance and not to its script.
class cEmitterNode : public cBxTypeObjNode {
public:
    cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data);
    cEmitterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cEmitterNode();
    virtual void update();
    virtual void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x18 */ tInstanceRecord* Instance;
    /* 0x1C */ tMakeParticleData* ParticleData;
    /* 0x20 */ tNodeEffect Effect;
};

// Particles as the node of an instance.
class cParticleNode : public cControllerNode {
public:
    virtual ~cParticleNode();
    cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data);
    cParticleNode(const int bucket, cBxReplayFrame* data);
    void update();
    void render();
    void signal(int signal, float arg);
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ tMakeParticleData* ParticleData;
    /* 0x30 */ tNodeEffect Effect;
};

// Descriptive name: how a camera node plays an animation. Times are in frames; below zero for the animation's end.
struct tCameraNodeData {
    /* 0x00 */ float Start;
    /* 0x04 */ float End;
    /* 0x08 */ float Speed;
    /* 0x0C */ int Reverse; // 1 to play from the end
    union {
        /* 0x10 */ int Animation; // its index
        /* 0x10 */ char* Name; // its name, as the front end gives it
    };
};

// What a script asks for to make a camera node.
struct tMakeCameraHeader {
    /* 0x00 */ char Unknown00[8];
};
struct tMakeCameraData : tMakeCameraHeader, tCameraNodeData {
};

// A camera node's state.
class cCameraNodeState : public cReplayRecordHeader {
public:
    ~cCameraNodeState() {}

    /* 0x08 */ float Start; // seconds
    /* 0x0C */ float End;
    /* 0x10 */ float Speed; // seconds a tick
    /* 0x14 */ float Time;
    /* 0x18 */ int Finished;
    /* 0x1C */ cCamAnimFrame Frame;
};

// Plays a camera animation.
class cCameraNode : public cCameraNodeState, public cBxTypeObjNode {
public:
    cCameraNode(const int bucket, tMakeCameraData* data);
    cCameraNode(const int bucket, const tCameraNodeData* params);
    virtual ~cCameraNode();
    virtual void update();
    // Four empty functions; no caller found.
    void func_001493E0() {}
    void func_001493D8() {}
    void func_001493D0() {}
    void func_001493C8() {}
    virtual void render() {}
    // Descriptive name: the camera's position in this frame.
    void getPosition(t4Vector& position) const { Frame.getPosition(position); }
    // Descriptive name: the camera's angles in this frame.
    void getAngles(t3Vector& angles) const { Frame.getAngles(angles); }
    // Descriptive name: the camera's focal length in this frame.
    void getFocalLength(float& focalLength) const { focalLength = Frame.Vals[11]; }
    virtual void writeToReplayFrame(cBxReplayFrame* data) {}
    virtual void readFromReplayFrame(cBxReplayFrame* data) {}
    // Descriptive name: works out the camera's frame at the present time.
    virtual void updateFrame();
    // Descriptive name: starts a camera animation, found by its name.
    void startAnimation(const tCameraNodeData* params);

    /* 0xC4 */ tPS2Camera* Camera; // the camera whose animation it plays
};

// What a collide emitter node writes to the replay.
class cCollideEmitterNodeState : public cReplayRecordHeader {
public:
    /* 0x08 */ char StateUnknown08[8];
    /* 0x10 */ t4Vector Position;
    /* 0x20 */ t4Vector Velocity;
    /* 0x30 */ int RiderIndex;
    /* 0x34 */ char StateUnknown34[0xC];
};

// Particles where a rider hit an instance.
class cCollideEmitterNode : public cBxTypeObjNode, public cCollideEmitterNodeState {
public:
    cCollideEmitterNode(const int bucket, tInstanceRecord* inst, cBoarder* rider, const tCollideInfo* collide,
                        tMakeParticleData* data);
    cCollideEmitterNode(const int bucket, cBxReplayFrame* data);
    virtual ~cCollideEmitterNode();
    void update();
    // Descriptive name: starts the effect where the rider hit the instance.
    void setupEffect();
    void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x60 */ tInstanceRecord* Instance;
    /* 0x64 */ tMakeParticleData* ParticleData;
    /* 0x68 */ char Unknown68[8];
    /* 0x70 */ tNodeEffect Effect;
};

// Plays the course's movie on an instance, a video screen.
class cMovieNode : public cControllerNode {
public:
    cMovieNode(const int bucket, tInstanceRecord* inst, tMakeNodeData* data); // data is unused, but it is passed
    cMovieNode(const int bucket, cBxReplayFrame* data);
    ~cMovieNode();
    virtual void update();
    void render();
    // Descriptive name: opens the movie of the current track.
    void openMovie();
    void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x2C */ int Stream; // the movie, released when the node goes
};

// Keeps which rails are on, for the replay.
class cRailManNode : public cBxSortObjNode {
public:
    cRailManNode(const int bucket);
    cRailManNode(const int bucket, cBxReplayFrame* data);
    virtual ~cRailManNode();
    void writeToReplayFrame(cBxReplayFrame* data);
    // Descriptive name: turns a rail on or off, as its record says.
    void applyRailState(int index);
    static void addRail(int id, int enable);

    /* 0x28 */ tRailInfo RailInfo[MAX_SWITCHED_RAILS];

    static cRailManNode* ActiveNode;
};

// Descriptive name: whether a rider may have another collide emitter.
bool canAddEmitter(cBoarder* rider);

#endif /* OBJECT_RAILMANNODE_H */
