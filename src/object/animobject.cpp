#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#pragma implementation "animobject.h"
#include "bx/appman.h"
#include "util/courseresolve.h"
#include "main/game.h"
#include "intersect/tree.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/railmannode.h"
#include "object/animobject.h"
#include "ai/boarder.h"
#include "main/memcard.h"
#include "object/scriptnode.h"
#include "realmem.h"
#include "render/lightman.h"
#include "render/graphicsman.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "intersect/intersect.h"
#include "ui/overlaycolours.h"

inline void cAnimObjectNode::createFrames()
{
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    int i;
    FrameCount = 0;
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Animation) {
            FrameCount++;
        }
    }
    if (FrameCount) {
        Frames = new ("MeshAnimFrames", MEMF_POOL | 0x10000000) cMeshAnimFrame[FrameCount];
    } else {
        Frames = 0;
    }
    mesh = model->m_Meshes;
    int frame = 0;
    for (i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Animation) {
            Frames[frame++].setAnimRecord(mesh->Animation, CurrTime);
        }
    }
}

inline bool cAnimObjectNode::isInView()
{
    t4Vector min(Instance->m_fvMin, 1.0f);
    t4Vector max(Instance->m_fvMax, 1.0f);
    return cAppMan::TheAppMan->GraphicsMan->ClipBoxToView(min, max) != GM_CLIPCODE_OUTSIDE;
}
#endif

INCLUDE_ASM("object/animobject", __15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);
#ifdef SKIP_ASM
cAnimObjectNode::cAnimObjectNode(int bucket, int type, tInstanceRecord* instance, tAnimObjectData* data, int start,
                                 int cacheNow)
    : cControllerNode(bucket, type, instance)
{
    tModelRecord* model = instance->m_Model;
    Bounds = 0;
    AnimType = data->Type;
    FromTime = data->FromTime < 0.0f ? 0.0f : data->FromTime;
    ToTime = data->ToTime < 0.0f ? model->AnimTime : data->ToTime;
    ScriptInterval = EA::Math::floatToInt(data->ScriptInterval * 60.0f);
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
    if (data->Dir == kAnimDir_Backwards) {
        AnimSpeed = -AnimSpeed;
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~INST_DRAWN_BY_COURSE) | INST_DRAWN_BY_NODE;
    createFrames();
    if (cacheNow) {
        cAnimObjectNode::cacheFrame();
    }
    Delay = 0;
    AnimActive = 1;
    AnimComplete = 0;
    if (start) {
        ScriptDelay = ScriptInterval;
    } else {
        ScriptDelay = 0;
    }
}
#endif

INCLUDE_ASM("object/animobject", __15cAnimObjectNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimObjectNode::cAnimObjectNode(int bucket, cBxReplayFrame* frame) : cControllerNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAnimObjectNodeState*>(this)), sizeof(cAnimObjectNodeState));
    Bounds = 0;
    int hasBounds;
    frame->read(reinterpret_cast<char*>(&hasBounds), sizeof(hasBounds));
    if (hasBounds) {
        cAnimObjectNode::makeBounds();
        frame->read(reinterpret_cast<char*>(&Bounds->Center), sizeof(t4Vector));
        frame->read(reinterpret_cast<char*>(&Bounds->Rotation), sizeof(t3Vector));
    }
    createFrames();
    if (FrameCount) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].readFromReplayFrame(frame);
        }
    }
    cAnimObjectNode::cacheFrame();
}
#endif

INCLUDE_ASM("object/animobject", _$_15cAnimObjectNode);
#ifdef SKIP_ASM
cAnimObjectNode::~cAnimObjectNode()
{
    if (Bounds) {
        cAppMan::TheAppMan->Game->OverlapMan->removeBox(&Bounds->Box);
        delete Bounds;
    }
    if (Frames) {
        delete[] Frames;
    }
}
#endif

INCLUDE_ASM("object/animobject", onCollide__15cAnimObjectNodeP8cBoarderPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
// Runs the instance's script, unless it ran a short time ago.
void cAnimObjectNode::onCollide(cBoarder* rider, const tCollideInfo* start, const tIntersectInfo* end)
{
    if (ScriptDelay == 0) {
        int script = getWScriptHeaderId(&gCourseData, Instance, kInstanceScript_OnCollide);
        ScriptDelay = ScriptInterval;
        if (script != -1) {
            new ("Script", MEMF_POOL) cScriptNode(kBucket_Objects, script, Instance, rider, start, end);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", updateBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::updateBounds()
{
    Bounds->Min = Bounds->Center - Bounds->Extent;
    Bounds->Max = Bounds->Center + Bounds->Extent;
    cAppMan::TheAppMan->Game->OverlapMan->updateBox(&Bounds->Box);
}
#endif

INCLUDE_ASM("object/animobject", countScriptDelay__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::countScriptDelay()
{
    if (ScriptInterval >= 0 && ScriptDelay > 0) {
        ScriptDelay--;
    }
}
#endif

INCLUDE_ASM("object/animobject", update__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::update()
{
    if (Bounds) {
        updateBounds();
    }
    countScriptDelay();
    if (!AnimComplete) {
        if (AnimActive) {
            if (Delay <= 0.0f) {
                CurrTime += AnimSpeed;
                if (AnimSpeed >= 0.0f) {
                    if (CurrTime >= ToTime) {
                        if (AnimType == kAnimObject_BackAndForth) {
                            AnimSpeed = -AnimSpeed;
                            CurrTime = ToTime - (CurrTime - ToTime);
                        } else if (AnimType == kAnimObject_Again) {
                            CurrTime = FromTime + (CurrTime - ToTime);
                        } else {
                            CurrTime = ToTime;
                        }
                        if (AnimType == kAnimObject_Once) {
                            AnimComplete = 1;
                        }
                    }
                } else if (CurrTime <= FromTime) {
                    if (AnimType == kAnimObject_BackAndForth) {
                        AnimSpeed = -AnimSpeed;
                        CurrTime = FromTime + (FromTime - CurrTime);
                    } else if (AnimType == kAnimObject_Again) {
                        CurrTime = ToTime - (FromTime - CurrTime);
                    } else {
                        CurrTime = FromTime;
                    }
                    if (AnimType == kAnimObject_Once) {
                        AnimComplete = 1;
                    }
                }
            }
            if (Delay > 0.0f) {
                Delay--;
            }
        }
        cacheFrame();
        if (AnimComplete) {
            expire(true);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", loseFocus__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::loseFocus()
{
    int startFlags = Instance->m_iFlags & INST_START_FLAGS;
    Instance->m_iFlags = startFlags | (startFlags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
    delete this;
}
#endif

INCLUDE_ASM("object/animobject", cacheFrame__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::cacheFrame()
{
    if (Frames) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].update(CurrTime);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", render__15cAnimObjectNode);
#ifdef SKIP_ASM
void cAnimObjectNode::render()
{
    if (Instance->m_iFlags & INST_DRAWN_BY_NODE) {
        drawInstance(&Instance->m_fmTransform, 1);
    }
}
#endif

INCLUDE_ASM("object/animobject", drawInstance__15cAnimObjectNodePC8t4Matrixi);
#ifdef SKIP_ASM
// Draws an instance with the node's frames as its meshes' matrices, when it is in view, or always without clip.
void cAnimObjectNode::drawInstance(const t4Matrix* transform, int clip)
{
    if (clip && !isInView()) {
        return;
    }
    tModelRecord* model = Instance->m_Model;
    tModelMesh* mesh = model->m_Meshes;
    t4Matrix matrices[MAX_MODEL_MESHES];
    int frame = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->Animation) {
            int parent = mesh->Parent;
            if (parent != -1) {
                matrices[i] = *getFrameMatrix(frame++) * matrices[parent];
            } else {
                matrices[i] = *getFrameMatrix(frame++);
            }
        } else {
            int parent = mesh->Parent;
            if (parent != -1) {
                matrices[i] = *mesh->Matrix * matrices[parent];
            } else {
                matrices[i] = *mesh->Matrix;
            }
        }
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (hasBounds() || (model->Flags & MODEL_OWN_LIGHT)) {
        graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.01f);
        graphics->RenderModel(model, Instance->m_MaterialBlock, *transform, Instance->LightMats, matrices, 0);
        graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    } else {
        tLightMats lights;
        t4Vector colours[3];
        t4Vector directions[3];
        t4Vector ambient;
        t4Vector position = getMatrixPosition(*transform);
        getLightsAt(&gCourseData, &position, reinterpret_cast<tBoarderRenderVector*>(&ambient),
                      reinterpret_cast<tBoarderRenderVector*>(colours),
                      reinterpret_cast<tBoarderRenderVector*>(directions));
        setLightMats(&lights, &ambient, &directions[0], &colours[0], &directions[1], &colours[1], &directions[2],
                      &colours[2]);
        turnLightMats(&lights, transform);
        graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.01f);
        graphics->RenderModel(model, Instance->m_MaterialBlock, *transform, lights.getMatrices(), matrices, 0);
        graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    }
}
#endif

INCLUDE_ASM("object/animobject", signal__15cAnimObjectNodeif);
#ifdef SKIP_ASM
void cAnimObjectNode::signal(int signal, float arg)
{
    if (signal == kAnimSignal_Delay) {
        Delay = EA::Math::floatToInt(arg * 60.0f);
    } else if (signal == kAnimSignal_SetTime) {
        float time = arg / 30.0f;
        if (time >= FromTime && time <= ToTime) {
            CurrTime = time;
        }
    } else {
        cControllerNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/animobject", getFrameMatrix__15cAnimObjectNodei);
#ifdef SKIP_ASM
t4Matrix* cAnimObjectNode::getFrameMatrix(int index)
{
    if (!Frames) {
        return 0;
    }
    return &Frames[index].FrameMatrix;
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__15cAnimObjectNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimObjectNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cControllerNode::writeToReplayFrame(frame);
    cAnimObjectNodeState* state = this;
    state->StateSize = sizeof(cAnimObjectNodeState);
    state->StateMarker = kStateMarker_AnimObjectNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAnimObjectNodeState));
    int hasBounds = Bounds != 0;
    frame->write(reinterpret_cast<const char*>(&hasBounds), sizeof(hasBounds));
    if (hasBounds) {
        frame->write(reinterpret_cast<const char*>(&Bounds->Center), sizeof(t4Vector));
        frame->write(reinterpret_cast<const char*>(&Bounds->Rotation), sizeof(t3Vector));
    }
    if (FrameCount > 0) {
        for (int i = 0; i < FrameCount; i++) {
            Frames[i].writeToReplayFrame(frame);
        }
    }
}
#endif

INCLUDE_RODATA("object/animobject", D_0038C338);

INCLUDE_ASM("object/animobject", makeBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
// Makes the bounds: a cube around the instance that holds it whichever way it is turned.
void cAnimObjectNode::makeBounds()
{
    Bounds = new ("AnimOverlapInfo", MEMF_POOL) tAnimObjectBounds;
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
    Bounds->Rotation = asVector3(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
    Bounds->Extent = t4Vector(extent, extent, extent, 0.0f);
    Bounds->Min = Instance->getPosition() + t4Vector(-extent, -extent, -extent, 0.0f);
    Bounds->Max = Instance->getPosition() + t4Vector(extent, extent, extent, 0.0f);
    Bounds->Box.setOwner(this);
    Bounds->Box.setBounds(&Bounds->Min, &Bounds->Max);
    cAppMan::TheAppMan->Game->OverlapMan->addBox(&Bounds->Box);
    Instance->m_iFlags &= ~(INST_CAN_BE_HIT | INST_HIT_BY_NODE);
}
#endif

INCLUDE_ASM("object/animobject", setBoundsPose__15cAnimObjectNodeRC8t4VectorRC8t3Vector);
#ifdef SKIP_ASM
void cAnimObjectNode::setBoundsPose(const t4Vector& center, const t3Vector& rotation)
{
    if (Bounds) {
        Bounds->Center = center;
        Bounds->Rotation = rotation;
    }
}
#endif

INCLUDE_ASM("object/animobject", getBounds__15cAnimObjectNode);
#ifdef SKIP_ASM
tAnimObjectBounds* cAnimObjectNode::getBounds()
{
    return Bounds;
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimDeltaNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, ATYPE_ANIMDELTA, instance, data, start, 1)
{
    Delta = 0.0f;
    AnimActive = 0;
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimDeltaNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimDeltaNode::cAnimDeltaNode(int bucket, cBxReplayFrame* frame) : cAnimObjectNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("object/animobject", update__14cAnimDeltaNode);
#ifdef SKIP_ASM
// Takes a tick off what is left to play, and lets the animation run while there is some.
void cAnimDeltaNode::update()
{
    if (AnimComplete) {
        countScriptDelay();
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
        countScriptDelay();
        if (Delay > 0) {
            Delay--;
        }
        if (AnimComplete) {
            expire(true);
        }
    }
}
#endif

INCLUDE_ASM("object/animobject", signal__14cAnimDeltaNodeif);
#ifdef SKIP_ASM
void cAnimDeltaNode::signal(int signal, float arg)
{
    if (signal == kAnimSignal_Advance) {
        Delta += arg / 30.0f;
    } else {
        cAnimObjectNode::signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__14cAnimDeltaNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAnimObjectNode::writeToReplayFrame(frame);
    frame->write(reinterpret_cast<const char*>(&Delta), sizeof(Delta));
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimComboNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
cAnimComboNode::cAnimComboNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, ATYPE_ANIMCOMBO, instance, data, start, 0)
{
    tModelRecord* model = instance->m_Model;
    tAnimComboData* combo = static_cast<tAnimComboData*>(data);
    FromTime2 = combo->StartTime < 0.0f ? data->ToTime : combo->StartTime;
    ToTime2 = combo->EndTime < 0.0f ? model->AnimTime : combo->EndTime;
    FromTime2 /= 30.0f;
    ToTime2 /= 30.0f;
    AnimSpeed2 = combo->ComboSpeed / 30.0f * (1.0f / 60.0f);
    Stop = combo->StopAtEnd != 0;
    StopInPlace = combo->StopAtEnd < 0;
    ComboXform = new ("ComboXform", MEMF_POOL) t4Matrix[FrameCount];
    AnimActive2 = 0;
    AnimComplete2 = 0;
    CurrTime2 = 0.0f;
    cAnimComboNode::cacheFrame();
}
#endif

INCLUDE_ASM("object/animobject", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimComboNode::cAnimComboNode(int bucket, cBxReplayFrame* frame) : cAnimObjectNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
    ComboXform = new ("ComboXform", MEMF_POOL) t4Matrix[FrameCount];
    frame->read(reinterpret_cast<char*>(ComboXform), FrameCount * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("object/animobject", _$_14cAnimComboNode);
#ifdef SKIP_ASM
cAnimComboNode::~cAnimComboNode()
{
    if (ComboXform) {
        delete[] ComboXform;
    }
}
#endif

INCLUDE_ASM("object/animobject", update__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::update()
{
    if (AnimComplete2) {
        countScriptDelay();
        return;
    }
    if (AnimActive2) {
        countScriptDelay();
        CurrTime2 += AnimSpeed2;
        if (CurrTime2 >= ToTime2) {
            CurrTime2 = ToTime2;
            if (Stop) {
                AnimComplete2 = 1;
            }
            AnimActive2 = 0;
        }
        cacheFrame();
    } else {
        cAnimObjectNode::update();
    }
}
#endif

INCLUDE_ASM("object/animobject", signal__14cAnimComboNodeif);
#ifdef SKIP_ASM
void cAnimComboNode::signal(int signal, float arg)
{
    if (signal == kAnimSignal_Combo) {
        if (!AnimActive2 && !AnimComplete2) {
            if (FrameCount > 0) {
                int frame = 0;
                tModelRecord* model = Instance->m_Model;
                tModelMesh* mesh = model->m_Meshes;
                for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
                    if (mesh->Animation) {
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

INCLUDE_ASM("object/animobject", loseFocus__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::loseFocus()
{
    if (AnimComplete2) {
        goIdle();
    } else {
        int startFlags = Instance->m_iFlags & INST_START_FLAGS;
        Instance->m_iFlags = startFlags | (startFlags >> INST_START_SHIFT) | INST_DRAWN_BY_COURSE;
        delete this;
    }
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimComboNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAnimObjectNode::writeToReplayFrame(frame);
    cAnimComboNodeState* state = this;
    state->StateSize = sizeof(cAnimComboNodeState);
    state->StateMarker = kStateMarker_AnimComboNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAnimComboNodeState));
    frame->write(reinterpret_cast<const char*>(ComboXform), FrameCount * sizeof(t4Matrix));
}
#endif

INCLUDE_ASM("object/animobject", cacheFrame__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::cacheFrame()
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
            if (mesh->Animation) {
                Frames[i].transform(ComboXform[i]);
                i++;
            }
        }
    } else {
        cAnimObjectNode::cacheFrame();
    }
}
#endif

INCLUDE_ASM("object/animobject", __16cAnimTexFlipNodeiP15tInstanceRecordP15tAnimObjectDatai);
#ifdef SKIP_ASM
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, tInstanceRecord* instance, tAnimObjectData* data, int start)
    : cAnimObjectNode(bucket, ATYPE_ANIMTEXFLIP, instance, data, start, 1)
{
    tAnimTexFlipData* flipData = static_cast<tAnimTexFlipData*>(data);
    FlipStep = flipData->FlipSpeed * (1.0f / 60.0f);
    FlipTime = 0.0f;
    if (flipData->StartTexture < 0.0f) {
        Texture = EA::Math::floatToInt(EA::Math::fCeil(frand(0.0f, 8.0f)));
    } else {
        Texture = flipData->StartTexture;
    }
    if (flipData->StartTexture == -2.0f) {
        RandomTexture = 1;
    } else {
        RandomTexture = 0;
    }
    Flip.init(Instance, Texture);
}
#endif

INCLUDE_ASM("object/animobject", __16cAnimTexFlipNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimTexFlipNode::cAnimTexFlipNode(int bucket, cBxReplayFrame* frame) : cAnimObjectNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAnimTexFlipNodeState*>(this)), sizeof(cAnimTexFlipNodeState));
    Flip.init(Instance, Texture);
}
#endif

INCLUDE_ASM("object/animobject", update__16cAnimTexFlipNode);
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
            Flip.setTexIndex(Texture);
        }
    }
    cAnimObjectNode::update();
}
#endif

INCLUDE_ASM("object/animobject", render__16cAnimTexFlipNode);
#ifdef SKIP_ASM
void cAnimTexFlipNode::render()
{
    if (Instance->m_iFlags & INST_DRAWN_BY_NODE) {
        drawInstance(&Instance->m_fmTransform, 1);
    }
}
#endif

INCLUDE_ASM("object/animobject", drawInstance__16cAnimTexFlipNodePC8t4Matrixi);
#ifdef SKIP_ASM
void cAnimTexFlipNode::drawInstance(const t4Matrix* transform, int clip)
{
    Flip.setupMaterialRecords();
    cAnimObjectNode::drawInstance(transform, clip);
}
#endif

INCLUDE_ASM("object/animobject", writeToReplayFrame__16cAnimTexFlipNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimTexFlipNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAnimObjectNode::writeToReplayFrame(frame);
    cAnimTexFlipNodeState* state = this;
    state->StateSize = sizeof(cAnimTexFlipNodeState);
    state->StateMarker = kStateMarker_AnimTexFlipNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAnimTexFlipNodeState));
}
#endif

INCLUDE_ASM("object/animobject", _GLOBAL_$I$__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii);

INCLUDE_ASM("object/animobject", isInView__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", createFrames__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", _$_16cAnimTexFlipNode);

INCLUDE_RODATA("object/animobject", D_0038C358);

INCLUDE_RODATA("object/animobject", D_0038C368);

INCLUDE_RODATA("object/animobject", D_0038C460);

INCLUDE_RODATA("object/animobject", D_0038C558);

INCLUDE_RODATA("object/animobject", D_0038C650);

INCLUDE_ASM("object/animobject", __tf16cAnimTexFlipNode);

INCLUDE_RODATA("object/animobject", D_0038C780);

INCLUDE_ASM("object/animobject", __tf14cAnimComboNode);

INCLUDE_ASM("object/animobject", _$_14cAnimDeltaNode);

INCLUDE_RODATA("object/animobject", D_0038C7A8);

INCLUDE_ASM("object/animobject", __tf14cAnimDeltaNode);

INCLUDE_ASM("object/animobject", getFrameCount__15cAnimObjectNode);

INCLUDE_ASM("object/animobject", setPosition__15cAnimObjectNodeRC8t4VectorRC8t3Vector);

INCLUDE_ASM("object/animobject", hasBounds__15cAnimObjectNode);

INCLUDE_RODATA("object/animobject", D_0038C7D0);

INCLUDE_ASM("object/animobject", __tf15cAnimObjectNode);

INCLUDE_ASM("object/animobject", func_0019AE68);

INCLUDE_ASM("object/animobject", func_0019AE90__FPv);

INCLUDE_ASM("object/animobject", func_0019AED0__FPv);

INCLUDE_RODATA("object/animobject", D_0038C7F0);

INCLUDE_RODATA("object/animobject", D_0038C800);

INCLUDE_ASM("object/animobject", __tf20cAnimObjectNodeState);

INCLUDE_RODATA("object/animobject", D_0038C910);

INCLUDE_ASM("object/animobject", __tf19cAnimComboNodeState);

INCLUDE_ASM("object/animobject", __tf21cAnimTexFlipNodeState);

INCLUDE_ASM("object/animobject", func_0019B050);

INCLUDE_ASM("object/animobject", func_0019B090);
