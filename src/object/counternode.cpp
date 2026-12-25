#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "object/objunknown346488.h"
#include "ai/boardercache.h"
#include "object/counternode.h"
#include "intersect/intersect.h"
#include "intersect/worldinttypes.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "realmem.h"
#include "ui/overlaycolours.h"
#include "replay/replay.h"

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
cControllerNode::cControllerNode(const int bucket, cBxReplayFrame* frame) : cBxSortObjNode(bucket, frame)
{
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(frame, this, frame));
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
// Gives the instance the flags back that it started with, and deletes the node.
void cControllerNode::loseFocus()
{
    Instance->m_iFlags &= INST_START_FLAGS;
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", expire__15cControllerNodeb);
#ifdef SKIP_ASM
// The same, unless the instance has a script for it. It stays active with its group.
void cControllerNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    Instance->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", runExpireScript__15cControllerNode);
#ifdef SKIP_ASM
bool cControllerNode::runExpireScript()
{
    int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnExpire);
    if (script >= 0) {
        cScriptNode::startScript(script, Instance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("object/counternode", signal__15cControllerNodeif);
#ifdef SKIP_ASM
void cControllerNode::signal(int signal, float arg)
{
    if (signal == kNodeSignal_Start) {
        Instance->m_iFlags &= ~INST_STOPPED;
    } else if (signal == kNodeSignal_Stop) {
        Instance->m_iFlags |= INST_STOPPED;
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

INCLUDE_ASM("object/counternode", intersectInstance__15cControllerNodeP19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
float cControllerNode::intersectInstance(cWorldIntersectType* test, tIntersectInfo* info)
{
    return instanceIntersect(&gCourseData, test, info, Instance);
}
#endif

INCLUDE_ASM("object/counternode", runCollideScript__15cControllerNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
void cControllerNode::runCollideScript(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnCollide);
    if (script != -1) {
        new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, Instance, rider, start, end);
    }
}
#endif

INCLUDE_ASM("object/counternode", makeThisDead__15cControllerNode);
#ifdef SKIP_ASM
void cControllerNode::makeThisDead()
{
    tInstanceRecord* inst = Instance;
    delete this;
    new ("DeadNode", MEMF_POOL) cDeadNode(inst, 0);
}
#endif

INCLUDE_ASM("object/counternode", makeDead__FP15tInstanceRecordPC13tMakeDeadData);
#ifdef SKIP_ASM
void makeDead(tInstanceRecord* inst, const tMakeDeadData* data)
{
    switch (data->Type) {
    case kMakeDead_Remove:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        inst->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
        inst->m_iFlags = inst->m_iFlags | (inst->m_iFlags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
        break;
    case kMakeDead_Expire:
        if (inst->m_pActiveNode != 0) {
            inst->m_pActiveNode->expire(true);
        }
        break;
    case kMakeDead_Dead:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("DeadNode", MEMF_POOL) cDeadNode(inst, 0);
        break;
    case kMakeDead_DeadAndStopped:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("DeadNode", MEMF_POOL) cDeadNode(inst, 1);
        break;
    case kMakeDead_Restore:
        if (inst->m_pActiveNode != 0) {
            if (inst->m_pActiveNode->ObjNodeType == ATYPE_DEAD || inst->m_pActiveNode->ObjNodeType == ATYPE_RESTORE) {
                break;
            }
            delete inst->m_pActiveNode;
        }
        new ("RestoreNode", MEMF_POOL) cRestoreNode(inst);
        break;
    }
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__15cControllerNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cControllerNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxSortObjNode::writeToReplayFrame(frame);
    writeReplayInstance(frame, this, Instance, frame);
}
#endif

INCLUDE_ASM("object/counternode", __9cDeadNodeP15tInstanceRecordi);
#ifdef SKIP_ASM
cDeadNode::cDeadNode(tInstanceRecord* inst, int stopped) : cControllerNode(kBucket_Dead, ATYPE_DEAD, inst)
{
    Instance->m_iFlags &= ~INST_COLLISION;
    Instance->m_iFlags &= ~INST_DRAWN_BY_COURSE;
    Instance->m_iFlags |= INST_DRAWN_BY_NODE;
    if (stopped) {
        Instance->m_iFlags |= INST_STOPPED;
    }
}
#endif

INCLUDE_ASM("object/counternode", _$_9cDeadNode);
#ifdef SKIP_ASM
cDeadNode::~cDeadNode()
{
    Instance->m_iFlags &= ~INST_COLLISION;
    Instance->m_iFlags &= ~INST_DRAWN_BY_COURSE;
    Instance->m_iFlags |= INST_DRAWN_BY_NODE;
}
#endif

INCLUDE_ASM("object/counternode", __12cRestoreNodeP15tInstanceRecord);
#ifdef SKIP_ASM
cRestoreNode::cRestoreNode(tInstanceRecord* inst) : cControllerNode(kBucket_Objects, ATYPE_RESTORE, inst)
{
    Instance->m_iFlags &= ~INST_COLLISION;
    Instance->m_iFlags &= ~INST_DRAWN_BY_COURSE;
    Instance->m_iFlags |= INST_DRAWN_BY_NODE;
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
cRestoreNode::cRestoreNode(int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__12cRestoreNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRestoreNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP15tInstanceRecordP16tMakeCounterData);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int bucket, tInstanceRecord* inst, tMakeCounterData* data)
    : cControllerNode(bucket, ATYPE_COUNTER, inst)
{
    Count = static_cast<short>(data->StartCount);
    Counted = 0;
    Timeout = static_cast<int>(data->Timeout * 60.0f);
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", update__12cCounterNode);
#ifdef SKIP_ASM
void cCounterNode::update()
{
    if (Count <= 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnTrigger);
        if (script >= 0) {
            cScriptNode::startScript(script, Instance);
        }
        expire(false);
    } else if (Timeout > 0 && --Timeout == 0) {
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/counternode", loseFocus__12cCounterNode);
#ifdef SKIP_ASM
void cCounterNode::loseFocus()
{
    if (Timeout >= 0) {
        Instance->m_iFlags &= INST_START_FLAGS;
        Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
        Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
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
    Instance->m_iFlags &= INST_START_FLAGS | INST_GROUP_ACTIVE;
    Instance->m_iFlags |= Instance->m_iFlags >> INST_START_SHIFT;
    Instance->m_iFlags |= INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/counternode", signal__12cCounterNodeif);
#ifdef SKIP_ASM
// Counts the node down. Two of the signals count each argument from 1 to 10 once only, one of those only after the argument
// before it.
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
    if (signal == kCounterSignal_CountOnce) {
        if (!(Counted & bit)) {
            Counted |= bit;
            decrement = true;
        }
    } else if (signal == kCounterSignal_CountInOrder) {
        if (!(Counted & bit)) {
            if (arg == 1.0f) {
                Counted |= 1;
                decrement = true;
            } else if (Counted & (bit >> 1)) {
                Counted |= bit;
                decrement = true;
            }
        }
    } else if (signal == kCounterSignal_Count) {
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
void cCounterNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cCounterNodeState* state = this;
    state->StateSize = sizeof(cCounterNodeState);
    state->StateMarker = kStateMarker_CounterNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", _GLOBAL_$I$__15cControllerNodeiiP15tInstanceRecord);

INCLUDE_ASM("object/counternode", _$_12cCounterNode);

INCLUDE_ASM("object/counternode", __tf12cCounterNode);

INCLUDE_ASM("object/counternode", signal__12cRestoreNodeif);

INCLUDE_ASM("object/counternode", expire__12cRestoreNodeb);

INCLUDE_ASM("object/counternode", __tf12cRestoreNode);

INCLUDE_ASM("object/counternode", signal__9cDeadNodeif);

INCLUDE_ASM("object/counternode", loseFocus__9cDeadNode);

INCLUDE_ASM("object/counternode", expire__9cDeadNodeb);

INCLUDE_ASM("object/counternode", __tf9cDeadNode);

INCLUDE_ASM("object/counternode", getBounds__15cControllerNode);

INCLUDE_ASM("object/counternode", func_0013B750__15cControllerNode);

INCLUDE_ASM("object/counternode", setPosition__15cControllerNodeRC8t4VectorRC8t3Vector);

INCLUDE_ASM("object/counternode", makeBounds__15cControllerNode);

INCLUDE_ASM("object/counternode", func_0013B768__15cControllerNode);

INCLUDE_ASM("object/counternode", bump__15cControllerNodePC12tCollideInfoPC14tIntersectInfo);

INCLUDE_ASM("object/counternode", onCollide__15cControllerNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);

INCLUDE_ASM("object/counternode", func_0013B7A0__15cControllerNode);

INCLUDE_ASM("object/counternode", getInstance__15cControllerNode);

INCLUDE_ASM("object/counternode", hasBounds__15cControllerNode);

INCLUDE_ASM("object/counternode", canWakeUp__15cControllerNode);

INCLUDE_ASM("object/counternode", wakeUp__15cControllerNode);

INCLUDE_ASM("object/counternode", goIdle__15cControllerNode);

INCLUDE_ASM("object/counternode", isIdle__15cControllerNode);

INCLUDE_ASM("object/counternode", __tf15cControllerNode);

INCLUDE_ASM("object/counternode", __tf17cCounterNodeState);

INCLUDE_ASM("object/counternode", func_0013B880);
