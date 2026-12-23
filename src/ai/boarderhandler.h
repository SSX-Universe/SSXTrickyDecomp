// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERHANDLER_H
#define AI_BOARDERHANDLER_H
#pragma interface

#include "ai/ai.h"
#include "render/ps2graphicsman.h"

class cAIUnknown3E0;
class cUnknown1C8C38;
class cAIUnknown3E4;
class cAIUnknown3E8;

// The rider's motion and control classes (all RTTI names, from the type-info functions at 0x120998-0x1239D0).
// cBoarderHandler derives from every one of them, and each has the rider as a virtual base, as SSX 3's motion and
// control classes have cRider: the pointer to the shared rider comes after the class's own state. The offsets in the
// comments are the ones in the class; the handler's offset of each is in its type-info record at 0x3677D8.

// Descriptive name: a quaternion, real part first (the product is func_001230F0). Size 0x10.
struct tBoarderQuaternion {
    tBoarderQuaternion() {}
    tBoarderQuaternion(float w, float x, float y, float z);

    /* 0x0 */ float W;
    /* 0x4 */ float X;
    /* 0x8 */ float Y;
    /* 0xC */ float Z;
};
tBoarderQuaternion func_001230F0(const tBoarderQuaternion& a, const tBoarderQuaternion& b);
t3Vector func_00123208(const t3vect& v, float scale);

// The saved states start with the size and marker of cReplayRecordHeader (their RTTI base).
class cAirMotionState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[0x18];
};

class cGroundMotionState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cRailSlideMotionState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[8];
};

// How a wipe-out starts (unnamed).
struct tAIUnknownWipeOut {
    /* 0x00 */ t4Vector Unknown00;
    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ t4Vector Velocity;
    /* 0x30 */ float Unknown30;
};

class cWipeoutMotionState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ float Unknown08; // over 0.1 the slide sound is silent
    /* 0x0C */ char Unknown0C[0x14];
    /* 0x20 */ tAIUnknownWipeOut WipeOut;
};

class cWipeOutRecoverMotionState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cBumpControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[8];
};

class cCruiseControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[0xC];
};

class cFinishLineControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[8];
};

class cResetWaitControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14;
};

class cLessonWaitControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cGateAnticipateControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[0xC];
};

class cLandNormalControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cNaturalAirControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cPrewindControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cRailSlideControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ char Unknown0C[8];
};

class cSpinControlState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[0x24];
    /* 0x2C */ float Unknown76C; // radians a second; its handler offset, as the rider has an Unknown2C
    /* 0x30 */ float Unknown770; // the same for the other axis
    /* 0x34 */ char Unknown34[0x3C];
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
    void func_00135EB8();
    void func_00136148();
    void func_00136370();
    void func_00136C48(tBoarderRenderMatrix* out);
    void func_00136E38(tBoarderRenderMatrix* out);

    /* 0x000 */ // cBoarder virtual base pointer
    /* 0x004 */ int Unknown004;
    /* 0x008 */ cUnknown1C8C38* Unknown008; // the shadow (0x180 bytes)
    /* 0x00C */ tBoarderValue Unknown00C;
    /* 0x020 */ tBoarderRenderRecord Unknown020;
    /* 0x200 */ tBoarderRenderRecord Unknown200;
    /* 0x3E0 */ cAIUnknown3E0* Unknown3E0; // the rider's effects (0xC360 bytes)
    /* 0x3E4 */ cAIUnknown3E4* Unknown3E4; // the player's indicator (0x260 bytes)
    /* 0x3E8 */ cAIUnknown3E8* Unknown3E8; // 0x150 bytes
    /* 0x3EC */ int Unknown3EC; // set while the two particle systems below run
    /* 0x3F0 */ int Unknown3F0;
    /* 0x3F4 */ int Unknown3F4;
    /* 0x3F8 */ int Unknown3F8;
    /* 0x3FC */ int Unknown3FC;
    /* 0x400 */ tBoarderRenderVector Unknown400;
    /* 0x410 */ tBoarderRenderVector Unknown410[3];
    /* 0x440 */ tBoarderRenderVector Unknown440[3];
    /* 0x470 */ tBoarderRenderVector Unknown470;
};

// Handler offset 0x480 (motion state 1). Size 0x30.
class cAirMotion : public cAirMotionState, virtual public cBoarder {
};

// 0x4B0 (motion state 2). Size 0x10.
class cGroundMotion : public cGroundMotionState, virtual public cBoarder {
};

// 0x4C0 (motion state 3). Size 0x20.
class cRailSlideMotion : public cRailSlideMotionState, virtual public cBoarder {
};

// 0x4E0 (motion state 4). Size 0x10.
class cStaticMotion : virtual public cBoarder {
};

// The object at 0x70 of cWipeOutMotion (unnamed; its constructor is func_001537D0).
class cAIUnknown560 {
public:
    cAIUnknown560();

    /* 0x00 */ t4Vector Unknown00;
    /* 0x10 */ char Unknown10[0x80];
};

// 0x4F0 (motion state 5). Size 0x100.
class cWipeOutMotion : public cWipeoutMotionState, virtual public cBoarder {
public:
    /* 0x64 */ char Unknown64[0xC];
    /* 0x70 */ cAIUnknown560 Unknown70;
};

// 0x5F0 (motion state 6). Size 0x10.
class cWipeOutRecoverMotion : public cWipeOutRecoverMotionState, virtual public cBoarder {
};

// 0x600 (control state 1). Size 0x10.
class cVoidControl : virtual public cBoarder {
};

// 0x610 (control state 2). Size 0x20.
class cBumpControl : public cBumpControlState, virtual public cBoarder {
};

// 0x630 (control state 3). Size 0x20.
class cCruiseControl : public cCruiseControlState, virtual public cBoarder {
};

// 0x650 (control state 4). Size 0x10.
class cChangeFakieControl : virtual public cBoarder {
};

// 0x660 (control state 5). Size 0x10.
class cFakieCruiseControl : virtual public cBoarder {
};

// 0x670 (control state 6). Size 0x20.
class cFinishLineControl : public cFinishLineControlState, virtual public cBoarder {
public:
    int func_001065C8();
    int func_001065F0();
};

// 0x690 (control state 7). Size 0x10.
class cGate2BaseControl : virtual public cBoarder {
public:
    void func_00105D80(int previous);
};

// 0x6A0 (control state 8). Size 0x20.
class cGateAnticipateControl : public cGateAnticipateControlState, virtual public cBoarder {
};

// 0x6C0 (control state 9). Size 0x10.
class cGateLaunchControl : virtual public cBoarder {
};

// 0x6D0 (control state 10). Size 0x10.
class cJumpControl : virtual public cBoarder {
};

// 0x6E0 (control state 11). Size 0x10.
class cLandHardControl : virtual public cBoarder {
};

// 0x6F0 (control state 12). Size 0x10.
class cLandNormalControl : public cLandNormalControlState, virtual public cBoarder {
};

// 0x700 (control state 13). Size 0x10.
class cNaturalAirControl : public cNaturalAirControlState, virtual public cBoarder {
};

// 0x710 (control state 14). Size 0x10.
class cPrewindControl : public cPrewindControlState, virtual public cBoarder {
public:
    void func_001055F0();
};

// 0x720 (control state 15). Size 0x20.
class cRailSlideControl : public cRailSlideControlState, virtual public cBoarder {
public:
    void func_00107628();
};

// 0x740 (control state 16). Size 0x80.
class cSpinControl : public cSpinControlState, virtual public cBoarder {
public:
    void func_00102800();
};

// 0x7C0 (control state 17). Size 0x10.
class cSitAndWaitControl : virtual public cBoarder {
public:
    void func_00105BC0(int arg);
};

// 0x7D0 (control state 18). Size 0x10.
class cGetupFromSitControl : virtual public cBoarder {
public:
    void func_00105C60(int arg);
};

// 0x7E0 (control state 19). Size 0x10.
class cWipeOutControl : virtual public cBoarder {
};

// 0x7F0 (control state 20). Size 0x10.
class cWipeOutRecoverControl : virtual public cBoarder {
};

// 0x800 (control state 21). Size 0x10.
class cLessonWaitControl : public cLessonWaitControlState, virtual public cBoarder {
};

// 0x810 (control state 22). Size 0x20.
class cResetWaitControl : public cResetWaitControlState, virtual public cBoarder {
};

// The rider's handler (RTTI name; type-info function 0x11F628, vtable 0x3661F0; cPlayer and cComputer derive from it).
// Its type-info record at 0x3677D8 lists the bases with their offsets; the last one, the bucket node, is at 0x82C.
// Its counterpart in SSX 3 is cRiderHandler. Size 0x860 without the rider.
class cBoarderHandler : public cBoarderRender,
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
    virtual ~cBoarderHandler();
    virtual void update();
    virtual void func_0017DF00();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_0011C648(int state);
    void func_0011C7D8(int state);
    void func_0011C6B0(int next);
    void func_0011C710(int previous);
    void func_0011C840(int next);
    void func_0011C8E8(int previous);
    void func_0011C770();
    void func_0011C9A0(int arg);
    void func_001364D0();
    void func_00136E70(int arg, const t4Vector& a, const t4Vector& b);
    void func_00136E90();
    tBoarderRenderVector* func_00136FF0(int index);
    tBoarderRenderVector* func_00137000(int index);
    tBoarderRenderVector* func_00137010();
    tBoarderRenderVector* func_00137018();
    void func_00137020();
};

#endif /* AI_BOARDERHANDLER_H */
