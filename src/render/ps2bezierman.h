#ifndef RENDER_PS2BEZIERMAN_H
#define RENDER_PS2BEZIERMAN_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"

struct tPatchCacheRef;
class cPS2GraphicsMan;

// A patch of the course (SSX 3's name; the member names with a prefix are SSX 3's too). ai/airefman.h's tAIUnknownRef1C0
// is the same record. Size 0x1C0.
struct tPatchRecord {
    /* 0x000 */ float m_fMapScale[4]; // its part of the light map: the start (0, 1) and the size (2)
    /* 0x010 */ char Unknown010[0x140]; // the VIF data the patch programs run on starts at 0
    /* 0x150 */ t3Vector m_fvMin;
    /* 0x15C */ t3Vector m_fvMax;
    /* 0x168 */ float Corners[4][4];
    /* 0x1A8 */ char Unknown1A8[4];
    /* 0x1AC */ int m_iFlags; // negative for patches drawn only in modes 3 and 5
    /* 0x1B0 */ short m_sTextures[4]; // -1 for none
    /* 0x1B8 */ char Unknown1B8[8];
};

// The patch manager's interface (SSX 3 name). Only a vtable pointer; every virtual is pure.
class cBezierMan {
public:
    virtual ~cBezierMan() {}
    virtual void Init() = 0;
    virtual void Purge() = 0;
    virtual void SetNearLOD(float lod) = 0;
    virtual void SetFarLOD(float lod) = 0;
    virtual float GetNearLOD() = 0;
    virtual float GetFarLOD() = 0;
    virtual void SetLmapStart(int start) = 0;
    virtual void EnableWireMode(bool enable) = 0;
    virtual void EnableLightMaps(bool enable) = 0;
    virtual void EnableShadows(bool enable) = 0;
    virtual bool IsWireModeEnabled() = 0;
    virtual bool IsLightMapsEnabled() = 0;
    virtual bool IsShadowsEnabled() = 0;
    virtual void ClearPatches() = 0;
    virtual void DrawPatches(cPS2GraphicsMan* gfxMan) = 0;
    virtual void AddPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag) = 0;
    virtual void QueueProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                               int index) = 0;
};

// What AddPatch reads from its third argument: a cache index and a second one that is negative when unused.
struct tPatchCacheRef {
    /* 0x0 */ int Index;
    /* 0x4 */ int Second;
};

// An entry of the queue at 0x30 (QueueProjectiveTexture's arguments).
struct tQueuedEntry {
    /* 0x00 */ t4Vector Vector;
    /* 0x10 */ t4Matrix First;
    /* 0x50 */ t4Matrix Second;
    /* 0x90 */ float Value;
    /* 0x94 */ int Index;
};

// Which list an entry is on (descriptive names; an enum because its store doesn't alias the lists' counts).
enum ePatchList {
    PATCHLIST_4X4 = 0,
    PATCHLIST_6X6 = 1,
    PATCHLIST_8X8 = 2,
    PATCHLIST_MIXED = 3
};

// One 0x18-byte entry of the patch pool; the lists run through Next.
struct tPatchEntry {
    /* 0x00 */ ePatchList Type;
    /* 0x04 */ int Flag; // 3 if AddPatch's flag was set
    /* 0x08 */ unsigned char Lod[4];
    /* 0x0C */ short Cache;
    /* 0x0E */ short Cache2;
    /* 0x10 */ tPatchRecord* Patch;
    /* 0x14 */ tPatchEntry* Next;
};

// A list with what draws it (descriptive names).
struct tPatchList {
    /* 0x0 */ int NumPatches;
    /* 0x4 */ tPatchEntry* Patches;
    /* 0x8 */ int Command; // the draw state manager's: it calls one of the constants chains
    /* 0xC */ const unsigned int* Programs; // the VU1 addresses its passes start
};

// The PS2 patch renderer. Only the members used by decompiled code are declared.
class cPS2BezierMan : public cBezierMan {
public:
    // The programs' constants for each kind of patch.
    unsigned int func_001DB8B0() { return Unknown534[0]; }
    unsigned int func_001DB8A8() { return Unknown534[1]; }
    unsigned int func_001DB8A0() { return Unknown534[2]; }
    unsigned int func_001DB898() { return Unknown534[3]; }

    cPS2BezierMan();
    virtual ~cPS2BezierMan();
    virtual void Init();
    virtual void Purge();
    virtual void SetNearLOD(float lod) { mNearLODcm = lod; }
    virtual void SetFarLOD(float lod) { mFarLODcm = lod; }
    virtual float GetNearLOD() { return mNearLODcm; }
    virtual float GetFarLOD() { return mFarLODcm; }
    virtual void SetLmapStart(int start) { mLmapStart = start; }
    virtual void EnableWireMode(bool enable) { mWireModeEnabled = enable; }
    virtual void EnableLightMaps(bool enable) { mLightMapsEnabled = enable; }
    virtual void EnableShadows(bool enable) { mShadowsEnabled = enable; }
    virtual bool IsWireModeEnabled() { return mWireModeEnabled; }
    virtual bool IsLightMapsEnabled() { return mLightMapsEnabled; }
    virtual bool IsShadowsEnabled() { return mShadowsEnabled; }
    virtual void ClearPatches();
    virtual void DrawPatches(cPS2GraphicsMan* gfxMan);
    virtual void AddPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag);
    // Descriptive name: Adds a projective texture to the queue for the patches.
    virtual void QueueProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                               int index);
    // Unnamed: allocates the patch pool and clears the lists (Init).
    // Descriptive name: Allocates the patch pool and clears the patch lists.
    void InitPatchPool();
    // Unnamed: frees the patch pool.
    // Descriptive name: Frees the patch pool.
    void PurgePatchPool();
    // Descriptive name: Allocates and fills the bezier tables.
    void InitTables();
    // Descriptive name: Frees the bezier tables.
    void PurgeTables();
    // Descriptive name: Fills a table with t cubed, t squared, t and 1 for each step.
    void FillBasisTable(float*& table);
    // Descriptive name: draws a second pass over the patches that the queued boxes fall on.
    void drawQueued(cPS2GraphicsMan* gfxMan); // draws the patches the queued entries fall on

    /* 0x004 */ char Unknown04[0xC];
    /* 0x010 */ float mNearLODcm;
    /* 0x014 */ float mFarLODcm;
    /* 0x018 */ bool mWireModeEnabled;
    /* 0x01C */ bool mLightMapsEnabled;
    /* 0x020 */ bool mShadowsEnabled;
    /* 0x024 */ int mLmapStart;
    /* 0x028 */ float Unknown28;
    /* 0x02C */ int mNumQueued; // the entries at 0x30, 0xA0 bytes each
    /* 0x030 */ tQueuedEntry mQueued[8];
    /* 0x530 */ void* Unknown530;
    /* 0x534 */ unsigned int Unknown534[4]; // the constants chains the draw state manager calls (EE addresses)
    /* 0x544 */ tPatchEntry* mPatchPool; // 0xC000 bytes
    /* 0x548 */ int mNumPatches;
    /* 0x54C */ int mNum4x4Patches;
    /* 0x550 */ tPatchEntry* m4x4Patches;
    /* 0x554 */ int mNum6x6Patches;
    /* 0x558 */ tPatchEntry* m6x6Patches;
    /* 0x55C */ int mNum8x8Patches;
    /* 0x560 */ tPatchEntry* m8x8Patches;
    /* 0x564 */ int mNumMixedPatches;
    /* 0x568 */ tPatchEntry* mMixedPatches;
    /* 0x56C */ tPatchList mLists[4]; // descriptive name: the lists above in the order of drawing, set by DrawPatches
};

#endif /* RENDER_PS2BEZIERMAN_H */
