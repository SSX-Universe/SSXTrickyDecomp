// Descriptive file name (the real one isn't known).
#include "common.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "bx/appman.h"
#include "ai/ai.h"
#include "realmem.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("object/scriptnode", func_0013BAD8__FPCc);
#ifdef SKIP_ASM
// Starts the script of this name, ending any node that already plays it.
void func_0013BAD8(const char* name)
{
    int script = func_00260DD8(&D_00346488, name);
    if (script >= 0) {
        func_0013BBC0(script);
        new ("Script", 0x40000000) cScriptNode(3, name, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", func_0013BB88__FPCc);
#ifdef SKIP_ASM
void func_0013BB88(const char* name)
{
    int script = func_00260DD8(&D_00346488, name);
    if (script >= 0) {
        func_0013BBC0(script);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", func_0013BBC0__Fi);
#ifdef SKIP_ASM
static inline bool isScript(const cBxTypeObjNode* node) { return node->ObjNodeType == 0x3E9; }
void func_0013BBC0(int script)
{
    tScriptData* data = func_00260E68(&D_00346488, script);
    if (data) {
        cBxObjNode* node = gBucketMan.first(3);
        while (node) {
            cBxTypeObjNode* typed = static_cast<cBxTypeObjNode*>(node);
            if (isScript(typed)) {
                cScriptNode* scriptNode = static_cast<cScriptNode*>(typed);
                if (scriptNode->Script == data) {
                    delete scriptNode;
                    return;
                }
            }
            node = gBucketMan.next(node, 3);
        }
    }
}
#endif

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiiP12tScriptRiderPC11tScriptPoseT4);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, const int script, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
    : cBxSortObjNode(bucket, 0x3E9)
{
    func_0013BA30(rider, start, end);
    Unknown0E4 = 0;
    Script = func_00260E68(&D_00346488, script);
    Unknown3C = 0;
    Unknown40 = 0.0f;
    Unknown38 = 0;
    func_0013BE78();
}
#endif

INCLUDE_ASM("object/scriptnode", _$_11cScriptNode);
#ifdef SKIP_ASM
cScriptNode::~cScriptNode()
{
}
#endif

INCLUDE_ASM("object/scriptnode", update__11cScriptNode);
#ifdef SKIP_ASM
void cScriptNode::update()
{
    func_0013BE78();
}
#endif

INCLUDE_ASM("object/scriptnode", func_0013BD40__FP15tInstanceRecordP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Starts the collision script of an instance, or tells the node that drives it about the collision.
void func_0013BD40(tInstanceRecord* inst, tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (inst->m_pActiveNode == 0 || inst->m_pActiveNode->func_0013B7D0()) {
        int script = func_0025FE78(&D_00346488, inst, 1);
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, inst, rider, start, end);
        }
    } else {
        inst->m_pActiveNode->func_0013B798(rider, start, end);
    }
}
#endif

INCLUDE_ASM("object/scriptnode", func_0013BE78__11cScriptNode);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
// Counts the delay down, then runs the script's commands until one has to wait or the script ends; then deletes the node.
void cScriptNode::func_0013BE78()
{
    if (Unknown40 > 0.0f) {
        Unknown40 = Unknown40 - 1.0f / 60.0f;
        if (Unknown40 >= 0.0f) {
            return;
        }
        Unknown40 = 0.0f;
    }
    if (Script == 0 || !(Unknown38 < Script->NumCommands)) {
        delete this;
        return;
    }
    while (Unknown38 < Script->NumCommands) {
        int result = func_0013BFD0();
        if (result == 0) {
            Unknown3C += reinterpret_cast<tScriptCommand*>(Script->Commands + Unknown3C)->Size;
            Unknown38++;
            if (Unknown38 < Script->NumCommands) {
                return;
            }
            break;
        }
        if (result == -1) {
            delete this;
            return;
        }
        Unknown3C += reinterpret_cast<tScriptCommand*>(Script->Commands + Unknown3C)->Size;
        Unknown38++;
    }
    delete this;
}
#endif

INCLUDE_ASM("object/scriptnode", func_0013BFD0__11cScriptNode);

INCLUDE_ASM("object/scriptnode", func_0013C5D0);

INCLUDE_ASM("object/scriptnode", func_0013D0B8__11cScriptNodeP15tMakeCameraData);
#ifdef SKIP_ASM
void cScriptNode::func_0013D0B8(tMakeCameraData* data)
{
    new ("Camera", 0x40000000) cCameraNode(3, data);
}
#endif

INCLUDE_ASM("object/scriptnode", func_0013D130);

INCLUDE_ASM("object/scriptnode", __11cScriptNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cScriptNode::cScriptNode(const int bucket, cBxReplayFrame* data) : cBxSortObjNode(bucket, data)
{
    read(data);
    int saved[2];
    data->read(reinterpret_cast<char*>(saved), 8);
    Script = reinterpret_cast<tScriptData*>(D_00346488.ScriptBase + saved[1]);
    if (saved[0] == -1) {
        Rider = 0;
    } else {
        Rider = reinterpret_cast<tScriptRider*>(D_00337C58->Unknown730->Unknown1C->Boarders[saved[0]]);
    }
    Unknown0E4 = func_00192DF0(data, data);
}
#endif

INCLUDE_ASM("object/scriptnode", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// Writes the state block, with the script and pose pointers made relative to their tables, then the rider's index,
// the script's offset and whatever func_00192F30 saves for the node.
void cScriptNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    write(data);
    int saved[2];
    saved[1] = reinterpret_cast<int>(Script) - D_00346488.ScriptBase;
    if (Rider) {
        saved[0] = Rider->Index;
    } else {
        saved[0] = -1;
    }
    data->write(reinterpret_cast<const char*>(saved), 8);
    func_00192F30(data, Unknown0E4, data);
}
#endif

INCLUDE_ASM("object/scriptnode", _GLOBAL_$I$func_0013BAD8__FPCc);

INCLUDE_ASM("object/scriptnode", func_0013D538__FiPv);
#ifdef SKIP_ASM
void func_0013D538(int script, void* unknown)
{
    new ("Script", 0x40000000) cScriptNode(3, script, unknown, 0, 0, 0);
}
#endif
