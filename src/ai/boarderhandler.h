// Descriptive file name (the real one isn't known).
#ifndef AI_BOARDERHANDLER_H
#define AI_BOARDERHANDLER_H
#pragma interface

#include "ai/ai.h"

class cAIUnknown3E0;

// The rider's motion and control classes (all RTTI names, from the type-info functions at 0x120998-0x1239D0).
// cBoarderHandler derives from every one of them, and each has the rider as a virtual base, as SSX 3's motion and
// control classes have cRider: the pointer to the shared rider comes after the class's own state. The offsets in the
// comments are the ones in the class; the handler's offset of each is in its type-info record at 0x3677D8.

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

class cWipeoutMotionState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[0x58];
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
    /* 0x08 */ char Unknown08[0x68];
};

// Paired records at 0x20 and 0x200 of the rider handler. Size 0x1E0.
// descriptive name
struct tBoarderRenderRecord {
    void clear()
    {
        Unknown1C4 = 0;
        Unknown1C0 = 0;
    }

    /* 0x000 */ char Unknown000[0x1C0];
    /* 0x1C0 */ int Unknown1C0;
    /* 0x1C4 */ int Unknown1C4;
    /* 0x1C8 */ char Unknown1C8[0x18];
};

// descriptive name
struct tBoarderRenderVector {
    /* 0x00 */ float Values[4];
};

// The rider's drawing side (RTTI name, type-info function 0x137040, vtable 0x369B20). Size 0x480.
class cBoarderRender : virtual public cBoarder {
public:
    cBoarderRender();
    virtual ~cBoarderRender();
    virtual void update();

    /* 0x000 */ // cBoarder virtual base pointer
    /* 0x004 */ char Unknown004[0x1C];
    /* 0x020 */ tBoarderRenderRecord Unknown020[2];
    /* 0x3E0 */ cAIUnknown3E0* Unknown3E0; // the rider's effects (0xC360 bytes)
    /* 0x3E4 */ char Unknown3E4[0x1C];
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

// 0x4F0 (motion state 5). Size 0x100.
class cWipeOutMotion : public cWipeoutMotionState, virtual public cBoarder {
public:
    /* 0x64 */ char Unknown64[0x9C];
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
};

// 0x720 (control state 15). Size 0x20.
class cRailSlideControl : public cRailSlideControlState, virtual public cBoarder {
};

// 0x740 (control state 16). Size 0x80.
class cSpinControl : public cSpinControlState, virtual public cBoarder {
};

// 0x7C0 (control state 17). Size 0x10.
class cSitAndWaitControl : virtual public cBoarder {
};

// 0x7D0 (control state 18). Size 0x10.
class cGetupFromSitControl : virtual public cBoarder {
};

// 0x7E0 (control state 19). Size 0x10.
class cWipeOutControl : virtual public cBoarder {
};

// 0x7F0 (control state 20). Size 0x10. Its RTTI name is cWipeOutRecoverControl (type-info function 0x120998), which
// ai/ai.h still uses for another class, the AI's object at 0x124.
class cBoarderUnknown7F0 : virtual public cBoarder {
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
                        public cBoarderUnknown7F0,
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
    void func_0011C6B0();
    void func_0011C710(int previous);
    void func_0011C840();
    void func_0011C8E8(int previous);
    void func_0011C770();
    void func_0011C9A0();
    void func_001364D0();
    void func_00136E38(t4Matrix* out);
    void func_00136E90();
    tBoarderRenderVector* func_00136FF0(int index);
    tBoarderRenderVector* func_00137000(int index);
    tBoarderRenderVector* func_00137010();
    tBoarderRenderVector* func_00137018();
    void func_00137020();
};

#endif /* AI_BOARDERHANDLER_H */
