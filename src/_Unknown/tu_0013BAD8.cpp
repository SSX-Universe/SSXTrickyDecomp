#include "common.h"
#include "object/scriptnode.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BAD8__FPCc);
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

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BB88__FPCc);
#ifdef SKIP_ASM
void func_0013BB88(const char* name)
{
    int script = func_00260DD8(&D_00346488, name);
    if (script >= 0) {
        func_0013BBC0(script);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BBC0__Fi);

INCLUDE_ASM("_Unknown/tu_0013BAD8", __11cScriptNodeiiP12tScriptRiderPC11tScriptPoseT4);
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

INCLUDE_ASM("_Unknown/tu_0013BAD8", _$_11cScriptNode);
#ifdef SKIP_ASM
cScriptNode::~cScriptNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BD38__11cScriptNode);
#ifdef SKIP_ASM
void cScriptNode::func_0013BD38()
{
    func_0013BE78();
}
#endif

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BD40);

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BE78__11cScriptNode);
#ifdef SKIP_ASM
// 93%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013BFD0__11cScriptNode);

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013C5D0);

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013D0B8);

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013D130);

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013D2F8);

INCLUDE_ASM("_Unknown/tu_0013BAD8", writeToReplayFrame__11cScriptNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
// 49%, see doc/problematic_functions.md
// Writes the state block, with the script and pose pointers made relative to their tables, then the rider's index,
// the script's offset and whatever func_00192F30 saves for the node.
void cScriptNode::writeToReplayFrame(cBxReplayFrame* data)
{
    int saved[2];

    cBxSortObjNode::writeToReplayFrame(data);
    StateSize = 0xB0;
    StateMarker = 0xDEADBF01;
    End.Unknown30 -= D_00346488.PoseBase;
    data->write(reinterpret_cast<const char*>(&StateSize), 0xB0);
    End.Unknown30 += D_00346488.PoseBase;
    saved[1] = reinterpret_cast<int>(Script) - D_00346488.ScriptBase;
    saved[0] = Rider != 0 ? Rider->Index : -1;
    data->write(reinterpret_cast<const char*>(saved), 8);
    func_00192F30(data, Unknown0E4, data);
}
#endif

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013D4B8);

INCLUDE_ASM("_Unknown/tu_0013BAD8", func_0013D538__FiPv);
#ifdef SKIP_ASM
void func_0013D538(int script, void* unknown)
{
    new ("Script", 0x40000000) cScriptNode(3, script, unknown, 0, 0, 0);
}
#endif
