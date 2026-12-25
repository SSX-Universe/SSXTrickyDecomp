// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "bx/appman.h"
#include "render/fogman.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "render/drawlayers.h"
#include "render/gsregs.h"
#include "math/vu0micro.h"
#include "cdvd_internal.h" // for libc__qsort
#include "main/courseresolve_ps2.h"

#ifdef SKIP_ASM
// Descriptive name: the sprites of the volume that is drawn.
tFogParticle gFogParticles[MAX_FOG_SPHERES];
// Descriptive name: The depth and index of each sphere of a fog volume, for sorting.
extern tFogSortKey gFogSortKeys[];
// Descriptive name: orders two sort keys by depth, farthest first.
int compareFogDepth(const void* a, const void* b);

// The bits of a float, as the GS registers take them.
static inline int floatBits(float value)
{
    union {
        float Float;
        int Int;
    } bits;
    bits.Float = value;
    return bits.Int;
}

// Which sides of the view a projected point is outside of, as eOutCode bits.
static inline int fogOutCode(const cPS2GraphicsMan* graphics, const t4Vector& p)
{
    int code = 0;
    if (p.Vector.X < graphics->ScreenMin.Vector.X) {
        code = OUT_LEFT;
    }
    if (graphics->ScreenMax.Vector.X < p.Vector.X) {
        code |= OUT_RIGHT;
    }
    if (p.Vector.Y < graphics->ScreenMin.Vector.Y) {
        code |= OUT_ABOVE;
    }
    if (graphics->ScreenMax.Vector.Y < p.Vector.Y) {
        code |= OUT_BELOW;
    }
    if (p.Vector.W < 0.0f) {
        code ^= OUT_LEFT | OUT_RIGHT | OUT_ABOVE | OUT_BELOW | OUT_NEAR;
    } else {
        if (p.Vector.Z > graphics->ScreenMin.Vector.Z) {
            code |= OUT_NEAR;
        }
        if (p.Vector.Z < graphics->ScreenMax.Vector.Z) {
            code |= OUT_FAR;
        }
    }
    return code;
}

// What the graphics manager's CalcSortZ does, in line.
static inline int calcSortZ(cPS2GraphicsMan* graphics, const t4Vector& point)
{
    graphics->ComputeNetMatrix();
    return vu0CalcSortZ(point, graphics->CurrentNetMatrix, graphics->SortZScale);
}
#endif

INCLUDE_ASM("render/fogman", __10cFogObjMani);
#ifdef SKIP_ASM
cFogObjMan::cFogObjMan(int bucket) : cBxObjNode(bucket)
{
    createVolumes();
}
#endif

INCLUDE_ASM("render/fogman", _$_10cFogObjMan);
#ifdef SKIP_ASM
cFogObjMan::~cFogObjMan()
{
    deleteVolumes();
}
#endif

INCLUDE_ASM("render/fogman", createVolumes__10cFogObjMan);
#ifdef SKIP_ASM
void cFogObjMan::createVolumes()
{
    for (int i = MAX_FOG_VOLUMES - 1; i >= 0; i--) {
        Volumes[i] = 0;
    }
    NumVolumes = gCourseData.Resolver.RefMan.Header->NumParticleModels;
    for (int i = 0; i < NumVolumes; i++) {
        tPS2ParticleModel* data = getParticleModel(&gCourseData.Resolver.RefMan, i);
        data->Volume = Volumes[i] = new ("FogVolume", 0) cPS2FogVolume;
        data->Volume->init(data);
    }
}
#endif

INCLUDE_ASM("render/fogman", deleteVolumes__10cFogObjMan);
#ifdef SKIP_ASM
void cFogObjMan::deleteVolumes()
{
    for (int i = 0; i < NumVolumes; i++) {
        if (Volumes[i] != 0) {
            delete Volumes[i];
        }
    }
}
#endif

void cFogObjMan::update()
{
}

INCLUDE_ASM("render/fogman", render__10cFogObjMan);
#ifdef SKIP_ASM
// Descriptive name: a group of the course's list. The match needs it.
static inline tPS2TGroup* groupInView(cCourseData& course, int i)
{
    return course.GroupsInView.getGroup(i);
}
// Descriptive name: a view matrix's position with its sign changed, not yet turned back by the rotation. The
// match needs it.
static inline t4Vector viewPosition(const t4Matrix& view)
{
    return -1.0f * view.getOffset();
}
// Descriptive names: from how far away on a volume isn't drawn, and where and over what length it fades out before that.
#define FOG_FARTHEST 20000.182f
#define FOG_FAR_FADE_START 12500.374f
#define FOG_FAR_FADE_LENGTH 7499.8077f

// Draws the volumes of the groups and nodes in view. They fade out with the distance from the camera.
void cFogObjMan::render()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int texture = cAppMan::TheAppMan->EffectsLoader->Textures[FXTEX_FOG0];
    graphics->PushDrawState();
    graphics->SetDrawLayer(DRAW_LAYER_FOG);
    graphics->SetTexture(texture, 0);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    graphics->SetTexture(-1, 1);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.0f);

    t4Vector camera = viewPosition(graphics->GetView());
    camera = transform(graphics->GetView(), camera);
    camera.Vector.W = 1.0f;

    tPS2TGroup* group;
    for (int i = 0; i < MAX_GROUPS_IN_VIEW && (group = groupInView(gCourseData, i)) != 0; i++) {
        if (group->NodesInView == 0) {
            continue;
        }
        for (int j = 0; j < gCourseData.Resolver.RefMan.Table->NumINodes; j++) {
            tPS2INode* node = &group->Nodes[j];
            int count = node->NumParticleModelsInside;
            if (count == 0) {
                continue;
            }
            if (((group->NodesInView >> j) & 1) == 0) {
                continue;
            }
            // Both are read once for the node, before the calls in the loop.
            bool partial = !((group->NodesWhollyInView >> j) & 1);
            tParticleInstanceRef* instances = node->ParticleModels;
            for (int k = 0; k < count; k++) {
                tParticleInstanceRecord* instance = instances[k].Pointer;
                int clip; // not set for a node that is wholly in view
                if (partial) {
                    clip = graphics->ClipBoxToView(t4Vector(instance->m_fvMin, 1.0f), t4Vector(instance->m_fvMax, 1.0f));
                    if (clip == GM_CLIPCODE_OUTSIDE) {
                        continue;
                    }
                }
                // The middle of the instance's box.
                t4Vector centre((instance->m_fvMin + instance->m_fvMax) * 0.5f, 1.0f);
                t4Vector offset = centre - camera;
                offset.Vector.W = 0.0f;
                float distance = ~offset;
                if (distance >= FOG_FARTHEST) {
                    continue;
                }
                float alpha;
                if (distance < FOG_FAR_FADE_START) {
                    alpha = 1.0f;
                } else {
                    alpha = (FOG_FARTHEST - distance) / FOG_FAR_FADE_LENGTH;
                }
                instance->ParticleModel->Volume->render(instance->m_fmTransform, clip, alpha);
            }
        }
    }
    graphics->PopDrawState();
}
#endif

INCLUDE_ASM("render/fogman", __10cFogVolume);
#ifdef SKIP_ASM
cFogVolume::cFogVolume()
{
}
#endif

INCLUDE_ASM("render/fogman", _$_10cFogVolume);
#ifdef SKIP_ASM
cFogVolume::~cFogVolume()
{
}
#endif

void cFogVolume::init(tPS2ParticleModel* data)
{
}

void cFogVolume::unknownSlot2()
{
}

void cFogVolume::render(const t4Matrix& transform, int clip, float alpha)
{
}

INCLUDE_ASM("render/fogman", __13cPS2FogVolume);
#ifdef SKIP_ASM
cPS2FogVolume::cPS2FogVolume()
{
    Data = 0;
}
#endif

INCLUDE_ASM("render/fogman", _$_13cPS2FogVolume);
#ifdef SKIP_ASM
cPS2FogVolume::~cPS2FogVolume()
{
    delete[] Data;
}
#endif

INCLUDE_ASM("render/fogman", init__13cPS2FogVolumeP17tPS2ParticleModel);
#ifdef SKIP_ASM
// Copies the spheres of a particle model. Only the first hierarchy is read, once for each of them.
void cPS2FogVolume::init(tPS2ParticleModel* data)
{
    NumSpheres = 0;
    tPS2ParticleHierarchy* hierarchy = data->Hierarchies;
    for (int i = 0; i < data->NumHierarchies; i++) {
        if (hierarchy->Mesh && hierarchy->Mesh->NumVolumes) {
            NumSpheres += hierarchy->Mesh->NumVolumes;
        }
    }
    Data = new ("FogVolData", 0) char[NumSpheres * (2 * sizeof(t4Vector) + sizeof(tARGB) + sizeof(float))];
    char* next = Data;
    Positions = reinterpret_cast<t4Vector*>(next);
    next += NumSpheres * sizeof(t4Vector);
    ScreenPositions = reinterpret_cast<t4Vector*>(next);
    next += NumSpheres * sizeof(t4Vector);
    Colours = reinterpret_cast<tARGB*>(next);
    next += NumSpheres * sizeof(tARGB);
    Radii = reinterpret_cast<float*>(next);
    int index = 0;
    for (int i = 0; i < data->NumHierarchies; i++) {
        tPS2ParticleMesh* mesh = hierarchy->Mesh;
        if (mesh && mesh->NumVolumes) {
            tParticleVolumeRecord* sphere = mesh->Volumes;
            for (int j = 0; j < mesh->NumVolumes; j++, sphere++) {
                Positions[index].x() = sphere->m_fvPos.Vector.X;
                Positions[index].y() = sphere->m_fvPos.Vector.Y;
                Positions[index].z() = sphere->m_fvPos.Vector.Z;
                Positions[index].w() = 1.0f;
                Radii[index] = sphere->m_fRadius;
                Colours[index].A = 128.0f;
                Colours[index].R = sphere->m_fvRGB.Vector.X * 128.0f;
                Colours[index].G = sphere->m_fvRGB.Vector.Y * 128.0f;
                Colours[index].B = sphere->m_fvRGB.Vector.Z * 128.0f;
                index++;
            }
        }
    }
}
#endif

void cPS2FogVolume::unknownSlot2()
{
}

// Descriptive names: how far away the spheres start, and over what depth from there on they fade in.
#define FOG_NEAREST 500.0f
#define FOG_FADE_DEPTH 2101.9497f

INCLUDE_ASM("render/fogman", render__13cPS2FogVolumeRC8t4Matrixif);
#ifdef SKIP_ASM
// Draws the spheres as sprites, farthest first. Those too near are left out, and the next ones fade in. With clip
// set, a sprite with both corners outside the same clip edge is dropped. Nothing checks that there are at most
// MAX_FOG_SPHERES.
void cPS2FogVolume::render(const t4Matrix& transform, int clip, float alpha)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    graphics->ComputeNetMatrix();
    graphics->SetAlphaSort(GM_ALPHASORT_KEY, calcSortZ(graphics, transform.getOffset()));
    t4Matrix net = transform * graphics->ScreenNetMatrix;
    int i;
    for (i = 0; i < NumSpheres; i++) {
        ScreenPositions[i] = net * Positions[i];
        gFogSortKeys[i].mIdx = static_cast<unsigned short>(i);
        gFogSortKeys[i].miZ = static_cast<int>(ScreenPositions[i].w());
    }
    libc__qsort(gFogSortKeys, NumSpheres, sizeof(tFogSortKey), compareFogDepth);
    int count = 0;
    for (i = 0; i < NumSpheres; i++) {
        if (static_cast<float>(gFogSortKeys[i].miZ) > FOG_NEAREST) {
            int index = gFogSortKeys[i].mIdx;
            float inverseW = 1.0f / ScreenPositions[index].w();
            ScreenPositions[index].w() = inverseW;
            ScreenPositions[index].x() *= inverseW;
            ScreenPositions[index].y() *= inverseW;
            float size = Radii[index] * inverseW;
            t4Vector offset(graphics->ScreenMatrix.Rows[0].Vector.X * size, graphics->ScreenMatrix.Rows[1].Vector.Y * size,
                            0.0f, 0.0f);
            gFogParticles[count].TopLeft = ScreenPositions[index] - offset;
            gFogParticles[count].BottomRight = ScreenPositions[index] + offset;
            if (clip) {
                if (fogOutCode(graphics, gFogParticles[count].TopLeft) & fogOutCode(graphics, gFogParticles[count].BottomRight)) {
                    continue;
                }
            }
            gFogParticles[count].Colour.R = Colours[index].R;
            gFogParticles[count].Colour.G = Colours[index].G;
            gFogParticles[count].Colour.B = Colours[index].B;
            if (static_cast<float>(gFogSortKeys[i].miZ) < FOG_NEAREST + FOG_FADE_DEPTH) {
                float fade = (static_cast<float>(gFogSortKeys[i].miZ) - FOG_NEAREST) / FOG_FADE_DEPTH;
                gFogParticles[count].Colour.A = Colours[index].A * (fade * fade) * alpha;
            } else {
                gFogParticles[count].Colour.A = Colours[index].A * alpha;
            }
            count++;
        }
    }
    if (count) {
        unsigned long* start = graphics->VifPtr;
        float topLeftST[2];
        float bottomRightST[2];
        topLeftST[0] = 0.0f;
        topLeftST[1] = 0.0f;
        bottomRightST[0] = 1.0f;
        bottomRightST[1] = 1.0f;
        // A sprite takes five registers, two to a quadword; an odd one at the end is filled up. The tags take three more.
        int odd;
        int qwc;
        if (count % 2 == 0) {
            odd = 0;
            qwc = (count * 5 >> 1) + 3;
        } else {
            odd = 1;
            qwc = (count * 5 >> 1) + 4;
        }
        start[0] = DMA_CNT(qwc + 1);
        start[1] = 0;
        start[2] = 0;
        start[3] = VIF_CODES(0, VIF_DIRECT(qwc));
        start[4] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_REGLIST, 1);
        start[5] = SCE_GS_PRIM;
        start[6] = SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0);
        start[7] = 0;
        start[8] = SCE_GIF_SET_TAG(count, 1, 0, 0, SCE_GIF_REGLIST, 5);
        start[9] = 0x52512; // ST, RGBAQ, XYZ2, ST, XYZ2
        unsigned long* packet = start + 10;
        for (int i = 0; i < count; i++) {
            packet[0] = SCE_GS_SET_ST(floatBits(topLeftST[0]), floatBits(topLeftST[1]));
            packet[1] = SCE_GS_SET_RGBAQ(static_cast<int>(gFogParticles[i].Colour.R), static_cast<int>(gFogParticles[i].Colour.G),
                                         static_cast<int>(gFogParticles[i].Colour.B), static_cast<int>(gFogParticles[i].Colour.A),
                                         floatBits(1.0f));
            packet[2] = SCE_GS_SET_XYZ(static_cast<int>(gFogParticles[i].TopLeft.x()),
                                       static_cast<int>(gFogParticles[i].TopLeft.y()),
                                       static_cast<int>(gFogParticles[i].TopLeft.z() * gFogParticles[i].TopLeft.w()));
            packet[3] = SCE_GS_SET_ST(floatBits(bottomRightST[0]), floatBits(bottomRightST[1]));
            packet[4] = SCE_GS_SET_XYZ(static_cast<int>(gFogParticles[i].BottomRight.x()),
                                       static_cast<int>(gFogParticles[i].BottomRight.y()),
                                       static_cast<int>(gFogParticles[i].BottomRight.z() * gFogParticles[i].BottomRight.w()));
            packet += 5;
        }
        if (odd) {
            *packet++ = 0;
        }
        unsigned long* end = packet;
        packet += 2;
        graphics->VifPtr = packet;
        graphics->AddDMAToWorld(start, end, false);
    }
}
#endif

INCLUDE_ASM("render/fogman", compareFogDepth__FPCvT0);
#ifdef SKIP_ASM
int compareFogDepth(const void* a, const void* b)
{
    return static_cast<const tFogSortKey*>(a)->miZ < static_cast<const tFogSortKey*>(b)->miZ;
}
#endif

INCLUDE_ASM("render/fogman", _GLOBAL_$I$gFogParticles);

INCLUDE_RODATA("render/fogman", _vt$13cPS2FogVolume);

INCLUDE_RODATA("render/fogman", _vt$10cFogObjMan);

INCLUDE_RODATA("render/fogman", _vt$10cFogVolume);

INCLUDE_ASM("render/fogman", __tf13cPS2FogVolume);

INCLUDE_ASM("render/fogman", __tf10cFogObjMan);

INCLUDE_ASM("render/fogman", __tf10cFogVolume);

INCLUDE_ASM("render/fogman", func_001CAE48);

INCLUDE_ASM("render/fogman", func_001CAE78);

INCLUDE_ASM("render/fogman", func_001CAEB8);

// The unit's .data, at the end of the file (doc/data_sections.md).
tFogSortKey gFogSortKeys[MAX_FOG_SPHERES] = { { 0 } };
