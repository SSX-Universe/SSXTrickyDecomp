#include "common.h"
#include "render/ps2bezierman.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "math/eamath.h"

#ifdef SKIP_ASM
// Descriptive names: the entry points of the four patch microprograms, by their byte address in VU1 memory. Each program
// has its own labels: retail loads the address again for every table, where it is the same.
extern int Patch4x4_0[], Patch4x4_28[], Patch4x4_50[], Patch4x4_68[], Patch4x4_80[], Patch4x4_E0[];
extern int Patch6x6_0[], Patch6x6_28[], Patch6x6_50[], Patch6x6_68[], Patch6x6_80[], Patch6x6_E0[];
extern int Patch8x8_0[], Patch8x8_28[], Patch8x8_50[], Patch8x8_68[], Patch8x8_80[], Patch8x8_E0[];
extern int PatchMixed_0[], PatchMixed_28[], PatchMixed_50[], PatchMixed_68[], PatchMixed_80[], PatchMixed_180[];
#define VU1_ADDRESS(label) (reinterpret_cast<unsigned int>(label) >> 3)
// The entry points as MSCAL takes them, one table for each list.
static unsigned int D_003D0F58[6] = {
    VU1_ADDRESS(Patch4x4_50), VU1_ADDRESS(Patch4x4_0), VU1_ADDRESS(Patch4x4_80),
    VU1_ADDRESS(Patch4x4_68), VU1_ADDRESS(Patch4x4_28), VU1_ADDRESS(Patch4x4_E0)
};
static unsigned int D_003D0F40[6] = {
    VU1_ADDRESS(Patch6x6_50), VU1_ADDRESS(Patch6x6_0), VU1_ADDRESS(Patch6x6_80),
    VU1_ADDRESS(Patch6x6_68), VU1_ADDRESS(Patch6x6_28), VU1_ADDRESS(Patch6x6_E0)
};
static unsigned int D_003D0F28[6] = {
    VU1_ADDRESS(Patch8x8_50), VU1_ADDRESS(Patch8x8_0), VU1_ADDRESS(Patch8x8_80),
    VU1_ADDRESS(Patch8x8_68), VU1_ADDRESS(Patch8x8_28), VU1_ADDRESS(Patch8x8_E0)
};
static unsigned int D_003D0F10[6] = {
    VU1_ADDRESS(PatchMixed_50), VU1_ADDRESS(PatchMixed_0), VU1_ADDRESS(PatchMixed_80),
    VU1_ADDRESS(PatchMixed_68), VU1_ADDRESS(PatchMixed_28), VU1_ADDRESS(PatchMixed_180)
};

// Descriptive name: func_001E93B8 with no packet, in line. Sets the command the draw state manager runs next.
// Written in place, DrawPatches drops from a match to 96.6% and func_001DA5C8 to 98.0%.
static inline void setCommand(cPS2GraphicsMan* graphics, int command)
{
    tDrawState* state = graphics->mCurrentDrawState;
    if (state->Unknown10 != command || state->Unknown00 != 0) {
        state->Unknown10 = command;
        state->Unknown00 = 0;
        graphics->mDrawStateDirty = true;
    }
}

// Descriptive name: the packet that starts a patch's program: a reference to the patch's data (0x15 quads), the light
// map's CLAMP_2 and the MSCAL. Three places write it; in place nothing changes.
static inline void writePatch(unsigned long* packet, int at, const tPatchEntry* entry, const tPatchList* list, int program)
{
    packet[at] = static_cast<unsigned long>(reinterpret_cast<unsigned int>(entry->Patch)) << 32 | 0x30000015;
    packet[at + 1] = 0;
    packet[at + 2] = 0x10000004;
    packet[at + 3] = 0;
    packet[at + 4] = 0x1000000000000000;
    packet[at + 5] = 0x5000000200000000;
    packet[at + 6] = 0x1000000000008001;
    packet[at + 7] = 0xE;
    // The light map's part of the texture, which its coordinates are kept inside.
    int u = EA::Math::floatToInt(entry->Patch->m_fMapScale[0] * 128.0f);
    int v = EA::Math::floatToInt(entry->Patch->m_fMapScale[1] * 128.0f);
    int size = EA::Math::floatToInt(entry->Patch->m_fMapScale[2] * 128.0f);
    packet[at + 8] = 0xA | static_cast<unsigned long>(u) << 4 | static_cast<unsigned long>(u + size - 1) << 14 |
                     static_cast<unsigned long>(v) << 24 | static_cast<unsigned long>(v + size - 1) << 34;
    packet[at + 9] = 9;
    packet[at + 10] = 0;
    packet[at + 11] = static_cast<unsigned long>(list->Programs[program] | 0x14000000) << 32;
}

// Descriptive name: a queued entry's second matrix. Two places write it; in place nothing changes.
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

// Descriptive name: the four levels of detail, a word each. Three places write them; in place nothing changes.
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
    Unknown28 = 8.0f;
    mNearLODcm = 3000.0f;
    mFarLODcm = 15000.0f;
    func_001DB150();
    Unknown530 = 0;
    func_001DB1E8();
}
#endif

INCLUDE_ASM("render/ps2bezierman", Purge__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Purge()
{
    func_001DB1C8();
    func_001DB4F8();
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
        entry->Flag = 3;
    } else {
        entry->Flag = 0;
    }
    entry->Patch = patch;
    entry->Lod[0] = lod[0];
    entry->Lod[1] = lod[1];
    entry->Lod[2] = lod[2];
    entry->Lod[3] = lod[3];
    entry->Cache = cache->Index;
    if (cache->Second < 0) {
        entry->Cache2 = -1;
    } else if (mLightMapsEnabled) {
        entry->Cache2 = (unsigned short)cache->Second;
    } else {
        entry->Cache2 = -1;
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

INCLUDE_ASM("render/ps2bezierman", func_001D9EB8__13cPS2BezierManPC8t4VectorPC8t4MatrixT2fi);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001D9EB8(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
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
    mLists[0].NumPatches = mNum4x4Patches;
    mLists[0].Patches = m4x4Patches;
    mLists[0].Command = 3;
    mLists[0].Programs = D_003D0F58;
    mLists[1].NumPatches = mNum6x6Patches;
    mLists[1].Patches = m6x6Patches;
    mLists[1].Command = 2;
    mLists[1].Programs = D_003D0F40;
    mLists[2].NumPatches = mNum8x8Patches;
    mLists[2].Patches = m8x8Patches;
    mLists[2].Command = 1;
    mLists[2].Programs = D_003D0F28;
    mLists[3].NumPatches = mNumMixedPatches;
    mLists[3].Patches = mMixedPatches;
    mLists[3].Command = 4;
    mLists[3].Programs = D_003D0F10;
    gfxMan->ComputeNetMatrix();
    if (mShadowsEnabled) {
        func_001DA5C8(gfxMan);
    }
    int program;
    unsigned long* packet;
    unsigned short texture = 0xFFFF;
    unsigned short lightMap = 0xFFFF;
    gfxMan->func_001E9478(1, 0, 0.08f);
    gfxMan->func_001E91E8(1, 1);
    gfxMan->func_001E9338(0, 0);
    gfxMan->func_001E9338(2, 1);
    for (int i = 0; i < 3; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            setCommand(gfxMan, list->Command);
            for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
                program = entry->Flag + 1;
                if (entry->Cache != texture) {
                    gfxMan->SetTexture(entry->Cache, 0);
                    texture = entry->Cache;
                }
                if (entry->Cache2 != lightMap) {
                    gfxMan->SetTexture(entry->Cache2, 1);
                    lightMap = entry->Cache2;
                }
                packet = vifPtr;
                packet[0] = 0x10000001;
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = 0x6C15800000000000;
                writePatch(packet, 4, entry, list, program);
                vifPtr = packet + 18;
                gfxMan->AddDMAToWorld(packet, packet + 16, false);
            }
        }
    }
    tPatchList* list = &mLists[3];
    if (list->NumPatches) {
        setCommand(gfxMan, list->Command);
        for (tPatchEntry* entry = list->Patches; entry; entry = entry->Next) {
            program = entry->Flag + 1;
            if (entry->Cache != texture) {
                gfxMan->SetTexture(entry->Cache, 0);
                texture = entry->Cache;
            }
            if (entry->Cache2 != lightMap) {
                gfxMan->SetTexture(entry->Cache2, 1);
                lightMap = entry->Cache2;
            }
            packet = vifPtr;
            packet[0] = 0x10000002;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = 0x6C16800000000000;
            vifPtr = packet + 4;
            writeLods(packet, 4, entry);
            writePatch(packet, 6, entry, list, program);
            vifPtr = packet + 20;
            gfxMan->AddDMAToWorld(packet, packet + 18, false);
        }
    }
    gfxMan->SetTexture(-1, 0);
    gfxMan->SetTexture(-1, 1);
    gfxMan->func_001E9478(0, 2, 0.08f);
    gfxMan->func_001E9338(0, 1);
    setCommand(gfxMan, 0);
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DA5C8__13cPS2BezierManP15cPS2GraphicsMan);

// 99.9%: only the stack slot of the first `second` differs (0x58; ours 0x5C)
#ifdef SKIP_ASM
// Draws the patches that the queued entries' boxes fall on, a second pass for each entry over the patch, and takes them
// off their lists.
void cPS2BezierMan::func_001DA5C8(cPS2GraphicsMan* gfxMan)
{
    tPatchEntry* entry;
    tPatchEntry* previous;
    int hits[8];
    int numHits;
    int j;
    int program;
    unsigned long* end;
    unsigned long* packet;
    unsigned short texture;
    unsigned short lightMap;
    unsigned long*& vifPtr = gfxMan->VifPtr;
    if (mNumQueued == 0) {
        return;
    }
    texture = 0xFFFF;
    lightMap = 0xFFFF;
    gfxMan->func_001E9338(0, 0);
    gfxMan->func_001E9338(2, 1);
    gfxMan->ComputeNetMatrix();
    for (int i = 0; i < 3; i++) {
        tPatchList* list = &mLists[i];
        if (list->NumPatches) {
            setCommand(gfxMan, list->Command);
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
                    program = entry->Flag + 1;
                    if (entry->Cache != texture) {
                        gfxMan->SetTexture(entry->Cache, 0);
                        texture = entry->Cache;
                    }
                    if (entry->Cache2 != lightMap) {
                        gfxMan->SetTexture(entry->Cache2, 1);
                        lightMap = entry->Cache2;
                    }
                    packet = vifPtr;
                    packet[0] = 0x10000001;
                    packet[1] = 0;
                    packet[2] = 0;
                    packet[3] = 0x6C15800000000000;
                    writePatch(packet, 4, entry, list, program);
                    vifPtr = packet + 18;
                    end = packet + 16;
                    gfxMan->func_001E91E8(1, 1);
                    gfxMan->AddDMAToWorld(packet, end, false);
                    gfxMan->func_001E91E8(2, 1);
                    int second = entry->Flag + 2;
                    for (j = 0; j < numHits; j++) {
                        packet = vifPtr;
                        packet[0] = 0x10000009;
                        packet[1] = 0;
                        packet[2] = 0;
                        packet[3] = 0x6C04800000000000;
                        const tQueuedEntry* queued = &mQueued[hits[j]];
                        writeQueuedMatrix(packet, 4, queued);
                        packet[12] = 0x1000000000000000;
                        packet[13] = 0x5000000200000000;
                        packet[14] = 0x1000000000008001;
                        packet[15] = 0xE;
                        packet[16] = 5;
                        packet[17] = 9;
                        packet[18] = static_cast<unsigned long>(list->Programs[second] | 0x15000000) << 32;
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
    tPatchList* list = &mLists[3];
    if (list->NumPatches) {
        setCommand(gfxMan, list->Command);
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
                program = entry->Flag + 1;
                if (entry->Cache != texture) {
                    gfxMan->SetTexture(entry->Cache, 0);
                    texture = entry->Cache;
                }
                if (entry->Cache2 != lightMap) {
                    gfxMan->SetTexture(entry->Cache2, 1);
                    lightMap = entry->Cache2;
                }
                packet = vifPtr;
                packet[0] = 0x10000002;
                packet[1] = 0;
                packet[2] = 0;
                packet[3] = 0x6C16800000000000;
                vifPtr = packet + 4;
                writeLods(packet, 4, entry);
                writePatch(packet, 6, entry, list, program);
                vifPtr = packet + 20;
                end = packet + 18;
                gfxMan->func_001E91E8(1, 1);
                gfxMan->AddDMAToWorld(packet, end, false);
                gfxMan->func_001E91E8(2, 1);
                int second = entry->Flag + 2;
                for (j = 0; j < numHits; j++) {
                    packet = vifPtr;
                    packet[0] = 0x1000000A;
                    packet[1] = 0;
                    packet[2] = 0;
                    packet[3] = 0x6C05800000000000;
                    vifPtr = packet + 4;
                    writeLods(packet, 4, entry);
                    const tQueuedEntry* queued = &mQueued[hits[j]];
                    writeQueuedMatrix(packet, 6, queued);
                    packet[14] = 0x1000000000000000;
                    packet[15] = 0x5000000200000000;
                    packet[16] = 0x1000000000008001;
                    packet[17] = 0xE;
                    packet[18] = 5;
                    packet[19] = 9;
                    packet[20] = static_cast<unsigned long>(list->Programs[second] | 0x15000000) << 32;
                    packet[21] = 0x1000000000000000;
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
    gfxMan->func_001E9478(0, 2, 0.08f);
    gfxMan->func_001E9338(0, 1);
    setCommand(gfxMan, 0);
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB150__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001DB150()
{
    mPatchPool = new ("REND PATCH", 0) tPatchEntry[2048];
    ClearPatches();
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB1C8__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001DB1C8()
{
    if (mPatchPool) {
        delete[] mPatchPool;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB1E8__13cPS2BezierMan);
#ifdef SKIP_ASM
// Builds the constants of the patch programs, one block for each grid size (4, 6, 8 and the mixed one): the powers of
// the parameter (func_001DB530), then the lightmap coordinates of the grid's points.
void cPS2BezierMan::func_001DB1E8()
{
    if (Unknown530) {
        delete[] Unknown530;
        Unknown530 = 0;
    }
    char* block = new ("BEZIER TABLES", 0) char[0xE00];
    Unknown530 = block;
    float* table = reinterpret_cast<float*>(block);
    Unknown534[0] = reinterpret_cast<unsigned int>(block);
    block += 0x220;
    Unknown534[1] = reinterpret_cast<unsigned int>(block);
    block += 0x360;
    Unknown534[2] = reinterpret_cast<unsigned int>(block);
    block += 0x520;
    Unknown534[3] = reinterpret_cast<unsigned int>(block);
    float* p;
    float step;
    float s;
    int i;
    func_001DB530(table);
    p = table;
    step = Unknown28 * (1.0f / 128.0f) * (1.0f / 3.0f);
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
    table = reinterpret_cast<float*>(Unknown534[1]);
    func_001DB530(table);
    p = table;
    step = Unknown28 * (1.0f / 128.0f) * (1.0f / 5.0f);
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
    table = reinterpret_cast<float*>(Unknown534[2]);
    func_001DB530(table);
    p = table;
    step = Unknown28 * (1.0f / 128.0f) * (1.0f / 7.0f);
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
    table = reinterpret_cast<float*>(Unknown534[3]);
    func_001DB530(table);
    p = table;
    step = Unknown28 * (1.0f / 128.0f) * (1.0f / 7.0f);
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

INCLUDE_ASM("render/ps2bezierman", func_001DB4F8__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001DB4F8()
{
    if (Unknown530) {
        delete[] Unknown530;
        Unknown530 = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB530__13cPS2BezierManRPf);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001DB530(float*& table)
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
    table += 0x48;
}
#endif

INCLUDE_ASM("render/ps2bezierman", _GLOBAL_$I$__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", IsShadowsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsShadowsEnabled()
{
    return mShadowsEnabled;
}
#endif

INCLUDE_ASM("render/ps2bezierman", IsLightMapsEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsLightMapsEnabled()
{
    return mLightMapsEnabled;
}
#endif

INCLUDE_ASM("render/ps2bezierman", IsWireModeEnabled__13cPS2BezierMan);
#ifdef SKIP_ASM
bool cPS2BezierMan::IsWireModeEnabled()
{
    return mWireModeEnabled;
}
#endif

INCLUDE_ASM("render/ps2bezierman", EnableShadows__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableShadows(bool enable)
{
    mShadowsEnabled = enable;
}
#endif

INCLUDE_ASM("render/ps2bezierman", EnableLightMaps__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableLightMaps(bool enable)
{
    mLightMapsEnabled = enable;
}
#endif

INCLUDE_ASM("render/ps2bezierman", EnableWireMode__13cPS2BezierManb);
#ifdef SKIP_ASM
void cPS2BezierMan::EnableWireMode(bool enable)
{
    mWireModeEnabled = enable;
}
#endif

INCLUDE_ASM("render/ps2bezierman", SetLmapStart__13cPS2BezierMani);
#ifdef SKIP_ASM
void cPS2BezierMan::SetLmapStart(int start)
{
    mLmapStart = start;
}
#endif

INCLUDE_ASM("render/ps2bezierman", GetFarLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetFarLOD()
{
    return mFarLODcm;
}
#endif

INCLUDE_ASM("render/ps2bezierman", GetNearLOD__13cPS2BezierMan);
#ifdef SKIP_ASM
float cPS2BezierMan::GetNearLOD()
{
    return mNearLODcm;
}
#endif

INCLUDE_ASM("render/ps2bezierman", SetFarLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetFarLOD(float lod)
{
    mFarLODcm = lod;
}
#endif

INCLUDE_ASM("render/ps2bezierman", SetNearLOD__13cPS2BezierManf);
#ifdef SKIP_ASM
void cPS2BezierMan::SetNearLOD(float lod)
{
    mNearLODcm = lod;
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB898__13cPS2BezierMan);
#ifdef SKIP_ASM
unsigned int cPS2BezierMan::func_001DB898()
{
    return Unknown534[3];
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB8A0__13cPS2BezierMan);
#ifdef SKIP_ASM
unsigned int cPS2BezierMan::func_001DB8A0()
{
    return Unknown534[2];
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB8A8__13cPS2BezierMan);
#ifdef SKIP_ASM
unsigned int cPS2BezierMan::func_001DB8A8()
{
    return Unknown534[1];
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB8B0__13cPS2BezierMan);
#ifdef SKIP_ASM
unsigned int cPS2BezierMan::func_001DB8B0()
{
    return Unknown534[0];
}
#endif

INCLUDE_RODATA("render/ps2bezierman", _vt$13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", __tf13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", _$_10cBezierMan);
#ifdef SKIP_ASM
cBezierMan::~cBezierMan()
{
}
#endif

INCLUDE_ASM("render/ps2bezierman", __tf10cBezierMan);

INCLUDE_ASM("render/ps2bezierman", func_001DB970__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_001DB970(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB9B0__FPv);
#ifdef SKIP_ASM
// The same for arrays.
void func_001DB9B0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("render/ps2bezierman", _vt$10cBezierMan);
