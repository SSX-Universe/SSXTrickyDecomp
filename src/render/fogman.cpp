// Descriptive file name (the real one isn't known).
#include "common.h"
#include "render/fogman.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "math/vu0micro.h"
#include "cdvd_internal.h" // for qsort, func_002FB5C8
#include "main/courseresolve_ps2.h"
#include "bx/appman.h"

#ifdef SKIP_ASM
extern tFogParticle D_0033D810[100];
extern tFogSortKey D_0033EAD0[];
int func_001CAD28(const void* a, const void* b); // orders two sort keys by depth, nearest first

// The bit pattern of a float (SSX 3's).
static inline int floatBits(float value)
{
    union {
        float Float;
        int Int;
    } bits;
    bits.Float = value;
    return bits.Int;
}

// The clip outcode of a projected point (SSX 3's fogOutCode).
static inline int fogOutCode(const cPS2GraphicsMan* graphics, const t4Vector& p)
{
    int code = 0;
    if (p.Vector.X < graphics->ScreenMin.Vector.X) {
        code = 2;
    }
    if (graphics->ScreenMax.Vector.X < p.Vector.X) {
        code |= 1;
    }
    if (p.Vector.Y < graphics->ScreenMin.Vector.Y) {
        code |= 8;
    }
    if (graphics->ScreenMax.Vector.Y < p.Vector.Y) {
        code |= 4;
    }
    if (p.Vector.W < 0.0f) {
        code ^= 0x2F;
    } else {
        if (p.Vector.Z > graphics->ScreenMin.Vector.Z) {
            code |= 0x20;
        }
        if (p.Vector.Z < graphics->ScreenMax.Vector.Z) {
            code |= 0x10;
        }
    }
    return code;
}

// CalcSortZ of the graphics manager, which retail has in line here.
static inline int calcSortZ(cPS2GraphicsMan* graphics, const t4Vector& point)
{
    graphics->ComputeNetMatrix();
    return vu0CalcSortZ(point, graphics->CurrentNetMatrix, graphics->SortZScale);
}
// Descriptive name: a matrix's position. Retail copies it twice for a view and for a volume's matrix.
static inline t4Vector matrixPosition(const t4Matrix& m)
{
    t4Vector position;
    position = static_cast<const t4Vector&>(m.Rows[3]);
    return position;
}
#endif

INCLUDE_ASM("render/fogman", __10cFogObjMani);

INCLUDE_ASM("render/fogman", _$_10cFogObjMan);
#ifdef SKIP_ASM
cFogObjMan::~cFogObjMan()
{
    func_001C9CD0();
}
#endif

INCLUDE_ASM("render/fogman", func_001C9BA8__10cFogObjMan);
#ifdef SKIP_ASM
// 94.5%, see doc/problematic_functions.md
void cFogObjMan::func_001C9BA8()
{
    for (int i = 0x3F; i >= 0; i--) {
        Volumes[i] = 0;
    }
    NumVolumes = D_00346488.Resolver.Header->NumFogVolumes;
    int i = 0;
    if (i < NumVolumes) {
        do {
            tPS2ParticleModel* data = func_00252318(&D_00346488, i);
            data->Volume = Volumes[i] = new ("FogVolume", 0) cPS2FogVolume;
            data->Volume->unknownSlot1(data);
            i++;
        } while (i < NumVolumes);
    }
}
#endif

INCLUDE_ASM("render/fogman", func_001C9CD0__10cFogObjMan);
#ifdef SKIP_ASM
void cFogObjMan::func_001C9CD0()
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

INCLUDE_ASM("render/fogman", func_0017DF00__10cFogObjMan);
#ifdef SKIP_ASM
// Descriptive name: a group of the course's list. In place, the list's address is made in one step.
static inline tPS2TGroup* groupInView(cObjUnknown346488& course, int i)
{
    return course.Unknown3C.func_0025ECB8(i);
}
// Descriptive name: a view matrix's position with its sign changed, not yet turned back by the rotation. In place, the
// temporaries are kept for the rest of the function.
static inline t4Vector viewPosition(const t4Matrix& view)
{
    return -1.0f * matrixPosition(view);
}
// Draws the volumes of the groups and nodes in view. Those 20,000 or more from the camera are left out, and they fade out
// from 12,500.
void cFogObjMan::func_0017DF00()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int texture = D_00337C58->Unknown30->Textures[34];
    graphics->func_001E9698();
    graphics->func_001E9458(4);
    graphics->SetTexture(texture, 0);
    graphics->func_001E9338(1, 0);
    graphics->SetTexture(-1, 1);
    graphics->func_001E9418(3);
    graphics->func_001E94E8(1);
    graphics->func_001E9478(0, 2, 0.0f);

    t4Vector camera = viewPosition(graphics->GetView());
    const t4Matrix& view = graphics->GetView();
    camera = t4Vector(camera.Vector.X * view.Rows[0].Vector.X + camera.Vector.Y * view.Rows[0].Vector.Y +
                          camera.Vector.Z * view.Rows[0].Vector.Z + camera.Vector.W * view.Rows[0].Vector.W,
                      camera.Vector.X * view.Rows[1].Vector.X + camera.Vector.Y * view.Rows[1].Vector.Y +
                          camera.Vector.Z * view.Rows[1].Vector.Z + camera.Vector.W * view.Rows[1].Vector.W,
                      camera.Vector.X * view.Rows[2].Vector.X + camera.Vector.Y * view.Rows[2].Vector.Y +
                          camera.Vector.Z * view.Rows[2].Vector.Z + camera.Vector.W * view.Rows[2].Vector.W,
                      camera.Vector.X * view.Rows[3].Vector.X + camera.Vector.Y * view.Rows[3].Vector.Y +
                          camera.Vector.Z * view.Rows[3].Vector.Z + camera.Vector.W * view.Rows[3].Vector.W);
    camera.Vector.W = 1.0f;

    tPS2TGroup* group;
    for (int i = 0; i < 0xA2 && (group = groupInView(D_00346488, i)) != 0; i++) {
        if (group->NodesInView == 0) {
            continue;
        }
        for (int j = 0; j < D_00346488.Resolver.Table->NumINodes; j++) {
            tPS2INode* node = &group->Unknown38INodes[j];
            int count = node->NumParticleModelsInside;
            if (count == 0) {
                continue;
            }
            if (((group->NodesInView >> j) & 1) == 0) {
                continue;
            }
            bool partial = !((group->NodesWhollyInView >> j) & 1);
            tParticleInstanceRef* instances = node->ParticleModels;
            for (int k = 0; k < count; k++) {
                tAIUnknownRef70* instance = instances[k].Pointer;
                int clip;
                if (partial) {
                    clip = graphics->func_001E1B10(t4Vector(instance->m_fvMin, 1.0f), t4Vector(instance->m_fvMax, 1.0f));
                    if (clip == 1) {
                        continue;
                    }
                }
                t4Vector centre((instance->m_fvMin + instance->m_fvMax) * 0.5f, 1.0f);
                t4Vector offset = centre - camera;
                offset.Vector.W = 0.0f;
                float distance = ~offset;
                if (distance >= 20000.182f) {
                    continue;
                }
                float alpha;
                if (distance < 12500.374f) {
                    alpha = 1.0f;
                } else {
                    alpha = (20000.182f - distance) / 7499.8077f;
                }
                instance->ParticleModel->Volume->unknownSlot3(instance->m_fmTransform, clip, alpha);
            }
        }
    }
    graphics->func_001E9670();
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

void cFogVolume::unknownSlot1(tPS2ParticleModel* data)
{
}

void cFogVolume::unknownSlot2()
{
}

void cFogVolume::unknownSlot3(const t4Matrix& transform, int clip, float alpha)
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

INCLUDE_ASM("render/fogman", unknownSlot1__13cPS2FogVolumeP17tPS2ParticleModel);
#ifdef SKIP_ASM
// Copies the spheres of a particle model. Only the first hierarchy is read, once for each of them, as in SSX 3.
void cPS2FogVolume::unknownSlot1(tPS2ParticleModel* data)
{
    NumSpheres = 0;
    tPS2ParticleHierarchy* hierarchy = data->Hierarchies;
    for (int i = 0; i < data->NumHierarchies; i++) {
        if (hierarchy->Mesh && hierarchy->Mesh->NumVolumes) {
            NumSpheres += hierarchy->Mesh->NumVolumes;
        }
    }
    Data = new ("FogVolData", 0) char[NumSpheres * 0x34];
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

INCLUDE_ASM("render/fogman", unknownSlot3__13cPS2FogVolumeRC8t4Matrixif);
#ifdef SKIP_ASM
// Draws the spheres as sprites, nearest first. Those within 500 are left out and fade in up to about 2,600. With clip
// set, a sprite with both corners outside the same clip edge is dropped. The sprites aren't counted against the table's
// 100.
// 99.6%: this and the graphics manager swap their registers
void cPS2FogVolume::unknownSlot3(const t4Matrix& transform, int clip, float alpha)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->ComputeNetMatrix();
    graphics->func_001E93E8(2, calcSortZ(graphics, matrixPosition(transform)));
    t4Matrix net = transform * graphics->ScreenNetMatrix;
    int i;
    for (i = 0; i < NumSpheres; i++) {
        ScreenPositions[i] = net * Positions[i];
        D_0033EAD0[i].mIdx = static_cast<unsigned short>(i);
        D_0033EAD0[i].miZ = static_cast<int>(ScreenPositions[i].w());
    }
    func_002FB5C8(D_0033EAD0, NumSpheres, sizeof(tFogSortKey), func_001CAD28);
    int count = 0;
    for (i = 0; i < NumSpheres; i++) {
        if (static_cast<float>(D_0033EAD0[i].miZ) > 500.0f) {
            int index = D_0033EAD0[i].mIdx;
            float inverseW = 1.0f / ScreenPositions[index].w();
            ScreenPositions[index].w() = inverseW;
            ScreenPositions[index].x() *= inverseW;
            ScreenPositions[index].y() *= inverseW;
            float size = Radii[index] * inverseW;
            t4Vector offset(graphics->ScreenMatrix.Rows[0].Vector.X * size, graphics->ScreenMatrix.Rows[1].Vector.Y * size,
                            0.0f, 0.0f);
            D_0033D810[count].TopLeft = ScreenPositions[index] - offset;
            D_0033D810[count].BottomRight = ScreenPositions[index] + offset;
            if (clip) {
                if (fogOutCode(graphics, D_0033D810[count].TopLeft) & fogOutCode(graphics, D_0033D810[count].BottomRight)) {
                    continue;
                }
            }
            D_0033D810[count].Colour.R = Colours[index].R;
            D_0033D810[count].Colour.G = Colours[index].G;
            D_0033D810[count].Colour.B = Colours[index].B;
            if (static_cast<float>(D_0033EAD0[i].miZ) < 2601.9497f) {
                float fade = (static_cast<float>(D_0033EAD0[i].miZ) - 500.0f) / 2101.9497f;
                D_0033D810[count].Colour.A = Colours[index].A * (fade * fade) * alpha;
            } else {
                D_0033D810[count].Colour.A = Colours[index].A * alpha;
            }
            count++;
        }
    }
    if (count) {
        unsigned long* start = graphics->VifPtr;
        float st0[2];
        float st1[2];
        st0[0] = 0.0f;
        st0[1] = 0.0f;
        st1[0] = 1.0f;
        st1[1] = 1.0f;
        int odd;
        int qwc;
        if ((count & 1) == 0) {
            odd = 0;
            qwc = (count * 5 >> 1) + 3;
        } else {
            odd = 1;
            qwc = (count * 5 >> 1) + 4;
        }
        start[0] = (qwc + 1) | 0x10000000;
        start[1] = 0;
        start[2] = 0;
        start[3] = static_cast<unsigned long>(qwc | 0x50000000) << 32;
        start[4] = 0x1400000000008001;
        start[5] = 0;
        start[6] = 0x56;
        start[7] = 0;
        start[8] = static_cast<unsigned long>(count | 0x8000) | 0x5400000000000000;
        start[9] = 0x52512;
        unsigned long* packet = start + 10;
        for (int i = 0; i < count; i++) {
            packet[0] = floatBits(st0[0]) | static_cast<long>(floatBits(st0[1])) << 32;
            packet[1] = static_cast<int>(D_0033D810[i].Colour.R) | static_cast<long>(static_cast<int>(D_0033D810[i].Colour.G)) << 8 |
                        static_cast<long>(static_cast<int>(D_0033D810[i].Colour.B)) << 16 |
                        static_cast<long>(static_cast<int>(D_0033D810[i].Colour.A)) << 24 |
                        static_cast<long>(floatBits(1.0f)) << 32;
            packet[2] = static_cast<int>(D_0033D810[i].TopLeft.x()) |
                        static_cast<long>(static_cast<int>(D_0033D810[i].TopLeft.y())) << 16 |
                        static_cast<long>(static_cast<int>(D_0033D810[i].TopLeft.z() * D_0033D810[i].TopLeft.w())) << 32;
            packet[3] = floatBits(st1[0]) | static_cast<long>(floatBits(st1[1])) << 32;
            packet[4] = static_cast<int>(D_0033D810[i].BottomRight.x()) |
                        static_cast<long>(static_cast<int>(D_0033D810[i].BottomRight.y())) << 16 |
                        static_cast<long>(static_cast<int>(D_0033D810[i].BottomRight.z() * D_0033D810[i].BottomRight.w())) << 32;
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

INCLUDE_ASM("render/fogman", func_001CAD28);

INCLUDE_ASM("render/fogman", func_001CAD38);

INCLUDE_ASM("render/fogman", __tf13cPS2FogVolume);

INCLUDE_ASM("render/fogman", __tf10cFogObjMan);

INCLUDE_ASM("render/fogman", __tf10cFogVolume);

INCLUDE_ASM("render/fogman", func_001CAE48);

INCLUDE_ASM("render/fogman", func_001CAE78);

INCLUDE_ASM("render/fogman", func_001CAEB8);
