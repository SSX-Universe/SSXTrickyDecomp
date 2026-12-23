#include "common.h"
#include "object/railmannode.h"
#include "string.h"
#include "ai/aiworld.h"
#include "bx/appman.h"
#include "realmem.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "render/ps2graphicsman.h"
#include "ui/overlaycolours.h"

extern int D_0032DE88; // the current track number
extern int D_0031D498[];
int bxStringHash(char* name);
#endif

#ifdef SKIP_ASM
static inline bool isNodeType(const cBxTypeObjNode* node, int type) { return node->ObjNodeType == type; }
#endif

#ifdef SKIP_ASM
// The texture a flip starts at: the one the script names, or a random one from first up (descriptive name).
static inline int startTexture(int id, float first)
{
    if (id < first) {
        return EA::Math::floatToInt(EA::Math::fCeil(frand(first, first + 8.0f)));
    }
    return id;
}
#endif

#ifdef SKIP_ASM
// Frees a slot of the table of scrolled models (descriptive name).
static inline void freeModelSlot(int slot)
{
    D_0031D938[slot].Unknown8 = 1;
    D_0031D938[slot].Model = 0;
    D_0031D938[slot].Count = 0;
}

#endif

#ifdef SKIP_ASM
// How many riders the race has (descriptive name).
static inline int numRiders() { return D_00337C58->Unknown730->Unknown1C->Unknown88; }

// The position and the angles a camera animation's frame holds (descriptive names).
static inline t4Vector framePosition(const cCamAnimFrame& frame)
{
    return t4Vector(frame.Vals[0], frame.Vals[1], frame.Vals[2], 1.0f);
}
static inline t3Vector frameAngles(const cCamAnimFrame& frame)
{
    return t3Vector(frame.Vals[3], frame.Vals[4], frame.Vals[5]);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cRollerNode);
#ifdef SKIP_ASM
cRollerNode::~cRollerNode()
{
    D_00337C58->Unknown730->Unknown30->func_0014FB38(&Unknown2C0);
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags = Instance->m_iFlags | (Instance->m_iFlags >> 16) | 2;
}
#endif

INCLUDE_ASM("object/railmannode", func_0013E140);

INCLUDE_ASM("object/railmannode", func_0013E6A0);

INCLUDE_ASM("object/railmannode", expire__11cRollerNodeb);
#ifdef SKIP_ASM
void cRollerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    func_0013B7C8();
}
#endif

INCLUDE_ASM("object/railmannode", func_0013E8A8);

INCLUDE_ASM("object/railmannode", func_0013ED30);

INCLUDE_ASM("object/railmannode", func_0013EDA8);

INCLUDE_ASM("object/railmannode", func_0013F330);

INCLUDE_ASM("object/railmannode", func_0013F448);

INCLUDE_ASM("object/railmannode", func_0013F5C8);

INCLUDE_ASM("object/railmannode", func_0013F9F8);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cRollerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRollerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cRollerNodeState* state = this;
    state->StateSize = sizeof(cRollerNodeState);
    state->StateMarker = 0xDEADBF05;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRollerNodeState));
    func_00154480(data);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceData);
#ifdef SKIP_ASM
// 66.7%, see doc/problematic_functions.md
cDebounceNode::cDebounceNode(const int bucket, tInstanceRecord* inst, const tMakeDebounceData* data)
    : cControllerNode(bucket, 2, inst)
{
    Life = EA::Math::floatToInt(data->Time * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __13cDebounceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDebounceNode::cDebounceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Life), 4);
}
#endif

INCLUDE_ASM("object/railmannode", update__13cDebounceNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
void cDebounceNode::update()
{
    if (Life > 0 && --Life == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__13cDebounceNode);
#ifdef SKIP_ASM
void cDebounceNode::loseFocus()
{
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__13cDebounceNodeb);
#ifdef SKIP_ASM
void cDebounceNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (Life >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cDebounceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cDebounceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Life), 4);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP15tInstanceRecordP14tMakeTimerData);
#ifdef SKIP_ASM
// 45.4%, see doc/problematic_functions.md
cTimerNode::cTimerNode(const int bucket, tInstanceRecord* inst, tMakeTimerData* data)
    : cControllerNode(bucket, 8, inst)
{
    StateUnknown08 = EA::Math::floatToInt(data->Unknown0C * 60.0f);
    StateUnknown0C = EA::Math::floatToInt(data->Unknown10 * 60.0f);
}
#endif

INCLUDE_ASM("object/railmannode", __10cTimerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTimerNode::cTimerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTimerNodeState*>(this)), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", func_0013FEA0);

INCLUDE_ASM("object/railmannode", loseFocus__10cTimerNode);
#ifdef SKIP_ASM
void cTimerNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__10cTimerNodeb);
#ifdef SKIP_ASM
void cTimerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cTimerNodeif);
#ifdef SKIP_ASM
// 88.2%, see doc/problematic_functions.md
void cTimerNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown0C = EA::Math::floatToInt(arg * 60.0f);
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cTimerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTimerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTimerNodeState* state = this;
    state->StateSize = sizeof(cTimerNodeState);
    state->StateMarker = 0xDEADBF21;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTimerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP15tInstanceRecordP13tMakeRailData);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, tInstanceRecord* inst, tMakeRailData* data) : cControllerNode(bucket, 9, inst)
{
    StateRail = data->Rail;
    StateTime = EA::Math::floatToInt(data->Time * 60.0f);
    unsigned int flags = Instance->m_iFlags;
    flags = (flags & ~2u) | 4;
    flags = (flags & ~0x20u) | 0x40;
    bool enable = data->Enable != 0;
    StateEnable = enable;
    Instance->m_iFlags = flags;
    if (enable) {
        func_001403C0();
    } else {
        func_00140400();
    }
}
#endif

INCLUDE_ASM("object/railmannode", __9cRailNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRailNode::cRailNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRailNodeState*>(this)), sizeof(cRailNodeState));
    if (StateEnable) {
        func_001403C0();
    } else {
        func_00140400();
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cRailNode);
#ifdef SKIP_ASM
cRailNode::~cRailNode()
{
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    if (StateRail != -1) {
        tRailResource* rail = func_002609B0(&D_00346488, StateRail);
        unsigned int flags = rail->Flags;
        rail->Flags = (flags & 0xFFFF0000) | (flags >> 16);
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__9cRailNode);
#ifdef SKIP_ASM
// Expires the node once its time has run out.
void cRailNode::update()
{
    if (StateTime > 0 && --StateTime == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::loseFocus()
{
    if (StateTime >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", expire__9cRailNodeb);
#ifdef SKIP_ASM
void cRailNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateTime >= 0) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__9cRailNodeif);
#ifdef SKIP_ASM
void cRailNode::signal(int signal, float arg)
{
    if (signal == 0) {
        func_00140400();
    } else if (signal == 1) {
        func_001403C0();
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001403C0__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::func_001403C0()
{
    if (StateRail != -1) {
        func_002609B0(&D_00346488, StateRail)->Flags |= 1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00140400__9cRailNode);
#ifdef SKIP_ASM
void cRailNode::func_00140400()
{
    if (StateRail != -1) {
        func_002609B0(&D_00346488, StateRail)->Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cRailNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cRailNodeState* state = this;
    state->StateSize = sizeof(cRailNodeState);
    state->StateMarker = 0xDEADBF13;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRailNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData);
#ifdef SKIP_ASM
// 33.9%, see doc/problematic_functions.md
cBoostNode::cBoostNode(const int bucket, const int type, tInstanceRecord* inst, tMakeBoostData* data)
    : cControllerNode(bucket, type, inst)
{
    Type = data->Type;
    BoostTime = EA::Math::floatToInt(data->BoostTime * 60.0f);
    Time = Type == 1 ? BoostTime : 0;
    Boost = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    Unknown70.setOwner(this);
    MaxSpeed = data->MaxSpeed * 100.0f;
    Drag = data->Drag;
    Unknown70.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __10cBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBoostNode::cBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBoostNodeState*>(this)), sizeof(cBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cBoostNode);
#ifdef SKIP_ASM
cBoostNode::~cBoostNode()
{
    D_00337C58->Unknown730->Unknown30->func_0014FB38(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", func_00140688);

INCLUDE_ASM("object/railmannode", func_00140838__10cBoostNodeP8cBoarder);
#ifdef SKIP_ASM
// Pushes a rider until it moves at the node's top speed along the push.
void cBoostNode::func_00140838(cBoarder* rider)
{
    t4Vector& velocity = static_cast<t4Vector&>(rider->Unknown150);
    float speed = MaxSpeed - velocity * Boost;
    if (speed > 0.0f) {
        t4Vector push = Boost * (speed * Drag * (1.0f / 60.0f));
        velocity += push;
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__10cBoostNodeif);
#ifdef SKIP_ASM
// Signal 1 restarts the boost timer.
void cBoostNode::signal(int signal, float arg)
{
    if (signal == 1) {
        Time = BoostTime;
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cBoostNodeState* state = this;
    state->StateSize = sizeof(cBoostNodeState);
    state->StateMarker = 0xDEADBEFA;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP15tInstanceRecordP17tMakeLapBoostData);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, tInstanceRecord* inst, tMakeLapBoostData* data)
    : cControllerNode(bucket, 15, inst)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    StateUnknown20 = data->Unknown10 * 100.0f;
    StateUnknown24 = data->Unknown0C;
    for (int i = 0; i < numRiders(); i++) {
        StateUnknown28[i] = D_00337C58->Unknown730->func_001814A8(i)->Unknown114;
        StateUnknown34[i] = 0;
    }
    Unknown70.setOwner(this);
    Unknown70.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __13cLapBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cLapBoostNode::cLapBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cLapBoostNodeState*>(this)), sizeof(cLapBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cLapBoostNode);
#ifdef SKIP_ASM
cLapBoostNode::~cLapBoostNode()
{
    D_00337C58->Unknown730->Unknown30->func_0014FB38(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", func_00140B90);

void func_00141188()
{
}

void func_00141190()
{
}

INCLUDE_ASM("object/railmannode", expire__13cLapBoostNodeb);
#ifdef SKIP_ASM
void cLapBoostNode::expire(const bool runscript)
{
    if (runscript) {
        runExpireScript();
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cLapBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cLapBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cLapBoostNodeState* state = this;
    state->StateSize = sizeof(cLapBoostNodeState);
    state->StateMarker = 0xDEADBF0D;
    data->write(reinterpret_cast<const char*>(state), sizeof(cLapBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP15tInstanceRecordP20tMakeRandomBoostData);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, tInstanceRecord* inst, tMakeRandomBoostData* data)
    : cBoostNode(bucket, 0x10, inst, data)
{
    StateUnknown10 = t4Vector(data->X, data->Y, data->Z, 0.0f);
    MEM_fill(StateUnknown80, 0, 6);
    for (int i = 0; i < 6; i++) {
        StateUnknown20[i] = t4Vector(1e10f, 1e10f, 1e10f, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __16cRandomBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRandomBoostNode::cRandomBoostNode(const int bucket, cBxReplayFrame* data) : cBoostNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRandomBoostNodeState*>(this)), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", func_00141360);

INCLUDE_ASM("object/railmannode", func_001415A0__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::func_001415A0()
{
    MEM_fill(StateUnknown80, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", func_001415B0__16cRandomBoostNode);
#ifdef SKIP_ASM
void cRandomBoostNode::func_001415B0()
{
    if (Time <= 0) {
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
            if (StateUnknown80[i] == 0) {
                (StateUnknown20 + i)->Vector.X = 1e10f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__16cRandomBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandomBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoostNode::writeToReplayFrame(data);
    cRandomBoostNodeState* state = this;
    state->StateSize = sizeof(cRandomBoostNodeState);
    state->StateMarker = 0xDEADBF16;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRandomBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTubeEndBoostNodeiP15tInstanceRecordP21tMakeTubeEndBoostData);
#ifdef SKIP_ASM
cTubeEndBoostNode::cTubeEndBoostNode(const int bucket, tInstanceRecord* inst, tMakeTubeEndBoostData* data)
    : cBoostNode(bucket, 0x18, inst, data)
{
    StateUnknown10[0] = t4Vector(data->Unknown28[0], data->Unknown28[1], data->Unknown28[2], 0.0f);
    StateUnknown10[1] = t4Vector(data->Unknown28[3], data->Unknown28[4], data->Unknown28[5], 0.0f);
    StateUnknown10[2] = t4Vector(data->Unknown28[6], data->Unknown28[7], data->Unknown28[8], 0.0f);
    StateUnknownA0[0] = data->Unknown28[9] * 100.0f;
    StateUnknownA0[1] = data->Unknown28[10] * 100.0f;
    StateUnknownA0[2] = data->Unknown28[11] * 100.0f;
    MEM_fill(StateUnknownAC, 0, 6);
    for (int i = 0; i < 6; i++) {
        StateUnknown40[i] = t4Vector(1e10f, 1e10f, 1e10f, 0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __17cTubeEndBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTubeEndBoostNode::cTubeEndBoostNode(const int bucket, cBxReplayFrame* data) : cBoostNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTubeEndBoostNodeState*>(this)), sizeof(cTubeEndBoostNodeState));
    data->read(reinterpret_cast<char*>(D_0031D338), sizeof(D_0031D338));
}
#endif

INCLUDE_ASM("object/railmannode", func_001418A8);

INCLUDE_ASM("object/railmannode", func_001419F8__17cTubeEndBoostNode);
#ifdef SKIP_ASM
void cTubeEndBoostNode::func_001419F8()
{
    MEM_fill(StateUnknownAC, 0, 6);
}
#endif

INCLUDE_ASM("object/railmannode", func_00141A08__17cTubeEndBoostNode);
#ifdef SKIP_ASM
// 96.6%, see doc/problematic_functions.md
void cTubeEndBoostNode::func_00141A08()
{
    if (Time <= 0) {
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
            if (StateUnknownAC[i] == 0) {
                (StateUnknown40 + i)->Vector.X = 1e10f;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTubeEndBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTubeEndBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoostNode::writeToReplayFrame(data);
    cTubeEndBoostNodeState* state = this;
    state->StateSize = sizeof(cTubeEndBoostNodeState);
    state->StateMarker = 0xDEADBF29;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTubeEndBoostNodeState));
    data->write(reinterpret_cast<char*>(D_0031D338), sizeof(D_0031D338));
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP15tInstanceRecordP15tMakeZBoostData);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, tInstanceRecord* inst, tMakeZBoostData* data) : cControllerNode(bucket, 0x12, inst)
{
    StateUnknown10 = t4Vector(data->BoostX, data->BoostY, data->BoostZ, 0.0f);
    StateMaxSpeed = data->MaxSpeed * 100.0f;
    StateDrag = data->Drag;
    StateUnknown2C = data->Unknown20;
    StateUnknown30 = data->Unknown24;
    MEM_fill(StateUnknown34, 0, 6);
    Unknown70.setOwner(this);
    Unknown70.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", __11cZBoostNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cZBoostNode::cZBoostNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cZBoostNodeState*>(this)), sizeof(cZBoostNodeState));
    Unknown70.setOwner(this);
    Unknown70.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cZBoostNode);
#ifdef SKIP_ASM
cZBoostNode::~cZBoostNode()
{
    D_00337C58->Unknown730->Unknown30->func_0014FB38(&Unknown70);
}
#endif

INCLUDE_ASM("object/railmannode", func_00141CD8);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cZBoostNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cZBoostNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cZBoostNodeState* state = this;
    state->StateSize = sizeof(cZBoostNodeState);
    state->StateMarker = 0xDEADBF26;
    data->write(reinterpret_cast<const char*>(state), sizeof(cZBoostNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData);
#ifdef SKIP_ASM
// 55.4%, see doc/problematic_functions.md
cUVScrollNode::cUVScrollNode(const int bucket, const int type, tInstanceRecord* inst, tMakeUVScrollData* data)
    : cControllerNode(bucket, type, inst)
{
    Unknown50 = data;
    StateUnknown0C = EA::Math::floatToInt(data->Unknown20 * 60.0f);
    UVOffset.Unknown0 = 0;
    UVOffset.Unknown4 = 0;
    Unknown64 = 0;
    TimeOn = data->TimeOn;
    StateUnknown08 = data->Unknown0C;
    TimeOff = data->TimeOff;
    StateUnknown18 = 0;
    StateUnknown1C = 1;
    StateUnknown20 = 30;
    func_001421A8();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    func_00142220();
}
#endif

INCLUDE_ASM("object/railmannode", __13cUVScrollNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollNode::cUVScrollNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollNodeState*>(this)), sizeof(cUVScrollNodeState));
    Unknown50 = reinterpret_cast<tMakeUVScrollData*>(func_00192EF8(data, data));
    func_001421A8();
    func_00142220();
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cUVScrollNode);
#ifdef SKIP_ASM
cUVScrollNode::~cUVScrollNode()
{
    if (Unknown68 >= 0) {
        D_0031D938[Unknown68].Count--;
        if (D_0031D938[Unknown68].Count <= 0) {
            freeModelSlot(Unknown68);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001421A8__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::func_001421A8()
{
    tMakeUVScrollData* data = Unknown50;
    ScrollU = data->ScrollU;
    ScrollV = data->ScrollV;
    TimeOn = data->TimeOn;
    TimeOff = data->TimeOff;
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    Unknown64 = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Data) {
            Unknown64 += mesh->Data->Unknown20;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00142220__13cUVScrollNode);
#ifdef SKIP_ASM
void cUVScrollNode::func_00142220()
{
    Unknown68 = -1;
    for (int i = 0; i < 128; i++) {
        tModelRecord* model = D_0031D938[i].Model;
        if (model) {
            if (model == Instance->m_Model) {
                Unknown68 = i;
                break;
            }
        } else if (Unknown68 < 0) {
            Unknown68 = i;
        }
    }
    if (Unknown68 >= 0) {
        D_0031D938[Unknown68].Model = Instance->m_Model;
        D_0031D938[Unknown68].Count++;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001422E0);

INCLUDE_ASM("object/railmannode", func_0013B798__13cUVScrollNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
void cUVScrollNode::func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (StateUnknown20 <= 0) {
        func_0013AAF8(rider, start, end);
        StateUnknown20 = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0017DF00__13cUVScrollNode);
#ifdef SKIP_ASM
// Draws the instance with its scrolled UVs; only the first node of a model scrolls it each frame.
void cUVScrollNode::func_0017DF00()
{
    const tModelRecord* model = Instance->m_Model;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    tUnknownVec2 offsets[24];
    const tUnknownVec2* scroll = offsets;
    for (int i = 0; i < Unknown64; i++) {
        offsets[i] = UVOffset;
    }
    if (Unknown68 >= 0) {
        int drawn = D_0031D938[Unknown68].Unknown8;
        D_0031D938[Unknown68].Unknown8 = 1;
        if (drawn) {
            scroll = 0;
        }
    }
    graphics->RenderModel(reinterpret_cast<const tInstanceRecord*>(model), Instance->m_MaterialBlock,
                          Instance->m_fmTransform, &Instance->Unknown40, 0, reinterpret_cast<int>(scroll));
}
#endif

INCLUDE_ASM("object/railmannode", func_001427B8__13cUVScrollNodeP27tTexFlipMaterialBlockRecordi);
#ifdef SKIP_ASM
// The same with a texture flip's materials, and only when the instance is in view.
void cUVScrollNode::func_001427B8(tTexFlipMaterialBlockRecord* materials, int flag)
{
    const tModelRecord* model = Instance->m_Model;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    tUnknownVec2 offsets[24];
    const tUnknownVec2* scroll = offsets;
    for (int i = 0; i < Unknown64; i++) {
        offsets[i] = UVOffset;
    }
    if (Unknown68 >= 0) {
        int drawn = D_0031D938[Unknown68].Unknown8;
        D_0031D938[Unknown68].Unknown8 = 1;
        if (drawn) {
            scroll = 0;
        }
    }
    if (graphics->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        graphics->RenderModel(reinterpret_cast<const tInstanceRecord*>(model),
                              reinterpret_cast<const tMaterialBlockRecord*>(materials), Instance->m_fmTransform,
                              &Instance->Unknown40, 0, reinterpret_cast<int>(scroll));
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cUVScrollNodeif);
#ifdef SKIP_ASM
// The signals set the scroll speed (1, 2), the on and off times (3, 4) and the offset (5, 6); values out of
// range are ignored.
void cUVScrollNode::signal(int signal, float arg)
{
    if (signal == 1 || signal == 2) {
        if (arg >= -1.0f && arg <= 1.0f) {
            if (signal == 1) {
                ScrollU = arg;
            } else {
                ScrollV = arg;
            }
        }
    } else if (signal == 3 || signal == 4) {
        if (arg >= 0.0f && arg <= 60.0f) {
            if (signal == 3) {
                TimeOn = arg;
            } else {
                TimeOff = arg;
            }
        }
    } else if (signal == 5 || signal == 6) {
        if (arg >= -4.0f && arg <= 4.0f) {
            if (signal == 5) {
                UVOffset.Unknown0 = arg;
            } else {
                UVOffset.Unknown4 = arg;
            }
        }
    }
    if (signal < 1 || signal > 6) {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cUVScrollNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cUVScrollNodeState* state = this;
    state->StateSize = sizeof(cUVScrollNodeState);
    state->StateMarker = 0xDEADBF22;
    data->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollNodeState));
    func_00193020(data, reinterpret_cast<char*>(Unknown50), data);
}
#endif

INCLUDE_ASM("object/railmannode", __8cTexFlip);
#ifdef SKIP_ASM
cTexFlip::cTexFlip()
{
    Instance = 0;
    TexIndex = 0;
    NumMaterials = 0;
    NumTexFlipMaterials = 0;
}
#endif

INCLUDE_ASM("object/railmannode", func_00142AF0__8cTexFlipP15tInstanceRecordi);
#ifdef SKIP_ASM
// 92.2%, see doc/problematic_functions.md
void cTexFlip::func_00142AF0(tInstanceRecord* inst, int texIndex)
{
    Instance = inst;
    NumMaterials = inst->m_MaterialBlock->NumMaterials;
    int i;
    for (i = 0; i < NumMaterials; i++) {
        if (Instance->m_MaterialBlock->Materials[i]->TextureFlip) {
            NumTexFlipMaterials = Instance->m_MaterialBlock->Materials[i]->TextureFlip->NumTextures;
            break;
        }
    }
    func_00142C78(texIndex);
    MEM_fill(&MaterialBlock, 0, sizeof(MaterialBlock));
    MaterialBlock.NumMaterials = NumMaterials;
    for (i = 0; i < NumMaterials; i++) {
        tMaterialRecord* material = Instance->m_MaterialBlock->Materials[i];
        if (material->TextureFlip) {
            tMaterialRecord* record = &MaterialBlock.MaterialRecords[i];
            MaterialBlock.Materials[i] = record;
            record->Unknown40 = material->Unknown40;
            short* unknown = MaterialBlock.MaterialRecords[0].Unknown02; // retail always writes the first record's
            for (int j = 0; j < 3; j++) {
                *unknown++ = -1;
            }
            MaterialBlock.MaterialRecords[i].Texture = material->TextureFlip->Textures[TexIndex].Texture;
        } else {
            MaterialBlock.Materials[i] = material;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00142C78__8cTexFlipi);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
// Picks the texture to show: a negative index is a random one, then it is kept inside the flip's textures.
void cTexFlip::func_00142C78(int index)
{
    if (index < 0) {
        if (NumTexFlipMaterials >= 3) {
            index = EA::Math::floatToInt(EA::Math::fCeil(frand(1.0f, static_cast<float>(NumTexFlipMaterials))));
        } else {
            index = 1;
        }
    }
    if (index >= NumTexFlipMaterials) {
        index = NumTexFlipMaterials - 1;
    }
    TexIndex = index;
}
#endif

INCLUDE_ASM("object/railmannode", setupMaterialRecords__8cTexFlip);
#ifdef SKIP_ASM
// Gives each animated material copy the current texture of its flip.
void cTexFlip::setupMaterialRecords()
{
    for (int i = 0; i < NumMaterials; i++) {
        tTextureFlipRecord* flip = Instance->m_MaterialBlock->Materials[i]->TextureFlip;
        if (flip) {
            MaterialBlock.MaterialRecords[i].Texture = flip->Textures[TexIndex].Texture;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00142DA8__8cTexFlip);
#ifdef SKIP_ASM
// Draws the instance with this node's materials.
void cTexFlip::func_00142DA8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (graphics->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        setupMaterialRecords();
        graphics->RenderModel(reinterpret_cast<const tInstanceRecord*>(Instance->m_Model),
                              reinterpret_cast<const tMaterialBlockRecord*>(&MaterialBlock),
                              Instance->m_fmTransform, &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeTexFlipData* data)
    : cControllerNode(bucket, 0xB, inst)
{
    StateUnknown10 = 0;
    StateUnknown0C = EA::Math::floatToInt(data->Unknown18 * 60.0f);
    StateUnknown14 = data->Unknown14 * (1.0f / 60.0f);
    Unknown2D0 = 1;
    StateUnknown20 = data->Unknown10;
    StateUnknown08 = data->Unknown1C;
    StateUnknown18 = StateUnknown14;
    StateUnknown24 = 30;
    StateUnknown1C = startTexture(data->StartId, StateUnknown10);
    if (data->StartId == -2.0f) {
        StateUnknown28 = 1;
    } else {
        StateUnknown28 = 0;
    }
    Unknown58.func_00142AF0(Instance, StateUnknown1C);
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __12cTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTexFlipNode::cTexFlipNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTexFlipNodeState*>(this)), sizeof(cTexFlipNodeState));
    Unknown58.func_00142AF0(Instance, StateUnknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", func_001430B8);

INCLUDE_ASM("object/railmannode", func_0013B798__12cTexFlipNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
void cTexFlipNode::func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (StateUnknown24 <= 0) {
        func_0013AAF8(rider, start, end);
        StateUnknown24 = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001433B8__12cTexFlipNode);
#ifdef SKIP_ASM
void cTexFlipNode::func_001433B8()
{
    if (Unknown2D0) {
        Unknown58.func_00142DA8();
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cTexFlipNodeif);
#ifdef SKIP_ASM
void cTexFlipNode::signal(int signal, float arg)
{
    switch (signal) {
    case 1:
        StateUnknown14 = arg;
        break;
    case 2:
        if (arg >= 0.0f && arg < 9.0f) {
            StateUnknown1C = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown58.func_00142C78(StateUnknown1C);
        }
        break;
    case 3:
        StateUnknown1C++;
        if (StateUnknown1C >= Unknown58.getNumTextures()) {
            StateUnknown1C = 1;
        }
        Unknown58.func_00142C78(StateUnknown1C);
        break;
    case 4:
        Unknown2D0 = arg != 0.0f;
        break;
    default:
        cControllerNode::signal(signal, arg);
        break;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTexFlipNodeState* state = this;
    state->StateSize = sizeof(cTexFlipNodeState);
    state->StateMarker = 0xDEADBF1D;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", func_00143550);

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP15tInstanceRecordP14tMakeFenceDatabf);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, tInstanceRecord* inst, tMakeFenceData* data, bool next, float force)
    : cControllerNode(bucket, 0xC, inst)
{
    FenceData = data;
    func_00143FF8();
    setForce(force);
    NextPropTime = 4;
    PrevPropTime = 4;
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cFenceNode);
#ifdef SKIP_ASM
cFenceNode::~cFenceNode()
{
    if (GridMesh) {
        D_00337C58->Unknown724->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __10cFenceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFenceNode::cFenceNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cFenceNodeState* state = this;
    FenceData = reinterpret_cast<tMakeFenceData*>(func_00192EF8(data, data));
    func_00143FF8();
    data->read(reinterpret_cast<char*>(state), sizeof(cFenceNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", makeNeighbour__10cFenceNodeP15tInstanceRecordb);
#ifdef SKIP_ASM
// 96.1%, see doc/problematic_functions.md
void cFenceNode::makeNeighbour(tInstanceRecord* pInst, bool bNext)
{
    if (GridMesh && pInst) {
        float force;
        if (ForceStep < 0.0f) {
            force = ForceMax * 0.4f;
        } else {
            force = ForceMax * -0.4f;
        }
        cControllerNode* node = pInst->m_pActiveNode;
        if (node) {
            if (isNodeType(node, 0xC) && __builtin_fabsf(force) >= 0.25f) {
                if (bNext) {
                    if (NextInstance && NextInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(NextInstance->m_pActiveNode)->neighbourCollide(bNext, force);
                    }
                } else {
                    if (PrevInstance && PrevInstance->m_pActiveNode) {
                        static_cast<cFenceNode*>(PrevInstance->m_pActiveNode)->neighbourCollide(false, force);
                    }
                }
            }
        } else if (__builtin_fabsf(force) >= 0.25f) {
            new ("Fence", 0x40000000) cFenceNode(3, pInst, FenceData, bNext, force);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", neighbourCollide__10cFenceNodebf);
#ifdef SKIP_ASM
void cFenceNode::neighbourCollide(bool bNext, float force)
{
    setForce(force);
    if (bNext) {
        if (!NextPropTime) {
            NextPropTime = 4;
        }
    } else {
        if (!PrevPropTime) {
            PrevPropTime = 4;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", update__10cFenceNode);
#ifdef SKIP_ASM
void cFenceNode::update()
{
    if (NextPropTime > 0 && --NextPropTime == 0) {
        makeNeighbour(NextInstance, true);
    }
    if (PrevPropTime > 0 && --PrevPropTime == 0) {
        makeNeighbour(PrevInstance, false);
    }
    Force += ForceStep;
    if (ForceMax < 0.01f && __builtin_fabsf(Force) < 0.01f) {
        expire(true);
        return;
    }
    if (ForceStep >= 0.0f) {
        if (Force >= ForceMax) {
            Force = ForceMax;
            ForceMax *= 0.5f;
            ForceStep = -ForceMax * 0.1f;
        }
    } else {
        if (Force <= -ForceMax) {
            Force = -ForceMax;
            ForceMax *= 0.5f;
            ForceStep = ForceMax * 0.1f;
        }
    }
    updateGrid();
}
#endif

INCLUDE_ASM("object/railmannode", updateGrid__10cFenceNode);

INCLUDE_ASM("object/railmannode", func_00143FF8__10cFenceNode);

INCLUDE_ASM("object/railmannode", func_00144428__10cFenceNodeiPC11tNodeImpact);
#ifdef SKIP_ASM
// Something hit the fence: it takes the force and passes it to both neighbours.
void cFenceNode::func_00144428(int unused, const tNodeImpact* impact)
{
    if (ForceMax >= 1.0f) {
        return;
    }
    setForce(impact->Direction * impact->Normal * (impact->Speed * 0.001f));
    if (NextPropTime == 0) {
        NextPropTime = 4;
    }
    if (PrevPropTime == 0) {
        PrevPropTime = 4;
    }
}
#endif

INCLUDE_ASM("object/railmannode", setForce__10cFenceNodef);
#ifdef SKIP_ASM
void cFenceNode::setForce(float force)
{
    ForceMax = ForceMax + __builtin_fabsf(force);
    if (ForceMax > 1.0f) {
        ForceMax = 1.0f;
    }
    if (ForceStep == 0.0f) {
        if (force < 0.0f) {
            ForceStep = ForceMax * -0.1f;
        } else {
            ForceStep = ForceMax * 0.1f;
        }
    } else if (ForceStep < 0.0f) {
        ForceStep = ForceMax * -0.1f;
    } else {
        ForceStep = ForceMax * 0.1f;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00144578);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cFenceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFenceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00193020(data, reinterpret_cast<char*>(FenceData), data);
    cFenceNodeState* state = this;
    state->StateSize = sizeof(cFenceNodeState);
    state->StateMarker = 0xDEADBF03;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFenceNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP15tInstanceRecordP13tMakeFlagData);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, tInstanceRecord* inst, tMakeFlagData* data) : cControllerNode(bucket, 0xD, inst)
{
    FlagData = data;
    func_00144938();
}
#endif

INCLUDE_ASM("object/railmannode", __9cFlagNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cFlagNode::cFlagNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    FlagData = reinterpret_cast<tMakeFlagData*>(func_00192EF8(data, data));
    func_00144938();
    data->read(reinterpret_cast<char*>(static_cast<cFlagNodeState*>(this)), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", _$_9cFlagNode);
#ifdef SKIP_ASM
cFlagNode::~cFlagNode()
{
    if (GridMesh) {
        D_00337C58->Unknown724->DeleteGridMesh(GridMesh);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00144938__9cFlagNode);

INCLUDE_ASM("object/railmannode", update__9cFlagNode);
#ifdef SKIP_ASM
void cFlagNode::update()
{
    if (StateUnknown08 > 0) {
        if (--StateUnknown08 == 0) {
            expire(true);
            return;
        }
    }
    Unknown44 += Unknown3C;
    if (Unknown44 >= 1.0f) {
        Unknown44 -= 1.0f;
    }
    func_00144EC8();
}
#endif

INCLUDE_ASM("object/railmannode", func_00144EC8__9cFlagNode);

INCLUDE_ASM("object/railmannode", func_00145258);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__9cFlagNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cFlagNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00193020(data, reinterpret_cast<char*>(FlagData), data);
    cFlagNodeState* state = this;
    state->StateSize = sizeof(cFlagNodeState);
    state->StateMarker = 0xDEADBF04;
    data->write(reinterpret_cast<const char*>(state), sizeof(cFlagNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP15tInstanceRecordP16tMakeCrackedDataPC11tNodeImpact);
#ifdef SKIP_ASM
// 71.8%, see doc/problematic_functions.md
cCrackedNode::cCrackedNode(const int bucket, tInstanceRecord* inst, tMakeCrackedData* data, const tNodeImpact* impact)
    : cControllerNode(bucket, 14, inst)
{
    StateUnknown08 = EA::Math::floatToInt(data->Time * 60.0f);
    StateUnknown10 = data->Unknown10;
    StateUnknown0C = 30;
    func_00145808(impact);
    Instance->m_iFlags &= ~2u;
    Instance->m_iFlags |= 4;
    Unknown40.func_00142AF0(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", __12cCrackedNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrackedNode::cCrackedNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCrackedNodeState*>(this)), sizeof(cCrackedNodeState));
    Unknown40.func_00142AF0(Instance, -1);
}
#endif

INCLUDE_ASM("object/railmannode", func_001455A0);

INCLUDE_ASM("object/railmannode", expire__12cCrackedNodeb);
#ifdef SKIP_ASM
void cCrackedNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", loseFocus__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::loseFocus()
{
    if (StateUnknown08 >= 0) {
        Instance->m_iFlags &= 0xFFFF0000;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001457A0__12cCrackedNode);
#ifdef SKIP_ASM
void cCrackedNode::func_001457A0()
{
    Unknown40.func_00142DA8();
}
#endif

INCLUDE_ASM("object/railmannode", signal__12cCrackedNodeif);
#ifdef SKIP_ASM
// 85.6%, see doc/problematic_functions.md
void cCrackedNode::signal(int signal, float arg)
{
    if (signal == 1) {
        StateUnknown08 = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == 2) {
        StateUnknown10 = arg;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_001457E8__12cCrackedNodeiPC11tNodeImpact);
#ifdef SKIP_ASM
void cCrackedNode::func_001457E8(int unused, const tNodeImpact* impact)
{
    if (StateUnknown0C == 0) {
        func_00145808(impact);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00145808__12cCrackedNodePC11tNodeImpact);
#ifdef SKIP_ASM
// A hit wears the ice out by its force along the surface normal.
void cCrackedNode::func_00145808(const tNodeImpact* impact)
{
    if (impact != 0 && StateUnknown10 > 0.0f) {
        StateUnknown10 -= __builtin_fabsf(impact->Normal * impact->Direction * impact->Speed) * (36.0f * 0.001f);
        StateUnknown0C = 30;
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cCrackedNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrackedNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrackedNodeState* state = this;
    state->StateSize = 0x14;
    state->StateMarker = 0xDEADBEFF;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrackedNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", func_001458E0);

INCLUDE_ASM("object/railmannode", func_00145AE8__Fv);
#ifdef SKIP_ASM
// Clears the first half-word of each of the 16 entries of an unnamed table.
void func_00145AE8()
{
    D_0031D370 = 0;
    for (int i = 0; i < 16; i++) {
        D_0031D4B8[i].Unknown0 = 0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP15tInstanceRecordP17tMakeCrowdBoxData);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, tInstanceRecord* inst, tMakeCrowdBoxData* data)
    : cControllerNode(bucket, 0x11, inst)
{
    StateUnknown08 = data->Unknown10;
    StateUnknown0C = data->Unknown14;
    StateUnknown10 = 0;
    func_00145C00();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __13cCrowdBoxNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCrowdBoxNode::cCrowdBoxNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCrowdBoxNodeState*>(this)), sizeof(cCrowdBoxNodeState));
    func_00145C00();
}
#endif

INCLUDE_ASM("object/railmannode", func_00145C00__13cCrowdBoxNode);
#ifdef SKIP_ASM
void cCrowdBoxNode::func_00145C00()
{
    MEM_fill(&Materials, 0, sizeof(Materials));
    Materials.NumMaterials = 0x10;
    for (int i = 0; i < 16; i++) {
        Unknown84[i] = BXrand() & 0xF;
        UnknownC4[i] = BXrand() & 3;
    }
    func_00145E08();
}
#endif

INCLUDE_ASM("object/railmannode", func_00145C88);

INCLUDE_ASM("object/railmannode", func_00145E08__13cCrowdBoxNode);
#ifdef SKIP_ASM
// 97.3%, see doc/problematic_functions.md
void cCrowdBoxNode::func_00145E08()
{
    int i;
    if (StateUnknown10) {
        for (i = 0; i < 16; i++) {
            Unknown84[i]++;
            if (Unknown84[i] >= 16 && (Unknown84[i] & 0xF) == 0) {
                unsigned int random = BXrand();
                UnknownC4[i] = random & 3;
                if (StateUnknown10 < 7 && (random & 0xFF) < D_0031D478[StateUnknown10]) {
                    Unknown84[i] = -static_cast<int>(random & 0x3F);
                }
            }
        }
    }
    int block = 0;
    for (i = 0; i < StateUnknown08; i++) {
        for (int column = 0; column < StateUnknown0C; column++) {
            if (Unknown84[block] >= 0) {
                Materials.Materials[block] = &D_0031D4B8[D_0031D378[UnknownC4[block]][(Unknown84[block] + block) & 0xF]];
            } else {
                Materials.Materials[block] = &D_0031D4B8[D_0031D378[UnknownC4[block]][0]];
            }
            block++;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0017DF00__13cCrowdBoxNode);
#ifdef SKIP_ASM
// Draws the crowd when it is in view.
void cCrowdBoxNode::func_0017DF00()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (graphics->func_001E1B10(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f)) != 1) {
        graphics->RenderModel(reinterpret_cast<const tInstanceRecord*>(Instance->m_Model),
                              reinterpret_cast<const tMaterialBlockRecord*>(&Materials), Instance->m_fmTransform,
                              &Instance->Unknown40, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cCrowdBoxNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCrowdBoxNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCrowdBoxNodeState* state = this;
    state->StateSize = sizeof(cCrowdBoxNodeState);
    state->StateMarker = 0xDEADBF00;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCrowdBoxNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP15tInstanceRecordP24tMakeUVScrollTexFlipData);
#ifdef SKIP_ASM
// 85.9%, see doc/problematic_functions.md
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, tInstanceRecord* inst, tMakeUVScrollTexFlipData* data)
    : cUVScrollNode(bucket, 0x13, inst, data)
{
    cUVScrollTexFlipNodeState* state = this;
    state->StateUnknown08 = data->Unknown2C;
    state->StateUnknown1C = data->Unknown28 * (1.0f / 60.0f);
    state->StateUnknown18 = state->StateUnknown1C;
    state->StateUnknown14 = 0.0f;
    state->StateUnknown0C = data->Unknown30;
    state->StateUnknown10 = startTexture(data->StartId, state->StateUnknown14);
    if (data->StartId == -2.0f) {
        state->StateUnknown20 = 1;
    } else {
        state->StateUnknown20 = 0;
    }
    Unknown90.func_00142AF0(Instance, state->StateUnknown10);
}
#endif

INCLUDE_ASM("object/railmannode", __20cUVScrollTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cUVScrollTexFlipNode::cUVScrollTexFlipNode(const int bucket, cBxReplayFrame* data) : cUVScrollNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cUVScrollTexFlipNodeState*>(this)),
               sizeof(cUVScrollTexFlipNodeState));
    Unknown90.func_00142AF0(Instance, StateUnknown10);
}
#endif

INCLUDE_ASM("object/railmannode", func_001462D0);

INCLUDE_ASM("object/railmannode", func_0017DF00__20cUVScrollTexFlipNode);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::func_0017DF00()
{
    Unknown90.setupMaterialRecords();
    func_001427B8(&Unknown90.MaterialBlock, Unknown308);
}
#endif

INCLUDE_ASM("object/railmannode", signal__20cUVScrollTexFlipNodeif);
#ifdef SKIP_ASM
// 75.8%, see doc/problematic_functions.md
void cUVScrollTexFlipNode::signal(int signal, float arg)
{
    if (signal == 21) {
        cUVScrollTexFlipNodeState::StateUnknown18 = arg;
    } else if (signal == 22) {
        if (arg >= 0.0f && arg < 9.0f) {
            cUVScrollTexFlipNodeState::StateUnknown10 = EA::Math::floatToInt(EA::Math::fCeil(arg));
            Unknown90.func_00142C78(cUVScrollTexFlipNodeState::StateUnknown10);
        }
    } else if (signal == 23) {
        cUVScrollTexFlipNodeState::StateUnknown10++;
        if (cUVScrollTexFlipNodeState::StateUnknown10 >= Unknown90.getNumTextures()) {
            cUVScrollTexFlipNodeState::StateUnknown10 = 1;
        }
        Unknown90.func_00142C78(cUVScrollTexFlipNodeState::StateUnknown10);
    } else {
        cUVScrollNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__20cUVScrollTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cUVScrollTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cUVScrollNode::writeToReplayFrame(data);
    cUVScrollTexFlipNodeState* state = this;
    state->StateSize = sizeof(cUVScrollTexFlipNodeState);
    state->StateMarker = 0xDEADBF23;
    data->write(reinterpret_cast<const char*>(state), sizeof(cUVScrollTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", func_001466B8);

INCLUDE_ASM("object/railmannode", __13cMeshAnimNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMeshAnimNode::cMeshAnimNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    cMeshAnimNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cMeshAnimNodeState));
    Unknown6CC = 0;
    Unknown6C0 = 0;
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cMeshAnimNode);
#ifdef SKIP_ASM
cMeshAnimNode::~cMeshAnimNode()
{
    if (Unknown6C0) {
        delete[] Unknown6C0;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00146F40);

INCLUDE_ASM("object/railmannode", func_00147230);

INCLUDE_ASM("object/railmannode", loseFocus__13cMeshAnimNode);
#ifdef SKIP_ASM
void cMeshAnimNode::loseFocus()
{
    if (Unknown6C4 == 1) {
        Instance->m_iFlags &= 0xFFFF0100;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    } else {
        func_0013ABF0();
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00147518);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cMeshAnimNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cMeshAnimNodeState* state = this;
    state->StateSize = sizeof(cMeshAnimNodeState);
    state->StateMarker = 0xDEADBF10;
    data->write(reinterpret_cast<const char*>(state), sizeof(cMeshAnimNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP15tInstanceRecordP21tMakeTrickTriggerDataP8cBoarder);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, tInstanceRecord* inst, tMakeTrickTriggerData* data,
                                     cBoarder* rider)
    : cControllerNode(bucket, 0x15, inst)
{
    StateUnknown08 = data->Unknown0C;
    StateUnknown0C = data->Unknown10;
    StateUnknown1C = EA::Math::floatToInt(data->Time * 60.0f);
    Unknown4C = rider;
    StateUnknown14 = rider->Unknown460;
    Unknown50.setOwner(this);
    StateUnknown10 = rider->Unknown5820.UnknownF0;
    Unknown50.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", __17cTrickTriggerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cTrickTriggerNode::cTrickTriggerNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cTrickTriggerNodeState*>(this)), sizeof(cTrickTriggerNodeState));
    Unknown4C = D_00337C58->Unknown730->func_001814A8(StateUnknown14);
    Unknown50.setOwner(this);
    Unknown50.func_00150818(&Instance->m_fvMin, &Instance->m_fvMax);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", _$_17cTrickTriggerNode);
#ifdef SKIP_ASM
cTrickTriggerNode::~cTrickTriggerNode()
{
    D_00337C58->Unknown730->Unknown30->func_0014FB38(&Unknown50);
}
#endif

INCLUDE_ASM("object/railmannode", func_00147AD8);

INCLUDE_ASM("object/railmannode", writeToReplayFrame__17cTrickTriggerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cTrickTriggerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cTrickTriggerNodeState* state = this;
    state->StateSize = sizeof(cTrickTriggerNodeState);
    state->StateMarker = 0xDEADBF20;
    data->write(reinterpret_cast<const char*>(state), sizeof(cTrickTriggerNodeState));
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, 0x3EB)
{
    Unknown18 = inst;
    Unknown1C = data;
    Effect.func_001D8490(inst->m_fmTransform, data);
}
#endif

INCLUDE_ASM("object/railmannode", __12cEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cEmitterNode::cEmitterNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    Unknown18 = reinterpret_cast<tInstanceRecord*>(func_00192DF0(data, data));
    Unknown1C = reinterpret_cast<tMakeParticleData*>(func_00192EC0(data, data));
    Effect.readFromReplayFrame(data);
    Effect.func_001D8490(Unknown18->m_fmTransform, Unknown1C);
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cEmitterNode);
#ifdef SKIP_ASM
cEmitterNode::~cEmitterNode()
{}
#endif

INCLUDE_ASM("object/railmannode", update__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::update()
{
    if ((Unknown18->m_iFlags & 0x900) != 0x100) {
        delete this;
    } else if (Effect.Unknown00 < 0.0f) {
        Effect.func_001D8B20();
    } else {
        Effect.func_001D8B20();
        if (Effect.Unknown00 <= 0.0f) {
            delete this;
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00147F28__12cEmitterNode);
#ifdef SKIP_ASM
void cEmitterNode::func_00147F28()
{
    Effect.func_001D8BC8();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cEmitterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cEmitterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    func_00192F30(data, reinterpret_cast<cAIUnknownRefItem*>(Unknown18), data);
    func_00192FE8(data, reinterpret_cast<char*>(Unknown1C), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP15tInstanceRecordP17tMakeParticleData);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, tInstanceRecord* inst, tMakeParticleData* data)
    : cControllerNode(bucket, 0x16, inst)
{
    Unknown2C = data;
    Effect.func_001D8490(inst->m_fmTransform, data);
    if (Effect.Unknown00 < 0.0f) {
        Effect.func_001D8AC8(0.0f);
    }
}
#endif

INCLUDE_ASM("object/railmannode", __13cParticleNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    Unknown2C = reinterpret_cast<tMakeParticleData*>(func_00192EF8(data, data));
    Effect.readFromReplayFrame(data);
    Effect.func_001D8490(Instance->m_fmTransform, Unknown2C);
}
#endif

INCLUDE_ASM("object/railmannode", _$_13cParticleNode);
#ifdef SKIP_ASM
cParticleNode::~cParticleNode()
{}
#endif

INCLUDE_ASM("object/railmannode", update__13cParticleNode);
#ifdef SKIP_ASM
void cParticleNode::update()
{
    if (Effect.Unknown00 < 0.0f) {
        Effect.func_001D8B20();
        return;
    }
    Effect.func_001D8B20();
    if (Effect.Unknown00 <= 0.0f) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/railmannode", signal__13cParticleNodeif);
#ifdef SKIP_ASM
void cParticleNode::signal(int signal, float arg)
{
    if (signal == 1) {
        if (Effect.Unknown00 < 0.0f) {
            Effect.func_001D8AC8(arg);
        }
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0017DF00__13cParticleNode);
#ifdef SKIP_ASM
void cParticleNode::func_0017DF00()
{
    Effect.func_001D8BC8();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__13cParticleNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cParticleNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    func_00193020(data, reinterpret_cast<char*>(Unknown2C), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __11cCameraNodeiP15tMakeCameraData);
#ifdef SKIP_ASM
// 47.0%, see doc/problematic_functions.md
cCameraNode::cCameraNode(const int bucket, tMakeCameraData* data) : cBxTypeObjNode(bucket, 1000)
{
    Animation = static_cast<tCameraAnimation*>(D_00346488.func_00254B78(data->Animation));
    func_00148350(data);
}
#endif

INCLUDE_ASM("object/railmannode", __11cCameraNodeiPC15tCameraNodeData);
#ifdef SKIP_ASM
// 65.3%, see doc/problematic_functions.md
cCameraNode::cCameraNode(const int bucket, const tCameraNodeData* params) : cBxTypeObjNode(bucket, 1000)
{
    func_00148350(params);
}
#endif

INCLUDE_ASM("object/railmannode", func_00148350__11cCameraNodePC15tCameraNodeData);
#ifdef SKIP_ASM
// 90.6%, see doc/problematic_functions.md
void cCameraNode::func_00148350(const tCameraNodeData* params)
{
    int hash = bxStringHash(params->Name);
    Animation = reinterpret_cast<tCameraAnimation*>(D_00346488.func_00255150(hash));
    if (Animation) {
        Start = (params->Start < 0.0f ? Animation->Length : params->Start) / 30.0f;
        End = params->End < 0.0f ? Animation->Length / 30.0f : params->End / 30.0f;
        Speed = params->Speed / 30.0f * (1.0f / 60.0f);
        if (params->Reverse == 1) {
            Speed = -Speed;
            Time = End;
        } else {
            Time = Start;
        }
        Finished = 0;
        Frame.AnimRecord = Animation->Record;
        func_00148550();
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_11cCameraNode);
#ifdef SKIP_ASM
cCameraNode::~cCameraNode()
{
}
#endif

INCLUDE_ASM("object/railmannode", update__11cCameraNode);
#ifdef SKIP_ASM
void cCameraNode::update()
{
    if (Finished) {
        return;
    }
    Time += Speed;
    if (Speed >= 0.0f) {
        if (Time >= End) {
            Time = End;
            Finished = 1;
        }
    } else {
        if (Time <= Start) {
            Time = Start;
            Finished = 1;
        }
    }
    func_00148550();
}
#endif

INCLUDE_ASM("object/railmannode", func_00148550__11cCameraNode);
#ifdef SKIP_ASM
void cCameraNode::func_00148550()
{
    Frame.update(Time);
}
#endif

INCLUDE_ASM("object/railmannode", __19cCollideEmitterNodeiP15tInstanceRecordP8cBoarderPC11tScriptPoseP17tMakeParticleData);
#ifdef SKIP_ASM
cCollideEmitterNode::cCollideEmitterNode(const int bucket, tInstanceRecord* inst, cBoarder* rider,
                                         const tScriptPose* pose, tMakeParticleData* data)
    : cBxTypeObjNode(bucket, 0x3EC)
{
    Unknown60 = inst;
    StateUnknown30 = rider->Unknown460;
    StateUnknown10 = pose->Unknown00;
    Unknown64 = data;
    float speed = ~t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f);
    t4Vector velocity = pose->Unknown20 * speed;
    StateUnknown20 = velocity;
    func_00148748();
    D_0031D498[StateUnknown30]++;
}
#endif

INCLUDE_ASM("object/railmannode", __19cCollideEmitterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCollideEmitterNode::cCollideEmitterNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCollideEmitterNodeState*>(this)),
               sizeof(cCollideEmitterNodeState));
    Unknown60 = reinterpret_cast<tInstanceRecord*>(func_00192DF0(data, data));
    Unknown64 = reinterpret_cast<tMakeParticleData*>(func_00192EC0(data, data));
    Effect.readFromReplayFrame(data);
    func_00148748();
    D_0031D498[StateUnknown30]++;
}
#endif

INCLUDE_ASM("object/railmannode", func_00148748__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::func_00148748()
{
    tParticleData data = *static_cast<tParticleData*>(Unknown64);
    data.OffX = StateUnknown10.Vector.X;
    data.OffY = StateUnknown10.Vector.Y;
    data.OffZ = StateUnknown10.Vector.Z;
    data.VelX = StateUnknown20.Vector.X;
    data.VelY = StateUnknown20.Vector.Y;
    data.VelZ = StateUnknown20.Vector.Z;
    Effect.func_001D8490(t4Matrix::Identity, &data);
}
#endif

INCLUDE_ASM("object/railmannode", _$_19cCollideEmitterNode);
#ifdef SKIP_ASM
cCollideEmitterNode::~cCollideEmitterNode()
{
    D_0031D498[StateUnknown30]--;
}
#endif

INCLUDE_ASM("object/railmannode", func_00148900__FP8cBoarder);
#ifdef SKIP_ASM
bool func_00148900(cBoarder* rider)
{
    if (rider->Unknown41C != 1) {
        return D_0031D498[rider->Unknown460] < 1;
    }
    return D_0031D498[rider->Unknown460] < 3;
}
#endif

INCLUDE_ASM("object/railmannode", update__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::update()
{
    if ((Unknown60->m_iFlags & 0x900) != 0x100) {
        delete this;
        return;
    }
    Effect.func_001D8B20();
    if (Effect.Unknown00 <= 0.0f) {
        delete this;
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_0017DF00__19cCollideEmitterNode);
#ifdef SKIP_ASM
void cCollideEmitterNode::func_0017DF00()
{
    Effect.func_001D8BC8();
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__19cCollideEmitterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCollideEmitterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    cCollideEmitterNodeState* state = this;
    state->StateSize = sizeof(cCollideEmitterNodeState);
    state->StateMarker = 0xDEADBF28;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCollideEmitterNodeState));
    func_00192F30(data, reinterpret_cast<cAIUnknownRefItem*>(Unknown60), data);
    func_00192FE8(data, reinterpret_cast<char*>(Unknown64), data);
    Effect.writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __10cMovieNodeiP15tInstanceRecord);
#ifdef SKIP_ASM
cMovieNode::cMovieNode(const int bucket, tInstanceRecord* inst) : cControllerNode(bucket, 0x17, inst)
{
    func_00148B28();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", __10cMovieNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cMovieNode::cMovieNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    func_00148B28();
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/railmannode", func_00148B28__10cMovieNode);
#ifdef SKIP_ASM
static inline int clampTrack(int track, int low, int high) { return track < low ? low : (track > high ? high : track); }
// Opens the movie of the current track.
void cMovieNode::func_00148B28()
{
    cVideoStreamMan* man = D_00337C58->Unknown730->VideoStreamMan;
    char path[0x40];
    int track = clampTrack(D_0032DE88, 0, 12);
    switch (track) {
    case 0:
        strcpy(path, "data/video/jgari");
        break;
    case 1:
        strcpy(path, "data/video/jsnow");
        break;
    case 2:
        strcpy(path, "data/video/jelysium");
        break;
    case 3:
        strcpy(path, "data/video/jmesa");
        break;
    case 4:
        strcpy(path, "data/video/jmerquer");
        break;
    case 5:
        strcpy(path, "data/video/jaloha");
        break;
    case 6:
        strcpy(path, "data/video/jpipe");
        break;
    case 8:
        strcpy(path, "data/video/jmegaple");
        break;
    case 11:
        strcpy(path, "data/video/jalaska");
        break;
    case 7:
    case 9:
    case 10:
    case 12:
    default:
        strcpy(path, "data/video/jumbo");
        break;
    }
    libc__strcat(path, ".sss");
    Unknown2C = man->OpenFile(path, 0x80, 0x40, 1, 15);
}
#endif

INCLUDE_ASM("object/railmannode", _$_10cMovieNode);
#ifdef SKIP_ASM
cMovieNode::~cMovieNode()
{
    D_00337C58->Unknown730->VideoStreamMan->func_00200098(Unknown2C);
}
#endif

void func_00148D20()
{
}

INCLUDE_ASM("object/railmannode", func_0017DF00__10cMovieNode);
#ifdef SKIP_ASM
// Draws the instance with the movie's current frame as its material.
void cMovieNode::func_0017DF00()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int material = D_00337C58->Unknown730->VideoStreamMan->func_002001C8(Unknown2C);
    graphics->func_001E9418(3);
    graphics->RenderModel(reinterpret_cast<const tInstanceRecord*>(Instance->m_Model),
                          reinterpret_cast<const tMaterialBlockRecord*>(material), Instance->m_fmTransform,
                          &Instance->Unknown40, 0, 0);
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__10cMovieNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMovieNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodei);
#ifdef SKIP_ASM
cRailManNode::cRailManNode(const int bucket) : cBxSortObjNode(bucket, 0x3ED)
{
    ActiveNode = this;
    for (int i = 0; i < 128; i++) {
        RailInfo[i].Unknown2 = 0;
        RailInfo[i].Unknown0 = -1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", __12cRailManNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// Restores the tracked rails from the replay and applies each one's state again.
cRailManNode::cRailManNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    ActiveNode = this;
    data->read(reinterpret_cast<char*>(RailInfo), sizeof(RailInfo));
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].Unknown0 != -1) {
            func_00148ED8(i);
        }
    }
}
#endif

INCLUDE_ASM("object/railmannode", func_00148ED8__12cRailManNodei);
#ifdef SKIP_ASM
// Sets or clears the flag of the rail's resource that says whether the rail is on.
void cRailManNode::func_00148ED8(int index)
{
    func_002609B0(&D_00346488, RailInfo[index].Unknown0);
    if (RailInfo[index].Unknown2) {
        func_002609B0(&D_00346488, RailInfo[index].Unknown0)->Flags |= 1;
    } else {
        func_002609B0(&D_00346488, RailInfo[index].Unknown0)->Flags &= ~1;
    }
}
#endif

INCLUDE_ASM("object/railmannode", _$_12cRailManNode);
#ifdef SKIP_ASM
cRailManNode::~cRailManNode()
{
    for (int i = 0; i < 128; i++) {
        if (RailInfo[i].Unknown0 != -1) {
            tRailResource* rail = func_002609B0(&D_00346488, RailInfo[i].Unknown0);
            unsigned int flags = rail->Flags;
            rail->Flags = (flags & 0xFFFF0000) | (flags >> 16);
        }
    }
    ActiveNode = 0;
}
#endif

INCLUDE_ASM("object/railmannode", addRail__12cRailManNodeii);
#ifdef SKIP_ASM
// Sets whether a rail is on, listing it first if the manager doesn't track it yet. SSX 3 name.
void cRailManNode::addRail(int id, int enable)
{
    if (ActiveNode == 0) {
        new ("RailMan", 0x40000000) cRailManNode(3);
    }
    int slot = -1;
    for (int i = 0; i < 128; i++) {
        if (slot == -1) {
            if (ActiveNode->RailInfo[i].Unknown0 == -1) {
                slot = i;
            }
        }
        if (ActiveNode->RailInfo[i].Unknown0 == id) {
            ActiveNode->RailInfo[i].Unknown2 = enable;
            ActiveNode->func_00148ED8(i);
            return;
        }
    }
    if (slot != -1) {
        ActiveNode->RailInfo[slot].Unknown0 = id;
        ActiveNode->RailInfo[slot].Unknown2 = enable;
        ActiveNode->func_00148ED8(slot);
    }
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__12cRailManNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRailManNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(RailInfo), sizeof(RailInfo));
}
#endif

INCLUDE_ASM("object/railmannode", _GLOBAL_$I$_$_11cRollerNode);

INCLUDE_ASM("object/railmannode", __tf12cRailManNode);

INCLUDE_ASM("object/railmannode", func_00149270);

INCLUDE_ASM("object/railmannode", func_001492C8);

INCLUDE_ASM("object/railmannode", readFromReplayFrame__11cCameraNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCameraNode::readFromReplayFrame(cBxReplayFrame* data)
{
}
#endif

INCLUDE_ASM("object/railmannode", writeToReplayFrame__11cCameraNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCameraNode::writeToReplayFrame(cBxReplayFrame* data)
{
}
#endif

INCLUDE_ASM("object/railmannode", func_00149338__C16cCameraNodeStateRf);
#ifdef SKIP_ASM
void cCameraNodeState::func_00149338(float& focalLength) const
{
    focalLength = Frame.Vals[11];
}
#endif

INCLUDE_ASM("object/railmannode", func_00149348__C16cCameraNodeStateR8t3Vector);
#ifdef SKIP_ASM
void cCameraNodeState::func_00149348(t3Vector& angles) const
{
    angles = frameAngles(Frame);
}
#endif

INCLUDE_ASM("object/railmannode", func_00149380__C16cCameraNodeStateR8t4Vector);
#ifdef SKIP_ASM
void cCameraNodeState::func_00149380(t4Vector& position) const
{
    position = framePosition(Frame);
}
#endif

INCLUDE_ASM("object/railmannode", func_0017DF00__11cCameraNode);
#ifdef SKIP_ASM
void cCameraNode::func_0017DF00()
{
}
#endif

void func_001493C8()
{
}

void func_001493D0()
{
}

void func_001493D8()
{
}

void func_001493E0()
{
}

INCLUDE_ASM("object/railmannode", func_001493E8);

INCLUDE_ASM("object/railmannode", _$_16cCameraNodeState);
#ifdef SKIP_ASM
cCameraNodeState::~cCameraNodeState() {}
#endif

INCLUDE_ASM("object/railmannode", func_001494A0);
