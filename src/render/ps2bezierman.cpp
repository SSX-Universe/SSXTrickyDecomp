#include "common.h"
#include "render/ps2bezierman.h"
#include "realmem.h"

INCLUDE_ASM("render/ps2bezierman", _$_13cPS2BezierMan);
#ifdef SKIP_ASM
cPS2BezierMan::~cPS2BezierMan()
{
    Purge();
}
#endif

INCLUDE_ASM("render/ps2bezierman", Init__13cPS2BezierMan);
#ifdef SKIP_ASM
// 89%, see doc/problematic_functions.md
void cPS2BezierMan::Init()
{
    mLmapStart = 0;
    mShadowsEnabled = true;
    Unknown28 = 8.0f;
    mNearLODcm = 3000.0f;
    mFarLODcm = 15000.0f;
    mWireModeEnabled = true;
    mLightMapsEnabled = true;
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
// 77%, see doc/problematic_functions.md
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
            mNum4x4Patches++;
            entry->Next = m4x4Patches;
            m4x4Patches = entry;
            entry->Type = 0;
            break;
        case 6:
            entry->Next = m6x6Patches;
            entry->Type = 1;
            mNum6x6Patches++;
            m6x6Patches = entry;
            break;
        case 8:
            entry->Next = m8x8Patches;
            entry->Type = 2;
            mNum8x8Patches++;
            m8x8Patches = entry;
            break;
        }
    } else {
        entry->Next = mMixedPatches;
        entry->Type = 3;
        mNumMixedPatches++;
        mMixedPatches = entry;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001D9EB8__13cPS2BezierManPC8t4VectorPC8t4MatrixT2fi);
#ifdef SKIP_ASM
// 5%, see doc/problematic_functions.md
void cPS2BezierMan::func_001D9EB8(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                                  int index)
{
    mQueued[mNumQueued].Vector = *vector;
    mQueued[mNumQueued].First = *first;
    mQueued[mNumQueued].Second = *second;
    mQueued[mNumQueued].Index = index;
    mQueued[mNumQueued].Value = value;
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
        func_0014A040(mPatchPool);
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB1E8__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", func_001DB4F8__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::func_001DB4F8()
{
    if (Unknown530) {
        func_0014A040(Unknown530);
        Unknown530 = 0;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_001DB530__13cPS2BezierManRPf);
#ifdef SKIP_ASM
// 44%, see doc/problematic_functions.md
void cPS2BezierMan::func_001DB530(float*& table)
{
    float* p = table;
    float t = 0.0f;
    for (int i = 7; i >= 0; i--) {
        float t2 = t * t;
        p[0] = t2 * t;
        p[2] = t;
        p[1] = t2;
        t += 0.14285715f;
        p[3] = 1.0f;
        p += 4;
    }
    t = 0.0f;
    for (int i = 5; i >= 0; i--) {
        float t2 = t * t;
        p[0] = t2 * t;
        p[2] = t;
        p[1] = t2;
        t += 0.2f;
        p[3] = 1.0f;
        p += 4;
    }
    t = 0.0f;
    for (int i = 3; i >= 0; i--) {
        float t2 = t * t;
        p[0] = t2 * t;
        p[2] = t;
        p[1] = t2;
        t += 0.33333334f;
        p[3] = 1.0f;
        p += 4;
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
