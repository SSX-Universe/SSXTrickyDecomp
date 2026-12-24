#include "common.h"

// Descriptive names: the two texture files of a head or a suit.
struct tTextureFilePair {
    const char* First;
    const char* Second;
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
#include "ui/overlaycolours.h"

extern const char* kBodyModelFilenames[];
extern const char* kHeadModelFilenames[];
extern const char* kpBoardModelFilename;
extern tTextureFilePair kHeadTextureFilenames[];
extern tTextureFilePair kSuitTextureFilenames[];
extern const char* kBoardTextureFilenames[];
#endif

#include "animation/bdrload_data.inc"

INCLUDE_ASM("animation/bdrload", createTextures__8cBdrLoadP8cBoarderi);
#ifdef SKIP_ASM
void cBdrLoad::createTextures(cBoarder* rider, int hasShadow)
{
    rider->Textures.createTextures();
    if (hasShadow) {
        rider->Handler->Shadow->LockShadowTexture();
    }
}
#endif

INCLUDE_ASM("animation/bdrload", addPart__8cBdrLoadPCcP10tCharModelP11cMdfArchive);
#ifdef SKIP_ASM
void cBdrLoad::addPart(const char* name, tCharModel* model, cMdfArchive* archive)
{
    if (name && archive) {
        archive->addModelPart(name, model);
    }
}
#endif

INCLUDE_ASM("animation/bdrload", buildBoarder__8cBdrLoadP12tBdrLoadSlot);
#ifdef SKIP_ASM
// Descriptive name: sets the model the shadow is drawn with. Written in place it doesn't match.
static inline void setShadowModel(cBoarderModel& models, tCharModel* model)
{
    models.ShadowModel = model;
}

// Gives the rider what was loaded: the parts of the models and the textures.
void cBdrLoad::buildBoarder(tBdrLoadSlot* slot)
{
    while (WaitsForDrawing && !cAppMan::TheAppMan->GraphicsMan->IsRenderIdle()) {
    }
    cBoarder* rider = slot->Boarder;
    tRosterEntry* entry = rider->Entry;
    cBoarderTextures* textures = &rider->Textures;
    if (slot->Flags.hasRiderModels()) {
        rider->initAnimation();
        cMdfArchive body;
        cMdfArchive board;
        cMdfArchive head;
        int lods[NUM_LODS];
        head.linkArchive(reinterpret_cast<tMdfArchive*>(slot->ModelData[kBdrModel_Head]));
        body.linkArchive(reinterpret_cast<tMdfArchive*>(slot->ModelData[kBdrModel_Body]));
        board.linkArchive(reinterpret_cast<tMdfArchive*>(slot->ModelData[kBdrModel_Board]));
        // A model for each version that was loaded.
        int count = 0;
        for (int i = 0; i < NUM_LODS; i++) {
            if (slot->Flags.Lods >> i & 1) {
                lods[count++] = i;
            }
        }
        rider->Model.allocModels(count);
        for (int i = 0; i < count; i++) {
            int lod = lods[i];
            // How many parts this version has.
            const char* boardName = kBoardModelParts[lod == LOD_SHADOW][entry->IsGoofy][entry->BoardKind];
            int numParts = 0;
            if (boardName) {
                numParts++;
            }
            for (int j = 0; j < NUM_HEAD_PARTS; j++) {
                if (kHeadModelParts[entry->HeadModel][lod][j]) {
                    numParts++;
                }
            }
            for (int j = 0; j < NUM_RIDER_PARTS; j++) {
                if (kRiderModelParts[entry->BodyModel][lod][j]) {
                    numParts++;
                }
            }
            tCharModel* model = &rider->Model.getModels()[i];
            model->allocParts(numParts);
            if (lod == LOD_SHADOW) {
                setShadowModel(rider->Model, model);
            }
            // The order of the parts in the model.
            addPart(kRiderModelParts[entry->BodyModel][lod][kRiderPart_Body], model, &body);
            addPart(boardName, model, &board);
            addPart(kHeadModelParts[entry->HeadModel][lod][kHeadPart_Head], model, &head);
            addPart(kRiderModelParts[entry->BodyModel][lod][kRiderPart_Unused], model, &body);
            addPart(kHeadModelParts[entry->HeadModel][lod][kHeadPart_Face], model, &head);
            addPart(kHeadModelParts[entry->HeadModel][lod][kHeadPart_Eyes], model, &head);
            addPart(kHeadModelParts[entry->HeadModel][lod][kHeadPart_Goggles], model, &head);
            addPart(kHeadModelParts[entry->HeadModel][lod][kHeadPart_Hair], model, &head);
            addPart(kRiderModelParts[entry->BodyModel][lod][kRiderPart_Pack], model, &body);
        }
    } else if (slot->Flags.hasBoardModel()) {
        cMdfArchive board;
        int lods[NUM_LODS];
        int count = 0;
        board.linkArchive(reinterpret_cast<tMdfArchive*>(slot->ModelData[kBdrModel_Board]));
        for (int i = 0; i < NUM_LODS; i++) {
            if (slot->Flags.Lods >> i & 1) {
                lods[count++] = i;
            }
        }
        for (int i = 0; i < count; i++) {
            addPart(kBoardModelParts[lods[i] == LOD_SHADOW][entry->IsGoofy][entry->BoardKind], &rider->Model.getModels()[i],
                          &board);
        }
    }
    if (slot->Flags.hasSuitTextures() || slot->Flags.hasRiderModels() || slot->Flags.hasBoardModel()) {
        rider->Model.addTextureNames(textures);
        if (!slot->ReplacesTextures) {
            for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
                if (slot->TextureData[i]) {
                    textures->loadTextures(slot->TextureData[i]);
                }
            }
            if (slot->Flags.Lods & 1 << LOD_SHADOW) {
                rider->Handler->Shadow->LockShadowTexture();
            }
        } else {
            for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
                if (slot->TextureData[i]) {
                    textures->updateTextures(slot->TextureData[i]);
                }
            }
        }
        if (slot->Flags.hasRiderModels() || slot->Flags.hasBoardModel()) {
            rider->Model.resolveTextures(textures);
        }
    }
    if (slot->Flags.hasRiderModels() || slot->Flags.hasBoardModel()) {
        rider->Model.setupParts(rider->DefaultBones, entry->Scale);
    }
    if (slot->Flags.hasRiderModels() || slot->Flags.hasBoardModel()) {
        rider->Model.setScale(entry->Scale);
    }
    rider->Model.setLoaded(1);
}
#endif

INCLUDE_ASM("animation/bdrload", setWaitForDrawing__8cBdrLoadi);
#ifdef SKIP_ASM
void cBdrLoad::setWaitForDrawing(int wait)
{
    WaitsForDrawing = wait;
}
#endif

INCLUDE_ASM("animation/bdrload", loadBoarder__8cBdrLoadP8cBoarderiG17tBoarderLoadFlags);
#ifdef SKIP_ASM
void cBdrLoad::loadBoarder(cBoarder* rider, int replacesTextures, tBoarderLoadFlags flags)
{
    tRosterEntry* entry = rider->Entry;
    tBdrLoadSlot ownSlot;
    tBdrLoadSlot* slot = &ownSlot;
    MEM_copy(&slot->Flags, &flags, sizeof(flags));
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        slot->ModelData[i] = 0;
    }
    for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
        slot->TextureData[i] = 0;
    }
    if (flags.hasRiderModels()) {
        slot->ModelData[kBdrModel_Body] = static_cast<char*>(FILE_loadpack(kBodyModelFilenames[entry->BodyModel], MEMF_FROMTOP));
        slot->ModelData[kBdrModel_Head] = static_cast<char*>(FILE_loadpack(kHeadModelFilenames[entry->HeadModel], MEMF_FROMTOP));
    }
    if (flags.hasBoardModel()) {
        slot->ModelData[kBdrModel_Board] = static_cast<char*>(FILE_loadpack(kpBoardModelFilename, MEMF_FROMTOP));
    }
    if (flags.hasHeadTextures()) {
        slot->TextureData[kBdrTexture_Head1] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFilenames[entry->HeadTexture].First, MEMF_FROMTOP));
        slot->TextureData[kBdrTexture_Head2] =
            static_cast<char*>(FILE_loadpack(kHeadTextureFilenames[entry->HeadTexture].Second, MEMF_FROMTOP));
    }
    if (flags.hasSuitTextures()) {
        slot->TextureData[kBdrTexture_Suit1] =
            static_cast<char*>(FILE_loadpack(kSuitTextureFilenames[entry->SuitTexture].First, MEMF_FROMTOP));
        slot->TextureData[kBdrTexture_Suit2] =
            static_cast<char*>(FILE_loadpack(kSuitTextureFilenames[entry->SuitTexture].Second, MEMF_FROMTOP));
    }
    if (flags.hasBoardTexture()) {
        slot->TextureData[kBdrTexture_Board] =
            static_cast<char*>(FILE_loadpack(kBoardTextureFilenames[entry->BoardTexture], MEMF_FROMTOP));
    }
    slot->State = kBdrLoad_Loaded;
    slot->Boarder = rider;
    slot->ReplacesTextures = replacesTextures;
    slot->Flags = flags;
    buildBoarder(slot);
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        if (slot->ModelData[i]) {
            REAL__MEM_free(slot->ModelData[i]);
        }
    }
    for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
        if (slot->TextureData[i]) {
            REAL__MEM_free(slot->TextureData[i]);
        }
    }
}
#endif

INCLUDE_ASM("animation/bdrload", setForFrontEnd__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::setForFrontEnd()
{
    Lods = 1 << LOD_HIGH;
    RiderModels = 1;
    BoardModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    KeepsAnimation = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", func_00201A58__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201A58()
{
    Lods = ALL_LODS;
    RiderModels = 1;
    BoardModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    KeepsAnimation = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", func_00201A78__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201A78()
{
    Lods = ALL_LODS;
    RiderModels = 1;
    BoardModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    KeepsAnimation = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", setForRace__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::setForRace()
{
    Lods = ALL_LODS;
    RiderModels = 1;
    BoardModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    KeepsAnimation = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", func_00201AB8__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::func_00201AB8()
{
    Lods = ALL_LODS;
    RiderModels = 1;
    BoardModel = 1;
    BoardTexture = 1;
    SuitTextures = 1;
    HeadTextures = 1;
    KeepsAnimation = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", setForNewBoard__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::setForNewBoard()
{
    Lods = 1 << LOD_HIGH;
    RiderModels = 0;
    BoardModel = 1;
    BoardTexture = 1;
    SuitTextures = 0;
    HeadTextures = 0;
    KeepsAnimation = 1;
}
#endif

INCLUDE_ASM("animation/bdrload", setForNewSuit__17tBoarderLoadFlags);
#ifdef SKIP_ASM
void tBoarderLoadFlags::setForNewSuit()
{
    Lods = 1 << LOD_HIGH;
    RiderModels = 0;
    BoardModel = 0;
    BoardTexture = 0;
    SuitTextures = 1;
    HeadTextures = 0;
    KeepsAnimation = 0;
}
#endif

INCLUDE_ASM("animation/bdrload", __13cAsyncBdrLoad);
#ifdef SKIP_ASM
cAsyncBdrLoad::cAsyncBdrLoad()
{
    for (int i = 0; i < kNumSlots; i++) {
        Slots[i].State = kBdrLoad_Free;
    }
}
#endif

INCLUDE_ASM("animation/bdrload", _$_13cAsyncBdrLoad);
#ifdef SKIP_ASM
cAsyncBdrLoad::~cAsyncBdrLoad()
{
    for (int i = 0; i < kNumSlots; i++) {
        if (Slots[i].State != kBdrLoad_Free) {
            cancel(i);
        }
    }
}
#endif

INCLUDE_ASM("animation/bdrload", setArchives__13cAsyncBdrLoadP13cAsyncBigFileT1T1);
#ifdef SKIP_ASM
void cAsyncBdrLoad::setArchives(cAsyncBigFile* models, cAsyncBigFile* boardModels, cAsyncBigFile* textures)
{
    ModelArchive = models;
    BoardModelArchive = boardModels;
    TextureArchive = textures;
}
#endif

INCLUDE_ASM("animation/bdrload", cancel__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::cancel(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        if (slot->ModelFiles[i] >= 0) {
            if (BoardModelArchive && i == kBdrModel_Board) {
                BoardModelArchive->releaseFile(slot->ModelFiles[kBdrModel_Board]);
            } else {
                ModelArchive->releaseFile(slot->ModelFiles[i]);
            }
        }
    }
    for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
        if (slot->TextureFiles[i] >= 0) {
            TextureArchive->releaseFile(slot->TextureFiles[i]);
        }
    }
    slot->State = kBdrLoad_Free;
}
#endif

INCLUDE_ASM("animation/bdrload", isLoaded__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
bool cAsyncBdrLoad::isLoaded(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    if (slot->State == kBdrLoad_Loading) {
        bool loaded = true;
        for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
            if (slot->ModelFiles[i] >= 0) {
                if (BoardModelArchive && i == kBdrModel_Board) {
                    loaded = BoardModelArchive->isLoaded(slot->ModelFiles[kBdrModel_Board]);
                } else {
                    loaded = ModelArchive->isLoaded(slot->ModelFiles[i]);
                }
                if (!loaded) {
                    break;
                }
            }
        }
        if (loaded) {
            for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
                if (slot->TextureFiles[i] >= 0) {
                    loaded = TextureArchive->isLoaded(slot->TextureFiles[i]);
                    if (!loaded) {
                        break;
                    }
                }
            }
        }
        if (!loaded) {
            return false;
        }
        slot->State = kBdrLoad_Loaded;
    }
    return true;
}
#endif

INCLUDE_ASM("animation/bdrload", startLoad__13cAsyncBdrLoadP8cBoarderiG17tBoarderLoadFlags);
#ifdef SKIP_ASM
int cAsyncBdrLoad::startLoad(cBoarder* rider, int replacesTextures, tBoarderLoadFlags flags)
{
    tRosterEntry* entry = rider->Entry;
    for (int i = 0; i < kNumSlots; i++) {
        tBdrLoadSlot* slot = &Slots[i];
        if (slot->State == kBdrLoad_Free) {
            MEM_copy(&slot->Flags, &flags, sizeof(flags));
            slot->State = kBdrLoad_Loading;
            slot->Boarder = rider;
            slot->ReplacesTextures = replacesTextures;
            slot->Flags = flags;
            for (int j = 0; j < NUM_BDR_MODEL_FILES; j++) {
                slot->ModelFiles[j] = -1;
            }
            for (int j = 0; j < NUM_BDR_TEXTURE_FILES; j++) {
                slot->TextureFiles[j] = -1;
            }
            if (flags.hasRiderModels()) {
                slot->ModelFiles[kBdrModel_Body] =
                    ModelArchive->requestFile(kBodyModelFilenames[entry->BodyModel], MEMF_FROMTOP, 0, 0);
                slot->ModelFiles[kBdrModel_Head] =
                    ModelArchive->requestFile(kHeadModelFilenames[entry->HeadModel], MEMF_FROMTOP, 0, 0);
            }
            if (flags.hasBoardModel()) {
                if (BoardModelArchive) {
                    slot->ModelFiles[kBdrModel_Board] = BoardModelArchive->requestFile(kpBoardModelFilename, MEMF_FROMTOP, 0, 0);
                } else {
                    slot->ModelFiles[kBdrModel_Board] = ModelArchive->requestFile(kpBoardModelFilename, MEMF_FROMTOP, 0, 0);
                }
            }
            if (flags.hasHeadTextures()) {
                slot->TextureFiles[kBdrTexture_Head1] =
                    TextureArchive->requestFile(kHeadTextureFilenames[entry->HeadTexture].First, MEMF_FROMTOP, 0, 0);
                slot->TextureFiles[kBdrTexture_Head2] =
                    TextureArchive->requestFile(kHeadTextureFilenames[entry->HeadTexture].Second, MEMF_FROMTOP, 0, 0);
            }
            if (flags.hasSuitTextures()) {
                slot->TextureFiles[kBdrTexture_Suit1] =
                    TextureArchive->requestFile(kSuitTextureFilenames[entry->SuitTexture].First, MEMF_FROMTOP, 0, 0);
                slot->TextureFiles[kBdrTexture_Suit2] =
                    TextureArchive->requestFile(kSuitTextureFilenames[entry->SuitTexture].Second, MEMF_FROMTOP, 0, 0);
            }
            if (flags.hasBoardTexture()) {
                slot->TextureFiles[kBdrTexture_Board] =
                    TextureArchive->requestFile(kBoardTextureFilenames[entry->BoardTexture], MEMF_FROMTOP, 0, 0);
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
    for (int i = 0; i < NUM_BDR_MODEL_FILES; i++) {
        if (slot->ModelFiles[i] >= 0) {
            if (BoardModelArchive && i == kBdrModel_Board) {
                slot->ModelData[kBdrModel_Board] = BoardModelArchive->getFile(slot->ModelFiles[kBdrModel_Board], MEMF_FROMTOP);
            } else {
                slot->ModelData[i] = ModelArchive->getFile(slot->ModelFiles[i], MEMF_FROMTOP);
            }
        } else {
            slot->ModelData[i] = 0;
        }
    }
    for (int i = 0; i < NUM_BDR_TEXTURE_FILES; i++) {
        if (slot->TextureFiles[i] >= 0) {
            slot->TextureData[i] = TextureArchive->getFile(slot->TextureFiles[i], MEMF_FROMTOP);
        } else {
            slot->TextureData[i] = 0;
        }
    }
    if (rider->Model.isLoaded()) {
        if (slot->Flags.hasRiderModels()) {
            rider->dropModel(!slot->Flags.KeepsAnimation);
        } else if (slot->Flags.hasBoardModel()) {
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
