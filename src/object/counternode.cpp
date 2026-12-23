#include "common.h"
#include "object/counternode.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldinttypes.h"
#include "object/scriptnode.h"
#include "realmem.h"
#include "ui/overlaycolours.h"

cAIUnknownRefItem* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data);
#endif

INCLUDE_ASM("object/counternode", __15cControllerNodeiiP15tInstanceRecord);
#ifdef SKIP_ASM
cControllerNode::cControllerNode(const int bucket, const int type, tInstanceRecord* inst)
    : cBxSortObjNode(bucket, type)
{
    Instance = inst;
    inst->m_pActiveNode = this;
}
#endif

INCLUDE_ASM("object/counternode", __15cControllerNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cControllerNode::cControllerNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(data, this, data));
}
#endif

INCLUDE_ASM("object/counternode", _$_15cControllerNode);
#ifdef SKIP_ASM
cControllerNode::~cControllerNode()
{
    clearActiveNode(Instance);
}
#endif

INCLUDE_ASM("object/counternode", loseFocus__15cControllerNode);
#ifdef SKIP_ASM
// Clears the low half of the instance flags, ORs the high half into it, sets bit 1 and deletes this node.
void cControllerNode::loseFocus()
{
    Instance->m_iFlags &= 0xFFFF0000;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", expire__15cControllerNodeb);
#ifdef SKIP_ASM
// Unless the expire script takes over, restores the instance flags from their upper half, marks the instance
// expired and deletes the node.
void cControllerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", runExpireScript__15cControllerNode);
#ifdef SKIP_ASM
bool cControllerNode::runExpireScript()
{
    int script = getWScriptHeaderId(&gCourseData, Instance, 3);
    if (script >= 0) {
        startScript(script, Instance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("object/counternode", signal__15cControllerNodeif);
#ifdef SKIP_ASM
void cControllerNode::signal(int signal, float arg)
{
    if (signal == 7) {
        Instance->m_iFlags &= ~0x800u;
    } else if (signal == 8) {
        Instance->m_iFlags |= 0x800;
    }
}
#endif

INCLUDE_ASM("object/counternode", setActiveNode__15cControllerNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Attaches the instance to this node unless another node already drives it.
void cControllerNode::setActiveNode(tInstanceRecord* inst)
{
    if (inst != 0 && inst->m_pActiveNode == 0) {
        inst->m_pActiveNode = this;
    }
}
#endif

INCLUDE_ASM("object/counternode", clearActiveNode__15cControllerNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Detaches the instance from this node if this is the node driving it.
void cControllerNode::clearActiveNode(tInstanceRecord* inst)
{
    if (inst != 0 && inst->m_pActiveNode == this) {
        inst->m_pActiveNode = 0;
    }
}
#endif

INCLUDE_ASM("object/counternode", intersectInstance__15cControllerNodePvT1);
#ifdef SKIP_ASM
float cControllerNode::intersectInstance(void* input, void* output)
{
    return instanceIntersect(&gCourseData, static_cast<cWorldIntersectType*>(input), static_cast<tIntersectInfo*>(output),
                         Instance);
}
#endif

INCLUDE_ASM("object/counternode", runCollideScript__15cControllerNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
void cControllerNode::runCollideScript(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    int script = getWScriptHeaderId(&gCourseData, Instance, 1);
    if (script != -1) {
        new ("Script", 0x40000000) cScriptNode(3, script, Instance, rider, start, end);
    }
}
#endif

INCLUDE_ASM("object/counternode", makeThisDead__15cControllerNode);
#ifdef SKIP_ASM
void cControllerNode::makeThisDead()
{
    tInstanceRecord* inst = Instance;
    delete this;
    new ("DeadNode", 0x40000000) cDeadNode(inst, 0);
}
#endif

INCLUDE_RODATA("object/counternode", D_0036B0A8);

INCLUDE_ASM("object/counternode", makeDead__FP15tInstanceRecordPC13tMakeDeadData);
#ifdef SKIP_ASM
void makeDead(tInstanceRecord* inst, const tMakeDeadData* data)
{
    switch (data->Type) {
    case 0:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == 5) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        inst->m_iFlags &= 0xFFFF0100;
        inst->m_iFlags = inst->m_iFlags | (inst->m_iFlags >> 16) | 2;
        break;
    case 1:
        if (inst->m_pActiveNode != 0) {
            inst->m_pActiveNode->expire(true);
        }
        break;
    case 2:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == 5) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("DeadNode", 0x40000000) cDeadNode(inst, 0);
        break;
    case 3:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == 5) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("DeadNode", 0x40000000) cDeadNode(inst, 1);
        break;
    case 4:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == 5 || inst->m_pActiveNode->ObjNodeType == 0x3EE) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("RestoreNode", 0x40000000) cRestoreNode(inst);
        break;
    }
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__15cControllerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cControllerNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    writeReplayInstance(data, this, reinterpret_cast<cAIUnknownRefItem*>(Instance), data);
}
#endif

INCLUDE_ASM("object/counternode", __9cDeadNodeP15tInstanceRecordi);
#ifdef SKIP_ASM
cDeadNode::cDeadNode(tInstanceRecord* inst, int flag) : cControllerNode(13, 5, inst)
{
    Instance->m_iFlags &= ~0xF0u;
    Instance->m_iFlags &= ~2u;
    Instance->m_iFlags |= 4;
    if (flag) {
        Instance->m_iFlags |= 0x800;
    }
}
#endif

INCLUDE_ASM("object/counternode", _$_9cDeadNode);
#ifdef SKIP_ASM
cDeadNode::~cDeadNode()
{
    Instance->m_iFlags &= ~0xF0u;
    Instance->m_iFlags &= ~2u;
    Instance->m_iFlags |= 4;
}
#endif

INCLUDE_ASM("object/counternode", __12cRestoreNodeP15tInstanceRecord);
#ifdef SKIP_ASM
cRestoreNode::cRestoreNode(tInstanceRecord* inst) : cControllerNode(3, 0x3EE, inst)
{
    Instance->m_iFlags &= ~0xF0u;
    Instance->m_iFlags &= ~2u;
    Instance->m_iFlags |= 4;
}
#endif

INCLUDE_ASM("object/counternode", _$_12cRestoreNode);
#ifdef SKIP_ASM
cRestoreNode::~cRestoreNode()
{
}
#endif

INCLUDE_ASM("object/counternode", __12cRestoreNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRestoreNode::cRestoreNode(int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__12cRestoreNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRestoreNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP15tInstanceRecordP16tMakeCounterData);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int bucket, tInstanceRecord* inst, tMakeCounterData* data)
    : cControllerNode(bucket, 6, inst)
{
    Count = static_cast<short>(data->StartCount);
    Counted = 0;
    StateUnknown0C = static_cast<int>(data->Timeout * 60.0f);
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", update__12cCounterNode);
#ifdef SKIP_ASM
void cCounterNode::update()
{
    if (Count <= 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, 4);
        if (script >= 0) {
            startScript(script, Instance);
        }
        expire(false);
    } else if (StateUnknown0C > 0 && --StateUnknown0C == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/counternode", loseFocus__12cCounterNode);
#ifdef SKIP_ASM
void cCounterNode::loseFocus()
{
    if (StateUnknown0C >= 0) {
        Instance->m_iFlags &= 0xFFFF0000;
        Instance->m_iFlags |= Instance->m_iFlags >> 16;
        Instance->m_iFlags |= 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/counternode", expire__12cCounterNodeb);
#ifdef SKIP_ASM
void cCounterNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    Instance->m_iFlags &= 0xFFFF0100;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", signal__12cCounterNodeif);
#ifdef SKIP_ASM
// Signals 1 and 2 count the node down once per argument 1-10 (a bit each); 2 also needs the bit before it
// (except for argument 1), and 3 always counts. Any other signal goes to the controller node.
void cCounterNode::signal(int signal, float arg)
{
    int bit = 0;
    bool decrement = false;
    if (arg == 1.0f) {
        bit = 0x1;
    } else if (arg == 2.0f) {
        bit = 0x2;
    } else if (arg == 3.0f) {
        bit = 0x4;
    } else if (arg == 4.0f) {
        bit = 0x8;
    } else if (arg == 5.0f) {
        bit = 0x10;
    } else if (arg == 6.0f) {
        bit = 0x20;
    } else if (arg == 7.0f) {
        bit = 0x40;
    } else if (arg == 8.0f) {
        bit = 0x80;
    } else if (arg == 9.0f) {
        bit = 0x100;
    } else if (arg == 10.0f) {
        bit = 0x200;
    }
    if (signal == 1) {
        if (!(Counted & bit)) {
            Counted |= bit;
            decrement = true;
        }
    } else if (signal == 2) {
        if (!(Counted & bit)) {
            if (arg == 1.0f) {
                Counted |= 1;
                decrement = true;
            } else if (Counted & (bit >> 1)) {
                Counted |= bit;
                decrement = true;
            }
        }
    } else if (signal == 3) {
        decrement = true;
    } else {
        cControllerNode::signal(signal, arg);
    }
    if (decrement && Count > 0) {
        Count--;
    }
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__12cCounterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCounterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cCounterNodeState* state = this;
    state->StateSize = 0x10;
    state->StateMarker = 0xDEADBEFE;
    data->write(reinterpret_cast<const char*>(state), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", _GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord);

INCLUDE_ASM("object/counternode", _$_12cCounterNode);
#ifdef SKIP_ASM
cCounterNode::~cCounterNode()
{
}
#endif

INCLUDE_RODATA("object/counternode", _vt$12cCounterNode);

INCLUDE_RODATA("object/counternode", _vt$12cRestoreNode);

INCLUDE_RODATA("object/counternode", _vt$9cDeadNode);

INCLUDE_RODATA("object/counternode", _vt$15cControllerNode);

INCLUDE_ASM("object/counternode", __tf12cCounterNode);

INCLUDE_ASM("object/counternode", signal__12cRestoreNodeif);
#ifdef SKIP_ASM
void cRestoreNode::signal(int signal, float arg)
{
}
#endif

INCLUDE_ASM("object/counternode", expire__12cRestoreNodeb);
#ifdef SKIP_ASM
void cRestoreNode::expire(const bool runscript)
{
}
#endif

INCLUDE_RODATA("object/counternode", D_0036B488);

INCLUDE_ASM("object/counternode", __tf12cRestoreNode);

INCLUDE_ASM("object/counternode", signal__9cDeadNodeif);
#ifdef SKIP_ASM
void cDeadNode::signal(int signal, float arg)
{
}
#endif

INCLUDE_ASM("object/counternode", loseFocus__9cDeadNode);
#ifdef SKIP_ASM
void cDeadNode::loseFocus()
{
}
#endif

INCLUDE_ASM("object/counternode", expire__9cDeadNodeb);
#ifdef SKIP_ASM
void cDeadNode::expire(const bool runscript)
{
}
#endif

INCLUDE_RODATA("object/counternode", D_0036B4A8);

INCLUDE_ASM("object/counternode", __tf9cDeadNode);

INCLUDE_ASM("object/counternode", getBounds__15cControllerNode);
#ifdef SKIP_ASM
tAnimObjectBounds* cControllerNode::getBounds()
{
    return 0;
}
#endif

INCLUDE_ASM("object/counternode", func_0013B750__Fv);
#ifdef SKIP_ASM
void func_0013B750()
{
}
#endif

INCLUDE_ASM("object/counternode", setPosition__15cControllerNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
// What a node does with the pose a spline path gives its instance: nothing here; cAnimObjectNode overrides it.
void cControllerNode::setPosition(const t4Vector& position, const t3Vector& rotation)
{
}
#endif

INCLUDE_ASM("object/counternode", func_0013B760__Fv);
#ifdef SKIP_ASM
void func_0013B760()
{
}
#endif

INCLUDE_ASM("object/counternode", func_0013B768__Fv);
#ifdef SKIP_ASM
void func_0013B768()
{
}
#endif

INCLUDE_ASM("object/counternode", func_0013B770__15cControllerNodePC12tCollideInfoT1);
#ifdef SKIP_ASM
void cControllerNode::func_0013B770(const tCollideInfo* collide, const tCollideInfo* hit)
{
    func_0013B7C0();
}
#endif

INCLUDE_ASM("object/counternode", onCollide__15cControllerNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
void cControllerNode::onCollide(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
}
#endif

INCLUDE_ASM("object/counternode", func_0013B7A0__Fv);
#ifdef SKIP_ASM
void func_0013B7A0()
{
}
#endif

INCLUDE_ASM("object/counternode", func_0017DD98__15cControllerNode);
#ifdef SKIP_ASM
int cControllerNode::func_0017DD98()
{
    return reinterpret_cast<int>(Instance);
}
#endif

INCLUDE_ASM("object/counternode", func_0013B7B0__15cControllerNode);
#ifdef SKIP_ASM
int cControllerNode::func_0013B7B0()
{
    return 0;
}
#endif

INCLUDE_ASM("object/counternode", func_0013B7B8__15cControllerNode);
#ifdef SKIP_ASM
int cControllerNode::func_0013B7B8()
{
    return 1;
}
#endif

INCLUDE_ASM("object/counternode", func_0013B7C0__Fv);
#ifdef SKIP_ASM
void func_0013B7C0()
{
}
#endif

INCLUDE_ASM("object/counternode", func_0013B7C8__Fv);
#ifdef SKIP_ASM
void func_0013B7C8()
{
}
#endif

INCLUDE_ASM("object/counternode", func_0013B7D0__15cControllerNode);
#ifdef SKIP_ASM
int cControllerNode::func_0013B7D0()
{
    return 0;
}
#endif

INCLUDE_ASM("object/counternode", __tf15cControllerNode);

INCLUDE_RODATA("object/counternode", D_0036B4D8);

INCLUDE_ASM("object/counternode", __tf17cCounterNodeState);

INCLUDE_ASM("object/counternode", func_0013B880);
