#include "common.h"
#include "object/counternode.h"

INCLUDE_ASM("object/counternode", _$_15cControllerNode);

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

INCLUDE_ASM("object/counternode", signal__15cControllerNodeif);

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

INCLUDE_ASM("object/counternode", func_0013AAD0);

INCLUDE_ASM("object/counternode", func_0013AAF8);

INCLUDE_ASM("object/counternode", func_0013ABF0);

INCLUDE_ASM("object/counternode", func_0013AC88);

INCLUDE_ASM("object/counternode", writeToReplayFrame__15cControllerNodeP14cBxReplayFrame);

INCLUDE_ASM("object/counternode", func_0013AF38);

INCLUDE_ASM("object/counternode", func_0013AFB8);

INCLUDE_ASM("object/counternode", func_0013AFF8);

INCLUDE_ASM("object/counternode", func_0013B060);

INCLUDE_ASM("object/counternode", func_0013B078);

INCLUDE_ASM("object/counternode", func_0013B0B0);

INCLUDE_ASM("object/counternode", func_0013B0B8);

INCLUDE_ASM("object/counternode", __12cCounterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", func_0013B178);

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
// 86%, only the mtc1 hazard nop differs (doc/problematic_functions.md)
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

INCLUDE_ASM("object/counternode", func_0013B578);

INCLUDE_ASM("object/counternode", _$_12cCounterNode);
#ifdef SKIP_ASM
cCounterNode::~cCounterNode()
{
}
#endif

INCLUDE_ASM("object/counternode", __tf12cCounterNode);

void func_0013B670()
{
}

void func_0013B678()
{
}

INCLUDE_ASM("object/counternode", func_0013B680);

void func_0013B6D8()
{
}

void func_0013B6E0()
{
}

void func_0013B6E8()
{
}

INCLUDE_ASM("object/counternode", func_0013B6F0);
