#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_00198810.h"
// ai/ai.h isn't included: retail's name strings of this unit have none of the rider's motions, controls and states.
#include "_Unknown/tu_00198810.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "bx/appman.h"
#include "main/game.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"

// Here because the constructors have it in line.
inline void cAnimObjectNode::func_0019AAB0()
{
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    int i;
    FrameCount = 0;
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Unknown10) {
            FrameCount++;
        }
    }
    if (FrameCount) {
        Frames = new ("MeshAnimFrames", 0x50000000) cMeshAnimFrame[FrameCount];
    } else {
        Frames = 0;
    }
    mesh = model->m_Meshes;
    int frame = 0;
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Unknown10) {
            Frames[frame++].setAnimRecord(mesh->Unknown10, CurrTime);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);
#ifdef SKIP_ASM
cAnimObjectNode::cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start,
                                 int flag)
    : cControllerNode(bucket, type, instance)
{
    tModelRecord* model = instance->m_Model;
    Bounds = 0;
    AnimType = data->Type;
    FromTime = data->FromTime < 0.0f ? 0.0f : data->FromTime;
    ToTime = data->ToTime < 0.0f ? model->Unknown14 : data->ToTime;
    Unknown18 = EA::Math::floatToInt(data->Unknown20 * 60.0f);
    FromTime /= 30.0f;
    ToTime /= 30.0f;
    float time = FromTime;
    if (data->RandomStart) {
        time = AIfrand(FromTime, ToTime);
    }
    CurrTime = time;
    if (data->SpeedRange != 0.0f) {
        AnimSpeed = AIrangernd(data->Speed / 30.0f, data->SpeedRange / 30.0f) * (1.0f / 60.0f);
    } else {
        AnimSpeed = data->Speed / 30.0f * (1.0f / 60.0f);
    }
    if (data->Dir == 4) {
        AnimSpeed = -AnimSpeed;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    func_0019AAB0();
    if (flag) {
        cAnimObjectNode::func_00199258();
    }
    Delay = 0;
    AnimActive = 1;
    AnimComplete = 0;
    if (start) {
        Unknown1C = Unknown18;
    } else {
        Unknown1C = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __15cAnimObjectNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimObjectNode::cAnimObjectNode(int bucket, cBxReplayFrame* data) : cControllerNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimObjectNodeState*>(this)), sizeof(cAnimObjectNodeState));
    Bounds = 0;
    int hasBounds;
    data->read(reinterpret_cast<char*>(&hasBounds), sizeof(hasBounds));
    if (hasBounds) {
        cAnimObjectNode::func_0013B760();
        data->read(reinterpret_cast<char*>(&Bounds->Center), sizeof(t4Vector));
        data->read(reinterpret_cast<char*>(&Bounds->UnknownC8), sizeof(t3Vector));
    }
    func_0019AAB0();
    if (FrameCount) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].readFromReplayFrame(data);
        }
    }
    cAnimObjectNode::func_00199258();
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", _$_15cAnimObjectNode);
#ifdef SKIP_ASM
cAnimObjectNode::~cAnimObjectNode()
{
    if (Bounds) {
        D_00337C58->Unknown730->Unknown30->func_0014FB38(&Bounds->Box);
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
#ifdef SKIP_ASM
// Moves the bounds to where the object is.
void cAnimObjectNode::func_00198FC0()
{
    Bounds->Min = Bounds->Center - Bounds->Extent;
    Bounds->Max = Bounds->Center + Bounds->Extent;
    D_00337C58->Unknown730->Unknown30->func_0014FE68(&Bounds->Box);
}
#endif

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
#ifdef SKIP_ASM
void cAnimObjectNode::update()
{
    if (Bounds) {
        func_00198FC0();
    }
    func_00199030();
    if (!AnimComplete) {
        if (AnimActive) {
            if (Delay <= 0.0f) {
                CurrTime += AnimSpeed;
                if (AnimSpeed >= 0.0f) {
                    if (CurrTime >= ToTime) {
                        if (AnimType == 2) {
                            AnimSpeed = -AnimSpeed;
                            CurrTime = ToTime - (CurrTime - ToTime);
                        } else if (AnimType == 1) {
                            CurrTime = FromTime + (CurrTime - ToTime);
                        } else {
                            CurrTime = ToTime;
                        }
                        if (AnimType == 0) {
                            AnimComplete = 1;
                        }
                    }
                } else if (CurrTime <= FromTime) {
                    if (AnimType == 2) {
                        AnimSpeed = -AnimSpeed;
                        CurrTime = FromTime + (FromTime - CurrTime);
                    } else if (AnimType == 1) {
                        CurrTime = ToTime - (FromTime - CurrTime);
                    } else {
                        CurrTime = FromTime;
                    }
                    if (AnimType == 0) {
                        AnimComplete = 1;
                    }
                }
            }
            if (Delay > 0.0f) {
                Delay--;
            }
        }
        func_00199258();
        if (AnimComplete) {
            expire(true);
        }
    }
}
#endif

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
        func_00199320(&Instance->m_fmTransform, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199320__15cAnimObjectNodePC8t4Matrixi);
#ifdef SKIP_ASM
// Draws an instance with the node's frames as its meshes' matrices, when it is in view (or always when flag is 0).
void cAnimObjectNode::func_00199320(const t4Matrix* transform, int flag)
{
    if (flag && !func_0019AA18()) {
        return;
    }
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    t4Matrix matrices[24];
    int frame = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Unknown10) {
            int parent = mesh->Unknown00;
            if (parent != -1) {
                matrices[i] = *func_001998D0(frame++) * matrices[parent];
            } else {
                matrices[i] = *func_001998D0(frame++);
            }
        } else {
            int parent = mesh->Unknown00;
            if (parent != -1) {
                matrices[i] = *mesh->Unknown14 * matrices[parent];
            } else {
                matrices[i] = *mesh->Unknown14;
            }
        }
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (func_0013B7B0() || (model->Unknown10 & 2)) {
        graphics->func_001E9478(0, 2, 0.01f);
        graphics->RenderModel(model, Instance->m_MaterialBlock, *transform, &Instance->Unknown40, matrices, 0);
        graphics->func_001E9478(0, 2, 0.08f);
    } else {
        tLightMats lights;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector ambient;
        t4Vector position = getMatrixPosition(*transform);
        func_0025A160(&D_00346488, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        func_001CE140(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        func_001CE310(&lights, transform);
        graphics->func_001E9478(0, 2, 0.01f);
        graphics->RenderModel(model, Instance->m_MaterialBlock, *transform, &lights.Matrix0, matrices, 0);
        graphics->func_001E9478(0, 2, 0.08f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", signal__15cAnimObjectNodeif);
#ifdef SKIP_ASM
void cAnimObjectNode::signal(int signal, float arg)
{
    if (signal == 1) {
        Delay = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == 4) {
        float time = arg / 30.0f;
        if (time >= FromTime && time <= ToTime) {
            CurrTime = time;
        }
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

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

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C338);

INCLUDE_ASM("_Unknown/tu_00198810", func_0013B760__15cAnimObjectNode);
#ifdef SKIP_ASM
// Makes the bounds: a cube around the instance that holds it whichever way it is turned.
void cAnimObjectNode::func_0013B760()
{
    Bounds = new ("AnimOverlapInfo", 0x40000000) tAnimObjectBounds;
    t4Vector min = t4Vector(Instance->m_fvMin, 1.0f) - Instance->getPosition();
    t4Vector max = t4Vector(Instance->m_fvMax, 1.0f) - Instance->getPosition();
    float extent = 1e-10f;
    if (extent < EA::Math::fAbs(min.Vector.X)) {
        extent = EA::Math::fAbs(min.Vector.X);
    }
    if (extent < EA::Math::fAbs(max.Vector.X)) {
        extent = EA::Math::fAbs(max.Vector.X);
    }
    if (extent < EA::Math::fAbs(min.Vector.Y)) {
        extent = EA::Math::fAbs(min.Vector.Y);
    }
    if (extent < EA::Math::fAbs(max.Vector.Y)) {
        extent = EA::Math::fAbs(max.Vector.Y);
    }
    if (extent < EA::Math::fAbs(min.Vector.Z)) {
        extent = EA::Math::fAbs(min.Vector.Z);
    }
    if (extent < EA::Math::fAbs(max.Vector.Z)) {
        extent = EA::Math::fAbs(max.Vector.Z);
    }
    Bounds->Center = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Bounds->UnknownC8 = asVector3(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    Bounds->Extent = t4Vector(extent, extent, extent, 0.0f);
    Bounds->Min = Instance->getPosition() + t4Vector(-extent, -extent, -extent, 0.0f);
    Bounds->Max = Instance->getPosition() + t4Vector(extent, extent, extent, 0.0f);
    Bounds->Box.setOwner(this);
    func_001507E8(&Bounds->Box, &Bounds->Min, &Bounds->Max);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Bounds->Box);
    Instance->m_iFlags &= ~0x60u;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_00198810", func_0013B748__15cAnimObjectNode);
#ifdef SKIP_ASM
tAnimObjectBounds* cAnimObjectNode::func_0013B748()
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
#ifdef SKIP_ASM
void cAnimDeltaNode::update()
{
    if (AnimComplete) {
        func_00199030();
        return;
    }
    if (Delta >= 0.0f) {
        if (Delta > 0.0f) {
            Delta -= fabsf(AnimSpeed);
            if (Delta < 0.0f) {
                Delta = 0.0f;
            }
        }
        cAnimObjectNode::update();
        if (Delta > 0.0f) {
            AnimActive = 1;
        } else {
            AnimActive = 0;
        }
    } else {
        func_00199030();
        if (Delay > 0) {
            Delay--;
        }
        if (AnimComplete) {
            expire(true);
        }
    }
}
#endif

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
#ifdef SKIP_ASM
cAnimComboNode::cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, 0x102, instance, data, start, 0)
{
    tModelRecord* model = instance->m_Model;
    tAnimComboData* combo = static_cast<tAnimComboData*>(data);
    FromTime2 = combo->StartTime < 0.0f ? data->ToTime : combo->StartTime;
    ToTime2 = combo->EndTime < 0.0f ? model->Unknown14 : combo->EndTime;
    FromTime2 /= 30.0f;
    ToTime2 /= 30.0f;
    AnimSpeed2 = combo->ComboSpeed / 30.0f * (1.0f / 60.0f);
    Stop = combo->StopAtEnd != 0;
    StopInPlace = combo->StopAtEnd < 0;
    ComboXform = new ("ComboXform", 0x40000000) t4Matrix[FrameCount];
    AnimActive2 = 0;
    AnimComplete2 = 0;
    CurrTime2 = 0.0f;
    cAnimComboNode::func_00199258();
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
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
                        ComboXform[frame] = Frames[frame].getFrameMatrix();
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
    state->StateSize = sizeof(cAnimComboNodeState);
    state->StateMarker = 0xDEADBEF4;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimComboNodeState));
    data->write(reinterpret_cast<const char*>(ComboXform), FrameCount * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199258__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::func_00199258()
{
    if (!Frames) {
        return;
    }
    if (AnimActive2 || (StopInPlace && AnimComplete2)) {
        int i;
        for (i = 0; i < FrameCount; i++) {
            Frames[i].update(CurrTime2);
        }
        tModelRecord* model = Instance->m_Model;
        tModelMesh* mesh = model->m_Meshes;
        i = 0;
        for (int j = 0; j < model->m_iNumMeshes; j++, mesh++) {
            if (mesh->Unknown10) {
                Frames[i].transform(ComboXform[i]);
                i++;
            }
        }
    } else {
        cAnimObjectNode::func_00199258();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, 0x103, instance, data, start, 1)
{
    tAnimTexFlipData* flipData = static_cast<tAnimTexFlipData*>(data);
    float step = flipData->FlipSpeed * (1.0f / 60.0f);
    float texture = flipData->StartTexture;
    FlipTime = 0.0f;
    FlipStep = step;
    float first = FlipTime;
    if (texture < first) {
        Texture = EA::Math::floatToInt(EA::Math::fCeil(frand(8.0f) + first));
    } else {
        Texture = flipData->StartTexture;
    }
    if (flipData->StartTexture == -2.0f) {
        RandomTexture = 1;
    } else {
        RandomTexture = 0;
    }
    Flip.func_00142AF0(Instance, Texture);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", __16cAnimTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, cBxReplayFrame* data) : cAnimObjectNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimTexFlipNodeState*>(this)), sizeof(cAnimTexFlipNodeState));
    Flip.func_00142AF0(Instance, Texture);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", update__16cAnimTexFlipNode);
#ifdef SKIP_ASM
void cAnimTexFlipNode::update()
{
    if (FlipStep > 0.0f) {
        FlipTime += FlipStep;
        if (FlipTime >= 1.0f) {
            FlipTime -= 1.0f;
            if (RandomTexture && Flip.getNumTextures() >= 2) {
                Texture = EA::Math::floatToInt(
                    EA::Math::fCeil(frand(0.0f, static_cast<float>(Flip.getNumTextures() - 1))));
            } else {
                Texture++;
                if (Texture >= Flip.getNumTextures()) {
                    Texture = 0;
                }
            }
            Flip.func_00142C78(Texture);
        }
    }
    cAnimObjectNode::update();
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0017DF00__16cAnimTexFlipNode);
#ifdef SKIP_ASM
void cAnimTexFlipNode::func_0017DF00()
{
    if (Instance->m_iFlags & 4) {
        func_00199320(&Instance->m_fmTransform, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_00199320__16cAnimTexFlipNodePC8t4Matrixi);
#ifdef SKIP_ASM
void cAnimTexFlipNode::func_00199320(const t4Matrix* transform, int flag)
{
    Flip.setupMaterialRecords();
    cAnimObjectNode::func_00199320(transform, flag);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", writeToReplayFrame__16cAnimTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimTexFlipNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    cAnimTexFlipNodeState* state = this;
    state->StateSize = sizeof(cAnimTexFlipNodeState);
    state->StateMarker = 0xDEADBEF5;
    data->write(reinterpret_cast<const char*>(state), sizeof(cAnimTexFlipNodeState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", _GLOBAL_$I$__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AA18__15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AAB0__15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", _$_16cAnimTexFlipNode);
#ifdef SKIP_ASM
cAnimTexFlipNode::~cAnimTexFlipNode()
{}
#endif

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C358);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C368);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C460);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C558);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C650);

INCLUDE_ASM("_Unknown/tu_00198810", __tf16cAnimTexFlipNode);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C780);

INCLUDE_ASM("_Unknown/tu_00198810", __tf14cAnimComboNode);

INCLUDE_ASM("_Unknown/tu_00198810", _$_14cAnimDeltaNode);
#ifdef SKIP_ASM
cAnimDeltaNode::~cAnimDeltaNode()
{}
#endif

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C7A8);

INCLUDE_ASM("_Unknown/tu_00198810", __tf14cAnimDeltaNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019ADE8__15cAnimObjectNode);
#ifdef SKIP_ASM
int cAnimObjectNode::func_0019ADE8()
{
    return FrameCount;
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0013B758__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
void cAnimObjectNode::func_0013B758(const t4Vector& center, const t3Vector& value)
{
    func_00199CC8(center, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0013B7B0__15cAnimObjectNode);
#ifdef SKIP_ASM
int cAnimObjectNode::func_0013B7B0()
{
    return Bounds != 0;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C7D0);

INCLUDE_ASM("_Unknown/tu_00198810", __tf15cAnimObjectNode);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AE68);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AE90__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0019AE90(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00198810", func_0019AED0__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete[]).
void func_0019AED0(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C7F0);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C800);

INCLUDE_ASM("_Unknown/tu_00198810", __tf20cAnimObjectNodeState);

INCLUDE_RODATA("_Unknown/tu_00198810", D_0038C910);

INCLUDE_ASM("_Unknown/tu_00198810", __tf19cAnimComboNodeState);

INCLUDE_ASM("_Unknown/tu_00198810", __tf21cAnimTexFlipNodeState);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019B050);

INCLUDE_ASM("_Unknown/tu_00198810", func_0019B090);
