#include "common.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/airefman.h"
#include "bx/appman.h"
#include "main/courseresolve_ps2.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/objunknown346488.h"
#include "render/ps2bezierman.h"
#include "render/ps2graphicsman.h"
#include "main/gamedata.h"

// Descriptive name: keeps a level of detail between two others.
static inline float clampLevel(float level, float low, float high)
{
    float result;
    if (level < low) {
        result = low;
    } else if (level > high) {
        result = high;
    } else {
        result = level;
    }
    return result;
}

// Descriptive name: a matrix's position. The copy of the named result is in retail here and, for an instance's matrix,
// in object/splinepathnode.
static inline t4Vector matrixPosition(const t4Matrix& view)
{
    t4Vector position = view.Rows[3];
    return position;
}

// Descriptive name: a view matrix's position with its sign changed, not yet turned back by the rotation. Retail keeps
// this step's temporaries apart from those of the caller, which an inline does and the same line in place doesn't.
static inline t4Vector viewPosition(const t4Matrix& view)
{
    return -1.0f * matrixPosition(view);
}
#endif

INCLUDE_ASM("_Unknown/tu_002008F8", func_002008F8__FP17cObjUnknown346488);
#ifdef SKIP_ASM
// Adds the patches of the terrain groups in view to the patch manager, each edge with a level of detail that falls
// with the distance of its two corners from the camera.
void func_002008F8(cObjUnknown346488* obj)
{
    unsigned char levels[4] = {4, 4, 6, 8};
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    bool skip = false;
    float nearLevel = 3.0f;
    float farLevel = 1.0f;
    float nearLod = static_cast<cBezierMan*>(graphics->func_001EA068())->GetNearLOD();
    float farLod = static_cast<cBezierMan*>(graphics->func_001EA068())->GetFarLOD();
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

    graphics->func_001E9068();
    if (D_0032DE8C != 3) {
        skip = D_0032DE8C != 5;
    }
    tPS2TGroup* group;
    for (int i = 0; i < 0xA2 && (group = obj->Unknown3C.func_0025ECB8(i)) != 0; i++) {
        if (group->NodesInView == 0) {
            continue;
        }
        for (int j = 0; j < obj->Resolver.Table->NumINodes; j++) {
            tPS2INode* node = &group->Unknown38INodes[j];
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
                if (patch->m_iFlags < 0 && skip) {
                    continue;
                }
                bool clipped;
                if (partial) {
                    int clip = graphics->func_001E1B10(t4Vector(patch->m_fvMin, 1.0f), t4Vector(patch->m_fvMax, 1.0f));
                    if (clip == 1) {
                        continue;
                    }
                    if (clip == 2) {
                        clip = graphics->func_001E1E68(t4Vector(patch->m_fvMin, 1.0f), t4Vector(patch->m_fvMax, 1.0f));
                    }
                    clipped = clip != 0;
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

                float level0 = base + scale * (distance0 + distance1);
                float level1 = base + scale * (distance2 + distance3);
                float level2 = base + scale * (distance0 + distance2);
                float level3 = base + scale * (distance1 + distance3);
                level0 = clampLevel(level0, farLevel, nearLevel);
                level1 = clampLevel(level1, farLevel, nearLevel);
                level2 = clampLevel(level2, farLevel, nearLevel);
                level3 = clampLevel(level3, farLevel, nearLevel);
                int index0 = EA::Math::floatToInt(level0);
                int index1 = EA::Math::floatToInt(level1);
                int index2 = EA::Math::floatToInt(level2);
                int index3 = EA::Math::floatToInt(level3);
                unsigned char lod[4];
                lod[0] = levels[index0];
                lod[1] = levels[index1];
                lod[2] = levels[index2];
                lod[3] = levels[index3];
                int cache[2]; // the two words of a tPatchCacheRef
                cache[0] = patch->m_sTextures[0];
                cache[1] = patch->m_sTextures[1];
                graphics->func_001E9008(patch, lod, reinterpret_cast<const tPatchCacheRef*>(cache), clipped);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002008F8", func_00201018);

INCLUDE_ASM("_Unknown/tu_002008F8", func_00201098);
