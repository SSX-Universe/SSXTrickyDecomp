#include "common.h"

// The texture files of a rider's head and helmet.
// Descriptive name: The texture files of a rider's head and helmet.
struct tHeadTextureFiles {
    const char* Unknown0;
    const char* Unknown4;
};
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "animation/bdrload.h"
#include "ai/boarderhandler.h"
#include "render/bxshadow.h"
#include "filesys_internal.h"
#include "main/gamedata.h"
#include "realmem.h"
#include "render/charmodel.h"
#include "render/graphicsman.h"
#include "string.h"
// The interface colours this file's static initialiser sets up (0x002023A8).
#include "ui/overlaycolours.h"

extern const char* kBodyModelFilenames[];
extern const char* kHeadModelFilenames[];
extern const char* kpBoardModelFilename;
extern tHeadTextureFiles kHeadTextureFilenames[];
extern tHeadTextureFiles kSuitTextureFilenames[];
extern const char* kBoardTextureFilenames[];
#endif

#include "animation/bdrload_data.inc"

INCLUDE_ASM("animation/bdrload", createTextures__8cBdrLoadP8cBoarderi);
#ifdef SKIP_ASM
void cBdrLoad::createTextures(cBoarder* rider, int arg)
{
    rider->Unknown4838.createTextures();
    if (arg) {
        rider->Unknown5AE0->Unknown008->LockShadowTexture();
    }
}
#endif

INCLUDE_ASM("animation/bdrload", addPart__8cBdrLoadPCcP10tCharModelP11cMdfArchive);
#ifdef SKIP_ASM
void cBdrLoad::addPart(const char* name, tCharModel* model, cMdfArchive* file)
{
    if (name && file) {
        file->addModelPart(name, model);
    }
}
#endif

INCLUDE_ASM("animation/bdrload", buildBoarder__8cBdrLoadP12tBdrLoadSlot);
#ifdef SKIP_ASM
// Descriptive name: sets the model the shadow is drawn with (cBoarderModel, beside setLoaded).
// Retail keeps the address of rider->Model for it, not the rider's: with the member set in place buildBoarder falls
// to 99.96%.
static inline void setShadowModel(cBoarderModel& models, tCharModel* model)
{
    models.ShadowModel = model;
}

// Gives what was loaded for a rider to it: the parts of its models, its head and its board's textures.
void cBdrLoad::buildBoarder(tBdrLoadSlot* slot)
{
    while (Unknown00 && !cAppMan::TheAppMan->GraphicsMan->IsRenderIdle()) {
    }
    cBoarder* rider = slot->Boarder;
    tRosterEntry* entry = rider->Entry;
    cBoarderTextures* textures = &rider->Unknown4838;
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
        rider->Model.allocModels(count);
        for (int i = 0; i < count; i++) {
            int lod = lods[i];
            const char* headName = kRiderHeadParts[lod == 3][entry->IsGoofy][entry->BoardKind];
            int numParts = 0;
            if (headName) {
                numParts++;
            }
            for (int j = 0; j < 5; j++) {
                if (kHeadModelParts[entry->HeadModel][lod][j]) {
                    numParts++;
                }
            }
            for (int j = 0; j < 3; j++) {
                if (kRiderModelParts[entry->BodyModel][lod][j]) {
                    numParts++;
                }
            }
            tCharModel* model = &rider->Model.getModels()[i];
            model->allocParts(numParts);
            if (lod == 3) {
                setShadowModel(rider->Model, model);
            }
            addPart(kRiderModelParts[entry->BodyModel][lod][0], model, &character);
            addPart(headName, model, &head);
            addPart(kHeadModelParts[entry->HeadModel][lod][2], model, &body);
            addPart(kRiderModelParts[entry->BodyModel][lod][2], model, &character);
            addPart(kHeadModelParts[entry->HeadModel][lod][3], model, &body);
            addPart(kHeadModelParts[entry->HeadModel][lod][4], model, &body);
            addPart(kHeadModelParts[entry->HeadModel][lod][0], model, &body);
            addPart(kHeadModelParts[entry->HeadModel][lod][1], model, &body);
            addPart(kRiderModelParts[entry->BodyModel][lod][1], model, &character);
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
            addPart(kRiderHeadParts[lods[i] == 3][entry->IsGoofy][entry->BoardKind], &rider->Model.getModels()[i],
                          &head);
        }
    } else {
    }
    if (slot->Flags.has11() || slot->Flags.has8() || slot->Flags.has9()) {
        rider->Model.addTextureNames(textures);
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
            rider->Model.resolveTextures(textures);
        }
    }
    if (slot->Flags.has8() || slot->Flags.has9()) {
        rider->Model.setupParts(rider->DefaultBones, entry->Scale);
    }
    if (slot->Flags.has8() || slot->Flags.has9()) {
        rider->Model.setScale(entry->Scale);
    }
    rider->Model.setLoaded(1);
}
#endif

INCLUDE_ASM("animation/bdrload", setWaitForDrawing__8cBdrLoadi);
#ifdef SKIP_ASM
void cBdrLoad::setWaitForDrawing(int wait)
{
    Unknown00 = wait;
}
#endif

INCLUDE_ASM("animation/bdrload", loadBoarder__8cBdrLoadP8cBoarderiG17tBoarderLoadFlags);
#ifdef SKIP_ASM
void cBdrLoad::loadBoarder(cBoarder* rider, int arg, tBoarderLoadFlags flags)
{
    tRosterEntry* entry = rider->Entry;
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
        slot->CharacterData[0] = static_cast<char*>(FILE_loadpack(kBodyModelFilenames[entry->BodyModel], 0x10));
        slot->CharacterData[1] = static_cast<char*>(FILE_loadpack(kHeadModelFilenames[entry->HeadModel], 0x10));
    }
    if (flags.has9()) {
        slot->CharacterData[2] = static_cast<char*>(FILE_loadpack(kpBoardModelFilename, 0x10));
    }
    if (flags.has12()) {
        slot->BoardData[0] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFilenames[entry->HeadTexture].Unknown0, 0x10));
        slot->BoardData[1] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFilenames[entry->HeadTexture].Unknown4, 0x10));
    }
    if (flags.has11()) {
        slot->BoardData[2] =
            static_cast<char*>(FILE_loadpack(kSuitTextureFilenames[entry->SuitTexture].Unknown0, 0x10));
        slot->BoardData[3] =
            static_cast<char*>(FILE_loadpack(kSuitTextureFilenames[entry->SuitTexture].Unknown4, 0x10));
    }
    if (flags.has10()) {
        slot->BoardData[4] = static_cast<char*>(FILE_loadpack(kBoardTextureFilenames[entry->BoardTexture], 0x10));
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

INCLUDE_ASM("animation/bdrload", setForFrontEnd__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::setForFrontEnd()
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

INCLUDE_ASM("animation/bdrload", func_00201A58__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201A58()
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

INCLUDE_ASM("animation/bdrload", func_00201A78__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201A78()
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

INCLUDE_ASM("animation/bdrload", setForRace__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::setForRace()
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

INCLUDE_ASM("animation/bdrload", func_00201AB8__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201AB8()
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

INCLUDE_ASM("animation/bdrload", func_00201AD8__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201AD8()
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

INCLUDE_ASM("animation/bdrload", func_00201B10__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201B10()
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

INCLUDE_ASM("animation/bdrload", __13cAsyncBdrLoad);
#ifdef SKIP_ASM
cAsyncBdrLoad::cAsyncBdrLoad()
{
    for (int i = 0; i < 12; i++) {
        Slots[i].State = 0;
    }
}
#endif

INCLUDE_ASM("animation/bdrload", _$_13cAsyncBdrLoad);
#ifdef SKIP_ASM
cAsyncBdrLoad::~cAsyncBdrLoad()
{
    for (int i = 0; i < 12; i++) {
        if (Slots[i].State) {
            cancel(i);
        }
    }
}
#endif

INCLUDE_ASM("animation/bdrload", setArchives__13cAsyncBdrLoadP13cAsyncBigFileT1T1);
#ifdef SKIP_ASM
void cAsyncBdrLoad::setArchives(cAsyncBigFile* characters, cAsyncBigFile* bodies, cAsyncBigFile* boards)
{
    CharacterArchive = characters;
    BodyArchive = bodies;
    BoardArchive = boards;
}
#endif

INCLUDE_ASM("animation/bdrload", cancel__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::cancel(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterFiles[i] >= 0) {
            if (BodyArchive && i == 2) {
                BodyArchive->releaseFile(slot->CharacterFiles[2]);
            } else {
                CharacterArchive->releaseFile(slot->CharacterFiles[i]);
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardFiles[i] >= 0) {
            BoardArchive->releaseFile(slot->BoardFiles[i]);
        }
    }
    slot->State = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", isLoaded__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
bool cAsyncBdrLoad::isLoaded(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    if (slot->State == 1) {
        bool loaded = true;
        for (int i = 0; i < 3; i++) {
            if (slot->CharacterFiles[i] >= 0) {
                if (BodyArchive && i == 2) {
                    loaded = BodyArchive->isLoaded(slot->CharacterFiles[2]);
                } else {
                    loaded = CharacterArchive->isLoaded(slot->CharacterFiles[i]);
                }
                if (!loaded) {
                    break;
                }
            }
        }
        if (loaded) {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardFiles[i] >= 0) {
                    loaded = BoardArchive->isLoaded(slot->BoardFiles[i]);
                    if (!loaded) {
                        break;
                    }
                }
            }
        }
        if (!loaded) {
            return false;
        }
        slot->State = 2;
    }
    return true;
}
#endif

INCLUDE_ASM("animation/bdrload", startLoad__13cAsyncBdrLoadP8cBoarderiG17tBoarderLoadFlags);
#ifdef SKIP_ASM
int cAsyncBdrLoad::startLoad(cBoarder* rider, int arg, tBoarderLoadFlags flags)
{
    tRosterEntry* entry = rider->Entry;
    for (int i = 0; i < 12; i++) {
        tBdrLoadSlot* slot = &Slots[i];
        if (slot->State == 0) {
            MEM_copy(&slot->Flags, &flags, sizeof(flags));
            slot->State = 1;
            slot->Boarder = rider;
            slot->Unknown08 = arg;
            slot->Flags = flags;
            for (int j = 0; j < 3; j++) {
                slot->CharacterFiles[j] = -1;
            }
            for (int j = 0; j < 5; j++) {
                slot->BoardFiles[j] = -1;
            }
            if (flags.has8()) {
                slot->CharacterFiles[0] =
                    CharacterArchive->requestFile(kBodyModelFilenames[entry->BodyModel], 0x10, 0, 0);
                slot->CharacterFiles[1] =
                    CharacterArchive->requestFile(kHeadModelFilenames[entry->HeadModel], 0x10, 0, 0);
            }
            if (flags.has9()) {
                if (BodyArchive) {
                    slot->CharacterFiles[2] = BodyArchive->requestFile(kpBoardModelFilename, 0x10, 0, 0);
                } else {
                    slot->CharacterFiles[2] = CharacterArchive->requestFile(kpBoardModelFilename, 0x10, 0, 0);
                }
            }
            if (flags.has12()) {
                slot->BoardFiles[0] =
                    BoardArchive->requestFile(kHeadTextureFilenames[entry->HeadTexture].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[1] =
                    BoardArchive->requestFile(kHeadTextureFilenames[entry->HeadTexture].Unknown4, 0x10, 0, 0);
            }
            if (flags.has11()) {
                slot->BoardFiles[2] =
                    BoardArchive->requestFile(kSuitTextureFilenames[entry->SuitTexture].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[3] =
                    BoardArchive->requestFile(kSuitTextureFilenames[entry->SuitTexture].Unknown4, 0x10, 0, 0);
            }
            if (flags.has10()) {
                slot->BoardFiles[4] =
                    BoardArchive->requestFile(kBoardTextureFilenames[entry->BoardTexture], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("animation/bdrload", finishLoad__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::finishLoad(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    cBoarder* rider = slot->Boarder;
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterFiles[i] >= 0) {
            if (BodyArchive && i == 2) {
                slot->CharacterData[2] = BodyArchive->getFile(slot->CharacterFiles[2], 0x10);
            } else {
                slot->CharacterData[i] = CharacterArchive->getFile(slot->CharacterFiles[i], 0x10);
            }
        } else {
            slot->CharacterData[i] = 0;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardFiles[i] >= 0) {
            slot->BoardData[i] = BoardArchive->getFile(slot->BoardFiles[i], 0x10);
        } else {
            slot->BoardData[i] = 0;
        }
    }
    if (rider->Model.isLoaded()) {
        if (slot->Flags.has8()) {
            rider->func_00116A18(!slot->Flags.Unknown13);
        } else if (slot->Flags.has9()) {
            resetBoards(&rider->Model);
        }
    }
    buildBoarder(slot);
}
#endif

INCLUDE_ASM("animation/bdrload", _GLOBAL_$I$kBodyModelFilenames);

INCLUDE_RODATA("animation/bdrload", _vt$13cAsyncBdrLoad);

INCLUDE_ASM("animation/bdrload", __tf13cAsyncBdrLoad);

INCLUDE_ASM("animation/bdrload", _$_8cBdrLoad);

INCLUDE_ASM("animation/bdrload", __tf8cBdrLoad);

INCLUDE_ASM("animation/bdrload", func_002024E0);

INCLUDE_RODATA("animation/bdrload", D_0039E280);
