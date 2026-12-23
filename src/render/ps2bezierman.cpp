#include "common.h"
#include "render/ps2bezierman.h"
#include "realmem.h"

INCLUDE_ASM("render/ps2bezierman", __13cPS2BezierMan);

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

INCLUDE_ASM("render/ps2bezierman", func_001D9F58);

INCLUDE_ASM("render/ps2bezierman", func_001DA5C8);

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

INCLUDE_ASM("render/ps2bezierman", func_001DB640);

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

INCLUDE_ASM("render/ps2bezierman", func_001DB898);

INCLUDE_ASM("render/ps2bezierman", func_001DB8A0);

INCLUDE_ASM("render/ps2bezierman", func_001DB8A8);

INCLUDE_ASM("render/ps2bezierman", func_001DB8B0);

INCLUDE_ASM("render/ps2bezierman", __tf13cPS2BezierMan);
