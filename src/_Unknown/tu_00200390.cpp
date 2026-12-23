#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "main/courseresolve_ps2.h"
#include "main/gamedata.h"
#include "object/lensfx.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"
#endif

INCLUDE_ASM("_Unknown/tu_00200390", renderModels__FP17cObjUnknown346488);
#ifdef SKIP_ASM
// Draws the instances of the groups in view.
void renderModels(cObjUnknown346488* obj)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetPixelTest(0, 2, 0.01f);
    graphics->SetBlendMode(3);
    for (int i = 0; i < 128; i++) {
        gUVScrollModelUses[i].Unknown8 = kUVScrollNotDrawn;
    }
    for (int i = 0; i < 0xA2; i++) {
        tPS2TGroup* group = obj->Unknown3C.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->NodesInView) {
            continue;
        }
        for (int j = 0; j < obj->Resolver.RefMan.Table->NumINodes; j++) {
            tPS2INode* inode = &group->Unknown38INodes[j];
            int count;
            if (D_0032B390.getRoster()->Unknown320 == 3 || D_0032B390.getRoster()->Unknown320 == 5) {
                count = inode->NumModelsAndGemsInside;
            } else {
                count = inode->NumModelsInside;
            }
            if (count && (group->NodesInView >> j & 1)) {
                tInstanceRecord** instances = inode->Models;
                int clip = !(group->NodesWhollyInView >> j & 1);
                for (int k = 0; k < count; k++) {
                    tInstanceRecord* inst = instances[k];
                    tModelRecord* model = inst->m_Model;
                    if ((inst->m_iFlags & 3) == 3) {
                        if (clip && graphics->ClipBoxToView(t4Vector(inst->m_fvMin, 1.0f), t4Vector(inst->m_fvMax, 1.0f)) == 1) {
                            continue;
                        }
                        graphics->RenderModel(model, model->UnknownC, inst->m_fmTransform, &inst->Unknown40, 0, 0);
                    }
                }
            }
        }
    }
    graphics->SetPixelTest(0, 2, 0.08f);
    cLightMan::TheLightMan->ClearChannel(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00200390", renderInstance__FP17cObjUnknown346488P15tInstanceRecordPC8t4MatrixP10tLightMats);
#ifdef SKIP_ASM
// Draws an instance with a transform and lights of the caller's.
void renderInstance(cObjUnknown346488* obj, tInstanceRecord* inst, const t4Matrix* transform, tLightMats* lights)
{
    tModelRecord* model = inst->m_Model;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    bool hidden = !(inst->m_iFlags & 1);
    if (!hidden) {
        graphics->RenderModel(model, model->UnknownC, *transform, &lights->Matrix0, 0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00200390", addHalos__FP17cObjUnknown346488P14cLensFXObjNode);
#ifdef SKIP_ASM
// Gives the lens effects the lights in view that have a halo.
// Descriptive name: Adds the halos of the lights.
void addHalos(cObjUnknown346488* obj, cLensFXObjNode* node)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    const tLensSettings* settings = reinterpret_cast<const tLensSettings*>(cAppMan::TheAppMan->Unknown730->Unknown2C);
    for (int i = 0; i < 0xA2; i++) {
        tPS2TGroup* group = obj->Unknown3C.getGroup(i);
        if (!group) {
            break;
        }
        if (!group->NodesInView) {
            continue;
        }
        for (int j = 0; j < obj->Resolver.RefMan.Table->NumINodes; j++) {
            tPS2INode* inode = &group->Unknown38INodes[j];
            if (group->NodesInView >> j & 1) {
                int count = inode->NumLightsInside;
                for (int k = 0; k < count; k++) {
                    tLightRecord* light = reinterpret_cast<tLightRecord**>(inode->LightsInsideOffset)[k];
                    if (light->Unknown04 & 0x70) {
                        t4Vector pos(light->m_fvWorldPos, 1.0f);
                        if (!graphics->GetOutCode(pos)) {
                            t4Vector viewPos = graphics->GetView() * pos;
                            if (viewPos.Vector.Z < settings->HaloDistance) {
                                node->func_001CC088(light, viewPos.Vector.Z);
                            }
                        }
                    }
                }
            }
        }
    }
}
#endif
