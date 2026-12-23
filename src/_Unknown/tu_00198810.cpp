#include "common.h"
#ifdef SKIP_ASM
#include "object/railmannode.h"
#include "realmem.h"

// descriptive name
struct tAnimObjectData;

// Animating course objects. The state precedes the controller in each replay constructor.
class cAnimObjectNodeState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ char Unknown08[4];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[8];
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ char Unknown20[4];
    /* 0x24 */ float Time;
    /* 0x28 */ char Unknown28[8];
};

// descriptive name
struct tAnimObjectBounds {
    /* 0x00 */ t4Vector Center;
    /* 0x10 */ t4Vector Extent;
    /* 0x20 */ t4Vector Min;
    /* 0x30 */ t4Vector Max;
    /* 0x40 */ char Unknown40[0x88];
    /* 0xC8 */ t3Vector UnknownC8;
};

class cAnimObjectNode : public cAnimObjectNodeState, public cControllerNode {
public:
    cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start, int flag);
    cAnimObjectNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimObjectNode();
    virtual void update();
    virtual void func_0017DF00();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void signal(int signal, float arg);
    void func_00199030();
    virtual void loseFocus();
    virtual void func_00199258();
    virtual void func_00199320(tInstanceRecord* instance, int flag);
    virtual int func_0019ADE8();
    t4Matrix* func_001998D0(int index);
    void func_00199CC8(const t4Vector& center, const t3Vector& value);
    tAnimObjectBounds* func_00199D08();
    bool func_0019ADF8();

    /* 0x5C */ int FrameCount;
    /* 0x60 */ cMeshAnimFrame* Frames;
    /* 0x64 */ tAnimObjectBounds* Bounds;
};

class cAnimDeltaNode : public cAnimObjectNode {
public:
    cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start);
    cAnimDeltaNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimDeltaNode();
    virtual void signal(int signal, float arg);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x68 */ float Delta;
};

class cAnimComboNodeState {
public:
    /* 0x00 */ int ComboSize;
    /* 0x04 */ int ComboMarker;
    /* 0x08 */ float AnimSpeed2;
    /* 0x0C */ float CurrTime2;
    /* 0x10 */ float FromTime2;
    /* 0x14 */ float ToTime2;
    /* 0x18 */ char AnimActive2;
    /* 0x19 */ char AnimComplete2;
    /* 0x1A */ char Stop;
    /* 0x1B */ char StopInPlace;
};

class cAnimComboNode : public cAnimComboNodeState, public cAnimObjectNode {
public:
    cAnimComboNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimComboNode();
    virtual void func_00199258();
    virtual void signal(int signal, float arg);
    virtual void loseFocus();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x84 */ t4Matrix* ComboXform;
};

class cAnimTexFlipNodeState {
public:
    /* 0x00 */ int FlipSize;
    /* 0x04 */ int FlipMarker;
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ int Texture;
    /* 0x14 */ char Unknown14[4];
};

class cAnimTexFlipNode : public cAnimTexFlipNodeState, public cAnimObjectNode {
public:
    cAnimTexFlipNode(int bucket, cBxReplayFrame* data);
    virtual ~cAnimTexFlipNode();
    virtual void func_0017DF00();
    virtual void func_00199320(tInstanceRecord* instance, int flag);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    /* 0x80 */ cTexFlip Flip;
};
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);

INCLUDE_ASM("_Unknown/tu_00198810", __15cAnimObjectNodeiP14cBxReplayFrame);

INCLUDE_ASM("_Unknown/tu_00198810", _$_15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_00198EB8);

INCLUDE_ASM("_Unknown/tu_00198810", func_00198FC0);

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
// 87.2%, see doc/problematic_functions.md
void cAnimObjectNode::func_00199258()
{
    if (Frames) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].update(Time);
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

INCLUDE_ASM("_Unknown/tu_00198810", func_001999E8);

INCLUDE_ASM("_Unknown/tu_00198810", func_00199CC8__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
// 73.8%, see doc/problematic_functions.md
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
    Unknown0C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __14cAnimDeltaNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199DB8);

INCLUDE_ASM("_Unknown/tu_00198810", signal__14cAnimDeltaNodeif);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_00198810", func_00199F20);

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
// 97.8%, see doc/problematic_functions.md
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
// 69.5%, see doc/problematic_functions.md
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
// 83.3%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_00198810", func_0019A5A8);

INCLUDE_ASM("_Unknown/tu_00198810", __16cAnimTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimTexFlipNodeState*>(this)), sizeof(cAnimTexFlipNodeState));
    Flip.func_00142AF0(Instance, Texture);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019A778);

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

INCLUDE_ASM("_Unknown/tu_00198810", func_0019A998);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AA18);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AAB0);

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

INCLUDE_ASM("_Unknown/tu_00198810", func_0019ADF0);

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
