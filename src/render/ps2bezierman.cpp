#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "util/menu.h"
#include "render/ps2graphicsman.h"
#endif
#include "render/ps2bezierman.h"
#include "realmem.h"
#include "render/gsregs.h"
#include "math/eamath.h"

#ifdef SKIP_ASM
// Descriptive names: the entry points of the four patch microprograms, by their byte address in VU1 memory. Each program
// has its own names, though the addresses are the same.
extern int Patch4x4_0[], Patch4x4_28[], Patch4x4_50[], Patch4x4_68[], Patch4x4_80[], Patch4x4_E0[];
extern int Patch6x6_0[], Patch6x6_28[], Patch6x6_50[], Patch6x6_68[], Patch6x6_80[], Patch6x6_E0[];
extern int Patch8x8_0[], Patch8x8_28[], Patch8x8_50[], Patch8x8_68[], Patch8x8_80[], Patch8x8_E0[];
extern int PatchMixed_0[], PatchMixed_28[], PatchMixed_50[], PatchMixed_68[], PatchMixed_80[], PatchMixed_180[];
#define VU1_ADDRESS(label) (reinterpret_cast<unsigned int>(label) >> 3)
// The entry points as MSCAL takes them, one table for each list.
// Descriptive name: The VU1 entry points for the 4 by 4 patches.
static unsigned int kPatch4x4Programs[6] = {
    VU1_ADDRESS(Patch4x4_50), VU1_ADDRESS(Patch4x4_0), VU1_ADDRESS(Patch4x4_80),
    VU1_ADDRESS(Patch4x4_68), VU1_ADDRESS(Patch4x4_28), VU1_ADDRESS(Patch4x4_E0)
};
// Descriptive name: The VU1 entry points for the 6 by 6 patches.
static unsigned int kPatch6x6Programs[6] = {
    VU1_ADDRESS(Patch6x6_50), VU1_ADDRESS(Patch6x6_0), VU1_ADDRESS(Patch6x6_80),
    VU1_ADDRESS(Patch6x6_68), VU1_ADDRESS(Patch6x6_28), VU1_ADDRESS(Patch6x6_E0)
};
// Descriptive name: The VU1 entry points for the 8 by 8 patches.
static unsigned int kPatch8x8Programs[6] = {
    VU1_ADDRESS(Patch8x8_50), VU1_ADDRESS(Patch8x8_0), VU1_ADDRESS(Patch8x8_80),
    VU1_ADDRESS(Patch8x8_68), VU1_ADDRESS(Patch8x8_28), VU1_ADDRESS(Patch8x8_E0)
};
// Descriptive name: The VU1 entry points for the patches of mixed size.
static unsigned int kPatchMixedPrograms[6] = {
    VU1_ADDRESS(PatchMixed_50), VU1_ADDRESS(PatchMixed_0), VU1_ADDRESS(PatchMixed_80),
    VU1_ADDRESS(PatchMixed_68), VU1_ADDRESS(PatchMixed_28), VU1_ADDRESS(PatchMixed_180)
};

// Descriptive name: no texture has this number; the first patch sets its own.
const unsigned short kNoTexture = 0xFFFF;

// Descriptive name: SetVu1Program with no packet, in line. The match needs it.
static inline void setShader(cPS2GraphicsMan* graphics, int shader)
{
    tDrawState* state = graphics->mCurrentDrawState;
    if (state->Shader != shader || state->ShaderPacket != 0) {
        state->Shader = shader;
        state->ShaderPacket = 0;
        graphics->mDrawStateDirty = true;
    }
}

// Descriptive name: the packet that starts a patch's program: a reference to the patch's data (0x15 quads), the light
// map's CLAMP_2 and the program's start.
static inline void writePatch(unsigned long* packet, int at, const tPatchEntry* entry, const tPatchList* list, int program)
{
    packet[at] = DMA_TAG(DMA_REF(21), entry->Patch);
    packet[at + 1] = 0;
    packet[at + 2] = DMA_CNT(4);
    packet[at + 3] = 0;
    packet[at + 4] = VIF_CODES(0, VIF_FLUSHE);
    packet[at + 5] = VIF_CODES(0, VIF_DIRECT(2));
    packet[at + 6] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
    packet[at + 7] = GIF_ADDRESS_DATA;
    // The light map's part of the texture, which its coordinates are kept inside.
    int u = EA::Math::floatToInt(entry->Patch->m_fMapScale[0] * 128.0f);
    int v = EA::Math::floatToInt(entry->Patch->m_fMapScale[1] * 128.0f);
    int size = EA::Math::floatToInt(entry->Patch->m_fMapScale[2] * 128.0f);
    packet[at + 8] = SCE_GS_SET_CLAMP(2, 2, u, u + size - 1, v, v + size - 1);
    packet[at + 9] = SCE_GS_CLAMP_2;
    packet[at + 10] = 0;
    packet[at + 11] = VIF_CODES(0, VIF_MSCAL(list->Programs[program]));
}

// Descriptive name: a queued entry's second matrix.
static inline void writeQueuedMatrix(unsigned long* packet, int at, const tQueuedEntry* queued)
{
    packet[at] = reinterpret_cast<const unsigned long*>(&queued->Second)[0];
    packet[at + 1] = reinterpret_cast<const unsigned long*>(&queued->Second)[1];
    packet[at + 2] = reinterpret_cast<const unsigned long*>(&queued->Second)[2];
    packet[at + 3] = reinterpret_cast<const unsigned long*>(&queued->Second)[3];
    packet[at + 4] = reinterpret_cast<const unsigned long*>(&queued->Second)[4];
    packet[at + 5] = reinterpret_cast<const unsigned long*>(&queued->Second)[5];
    packet[at + 6] = reinterpret_cast<const unsigned long*>(&queued->Second)[6];
    packet[at + 7] = reinterpret_cast<const unsigned long*>(&queued->Second)[7];
}

// Descriptive name: the four levels of detail, a word each.
static inline void writeLods(unsigned long* packet, int at, const tPatchEntry* entry)
{
    int* words = reinterpret_cast<int*>(packet);
    words[at * 2] = entry->Lod[0];
    words[at * 2 + 1] = entry->Lod[1];
    words[at * 2 + 2] = entry->Lod[2];
    words[at * 2 + 3] = entry->Lod[3];
}
#endif

INCLUDE_ASM("render/ps2bezierman", __13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::cPS2BezierMan()
{
    Init();
}
#endif

INCLUDE_ASM("render/ps2bezierman", _$_13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::~cPS2BezierMan()
{
    Purge();
}
#endif

INCLUDE_ASM("render/ps2bezierman", Init__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Init()
{
    mLmapStart = 0;
    mWireModeEnabled = true;
    mLightMapsEnabled = true;
    mShadowsEnabled = true;
    LightMapSize = 8.0f;
    mNearLODcm = 3000.0f;
    mFarLODcm = 15000.0f;
    InitPatchPool();
    TableMemory = 0;
    InitTables();
}
#endif

INCLUDE_ASM("render/ps2bezierman", Purge__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Purge()
{
    PurgePatchPool();
    PurgeTables();
}
#endif

INCLUDE_ASM("render/ps2bezierman", ClearPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::ClearPatches()
{
    mNumPatches = 0;
    mNum4x4Patches = 0;
    mNum6x6Patches = 0;
    mNum8x8Patches = 0;
    mNumMixedPatches = 0;
    m4x4Patches = 0;
    m6x6Patches = 0;
    m8x8Patches = 0;
    mMixedPatches = 0;
    mNumQueued = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", AddPatch__13cPS2BezierManP12tPatchRecordPCUcPC14tPatchCacheRefb);
#ifdef SKIP_ASM
void cPS2BezierMan::AddPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag)
{
    tPatchEntry* entry = &mPatchPool[mNumPatches++];
    if (flag) {
        entry->FirstProgram = 3;
    } else {
        entry->FirstProgram = 0;
    }
    entry->Patch = patch;
    entry->Lod[0] = lod[0];
    entry->Lod[1] = lod[1];
    entry->Lod[2] = lod[2];
    entry->Lod[3] = lod[3];
    entry->Texture = cache->Texture;
    if (cache->LightMap < 0) {
        entry->LightMap = -1;
    } else if (mLightMapsEnabled) {
        entry->LightMap = (unsigned short)cache->LightMap;
    } else {
        entry->LightMap = -1;
    }
    if (lod[0] == lod[1] && lod[2] == lod[3] && lod[0] == lod[2]) {
        switch (lod[0]) {
        case 4:
            entry->Next = m4x4Patches;
            mNum4x4Patches++;
            m4x4Patches = entry;
            entry->Type = PATCHLIST_4X4;
            break;
        case 6:
            entry->Next = m6x6Patches;
            mNum6x6Patches++;
            m6x6Patches = entry;
            entry->Type = PATCHLIST_6X6;
            break;
        case 8:
            entry->Next = m8x8Patches;
            mNum8x8Patches++;
            m8x8Patches = entry;
            entry->Type = PATCHLIST_8X8;
            break;
        }
    } else {
        entry->Next = mMixedPatches;
        mNumMixedPatches++;
        mMixedPatches = entry;
        entry->Type = PATCHLIST_MIXED;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", QueueProjectiveTexture__13cPS2BezierManPC8t4VectorPC8t4MatrixT2fi);
#ifdef SKIP_ASM
void cPS2BezierMan::QueueProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                                  int index)
{
    mQueued[mNumQueued].Vector = *vector;
    mQueued[mNumQueued].First = *first;
    mQueued[mNumQueued].Second = *second;
    mQueued[mNumQueued].Value = value;
    mQueued[mNumQueued].Index = index;
    mNumQueued++;
}
#endif

INCLUDE_ASM("render/ps2bezierman", DrawPatches__13cPS2BezierManP15cPS2GraphicsMan);
#ifdef SKIP_ASM
// Draws the four lists, the mixed one with each patch's levels of detail.
void cPS2BezierMan::DrawPatches(cPS2GraphicsMan* gfxMan)
{
    unsigned long*& vifPtr = gfxMan->VifPtr;
    mLists[PATCHLIST_4X4].NumPatches = mNum4x4Patches;
    mLists[PATCHLIST_4X4].Patches = m4x4Patches;
    mLists[PATCHLIST_4X4].Shader = SHADER_PATCH_4X4;
    mLists[PATCHLIST_4X4].Programs = kPatch4x4Programs;
    mLists[PATCHLIST_6X6].NumPatches = mNum6x6Patches;
    mLists[PATCHLIST_6X6].Patches = m6x6Patches;
    mLists[PATCHLIST_6X6].Shader = SHADER_PATCH_6X6;
    mLists[PATCHLIST_6X6].Programs = kPatch6x6Programs;
    mLists[PATCHLIST_8X8].NumPatches = mNum8x8Patches;
    mLists[PATCHLIST_8X8].Patches = m8x8Patches;
    mLists[PATCHLIST_8X8].Shader = SHADER_PATCH_8X8;
    mLists[PATCHLIST_8X8].Programs = kPatch8x8Programs;
    mLists[PATCHLIST_MIXED].NumPatches = mNumMixedPatches;
    mLists[PATCHLIST_MIXED].Patches = mMixedPatches;
    mLists[PATCHLIST_MIXED].Shader = SHADER_PATCH_MIXED;
    mLists[PATCHLIST_MIXED].Programs = kPatchMixedPrograms;
    gfxMan->ComputeNetMatrix();
    if (mShadowsEnabled) {
        drawQueued(gfxMan);
    }
    int program;
    unsigned long* packet;
    unsigned short texture = kNoTexture;
    unsigned short lightMap = kNoTexture;
    gfxMan->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_NONE, 0.08f);
    gfxMan->SetSecondTextureMode(GM_SECOND_INVERT, 1);
    gfxMan->SetTextureClamp(GM_CLAMP_REPEAT, 0);
    gfxMan->SetTextureClamp(GM_CLAMP_NONE, 1);
    for (int i = 0; i < PATCHLIST_MIXED; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            setShader(gfxMan, list->Shader);
            for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
                program = entry->FirstProgram + 1;
                if (entry->Texture != texture) {
                    gfxMan->SetTexture(entry->Texture, 0);
                    texture = entry->Texture;
                }
                if (entry->LightMap != lightMap) {
                    gfxMan->SetTexture(entry->LightMap, 1);
                    lightMap = entry->LightMap;
                }
                packet = vifPtr;
                packet[0] = DMA_CNT(1);
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = VIF_CODES(0, VIF_UNPACK(21, VIF_TOPS));
                writePatch(packet, 4, entry, list, program);
                vifPtr = packet + 18;
                gfxMan->AddDMAToWorld(packet, packet + 16, false);
            }
        }
    }
    tPatchList* list = &mLists[PATCHLIST_MIXED];
    if (list->NumPatches) {
        setShader(gfxMan, list->Shader);
        for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
            program = entry->FirstProgram + 1;
            if (entry->Texture != texture) {
                gfxMan->SetTexture(entry->Texture, 0);
                texture = entry->Texture;
            }
            if (entry->LightMap != lightMap) {
                gfxMan->SetTexture(entry->LightMap, 1);
                lightMap = entry->LightMap;
            }
            packet = vifPtr;
            packet[0] = DMA_CNT(2);
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = VIF_CODES(0, VIF_UNPACK(22, VIF_TOPS));
            vifPtr = packet + 4;
            writeLods(packet, 4, entry);
            writePatch(packet, 6, entry, list, program);
            vifPtr = packet + 20;
            gfxMan->AddDMAToWorld(packet, packet + 18, false);
        }
    }
    gfxMan->SetTexture(-1, 0);
    gfxMan->SetTexture(-1, 1);
    gfxMan->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gfxMan->SetTextureClamp(GM_CLAMP_REPEAT, 1);
    setShader(gfxMan, SHADER_NONE);
}
#endif

INCLUDE_ASM("render/ps2bezierman", drawQueued__13cPS2BezierManP15cPS2GraphicsMan);

#ifdef SKIP_ASM
// Draws the patches that the queued entries' boxes fall on, a second pass for each entry over the patch, and takes them
// off their lists.
void cPS2BezierMan::drawQueued(cPS2GraphicsMan* gfxMan)
{
    tPatchEntry* entry;
    tPatchEntry* previous;
    int hits[8];
    int numHits;
    int i;
    int j;
    int program;
    int second;
    unsigned long* end;
    unsigned long* packet;
    unsigned short texture;
    unsigned short lightMap;
    unsigned long*& vifPtr = gfxMan->VifPtr;
    if (mNumQueued == 0) {
        return;
    }
    texture = kNoTexture;
    lightMap = kNoTexture;
    gfxMan->SetTextureClamp(GM_CLAMP_REPEAT, 0);
    gfxMan->SetTextureClamp(GM_CLAMP_NONE, 1);
    gfxMan->ComputeNetMatrix();
    for (i = 0; i < PATCHLIST_MIXED; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            setShader(gfxMan, list->Shader);
            previous = 0;
            for (entry = list->Patches; entry; entry = entry->Next) {
                numHits = 0;
                for (j = 0; j < mNumQueued; j++) {
                    if (gfxMan->ClipBoundBox(t4Vector(entry->Patch->m_fvMin, 1.0f), t4Vector(entry->Patch->m_fvMax, 1.0f),
                                             mQueued[j].First) != 1) {
                        hits[numHits++] = j;
                    }
                }
                if (numHits > 0) {
                    program = entry->FirstProgram + 1;
                    if (entry->Texture != texture) {
                        gfxMan->SetTexture(entry->Texture, 0);
                        texture = entry->Texture;
                    }
                    if (entry->LightMap != lightMap) {
                        gfxMan->SetTexture(entry->LightMap, 1);
                        lightMap = entry->LightMap;
                    }
                    packet = vifPtr;
                    packet[0] = DMA_CNT(1);
                    packet[1] = 0;
                    packet[2] = 0;
                    packet[3] = VIF_CODES(0, VIF_UNPACK(21, VIF_TOPS));
                    writePatch(packet, 4, entry, list, program);
                    vifPtr = packet + 18;
                    end = packet + 16;
                    gfxMan->SetSecondTextureMode(GM_SECOND_INVERT, 1);
                    gfxMan->AddDMAToWorld(packet, end, false);
                    gfxMan->SetSecondTextureMode(GM_SECOND_SUBTRACT, 1);
                    second = entry->FirstProgram + 2;
                    for (j = 0; j < numHits; j++) {
                        packet = vifPtr;
                        packet[0] = DMA_CNT(9);
                        packet[1] = 0;
                        packet[2] = 0;
                        packet[3] = VIF_CODES(0, VIF_UNPACK(4, VIF_TOPS));
                        const tQueuedEntry* queued = &mQueued[hits[j]];
                        writeQueuedMatrix(packet, 4, queued);
                        packet[12] = VIF_CODES(0, VIF_FLUSHE);
                        packet[13] = VIF_CODES(0, VIF_DIRECT(2));
                        packet[14] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
                        packet[15] = GIF_ADDRESS_DATA;
                        packet[16] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
                        packet[17] = SCE_GS_CLAMP_2;
                        packet[18] = VIF_CODES(0, VIF_MSCALF(list->Programs[second]));
                        packet[19] = 0;
                        vifPtr = packet + 22;
                        end = packet + 20;
                        if (mQueued[hits[j]].Index != lightMap) {
                            gfxMan->SetTexture(mQueued[hits[j]].Index, 1);
                            lightMap = mQueued[hits[j]].Index;
                        }
                        gfxMan->AddDMAToWorld(packet, end, true);
                    }
                    list->NumPatches--;
                    if (entry == list->Patches) {
                        list->Patches = entry->Next;
                    } else {
                        previous->Next = entry->Next;
                    }
                } else {
                    previous = entry;
                }
            }
        }
    }
    tPatchList* list = &mLists[PATCHLIST_MIXED];
    if (list->NumPatches) {
        setShader(gfxMan, list->Shader);
        previous = 0;
        for (entry = list->Patches; entry; entry = entry->Next) {
            numHits = 0;
            for (j = 0; j < mNumQueued; j++) {
                if (gfxMan->ClipBoundBox(t4Vector(entry->Patch->m_fvMin, 1.0f), t4Vector(entry->Patch->m_fvMax, 1.0f),
                                         mQueued[j].First) != 1) {
                    hits[numHits++] = j;
                }
            }
            if (numHits > 0) {
                program = entry->FirstProgram + 1;
                if (entry->Texture != texture) {
                    gfxMan->SetTexture(entry->Texture, 0);
                    texture = entry->Texture;
                }
                if (entry->LightMap != lightMap) {
                    gfxMan->SetTexture(entry->LightMap, 1);
                    lightMap = entry->LightMap;
                }
                packet = vifPtr;
                packet[0] = DMA_CNT(2);
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = VIF_CODES(0, VIF_UNPACK(22, VIF_TOPS));
                vifPtr = packet + 4;
                writeLods(packet, 4, entry);
                writePatch(packet, 6, entry, list, program);
                vifPtr = packet + 20;
                end = packet + 18;
                gfxMan->SetSecondTextureMode(GM_SECOND_INVERT, 1);
                gfxMan->AddDMAToWorld(packet, end, false);
                gfxMan->SetSecondTextureMode(GM_SECOND_SUBTRACT, 1);
                second = entry->FirstProgram + 2;
                for (j = 0; j < numHits; j++) {
                    packet = vifPtr;
                    packet[0] = DMA_CNT(10);
                    packet[1] = 0;
                    packet[2] = 0;
                    packet[3] = VIF_CODES(0, VIF_UNPACK(5, VIF_TOPS));
                    vifPtr = packet + 4;
                    writeLods(packet, 4, entry);
                    const tQueuedEntry* queued = &mQueued[hits[j]];
                    writeQueuedMatrix(packet, 6, queued);
                    packet[14] = VIF_CODES(0, VIF_FLUSHE);
                    packet[15] = VIF_CODES(0, VIF_DIRECT(2));
                    packet[16] = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
                    packet[17] = GIF_ADDRESS_DATA;
                    packet[18] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
                    packet[19] = SCE_GS_CLAMP_2;
                    packet[20] = VIF_CODES(0, VIF_MSCALF(list->Programs[second]));
                    packet[21] = VIF_CODES(0, VIF_FLUSHE);
                    vifPtr = packet + 24;
                    unsigned long* passEnd = packet + 22;
                    if (mQueued[hits[j]].Index != lightMap) {
                        gfxMan->SetTexture(mQueued[hits[j]].Index, 1);
                        lightMap = mQueued[hits[j]].Index;
                    }
                    gfxMan->AddDMAToWorld(packet, passEnd, true);
                }
                list->NumPatches--;
                if (entry == list->Patches) {
                    list->Patches = entry->Next;
                } else {
                    previous->Next = entry->Next;
                }
            } else {
                previous = entry;
            }
        }
    }
    gfxMan->SetTexture(-1, 0);
    gfxMan->SetTexture(-1, 1);
    gfxMan->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    gfxMan->SetTextureClamp(GM_CLAMP_REPEAT, 1);
    setShader(gfxMan, SHADER_NONE);
}
#endif

INCLUDE_ASM("render/ps2bezierman", InitPatchPool__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::InitPatchPool()
{
    mPatchPool = new ("REND PATCH", 0) tPatchEntry[2048];
    ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2bezierman", PurgePatchPool__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::PurgePatchPool()
{
    if (mPatchPool) {
        delete[] mPatchPool;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", InitTables__13cPS2BezierMan);
#ifdef SKIP_ASM
// Builds the constants of the patch programs, one block for each grid size (4, 6, 8 and the mixed one): the powers of
// the parameter (FillBasisTable), then the lightmap coordinates of the grid's points.
void cPS2BezierMan::InitTables()
{
    if (TableMemory) {
        delete[] TableMemory;
        TableMemory = 0;
    }
    char* block = new ("BEZIER TABLES", 0) char[0xE00];
    TableMemory = block;
    float* table = reinterpret_cast<float*>(block);
    Tables[PATCHLIST_4X4] = reinterpret_cast<unsigned int>(block);
    block += (8 + 6 + 4 + 4 * 4) * sizeof(t4Vector);
    Tables[PATCHLIST_6X6] = reinterpret_cast<unsigned int>(block);
    block += (8 + 6 + 4 + 6 * 6) * sizeof(t4Vector);
    Tables[PATCHLIST_8X8] = reinterpret_cast<unsigned int>(block);
    block += (8 + 6 + 4 + 8 * 8) * sizeof(t4Vector);
    Tables[PATCHLIST_MIXED] = reinterpret_cast<unsigned int>(block);
    float* p;
    float step;
    float s;
    int i;
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 3.0f);
    s = 0.0f;
    for (i = 0; i < 4; i++) {
        float t = 0.0f;
        for (int j = 0; j < 4; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
    table = reinterpret_cast<float*>(Tables[PATCHLIST_6X6]);
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 5.0f);
    s = 0.0f;
    for (i = 0; i < 6; i++) {
        float t = 0.0f;
        for (int j = 0; j < 6; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
    table = reinterpret_cast<float*>(Tables[PATCHLIST_8X8]);
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 7.0f);
    s = 0.0f;
    for (i = 0; i < 8; i++) {
        float t = 0.0f;
        for (int j = 0; j < 8; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
    table = reinterpret_cast<float*>(Tables[PATCHLIST_MIXED]);
    FillBasisTable(table);
    p = table;
    step = LightMapSize * (1.0f / 128.0f) * (1.0f / 7.0f);
    s = step;
    for (i = 0; i < 6; i++) {
        float t = step;
        for (int j = 0; j < 6; j++) {
            *p++ = s;
            *p++ = t;
            *p++ = 1.0f;
            *p++ = 1.0f;
            t += step;
        }
        s += step;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", PurgeTables__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::PurgeTables()
{
    if (TableMemory) {
        delete[] TableMemory;
        TableMemory = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", FillBasisTable__13cPS2BezierManRPf);
#ifdef SKIP_ASM
void cPS2BezierMan::FillBasisTable(float*& table)
{
    float* p = table;
    float step = 1.0f / 7.0f;
    float t = 0.0f;
    int i;
    for (i = 0; i < 8; i++) {
        float t2 = t * t;
        *p++ = t2 * t;
        *p++ = t2;
        *p++ = t;
        *p++ = 1.0f;
        t += step;
    }
    step = 1.0f / 5.0f;
    t = 0.0f;
    for (i = 0; i < 6; i++) {
        float t2 = t * t;
        *p++ = t2 * t;
        *p++ = t2;
        *p++ = t;
        *p++ = 1.0f;
        t += step;
    }
    step = 1.0f / 3.0f;
    t = 0.0f;
    for (i = 0; i < 4; i++) {
        float t2 = t * t;
        *p++ = t2 * t;
        *p++ = t2;
        *p++ = t;
        *p++ = 1.0f;
        t += step;
    }
    table += (8 + 6 + 4) * 4;
}
#endif

INCLUDE_ASM("render/ps2bezierman", _GLOBAL_$I$__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", IsShadowsEnabled__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", IsLightMapsEnabled__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", IsWireModeEnabled__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", EnableShadows__13cPS2BezierManb);

INCLUDE_ASM("render/ps2bezierman", EnableLightMaps__13cPS2BezierManb);

INCLUDE_ASM("render/ps2bezierman", EnableWireMode__13cPS2BezierManb);

INCLUDE_ASM("render/ps2bezierman", SetLmapStart__13cPS2BezierMani);

INCLUDE_ASM("render/ps2bezierman", GetFarLOD__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", GetNearLOD__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", SetFarLOD__13cPS2BezierManf);

INCLUDE_ASM("render/ps2bezierman", SetNearLOD__13cPS2BezierManf);

INCLUDE_ASM("render/ps2bezierman", getMixedTable__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", get8x8Table__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", get6x6Table__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", get4x4Table__13cPS2BezierMan);

INCLUDE_RODATA("render/ps2bezierman", _vt$13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", __tf13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", _$_10cBezierMan);

INCLUDE_ASM("render/ps2bezierman", __tf10cBezierMan);

INCLUDE_ASM("render/ps2bezierman", func_001DB970__FPv);

INCLUDE_ASM("render/ps2bezierman", func_001DB9B0__FPv);

INCLUDE_RODATA("render/ps2bezierman", _vt$10cBezierMan);
