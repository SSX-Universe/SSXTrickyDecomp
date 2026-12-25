#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "util/courseresolve.h"
#include "main/game.h"
#include "ai/boardercache.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "render/ps2bezierman.h"
#include "render/lightmangeneric.h"
#include "main/gamedata.h"
#include "object/lensfx.h"
#include "render/graphicsman.h"
#include "math/eamath.h"
#include "ui/overlaycolours.h"
#include "main/gamerender.h"
#endif

INCLUDE_ASM("main/gamerender", renderModels__FP11cCourseData);
#ifdef SKIP_ASM
// Draws the models in the terrain groups in view. The showoff has gems among them, which come last in each node's list.
void renderModels(cCourseData* courseData)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.01f);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    for (int i = 0; i < 128; i++) {
        gUVScrollModelUses[i].Drawn = kUVScrollNotDrawn;
    }
    for (int i = 0; i < MAX_GROUPS_IN_VIEW; i++) {
        tPS2TGroup* group = courseData->GroupsInView.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->NodesInView) {
            continue;
        }
        for (int j = 0; j < courseData->Resolver.RefMan.Table->NumINodes; j++) {
            tPS2INode* inode = &group->Nodes[j];
            int numModels;
            if (gGameData.getRoster()->Mode == kGameModePracticeShowoff ||
                gGameData.getRoster()->Mode == kGameModeCircuitShowoff) {
                numModels = inode->NumModelsAndGemsInside;
            } else {
                numModels = inode->NumModelsInside;
            }
            if (numModels && (group->NodesInView >> j & 1)) {
                tInstanceRecord** instances = inode->Models;
                int clip = !(group->NodesWhollyInView >> j & 1);
                for (int k = 0; k < numModels; k++) {
                    tInstanceRecord* inst = instances[k];
                    tModelRecord* model = inst->m_Model;
                    if ((inst->m_iFlags & (INST_VISIBLE | INST_DRAWN_BY_COURSE)) == (INST_VISIBLE | INST_DRAWN_BY_COURSE)) {
                        if (clip && graphics->ClipBoxToView(t4Vector(inst->m_fvMin, 1.0f),
                                                            t4Vector(inst->m_fvMax, 1.0f)) == GM_CLIPCODE_OUTSIDE) {
                            continue;
                        }
                        graphics->RenderModel(model, model->m_MaterialBlock, inst->m_fmTransform,
                                              inst->LightMats, 0, 0);
                    }
                }
            }
        }
    }
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    cLightMan::TheLightMan->ClearChannel(0);
}
#endif

INCLUDE_ASM("main/gamerender", renderInstance__FP11cCourseDataP15tInstanceRecordPC8t4MatrixP10tLightMats);
#ifdef SKIP_ASM
// Draws an instance with a transform and lights of the caller's.
void renderInstance(cCourseData* courseData, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights)
{
    tModelRecord* model = inst->m_Model;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    bool hidden = !(inst->m_iFlags & INST_VISIBLE);
    if (!hidden) {
        graphics->RenderModel(model, model->m_MaterialBlock, *transform, lights->getMatrices(), 0, 0);
    }
}
#endif

INCLUDE_ASM("main/gamerender", addHalos__FP11cCourseDataP14cLensFXObjNode);
#ifdef SKIP_ASM
// Descriptive name: gives the lens effects the lights in view that have a halo.
void addHalos(cCourseData* courseData, cLensFXObjNode* node)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    const cCourseConf* conf = cAppMan::TheAppMan->Game->CourseConf;
    for (int i = 0; i < MAX_GROUPS_IN_VIEW; i++) {
        tPS2TGroup* group = courseData->GroupsInView.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->NodesInView) {
            continue;
        }
        for (int j = 0; j < courseData->Resolver.RefMan.Table->NumINodes; j++) {
            tPS2INode* inode = &group->Nodes[j];
            if (group->NodesInView >> j & 1) {
                int count = inode->NumLightsInside;
                for (int k = 0; k < count; k++) {
                    tLightRecord* light = inode->LightsInside[k].Pointer;
                    if (light->m_iFlags & LIGHT_ANY_HALO) {
                        t4Vector pos(light->m_fvWorldPos, 1.0f);
                        if (!graphics->GetOutCode(pos)) {
                            t4Vector viewPos = graphics->GetView() * pos;
                            if (viewPos.Vector.Z < conf->HaloDistance) {
                                node->addHalo(light, viewPos.Vector.Z);
                            }
                        }
                    }
                }
            }
        }
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: keeps a level of detail between two others.
static inline float clampLevel(float level, float low, float high)
{
    float clamped;
    if (level < low) {
        clamped = low;
    } else if (level > high) {
        clamped = high;
    } else {
        clamped = level;
    }
    return clamped;
}

// Descriptive name: a view matrix's position with its sign changed, not yet turned back by the rotation. Written in place it
// doesn't match.
static inline t4Vector viewPosition(const t4Matrix& view)
{
    return -1.0f * view.getOffset();
}
#endif

INCLUDE_ASM("main/gamerender", renderPatches__FP11cCourseData);
#ifdef SKIP_ASM
// Adds the patches of the terrain groups in view to the patch manager, each edge with a level of detail that falls
// with the distance of its two corners from the camera.
void renderPatches(cCourseData* courseData)
{
    unsigned char levels[4] = {4, 4, 6, 8};
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    bool skipShowoffOnly = false;
    float nearLevel = 3.0f;
    float farLevel = 1.0f; // the levels count up towards the camera; levels[] turns them into the patch manager's
    float nearLod = static_cast<cBezierMan*>(graphics->GetBezierMan())->GetNearLOD();
    float farLod = static_cast<cBezierMan*>(graphics->GetBezierMan())->GetFarLOD();
    nearLod = nearLod * nearLod * 2.0f;
    farLod = farLod * farLod * 2.0f;
    float scale = -2.0f / (farLod - nearLod);
    float base = nearLevel - scale * nearLod;

    t4Vector camera;
    camera = viewPosition(graphics->GetView());
    const t4Matrix& view = graphics->GetView();
    camera = t4Vector(camera.Vector.X * view.Rows[0].Vector.X + camera.Vector.Y * view.Rows[0].Vector.Y +
                          camera.Vector.Z * view.Rows[0].Vector.Z + camera.Vector.W * view.Rows[0].Vector.W,
                      camera.Vector.X * view.Rows[1].Vector.X + camera.Vector.Y * view.Rows[1].Vector.Y +
                          camera.Vector.Z * view.Rows[1].Vector.Z + camera.Vector.W * view.Rows[1].Vector.W,
                      camera.Vector.X * view.Rows[2].Vector.X + camera.Vector.Y * view.Rows[2].Vector.Y +
                          camera.Vector.Z * view.Rows[2].Vector.Z + camera.Vector.W * view.Rows[2].Vector.W,
                      camera.Vector.X * view.Rows[3].Vector.X + camera.Vector.Y * view.Rows[3].Vector.Y +
                          camera.Vector.Z * view.Rows[3].Vector.Z + camera.Vector.W * view.Rows[3].Vector.W);
    camera.Vector.W = farLevel;

    graphics->clearPatches();
    if (gGameData.Roster.Mode != kGameModePracticeShowoff) {
        skipShowoffOnly = gGameData.Roster.Mode != kGameModeCircuitShowoff;
    }
    tPS2TGroup* group;
    for (int i = 0; i < MAX_GROUPS_IN_VIEW && (group = courseData->GroupsInView.getGroup(i)) != 0; i++) {
        if (group->NodesInView == 0) {
            continue;
        }
        for (int j = 0; j < courseData->Resolver.RefMan.Table->NumINodes; j++) {
            tPS2INode* node = &group->Nodes[j];
            if (node->NumPatchesInside == 0) {
                continue;
            }
            if (((group->NodesInView >> j) & 1) == 0) {
                continue;
            }
            bool partial = !((group->NodesWhollyInView >> j) & 1);
            tPatchRecord** patches = reinterpret_cast<tPatchRecord**>(node->PatchesOffset);
            long numPatches = node->NumPatchesInside;
            for (long k = 0; k < numPatches; k++, patches++) {
                tPatchRecord* patch = *patches;
                if (patch->m_iFlags < 0 && skipShowoffOnly) {
                    continue;
                }
                bool clipped;
                if (partial) {
                    int clip = graphics->ClipBoxToView(t4Vector(patch->m_fvMin, 1.0f), t4Vector(patch->m_fvMax, 1.0f));
                    if (clip == GM_CLIPCODE_OUTSIDE) {
                        continue;
                    }
                    if (clip == GM_CLIPCODE_CROSSING) {
                        clip = graphics->ClipBoxToGuardBand(t4Vector(patch->m_fvMin, 1.0f),
                                                            t4Vector(patch->m_fvMax, 1.0f));
                    }
                    clipped = clip != GM_CLIPCODE_INSIDE;
                } else {
                    clipped = false;
                }
                float x = camera.Vector.X - patch->Corners[0][0];
                float y = camera.Vector.Y - patch->Corners[0][1];
                float z = camera.Vector.Z - patch->Corners[0][2];
                float distance0 = x * x + y * y + z * z;
                x = camera.Vector.X - patch->Corners[1][0];
                y = camera.Vector.Y - patch->Corners[1][1];
                z = camera.Vector.Z - patch->Corners[1][2];
                float distance1 = x * x + y * y + z * z;
                x = camera.Vector.X - patch->Corners[2][0];
                y = camera.Vector.Y - patch->Corners[2][1];
                z = camera.Vector.Z - patch->Corners[2][2];
                float distance2 = x * x + y * y + z * z;
                x = camera.Vector.X - patch->Corners[3][0];
                y = camera.Vector.Y - patch->Corners[3][1];
                z = camera.Vector.Z - patch->Corners[3][2];
                float distance3 = x * x + y * y + z * z;

                // The four edges, named after the corners they join.
                float level01 = base + scale * (distance0 + distance1);
                float level23 = base + scale * (distance2 + distance3);
                float level02 = base + scale * (distance0 + distance2);
                float level13 = base + scale * (distance1 + distance3);
                level01 = clampLevel(level01, farLevel, nearLevel);
                level23 = clampLevel(level23, farLevel, nearLevel);
                level02 = clampLevel(level02, farLevel, nearLevel);
                level13 = clampLevel(level13, farLevel, nearLevel);
                int index01 = EA::Math::floatToInt(level01);
                int index23 = EA::Math::floatToInt(level23);
                int index02 = EA::Math::floatToInt(level02);
                int index13 = EA::Math::floatToInt(level13);
                unsigned char lod[4];
                lod[0] = levels[index01];
                lod[1] = levels[index23];
                lod[2] = levels[index02];
                lod[3] = levels[index13];
                tPatchCacheRef cache;
                cache.Texture = patch->m_sTextures[0];
                cache.LightMap = patch->m_sTextures[1];
                graphics->addPatch(patch, lod, &cache, clipped);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamerender", _GLOBAL_$I$renderModels__FP11cCourseData);

INCLUDE_ASM("main/gamerender", func_00201098);

INCLUDE_RODATA("main/gamerender", D_0039AFB0);

INCLUDE_RODATA("main/gamerender", D_0039AFB8);

