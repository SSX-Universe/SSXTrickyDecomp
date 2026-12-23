#include "common.h"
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

// Two files of a board.
struct tUnknown341CE8 {
    const char* Unknown0;
    const char* Unknown4;
};
extern const char* D_003419C8[];
extern const char* D_00341A00[];
extern const char* D_00341F98;
extern tUnknown341CE8 D_00341CE8[];
extern tUnknown341CE8 D_00341A38[];
extern const char* D_00341D50[];
// The names of a rider's model parts, by level of detail (the fourth is the shadow's).
extern const char* D_00341318[][4][3];
extern const char* D_00341588[][4][5];
extern const char* D_00341998[2][2][3]; // the shadow has its own
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_002010C8__8cBdrLoadP8cBoarderi);
#ifdef SKIP_ASM
void cBdrLoad::func_002010C8(cBoarder* rider, int arg)
{
    rider->Unknown4838.func_00204068();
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
        file->func_00208488(name, model);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201138__8cBdrLoadP12tBdrLoadSlot);
#ifdef SKIP_ASM
// Descriptive name: sets the model the shadow is drawn with (cAIUnknown79C, beside setLoaded).
// Retail keeps the address of rider->Unknown79C for it, not the rider's: with the member set in place func_00201138 falls
// to 99.96%.
static inline void setShadowModel(cAIUnknown79C& models, tCharModel* model)
{
    models.Unknown3F20 = model;
}

// Gives what was loaded for a rider to it: the parts of its models, its head and its board's textures.
void cBdrLoad::func_00201138(tBdrLoadSlot* slot)
{
    while (Unknown00 && !D_00337C58->Unknown724->IsRenderIdle()) {
    }
    cBoarder* rider = slot->Boarder;
    tAIUnknownEntry* entry = rider->Unknown464;
    cAIUnknown4838* textures = &rider->Unknown4838;
    if (slot->Flags.has8()) {
        rider->func_00117170();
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
        rider->Unknown79C.func_00207B58(count);
        for (int i = 0; i < count; i++) {
            int lod = lods[i];
            const char* headName = D_00341998[lod == 3][entry->Unknown40][entry->Unknown44];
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
                if (D_00341318[entry->Unknown50][lod][j]) {
                    numParts++;
                }
            }
            tCharModel* model = &rider->Unknown79C.getModels()[i];
            model->func_00206D68(numParts);
            if (lod == 3) {
                setShadowModel(rider->Unknown79C, model);
            }
            func_00201118(D_00341318[entry->Unknown50][lod][0], model, &character);
            func_00201118(headName, model, &head);
            func_00201118(D_00341588[entry->Unknown58][lod][2], model, &body);
            func_00201118(D_00341318[entry->Unknown50][lod][2], model, &character);
            func_00201118(D_00341588[entry->Unknown58][lod][3], model, &body);
            func_00201118(D_00341588[entry->Unknown58][lod][4], model, &body);
            func_00201118(D_00341588[entry->Unknown58][lod][0], model, &body);
            func_00201118(D_00341588[entry->Unknown58][lod][1], model, &body);
            func_00201118(D_00341318[entry->Unknown50][lod][1], model, &character);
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
            func_00201118(D_00341998[lods[i] == 3][entry->Unknown40][entry->Unknown44], &rider->Unknown79C.getModels()[i],
                          &head);
        }
    } else {
    }
    if (slot->Flags.has11() || slot->Flags.has8() || slot->Flags.has9()) {
        rider->Unknown79C.func_002082B8(textures);
        if (!slot->Unknown08) {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardData[i]) {
                    textures->func_002042E8(slot->BoardData[i]);
                }
            }
            if (slot->Flags.Unknown0 & 8) {
                rider->Unknown5AE0->Unknown008->LockShadowTexture();
            }
        } else {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardData[i]) {
                    textures->func_002043F8(slot->BoardData[i]);
                }
            }
        }
        if (slot->Flags.has8() || slot->Flags.has9()) {
            rider->Unknown79C.func_00208328(textures);
        }
    }
    if (slot->Flags.has8() || slot->Flags.has9()) {
        rider->Unknown79C.func_00207198(rider->Unknown4AE0, entry->Unknown60);
    }
    if (slot->Flags.has8() || slot->Flags.has9()) {
        rider->Unknown79C.func_00208220(entry->Unknown60);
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

INCLUDE_ASM("_Unknown/tu_002010C8", func_00201790__8cBdrLoadP8cBoarderiG14tUnknown201A98);
#ifdef SKIP_ASM
void cBdrLoad::func_00201790(cBoarder* rider, int arg, tUnknown201A98 flags)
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
        slot->BoardData[2] = static_cast<char*>(FILE_loadpack(D_00341A38[entry->Unknown4C].Unknown0, 0x10));
        slot->BoardData[3] = static_cast<char*>(FILE_loadpack(D_00341A38[entry->Unknown4C].Unknown4, 0x10));
    }
    if (flags.has10()) {
        slot->BoardData[4] = static_cast<char*>(FILE_loadpack(D_00341D50[entry->Unknown48], 0x10));
    }
    slot->State = 2;
    slot->Boarder = rider;
    slot->Unknown08 = arg;
    slot->Flags = flags;
    func_00201138(slot);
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

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
extern const char D_0039B0E0[];
extern const char D_0039B0F0[];
extern const char D_0039B100[];
extern const char D_0039B108[];
extern const char D_0039B118[];
extern const char D_0039B128[];
extern const char D_0039B138[];
extern const char D_0039B148[];
extern const char D_0039B160[];
extern const char D_0039B170[];
extern const char D_0039B180[];
extern const char D_0039B190[];
extern const char D_0039B1A0[];
extern const char D_0039B1B0[];
extern const char D_0039B1C0[];
extern const char D_0039B1D0[];
extern const char D_0039B1E0[];
extern const char D_0039B1E8[];
extern const char D_0039B200[];
extern const char D_0039B210[];
extern const char D_0039B220[];
extern const char D_0039B230[];
extern const char D_0039B240[];
extern const char D_0039B258[];
extern const char D_0039B268[];
extern const char D_0039B278[];
extern const char D_0039B288[];
extern const char D_0039B2A0[];
extern const char D_0039B2B0[];
extern const char D_0039B2C0[];
extern const char D_0039B2D0[];
extern const char D_0039B2E0[];
extern const char D_0039B2F0[];
extern const char D_0039B300[];
extern const char D_0039B310[];
extern const char D_0039B320[];
extern const char D_0039B338[];
extern const char D_0039B348[];
extern const char D_0039B358[];
extern const char D_0039B368[];
extern const char D_0039B380[];
extern const char D_0039B390[];
extern const char D_0039B3A0[];
extern const char D_0039B3B0[];
extern const char D_0039B3C8[];
extern const char D_0039B3D0[];
extern const char D_0039B3D8[];
extern const char D_0039B3E0[];
extern const char D_0039B3E8[];
extern const char D_0039B3F0[];
extern const char D_0039B3F8[];
extern const char D_0039B400[];
extern const char D_0039B408[];
extern const char D_0039B410[];
// The names of the riders' model parts, by level of detail.
const char* D_00341318[13][4][3] = {
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, D_0039B118, 0 },
        { D_0039B0F0, D_0039B128, 0 },
        { D_0039B100, D_0039B138, 0 },
        { D_0039B108, D_0039B148, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, 0, 0 },
        { D_0039B0F0, 0, 0 },
        { D_0039B100, 0, 0 },
        { D_0039B108, 0, 0 }
    },
    {
        { D_0039B0E0, D_0039B118, 0 },
        { D_0039B0F0, D_0039B128, 0 },
        { D_0039B100, D_0039B138, 0 },
        { D_0039B108, D_0039B148, 0 }
    }
};
const char* D_00341588[13][4][5] = {
    {
        { D_0039B160, D_0039B170, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, D_0039B1B0, D_0039B1C0, 0, 0 },
        { 0, D_0039B1D0, D_0039B1E0, 0, 0 },
        { 0, D_0039B1E8, D_0039B200, 0, 0 }
    },
    {
        { 0, D_0039B210, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, D_0039B220, D_0039B1C0, 0, 0 },
        { 0, D_0039B230, D_0039B1E0, 0, 0 },
        { 0, D_0039B240, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, D_0039B258, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, D_0039B268, D_0039B1C0, 0, 0 },
        { 0, D_0039B278, D_0039B1E0, 0, 0 },
        { 0, D_0039B288, D_0039B200, 0, 0 }
    },
    {
        { D_0039B2A0, 0, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, 0, D_0039B1C0, 0, 0 },
        { 0, 0, D_0039B1E0, 0, 0 },
        { 0, 0, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, 0, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, 0, D_0039B1C0, 0, 0 },
        { 0, 0, D_0039B1E0, 0, 0 },
        { 0, 0, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, 0, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, 0, D_0039B1C0, 0, 0 },
        { 0, 0, D_0039B1E0, 0, 0 },
        { 0, 0, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, D_0039B2B0, 0, D_0039B190, D_0039B1A0 },
        { 0, D_0039B2C0, D_0039B1C0, 0, 0 },
        { 0, D_0039B2D0, D_0039B1E0, 0, 0 },
        { 0, D_0039B2E0, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, 0, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, 0, D_0039B1C0, 0, 0 },
        { 0, 0, D_0039B1E0, 0, 0 },
        { 0, 0, D_0039B200, 0, 0 }
    },
    {
        { 0, D_0039B2F0, 0, D_0039B190, D_0039B1A0 },
        { 0, D_0039B300, D_0039B1C0, 0, 0 },
        { 0, D_0039B310, D_0039B1E0, 0, 0 },
        { 0, D_0039B320, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, 0, 0, D_0039B190, D_0039B1A0 },
        { 0, 0, D_0039B1C0, 0, 0 },
        { 0, 0, D_0039B1E0, 0, 0 },
        { 0, 0, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, D_0039B338, 0, D_0039B190, D_0039B1A0 },
        { 0, D_0039B348, D_0039B1C0, 0, 0 },
        { 0, D_0039B358, D_0039B1E0, 0, 0 },
        { 0, D_0039B368, D_0039B200, 0, 0 }
    },
    {
        { D_0039B160, D_0039B380, D_0039B180, D_0039B190, D_0039B1A0 },
        { 0, D_0039B390, D_0039B1C0, 0, 0 },
        { 0, D_0039B3A0, D_0039B1E0, 0, 0 },
        { 0, D_0039B3B0, D_0039B200, 0, 0 }
    },
    {
        { 0, 0, 0, D_0039B190, D_0039B1A0 },
        { 0, 0, D_0039B1C0, 0, 0 },
        { 0, 0, D_0039B1E0, 0, 0 },
        { 0, 0, D_0039B200, 0, 0 }
    }
};
const char* D_00341998[2][2][3] = {
    {
        { D_0039B3C8, D_0039B3D0, D_0039B3D8 },
        { D_0039B3E0, D_0039B3E8, D_0039B3F0 }
    },
    {
        { D_0039B3F8, D_0039B400, D_0039B408 },
        { D_0039B3F8, D_0039B400, D_0039B410 }
    }
};
