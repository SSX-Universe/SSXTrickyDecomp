#include "common.h"

// Two files of a board.
struct tUnknown341CE8 {
    const char* Unknown0;
    const char* Unknown4;
};
#ifdef SKIP_ASM
#include "_Unknown/tu_00201B50.h"
#include "_Unknown/tu_001C7E90.h"
#include "ai/ai.h"
#include "filesys_internal.h"
#include "main/gamedata.h"
#include "realmem.h"
#include "render/charmodel.h"
#include "render/ps2graphicsman.h"
#include "string.h"

extern const char* D_003419C8[];
extern const char* D_00341A00[];
extern const char* D_00341F98;
extern tUnknown341CE8 D_00341CE8[];
extern tUnknown341CE8 kBoardModelFiles[];
extern const char* D_00341D50[];
#endif

#include "_Unknown/tu_002010C8_data.inc"

INCLUDE_ASM("_Unknown/tu_002010C8", createTextures__8cBdrLoadP8cBoarderi);
#ifdef SKIP_ASM
void cBdrLoad::createTextures(cBoarder* rider, int arg)
{
    rider->Unknown4838.createTextures();
    if (arg) {
        rider->Unknown5AE0->Unknown008->LockShadowTexture();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201118__8cBdrLoadPCcP10tCharModelP11cMdfArchive);
#ifdef SKIP_ASM
void cBdrLoad::func_00201118(const char* name, tCharModel* model, cMdfArchive* file)
{
    if (name && file) {
        file->addModelPart(name, model);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", buildBoarder__8cBdrLoadP12tBdrLoadSlot);
#ifdef SKIP_ASM
// Descriptive name: sets the model the shadow is drawn with (cAIUnknown79C, beside setLoaded).
// Retail keeps the address of rider->Unknown79C for it, not the rider's: with the member set in place buildBoarder falls
// to 99.96%.
static inline void setShadowModel(cAIUnknown79C& models, tCharModel* model)
{
    models.Unknown3F20 = model;
}

// Gives what was loaded for a rider to it: the parts of its models, its head and its board's textures.
void cBdrLoad::buildBoarder(tBdrLoadSlot* slot)
{
    while (Unknown00 && !cAppMan::TheAppMan->Unknown724->IsRenderIdle()) {
    }
    cBoarder* rider = slot->Boarder;
    tAIUnknownEntry* entry = rider->Unknown464;
    cAIUnknown4838* textures = &rider->Unknown4838;
    if (slot->Flags.has8()) {
        rider->initAnimation();
        cMdfArchive character;
        cMdfArchive head;
        cMdfArchive body;
        int lods[4];
        body.linkArchive(reinterpret_cast<tMdfArchive*>(slot->CharacterData[1]));
        character.linkArchive(reinterpret_cast<tMdfArchive*>(slot->CharacterData[0]));
        head.linkArchive(reinterpret_cast<tMdfArchive*>(slot->CharacterData[2]));
        int count = 0;
        for (int i = 0; i < 4; i++) {
            if (slot->Flags.Unknown0 >> i & 1) {
                lods[count++] = i;
            }
        }
        rider->Unknown79C.allocModels(count);
        for (int i = 0; i < count; i++) {
            int lod = lods[i];
            const char* headName = kRiderHeadParts[lod == 3][entry->Unknown40][entry->Unknown44];
            int numParts = 0;
            if (headName) {
                numParts++;
            }
            for (int j = 0; j < 5; j++) {
                if (D_00341588[entry->Unknown58][lod][j]) {
                    numParts++;
                }
            }
            for (int j = 0; j < 3; j++) {
                if (kRiderModelParts[entry->Unknown50][lod][j]) {
                    numParts++;
                }
            }
            tCharModel* model = &rider->Unknown79C.getModels()[i];
            model->allocParts(numParts);
            if (lod == 3) {
                setShadowModel(rider->Unknown79C, model);
            }
            func_00201118(kRiderModelParts[entry->Unknown50][lod][0], model, &character);
            func_00201118(headName, model, &head);
            func_00201118(D_00341588[entry->Unknown58][lod][2], model, &body);
            func_00201118(kRiderModelParts[entry->Unknown50][lod][2], model, &character);
            func_00201118(D_00341588[entry->Unknown58][lod][3], model, &body);
            func_00201118(D_00341588[entry->Unknown58][lod][4], model, &body);
            func_00201118(D_00341588[entry->Unknown58][lod][0], model, &body);
            func_00201118(D_00341588[entry->Unknown58][lod][1], model, &body);
            func_00201118(kRiderModelParts[entry->Unknown50][lod][1], model, &character);
        }
    } else if (slot->Flags.has9()) {
        cMdfArchive head;
        int lods[4];
        int count = 0;
        head.linkArchive(reinterpret_cast<tMdfArchive*>(slot->CharacterData[2]));
        for (int i = 0; i < 4; i++) {
            if (slot->Flags.Unknown0 >> i & 1) {
                lods[count++] = i;
            }
        }
        for (int i = 0; i < count; i++) {
            func_00201118(kRiderHeadParts[lods[i] == 3][entry->Unknown40][entry->Unknown44], &rider->Unknown79C.getModels()[i],
                          &head);
        }
    } else {
    }
    if (slot->Flags.has11() || slot->Flags.has8() || slot->Flags.has9()) {
        rider->Unknown79C.addTextureNames(textures);
        if (!slot->Unknown08) {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardData[i]) {
                    textures->loadTextures(slot->BoardData[i]);
                }
            }
            if (slot->Flags.Unknown0 & 8) {
                rider->Unknown5AE0->Unknown008->LockShadowTexture();
            }
        } else {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardData[i]) {
                    textures->updateTextures(slot->BoardData[i]);
                }
            }
        }
        if (slot->Flags.has8() || slot->Flags.has9()) {
            rider->Unknown79C.resolveTextures(textures);
        }
    }
    if (slot->Flags.has8() || slot->Flags.has9()) {
        rider->Unknown79C.func_00207198(rider->Unknown4AE0, entry->Unknown60);
    }
    if (slot->Flags.has8() || slot->Flags.has9()) {
        rider->Unknown79C.setScale(entry->Unknown60);
    }
    rider->Unknown79C.setLoaded(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201788__8cBdrLoadi);
#ifdef SKIP_ASM
void cBdrLoad::func_00201788(int wait)
{
    Unknown00 = wait;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", loadBoarder__8cBdrLoadP8cBoarderiG14tUnknown201A98);
#ifdef SKIP_ASM
void cBdrLoad::loadBoarder(cBoarder* rider, int arg, tUnknown201A98 flags)
{
    tAIUnknownEntry* entry = rider->Unknown464;
    tBdrLoadSlot data;
    tBdrLoadSlot* slot = &data;
    MEM_copy(&slot->Flags, &flags, sizeof(flags));
    for (int i = 0; i < 3; i++) {
        slot->CharacterData[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        slot->BoardData[i] = 0;
    }
    if (flags.has8()) {
        slot->CharacterData[0] = static_cast<char*>(FILE_loadpack(D_003419C8[entry->Unknown50], 0x10));
        slot->CharacterData[1] = static_cast<char*>(FILE_loadpack(D_00341A00[entry->Unknown58], 0x10));
    }
    if (flags.has9()) {
        slot->CharacterData[2] = static_cast<char*>(FILE_loadpack(D_00341F98, 0x10));
    }
    if (flags.has12()) {
        slot->BoardData[0] = static_cast<char*>(FILE_loadpack(D_00341CE8[entry->Unknown54].Unknown0, 0x10));
        slot->BoardData[1] = static_cast<char*>(FILE_loadpack(D_00341CE8[entry->Unknown54].Unknown4, 0x10));
    }
    if (flags.has11()) {
        slot->BoardData[2] = static_cast<char*>(FILE_loadpack(kBoardModelFiles[entry->Unknown4C].Unknown0, 0x10));
        slot->BoardData[3] = static_cast<char*>(FILE_loadpack(kBoardModelFiles[entry->Unknown4C].Unknown4, 0x10));
    }
    if (flags.has10()) {
        slot->BoardData[4] = static_cast<char*>(FILE_loadpack(D_00341D50[entry->Unknown48], 0x10));
    }
    slot->State = 2;
    slot->Boarder = rider;
    slot->Unknown08 = arg;
    slot->Flags = flags;
    buildBoarder(slot);
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterData[i]) {
            REAL__MEM_free(slot->CharacterData[i]);
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardData[i]) {
            REAL__MEM_free(slot->BoardData[i]);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201A38__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201A38()
{
    Unknown0 = 1;
    Unknown8 = 1;
    Unknown9 = 1;
    Unknown10 = 1;
    Unknown11 = 1;
    Unknown12 = 1;
    Unknown13 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201A58__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201A58()
{
    Unknown0 = 0xF;
    Unknown8 = 1;
    Unknown9 = 1;
    Unknown10 = 1;
    Unknown11 = 1;
    Unknown12 = 1;
    Unknown13 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201A78__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201A78()
{
    Unknown0 = 0xF;
    Unknown8 = 1;
    Unknown9 = 1;
    Unknown10 = 1;
    Unknown11 = 1;
    Unknown12 = 1;
    Unknown13 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201A98__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201A98()
{
    Unknown0 = 0xF;
    Unknown8 = 1;
    Unknown9 = 1;
    Unknown10 = 1;
    Unknown11 = 1;
    Unknown12 = 1;
    Unknown13 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201AB8__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201AB8()
{
    Unknown0 = 0xF;
    Unknown8 = 1;
    Unknown9 = 1;
    Unknown10 = 1;
    Unknown11 = 1;
    Unknown12 = 1;
    Unknown13 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201AD8__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201AD8()
{
    Unknown0 = 1;
    Unknown8 = 0;
    Unknown9 = 1;
    Unknown10 = 1;
    Unknown11 = 0;
    Unknown12 = 0;
    Unknown13 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201B10__14tUnknown201A98);
#ifdef SKIP_ASM
void tUnknown201A98::func_00201B10()
{
    Unknown0 = 1;
    Unknown8 = 0;
    Unknown9 = 0;
    Unknown10 = 0;
    Unknown11 = 1;
    Unknown12 = 0;
    Unknown13 = 0;
}
#endif
