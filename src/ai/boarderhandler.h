// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERHANDLER_H
#define AI_BOARDERHANDLER_H
// No #pragma interface here: in retail the units that include this header keep the name strings of its classes (for
// ai/aistate those before cAIState's at 0x365040). They give the order of the classes: the motions and
// controls stand in the reverse of their declaration, their states in the order of theirs.

#include "ai/ai.h"
#include "ai/boardercmd.h"
#include "render/ps2graphicsman.h"
#include "math/quat.h"
#include "object/rigidbody.h"

class cAIUnknown3E0;
struct tAIUnknown24;
struct tIntersectInfo;
class cControllerNode;
class cRollerNode;
class cPlayerShadow;
class cAIUnknown3E4;
class cAIUnknown3E8;

// The rider's motion and control classes (all RTTI names, from the type-info functions at 0x120998-0x1239D0).
// cBoarderHandler derives from every one of them, and each has the rider as a virtual base, as SSX 3's motion and
// control classes have cRider: the pointer to the shared rider comes after the class's own state. The offsets in the
// comments are the ones in the class; the handler's offset of each is in its type-info record at 0x3677D8.

tquat func_001230F0(const tquat& a, const tquat& b); // the product a * b, as multiplyQuats
t3Vector func_00123208(const t3vect& v, float scale);

// The saved states. Each derives from cReplayRecordHeader (their type info).
class cAirMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ char Unknown08[0x18];
};

class cGroundMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // where the board's chatter is, in radians (SSX 3's ChatterTime)
};

class cRailSlideMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // how far the rider leans on the rail, in degrees or radians (SSX 3's RailLeanAngle)
    /* 0x0C */ float Unknown0C; // the time on the rail in seconds (SSX 3's RailTime)
};

// How a wipe-out starts (unnamed).
// It is SSX 3's tCollideInfo (position, direction, reflection and speed of a hit).
struct tAIUnknownWipeOut {
    /* 0x00 */ t4Vector Unknown00;
    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ t4Vector Velocity;
    /* 0x30 */ float Unknown30;
};

class cWipeoutMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // over 0.1 the slide sound is silent
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x20 */ tAIUnknownWipeOut WipeOut;
};

class cWipeOutRecoverMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cBumpControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the spin a hard bump gives him
    /* 0x0C */ float Unknown0C; // the angle turned so far
};

class cCruiseControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the seconds since lookBehind last had something to do
    /* 0x0C */ float Unknown0C; // the same for func_00103660
    /* 0x10 */ int Unknown10;
};

class cFinishLineControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08; // the step of the sequence after the finish
    /* 0x0C */ int Unknown0C; // the frames since
};

class cResetWaitControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the seconds waited
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14;
};

class cLessonWaitControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cGateAnticipateControlState : public cReplayRecordHeader {
public:
    // SSX 3's names (its cGateControlState).
    /* 0x08 */ float HeldAtExtremeSec;
    /* 0x0C */ float CurThrustMin;
    /* 0x10 */ float CurThrustMax;
};

class cLandNormalControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08;
};

class cNaturalAirControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the rider's Unknown214 when the control began
};

class cPrewindControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cRailSlideControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C; // the angle turned so far, in degrees
    /* 0x10 */ int Unknown10;
};

class cSpinControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown76C; // how fast he turns, in radians a second; its handler offset, as the rider has an Unknown2C
    /* 0x30 */ float Unknown770; // how fast he flips; its handler offset
    /* 0x34 */ float Unknown34; // the angle about Unknown40 (getAirTurn)
    /* 0x38 */ char Unknown38[8];
    /* 0x40 */ t4Vector Unknown40;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ bool Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ char Unknown68[8];
};

struct tBoarderRenderVector {
    tBoarderRenderVector() {}
    tBoarderRenderVector(float x, float y, float z, float w)
    {
        Values[0] = x;
        Values[1] = y;
        Values[2] = z;
        Values[3] = w;
    }
    // A colour, alpha first.
    tBoarderRenderVector(float alpha, const tRGB& colour)
    {
        Values[0] = alpha;
        Values[1] = colour.R;
        Values[2] = colour.G;
        Values[3] = colour.B;
    }
    tBoarderRenderVector& operator+=(const tBoarderRenderVector& v)
    {
        Values[0] += v.Values[0];
        Values[1] += v.Values[1];
        Values[2] += v.Values[2];
        Values[3] += v.Values[3];
        return *this;
    }

    /* 0x00 */ float Values[4];
};

// Descriptive name: a matrix kept as four vectors.
struct tBoarderRenderMatrix {
    /* 0x00 */ t4Vector Row0;
    /* 0x10 */ t4Vector Row1;
    /* 0x20 */ t4Vector Row2;
    /* 0x30 */ t4Vector Row3;
};

// The rings of up to seven matrices at 0x20 and 0x200 of the rider's drawing side. Size 0x1E0.
// descriptive name
struct tBoarderRenderRecord {
    tBoarderRenderRecord()
    {
        Unknown1C4 = 0;
        Unknown1C0 = 0;
    }
    void clear()
    {
        Unknown1C4 = 0;
        Unknown1C0 = 0;
    }
    void func_001F08D0(tBoarderRenderMatrix* newest); // draws it
    bool isDrawable() const { return Unknown1C4 >= 2; } // descriptive name
    tBoarderRenderMatrix* next() { return &Matrices[Unknown1C0]; }
    void add()
    {
        Unknown1C0 = (Unknown1C0 + 1) % 7;
        if (Unknown1C4 < 7) {
            Unknown1C4++;
        }
    }
    void remove()
    {
        if (Unknown1C4 > 0) {
            Unknown1C4--;
        }
    }

    /* 0x000 */ tBoarderRenderMatrix Matrices[7];
    /* 0x1C0 */ int Unknown1C0; // the slot the next matrix goes to
    /* 0x1C4 */ int Unknown1C4; // the number of matrices in use
    /* 0x1C8 */ tBoarderRenderVector Unknown1C8; // the colour, alpha first
    /* 0x1D8 */ char Unknown1D8[8];
};

// The rider's drawing side (RTTI name, type-info function 0x137040, vtable 0x369B20). Size 0x480.
class cBoarderRender : virtual public cBoarder {
public:
    cBoarderRender();
    virtual ~cBoarderRender();
    virtual void update();
    // Descriptive name: takes the light at the rider from the world: the ambient colour, three lights and their sum.
    void updateLights();
    // Descriptive name: adds a point to the streamers behind the hands and the board, or takes one away.
    void updateStreamers();
    void updateLOD();
    // Descriptive name: the points past both hands and at both elbows, for the streamer.
    void getHandPoints(tBoarderRenderMatrix* out);
    // Descriptive name: the four points of the board's streamer.
    void getBoardPoints(tBoarderRenderMatrix* out);

    // Descriptive name: clears both streamers.
    void clearStreamers()
    {
        Unknown020.clear();
        Unknown200.clear();
    }
    // Descriptive name: the sum of the lights at the rider.
    tBoarderRenderVector* getTotalLight() { return &Unknown470; }
    // Descriptive name: the ambient colour at the rider.
    tBoarderRenderVector* getAmbient() { return &Unknown400; }
    // Descriptive name: the colour of one of the rider's lights.
    tBoarderRenderVector* getLightColour(int index) { return &Unknown410[index]; }
    // Descriptive name: the direction of one of the rider's lights.
    tBoarderRenderVector* getLightDirection(int index) { return &Unknown440[index]; }

    /* 0x000 */ // cBoarder virtual base pointer
    /* 0x004 */ int Unknown004;
    /* 0x008 */ cPlayerShadow* Unknown008; // the shadow (0x180 bytes)
    /* 0x00C */ tBoarderValue Unknown00C;
    /* 0x020 */ tBoarderRenderRecord Unknown020;
    /* 0x200 */ tBoarderRenderRecord Unknown200;
    /* 0x3E0 */ cAIUnknown3E0* Unknown3E0; // the rider's effects (0xC360 bytes)
    /* 0x3E4 */ cAIUnknown3E4* Unknown3E4; // the player's indicator (0x260 bytes)
    /* 0x3E8 */ cAIUnknown3E8* Unknown3E8; // 0x150 bytes
    /* 0x3EC */ int Unknown3EC; // set while the two particle systems below run
    /* 0x3F0 */ int Unknown3F0[2]; // the ids of the two particle systems, by side
    /* 0x3F8 */ int Unknown3F8;
    /* 0x3FC */ int Unknown3FC;
    /* 0x400 */ tBoarderRenderVector Unknown400;
    /* 0x410 */ tBoarderRenderVector Unknown410[3];
    /* 0x440 */ tBoarderRenderVector Unknown440[3];
    /* 0x470 */ tBoarderRenderVector Unknown470;
};

// Descriptive name: a vector times scale. With the product written in place, cGroundMotion::resolve (94.7%) and
// cRailSlideMotion::resolve keep the addresses of its temporaries in saved registers.
inline t4Vector scaled(const t4Vector& v, float scale) { return scale * v; }

// Handler offset 0x480 (motion state 1). Size 0x30.
class cAirMotion : virtual public cBoarder, private cAirMotionState {
public:
    // Descriptive name: starts the landing: the animation goes by how far the rider is turned and leans, and by how
    // fast he falls.
    void playLandAnim(float turn, float lean, float fall);
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x4B0 (motion state 2). Size 0x10.
class cGroundMotion : virtual public cBoarder, private cGroundMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    // SSX 3's names for the four.
    float getSnowForce(const tAIUnknown24* surface, float depth, float depthSpeed, float time);
    float getBoostForce(const tAIUnknown24* surface);
    float getSlipForce(const tAIUnknown24* surface, float slipSpeed, float grip);
    float getDigForce(const tAIUnknown24* surface, float speed, float slipSpeed, float lean);
};

// 0x4C0 (motion state 3). Size 0x20.
class cRailSlideMotion : virtual public cBoarder, private cRailSlideMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x4E0 (motion state 4). Size 0x10.
class cStaticMotion : virtual public cBoarder {
public:
    void resolve();
};

// 0x4F0 (motion state 5). Size 0x100.
// The state is a private base in retail (its type info), and cBoarder::flagEventWipeout and cBXAudio::HandleWipeoutSlide use it
// from outside. Retail has no copy of an accessor for it, so the two classes are friends here (inferred).
class cWipeOutMotion : virtual public cBoarder, private cWipeoutMotionState {
    friend class cBoarder;
    friend class cBXAudio;

public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    // Descriptive name: gives the body the rider's mass and inertia, and returns the centre of it.
    t4Vector setupMass(); // gives the body the rider's mass, and returns the centre of it
    // Descriptive name: gives the body the rider's place and motion.
    void setupBody(); // gives the body the rider's place and motion
    void func_0010EBC8(cBoarder* rider); // does nothing
    // Descriptive name: bounces the body off an object that a controller node drives, and lets the node react.
    void hitNode(cControllerNode* node);
    // Descriptive name: bounces the body and a roller off each other, and sets the roller off.
    void hitRoller(cRollerNode* roller);
    // Descriptive name: starts the animation for getting up, by how the rider lies to the point he is to face.
    void playGetUpAnim();
    // Descriptive name: starts the animation for the way the rider falls.
    void playFallAnim(); // starts the animation for the way he falls
    // Descriptive name: moves the body, and the rider with it.
    void stepBody(float time, tIntersectInfo* info); // moves the body, and the rider with it
    // Descriptive name: moves the body out of the ground and off the objects it hits.
    void resolveBody(float time, tIntersectInfo* result); // moves the body out of what it hits
    // Descriptive name: the snow's push on the body at a depth.
    float getSnowForce(const tAIUnknown24* surface, float depth, float depthSpeed);
    // Descriptive name: looks for the ground under the body and keeps its surface, normal and height.
    bool findGround(); // looks for the ground under the body
    /* 0x64 */ char Unknown64[0xC];
    /* 0x70 */ cRigidBody Unknown70; // the body that tumbles
};

// 0x5F0 (motion state 6). Size 0x10.
class cWipeOutRecoverMotion : virtual public cBoarder, private cWipeOutRecoverMotionState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void resolve();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x600 (control state 1). Size 0x10.
class cVoidControl : virtual public cBoarder {
public:
    void update(const tControlCmd& cmd);
};

// 0x610 (control state 2). Size 0x20.
class cBumpControl : virtual public cBoarder, private cBumpControlState {
public:
    // Descriptive name.
    void setSpin(float first, float second)
    {
        Unknown08 = first;
        Unknown0C = second;
    }

    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x630 (control state 3). Size 0x20.
class cCruiseControl : virtual public cBoarder, private cCruiseControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    // Descriptive name: once a second, turns the head to a rider close behind.
    void lookBehind();
    void func_00103660();
    // Descriptive name: now and then, moves the arms while the rider leans far into a turn.
    void playLeanAnim();
};

// 0x650 (control state 4). Size 0x10.
class cChangeFakieControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x660 (control state 5). Size 0x10.
class cFakieCruiseControl : virtual public cBoarder {
public:
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x670 (control state 6). Size 0x20.
class cFinishLineControl : virtual public cBoarder, private cFinishLineControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    int func_001065C8();
    int func_001065F0();
};

// 0x810 (control state 22). Size 0x20.
class cResetWaitControl : virtual public cBoarder, public cResetWaitControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x690 (control state 7). Size 0x10.
class cGate2BaseControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
};

// 0x800 (control state 21). Size 0x10.
class cLessonWaitControl : virtual public cBoarder, private cLessonWaitControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
};

// 0x6A0 (control state 8). Size 0x20.
class cGateAnticipateControl : virtual public cBoarder, private cGateAnticipateControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x6C0 (control state 9). Size 0x10.
class cGateLaunchControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
};

// 0x6D0 (control state 10). Size 0x10.
class cJumpControl : virtual public cBoarder {
public:
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x6E0 (control state 11). Size 0x10.
class cLandHardControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x6F0 (control state 12). Size 0x10.
class cLandNormalControl : virtual public cBoarder, private cLandNormalControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void func_001049A0(float speed);
};

// 0x700 (control state 13). Size 0x10.
class cNaturalAirControl : virtual public cBoarder, private cNaturalAirControlState {
public:
    void gainFocus(int previous);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
};

// 0x710 (control state 14). Size 0x10.
class cPrewindControl : virtual public cBoarder, private cPrewindControlState {
public:
    // Descriptive names, after the member: the state is a private base in retail, and the riders' code reads it.
    int getUnknown08() const { return Unknown08; }
    void setUnknown08(int value) { Unknown08 = value; }

    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    // Descriptive name: starts the animation for the direction of the prewind.
    void playPrewindAnim();
    // Descriptive name: moves one of the two prewind values towards its target, faster for a better rider.
    void slidePrewind(float target, int flip, tBoarderValue* value, float rate);
};

// 0x720 (control state 15). Size 0x20.
class cRailSlideControl : virtual public cBoarder, private cRailSlideControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    // Descriptive name: starts the animation for the way the rider now stands on the rail, when a turn is done.
    void updateTurn();
    // Descriptive name: turns the rider a quarter on the rail to one side, with its animation.
    void turnOnRail(int arg);
    // Descriptive name: turns the rider's front to his back: flips him, his heading and his stick values.
    void changeFakie();
};

// 0x740 (control state 16). Size 0x80.
class cSpinControl : virtual public cBoarder, public cSpinControlState {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void func_00102800();
    // Descriptive name: starts a spin during a grab in the direction of the stick, if there is one.
    int startGrabSpin(const tControlCmd& cmd);
};

// 0x7C0 (control state 17). Size 0x10.
class cSitAndWaitControl : virtual public cBoarder {
public:
    void update(const tControlCmd& cmd);
};

// 0x7D0 (control state 18). Size 0x10.
class cGetupFromSitControl : virtual public cBoarder {
public:
    void update(const tControlCmd& cmd);
};

// 0x7E0 (control state 19). Size 0x10.
class cWipeOutControl : virtual public cBoarder {
public:
    void gainFocus(int previous);
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// 0x7F0 (control state 20). Size 0x10.
class cWipeOutRecoverControl : virtual public cBoarder {
public:
    void loseFocus(int next);
    void update(const tControlCmd& cmd);
};

// The rider's handler (RTTI name; type-info function 0x11F628, vtable 0x3661F0; cPlayer and cComputer derive from it).
// Its type-info record at 0x3677D8 lists the bases with their offsets; the last one, the bucket node, is at 0x82C.
// Its counterpart in SSX 3 is cRiderHandler. Size 0x860 without the rider.
class cBoarderHandler : virtual public cBoarder,
                        public cBoarderRender,
                        public cAirMotion,
                        public cGroundMotion,
                        public cRailSlideMotion,
                        public cStaticMotion,
                        public cWipeOutMotion,
                        public cWipeOutRecoverMotion,
                        public cVoidControl,
                        public cBumpControl,
                        public cCruiseControl,
                        public cChangeFakieControl,
                        public cFakieCruiseControl,
                        public cFinishLineControl,
                        public cGate2BaseControl,
                        public cGateAnticipateControl,
                        public cGateLaunchControl,
                        public cJumpControl,
                        public cLandHardControl,
                        public cLandNormalControl,
                        public cNaturalAirControl,
                        public cPrewindControl,
                        public cRailSlideControl,
                        public cSpinControl,
                        public cSitAndWaitControl,
                        public cGetupFromSitControl,
                        public cWipeOutControl,
                        public cWipeOutRecoverControl,
                        public cLessonWaitControl,
                        public cResetWaitControl,
                        public cBxSortObjNode {
public:
    // The default bucket only serves cPlayer and cComputer until their own constructors are declared.
    cBoarderHandler(short bucket = 0);
    virtual void render() { renderEffects(); }
    virtual void update()
    {
        // Retail calls the rider's own update directly, not through the vtable.
        cBoarder::update();
    }
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void _setMotionState(int state);
    void _setControlState(eControlState state);
    void loseMotionState(int next);
    void gainMotionState(int previous);
    void loseControlState(eControlState next);
    void gainControlState(eControlState previous);
    void resolveMotion();
    void updateControl(const tControlCmd& cmd);
    // Descriptive name: draws what goes with the rider: the trails, the displays above him and his shadow.
    void renderEffects();
    // Descriptive name: hands a trail to the rider's sprays.
    void addTrail(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    // Descriptive name: hands a landing to the rider's sprays.
    void addLanding(float speed);
};

// The rider's members that need the whole of cBoarderHandler: retail has their copies in front of its own.
inline void cBoarder::setMotionState(int arg)
{
    Unknown5AE0->_setMotionState(arg);
}

inline void cBoarder::setControlState(eControlState state)
{
    Unknown5AE0->_setControlState(state);
}

void func_00106DC0(cBoarder* rider); // empty

#endif /* AI_BOARDERHANDLER_H */
