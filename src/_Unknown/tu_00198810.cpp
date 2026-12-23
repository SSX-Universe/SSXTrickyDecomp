#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00198810.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);

INCLUDE_ASM("_Unknown/tu_00198810", __15cAnimObjectNodeiP14cBxReplayFrame);

INCLUDE_ASM("_Unknown/tu_00198810", _$_15cAnimObjectNode);
#ifdef SKIP_ASM
cAnimObjectNode::~cAnimObjectNode()
{
    if (Bounds) {
        D_00337C58->Unknown730->Unknown30->func_0014FB38(reinterpret_cast<cBroadPhaseBox*>(Bounds->Box));
        delete Bounds;
    }
    if (Frames) {
        delete[] Frames;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0013B798__15cAnimObjectNodeP12tScriptRiderPC11tScriptPoseT2);
#ifdef SKIP_ASM
// Runs the instance's script, unless it ran less than Unknown18 ticks ago.
void cAnimObjectNode::func_0013B798(tScriptRider* rider, const tScriptPose* start, const tScriptPose* end)
{
    if (Unknown1C == 0) {
        int script = func_0025FE78(&D_00346488, Instance, 1);
        Unknown1C = Unknown18;
        if (script != -1) {
            new ("Script", 0x40000000) cScriptNode(3, script, Instance, rider, start, end);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00198FC0__15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_00199030__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::func_00199030()
{
    if (Unknown18 >= 0 && Unknown1C > 0) {
        Unknown1C--;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", update__15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", loseFocus__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::loseFocus()
{
    int flags = Instance->m_iFlags & 0xFFFF0000;
    Instance->m_iFlags = flags | (flags >> 16) | 2;
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199258__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::func_00199258()
{
    if (Frames) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].update(CurrTime);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0017DF00__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::func_0017DF00()
{
    if (Instance->m_iFlags & 4) {
        func_00199320(Instance, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199320__15cAnimObjectNodeP15tInstanceRecordi);

INCLUDE_ASM("_Unknown/tu_00198810", signal__15cAnimObjectNodeif);

INCLUDE_ASM("_Unknown/tu_00198810", func_001998D0__15cAnimObjectNodei);
#ifdef SKIP_ASM
t4Matrix* cAnimObjectNode::func_001998D0(int index)
{
    if (!Frames) {
        return 0;
    }
    return &Frames[index].FrameMatrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", writeToReplayFrame__15cAnimObjectNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimObjectNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cControllerNode::writeToReplayFrame(data);
    cAnimObjectNodeState* state = this;
    state->StateSize = sizeof(cAnimObjectNodeState);
    state->StateMarker = 0xDEADBEF3;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimObjectNodeState));
    int hasBounds = Bounds != 0;
    data->write(reinterpret_cast<const char*>(&hasBounds), sizeof(hasBounds));
    if (hasBounds) {
        data->write(reinterpret_cast<const char*>(&Bounds->Center), sizeof(t4Vector));
        data->write(reinterpret_cast<const char*>(&Bounds->UnknownC8), sizeof(t3Vector));
    }
    if (FrameCount > 0) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_001999E8__15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_00199CC8__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
void cAnimObjectNode::func_00199CC8(const t4Vector& center, const t3Vector& value)
{
    if (Bounds) {
        Bounds->Center = center;
        Bounds->UnknownC8 = value;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199D08__15cAnimObjectNode);
#ifdef SKIP_ASM
tAnimObjectBounds* cAnimObjectNode::func_00199D08()
{
    return Bounds;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __14cAnimDeltaNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, 0x101, instance, data, start, 1)
{
    Delta = 0.0f;
    AnimActive = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __14cAnimDeltaNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", update__14cAnimDeltaNode);

INCLUDE_ASM("_Unknown/tu_00198810", signal__14cAnimDeltaNodeif);
#ifdef SKIP_ASM
void cAnimDeltaNode::signal(int signal, float arg)
{
    if (signal == 2) {
        Delta += arg / 30.0f;
    } else {
        cAnimObjectNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", writeToReplayFrame__14cAnimDeltaNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __14cAnimComboNodeiP15tInstanceRecordP15tAnimObjectDatai);

INCLUDE_ASM("_Unknown/tu_00198810", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
// 70.7%, see doc/problematic_functions.md
cAnimComboNode::cAnimComboNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
    ComboXform = new ("ComboXform", 0x40000000) t4Matrix[FrameCount];
    data->read(reinterpret_cast<char*>(ComboXform), FrameCount * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", _$_14cAnimComboNode);
#ifdef SKIP_ASM
cAnimComboNode::~cAnimComboNode()
{
    if (ComboXform) {
        delete[] ComboXform;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", update__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::update()
{
    if (AnimComplete2) {
        func_00199030();
        return;
    }
    if (AnimActive2) {
        func_00199030();
        CurrTime2 += AnimSpeed2;
        if (CurrTime2 >= ToTime2) {
            CurrTime2 = ToTime2;
            if (Stop) {
                AnimComplete2 = 1;
            }
            AnimActive2 = 0;
        }
        func_00199258();
    } else {
        cAnimObjectNode::update();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", signal__14cAnimComboNodeif);
#ifdef SKIP_ASM
// 91.6%, see doc/problematic_functions.md
void cAnimComboNode::signal(int signal, float arg)
{
    if (signal == 3) {
        if (!AnimActive2 && !AnimComplete2) {
            if (FrameCount > 0) {
                int frame = 0;
                tModelRecord* model = Instance->m_Model;
                tModelMesh* mesh = model->m_Meshes;
                for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
                    if (mesh->Unknown10) {
                        ComboXform[frame] = Frames[frame].FrameMatrix;
                        frame++;
                    }
                }
            }
            AnimActive2 = 1;
            CurrTime2 = FromTime2;
        }
    } else {
        cAnimObjectNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", loseFocus__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::loseFocus()
{
    if (AnimComplete2) {
        func_0013B7C8();
    } else {
        int flags = Instance->m_iFlags & 0xFFFF0000;
        Instance->m_iFlags = flags | (flags >> 16) | 2;
        delete this;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimComboNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    cAnimComboNodeState* state = this;
    state->ComboSize = sizeof(cAnimComboNodeState);
    state->ComboMarker = 0xDEADBEF4;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimComboNodeState));
    data->write(reinterpret_cast<const char*>(ComboXform), FrameCount * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199258__14cAnimComboNode);
#ifdef SKIP_ASM
// 88.2%, see doc/problematic_functions.md
void cAnimComboNode::func_00199258()
{
    if (Frames) {
        if (AnimActive2 || (StopInPlace && AnimComplete2)) {
            for (int i = 0; i < FrameCount; i++) {
                Frames[i].update(CurrTime2);
            }
            int frame = 0;
            tModelRecord* model = Instance->m_Model;
            tModelMesh* mesh = model->m_Meshes;
            for (int j = 0; j < model->m_iNumMeshes; j++, mesh++) {
                if (mesh->Unknown10) {
                    Frames[frame].func_001CB658(ComboXform[frame]);
                    frame++;
                }
            }
        } else {
            cAnimObjectNode::func_00199258();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai);

INCLUDE_ASM("_Unknown/tu_00198810", __16cAnimTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimTexFlipNodeState*>(this)), sizeof(cAnimTexFlipNodeState));
    Flip.func_00142AF0(Instance, Texture);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", update__16cAnimTexFlipNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_0017DF00__16cAnimTexFlipNode);
#ifdef SKIP_ASM
void cAnimTexFlipNode::func_0017DF00()
{
    if (Instance->m_iFlags & 4) {
        func_00199320(Instance, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199320__16cAnimTexFlipNodeP15tInstanceRecordi);
#ifdef SKIP_ASM
void cAnimTexFlipNode::func_00199320(tInstanceRecord* instance, int flag)
{
    Flip.setupMaterialRecords();
    cAnimObjectNode::func_00199320(instance, flag);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", writeToReplayFrame__16cAnimTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    cAnimTexFlipNodeState* state = this;
    state->FlipSize = sizeof(cAnimTexFlipNodeState);
    state->FlipMarker = 0xDEADBEF5;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimTexFlipNodeState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", _GLOBAL_$I$__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AA18__15cAnimObjectNode);
#ifdef SKIP_ASM
// 62.6%, see doc/problematic_functions.md
bool cAnimObjectNode::func_0019AA18()
{
    t4Vector min(Instance->m_fvMin.Vector.X, Instance->m_fvMin.Vector.Y, Instance->m_fvMin.Vector.Z, 1.0f);
    t4Vector max(Instance->m_fvMax.Vector.X, Instance->m_fvMax.Vector.Y, Instance->m_fvMax.Vector.Z, 1.0f);
    return D_00337C58->Unknown724->func_001E1B10(min, max) != 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AAB0__15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", _$_16cAnimTexFlipNode);
#ifdef SKIP_ASM
cAnimTexFlipNode::~cAnimTexFlipNode()
{}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __tf16cAnimTexFlipNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AD18);

INCLUDE_ASM("_Unknown/tu_00198810", _$_14cAnimDeltaNode);
#ifdef SKIP_ASM
cAnimDeltaNode::~cAnimDeltaNode()
{}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AD90);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019ADE8__15cAnimObjectNode);
#ifdef SKIP_ASM
int cAnimObjectNode::func_0019ADE8()
{
    return FrameCount;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019ADF0__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
void cAnimObjectNode::func_0019ADF0(const t4Vector& center, const t3Vector& value)
{
    func_00199CC8(center, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019ADF8__15cAnimObjectNode);
#ifdef SKIP_ASM
bool cAnimObjectNode::func_0019ADF8()
{
    return Bounds != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AE08);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AE68);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AE90);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AED0);

INCLUDE_ASM("_Unknown/tu_00198810", __tf20cAnimObjectNodeState);

INCLUDE_ASM("_Unknown/tu_00198810", __tf19cAnimComboNodeState);

INCLUDE_ASM("_Unknown/tu_00198810", __tf21cAnimTexFlipNodeState);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019B050);
