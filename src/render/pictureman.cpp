#include "common.h"

// Descriptive name: A texture file and the flags it is loaded with.
struct tTextureFile {
    const char* Path;
    int Flags;
};
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#ifdef SKIP_ASM
#include "render/pictureman.h"
#include "bx/appman.h"
#include "main/loadmodules.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "realstream.h"
#include "render/graphicsman.h"
#include "ui/overlaypictures.h"
#endif

// Descriptive name: A picture and the name of its shape.
struct tPictureShape {
    int Index;
    const char* Name;
};

#ifdef SKIP_ASM
// Descriptive name: The picture a negative index gives.
static tOverlayPicture gNoPicture;

void loadDVDPictures(void* pictures, int file, int async);
#endif

#include "render/pictureman_data.inc"

// Descriptive name: takes a texture from the shapes, if it is there. The functions below repeat it 10 times.
#define LOAD_TEXTURE(index, name) \
    shape = SHAPE_locatez(shapes, name); \
    if (shape) { \
        TextureIds[index] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, name, GM_TEXTYPE_DYNAMIC); \
    }

INCLUDE_ASM("render/pictureman", setFrontEndPictures__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setFrontEndPictures(void* shapes)
{
    SHAPE* shape = SHAPE_locatez(shapes, "gene");
    if (shape) {
        TextureIds[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "gene", GM_TEXTYPE_DYNAMIC);
    }
    LOAD_TEXTURE(1, "trik")
    LOAD_TEXTURE(2, "cons")
    LOAD_TEXTURE(3, "fe_1")
    LOAD_TEXTURE(4, "fe_2")
    LOAD_TEXTURE(5, "ps2c")
    LOAD_TEXTURE(6, "dvd1")

    Pictures[0].TextureId = TextureIds[0];
    Pictures[1].TextureId = TextureIds[1];
    Pictures[2].TextureId = TextureIds[2];
    Pictures[3].TextureId = TextureIds[3];
    Pictures[4].TextureId = TextureIds[3];
    Pictures[5].TextureId = TextureIds[3];
    Pictures[6].TextureId = TextureIds[3];
    Pictures[7].TextureId = TextureIds[3];
    Pictures[8].TextureId = TextureIds[3];
    Pictures[9].TextureId = TextureIds[3];
    Pictures[10].TextureId = TextureIds[3];
    Pictures[11].TextureId = TextureIds[3];
    Pictures[12].TextureId = TextureIds[3];
    Pictures[13].TextureId = TextureIds[3];
    Pictures[14].TextureId = TextureIds[3];
    Pictures[15].TextureId = TextureIds[3];
    Pictures[16].TextureId = TextureIds[3];
    Pictures[17].TextureId = TextureIds[3];
    Pictures[18].TextureId = TextureIds[3];
    Pictures[19].TextureId = TextureIds[3];
    Pictures[20].TextureId = TextureIds[3];
    Pictures[21].TextureId = TextureIds[3];
    Pictures[22].TextureId = TextureIds[3];
    Pictures[23].TextureId = TextureIds[3];
    Pictures[24].TextureId = TextureIds[3];
    Pictures[25].TextureId = TextureIds[3];
    Pictures[26].TextureId = TextureIds[3];
    Pictures[27].TextureId = TextureIds[3];
    Pictures[28].TextureId = TextureIds[3];
    Pictures[29].TextureId = TextureIds[3];
    Pictures[30].TextureId = TextureIds[3];
    Pictures[31].TextureId = TextureIds[3];
    Pictures[32].TextureId = TextureIds[3];
    Pictures[33].TextureId = TextureIds[3];
    Pictures[34].TextureId = TextureIds[3];
    Pictures[35].TextureId = TextureIds[3];
    Pictures[36].TextureId = TextureIds[3];
    Pictures[37].TextureId = TextureIds[3];
    Pictures[38].TextureId = TextureIds[4];
    Pictures[39].TextureId = TextureIds[4];
    Pictures[40].TextureId = TextureIds[3];
    Pictures[41].TextureId = TextureIds[3];
    Pictures[42].TextureId = TextureIds[3];
    Pictures[43].TextureId = TextureIds[4];
    Pictures[44].TextureId = TextureIds[3];
    Pictures[45].TextureId = TextureIds[4];
    Pictures[46].TextureId = TextureIds[4];
    Pictures[47].TextureId = TextureIds[6];
    Pictures[48].TextureId = TextureIds[4];
    Pictures[49].TextureId = TextureIds[4];
    Pictures[50].TextureId = TextureIds[4];
    Pictures[51].TextureId = TextureIds[4];
    Pictures[52].TextureId = TextureIds[4];
    Pictures[53].TextureId = TextureIds[4];
    Pictures[54].TextureId = TextureIds[4];
    Pictures[55].TextureId = TextureIds[4];
    Pictures[56].TextureId = TextureIds[4];
    Pictures[57].TextureId = TextureIds[4];
    Pictures[58].TextureId = TextureIds[4];
    Pictures[59].TextureId = TextureIds[4];
    Pictures[60].TextureId = TextureIds[4];
    Pictures[61].TextureId = TextureIds[5];
    Pictures[62].TextureId = TextureIds[3];
    Pictures[63].TextureId = TextureIds[3];
    Pictures[64].TextureId = TextureIds[3];
    Pictures[65].TextureId = TextureIds[3];
    Pictures[66].TextureId = TextureIds[3];
    Pictures[67].TextureId = TextureIds[3];
    Pictures[68].TextureId = TextureIds[3];
    Pictures[69].TextureId = TextureIds[3];
    Pictures[70].TextureId = TextureIds[3];
    Pictures[71].TextureId = TextureIds[3];
    Pictures[72].TextureId = TextureIds[3];
    Pictures[73].TextureId = TextureIds[3];
    Pictures[74].TextureId = TextureIds[3];
    Pictures[75].TextureId = TextureIds[3];
    Pictures[76].TextureId = TextureIds[3];
    Pictures[77].TextureId = TextureIds[3];
    Pictures[78].TextureId = TextureIds[3];
    Pictures[79].TextureId = TextureIds[5];
    Pictures[80].TextureId = TextureIds[5];
    Pictures[81].TextureId = TextureIds[5];
    Pictures[82].TextureId = TextureIds[5];
    Pictures[83].TextureId = TextureIds[3];
    Pictures[84].TextureId = TextureIds[3];
    Pictures[85].TextureId = TextureIds[3];
    Pictures[86].TextureId = TextureIds[3];
    Pictures[87].TextureId = TextureIds[3];
    Pictures[88].TextureId = TextureIds[3];
    Pictures[89].TextureId = TextureIds[3];
    Pictures[90].TextureId = TextureIds[3];
    Pictures[91].TextureId = TextureIds[3];
    Pictures[92].TextureId = TextureIds[3];
    Pictures[93].TextureId = TextureIds[3];
    Pictures[94].TextureId = TextureIds[3];
    Pictures[95].TextureId = TextureIds[3];
    Pictures[96].TextureId = TextureIds[3];
    Pictures[97].TextureId = TextureIds[3];
    Pictures[98].TextureId = TextureIds[3];
    Pictures[99].TextureId = TextureIds[3];
    Pictures[100].TextureId = TextureIds[3];
    Pictures[101].TextureId = TextureIds[3];
    Pictures[102].TextureId = TextureIds[3];
    Pictures[103].TextureId = TextureIds[3];
}
#endif

INCLUDE_ASM("render/pictureman", setOverlayPictures__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setOverlayPictures(void* shapes)
{
    SHAPE* shape = SHAPE_locatez(shapes, "map1");
    if (shape) {
        TextureIds[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "map1", GM_TEXTYPE_DYNAMIC);
    }
    LOAD_TEXTURE(1, "map4")
    LOAD_TEXTURE(2, "hud1")

    Pictures[0].TextureId = TextureIds[0];
    Pictures[PICTURE_PLAYER_RIGHT].TextureId = TextureIds[1];
    Pictures[PICTURE_PROGRESS_BAR_LEFT].TextureId = TextureIds[1];
    Pictures[PICTURE_PROGRESS_BAR].TextureId = TextureIds[1];
    Pictures[PICTURE_PLAYER_LEFT].TextureId = TextureIds[1];
    Pictures[PICTURE_RIDER_RIGHT].TextureId = TextureIds[1];
    Pictures[PICTURE_RIDER_LEFT].TextureId = TextureIds[1];
    Pictures[PICTURE_FINISH].TextureId = TextureIds[1];
    Pictures[PICTURE_CHECKPOINT].TextureId = TextureIds[1];
    Pictures[PICTURE_PROGRESS_END].TextureId = TextureIds[1];
    Pictures[PICTURE_PROGRESS_MIDDLE].TextureId = TextureIds[1];
    Pictures[11].TextureId = TextureIds[1];
    Pictures[12].TextureId = TextureIds[1];
    Pictures[PICTURE_SPARK_0].TextureId = TextureIds[1];
    Pictures[PICTURE_SPARK_1].TextureId = TextureIds[1];
    Pictures[PICTURE_SPARK_2].TextureId = TextureIds[1];
    Pictures[PICTURE_SPARK_3].TextureId = TextureIds[1];
    Pictures[PICTURE_SPARK_4].TextureId = TextureIds[1];
    Pictures[PICTURE_METER_RED].TextureId = TextureIds[1];
    Pictures[PICTURE_METER_ORANGE].TextureId = TextureIds[1];
    Pictures[PICTURE_METER_YELLOW].TextureId = TextureIds[1];
    Pictures[PICTURE_METER_EMPTY].TextureId = TextureIds[1];
    Pictures[22].TextureId = TextureIds[1];
    Pictures[PICTURE_METER_FRAME].TextureId = TextureIds[1];
    Pictures[PICTURE_FAKIE].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_T_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_R_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_I_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_C_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_K_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_Y_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_T].TextureId = TextureIds[0];
    Pictures[PICTURE_LETTER_R].TextureId = TextureIds[0];
    Pictures[PICTURE_LETTER_I].TextureId = TextureIds[0];
    Pictures[PICTURE_LETTER_C].TextureId = TextureIds[0];
    Pictures[PICTURE_LETTER_K].TextureId = TextureIds[0];
    Pictures[PICTURE_LETTER_Y].TextureId = TextureIds[0];
    Pictures[PICTURE_UBER_ICON].TextureId = TextureIds[0];
    Pictures[PICTURE_UBER_ICON_OFF].TextureId = TextureIds[1];
    Pictures[PICTURE_MEDAL_BRONZE].TextureId = TextureIds[1];
    Pictures[PICTURE_MEDAL_SILVER].TextureId = TextureIds[1];
    Pictures[PICTURE_MEDAL_GOLD].TextureId = TextureIds[1];
    Pictures[PICTURE_BOX_FILLING].TextureId = TextureIds[1];
    Pictures[PICTURE_ARROW_LEFT].TextureId = TextureIds[1];
    Pictures[PICTURE_ARROW_RIGHT].TextureId = TextureIds[1];
    Pictures[45].TextureId = TextureIds[1];
    Pictures[PICTURE_MULTIPLIER].TextureId = TextureIds[0];
    Pictures[PICTURE_ARROWS].TextureId = TextureIds[1];
    Pictures[48].TextureId = TextureIds[1];
    Pictures[49].TextureId = TextureIds[1];
    Pictures[PICTURE_NAME_CURSOR].TextureId = TextureIds[1];
    Pictures[51].TextureId = TextureIds[1];
    Pictures[52].TextureId = TextureIds[1];
    Pictures[PICTURE_TRICK_GOAL].TextureId = TextureIds[1];
    Pictures[PICTURE_LETTER_CURSOR].TextureId = TextureIds[1];
    Pictures[PICTURE_PANEL_CORNER].TextureId = TextureIds[1];
    Pictures[PICTURE_NUMBER_BOX_LEFT].TextureId = TextureIds[0];
    Pictures[PICTURE_NUMBER_BOX_RIGHT].TextureId = TextureIds[0];
    Pictures[PICTURE_NUMBER_BOX_MIDDLE].TextureId = TextureIds[0];
    Pictures[59].TextureId = TextureIds[0];
    Pictures[60].TextureId = TextureIds[0];
    Pictures[61].TextureId = TextureIds[0];
    Pictures[PICTURE_TITLE_LEFT].TextureId = TextureIds[1];
    Pictures[PICTURE_TITLE_MIDDLE].TextureId = TextureIds[1];
    Pictures[PICTURE_TITLE_RIGHT].TextureId = TextureIds[1];
    Pictures[65].TextureId = TextureIds[1];
    Pictures[66].TextureId = TextureIds[1];
    Pictures[67].TextureId = TextureIds[1];
    Pictures[68].TextureId = TextureIds[1];
    Pictures[PICTURE_GARIBALDI].TextureId = TextureIds[0];
    Pictures[PICTURE_SNOWDREAM].TextureId = TextureIds[0];
    Pictures[PICTURE_ELYSIUM_ALPS].TextureId = TextureIds[0];
    Pictures[PICTURE_MESABLANCA].TextureId = TextureIds[0];
    Pictures[PICTURE_MERQURY_CITY].TextureId = TextureIds[0];
    Pictures[PICTURE_ALOHA_ICE_JAM].TextureId = TextureIds[0];
    Pictures[PICTURE_PIPEDREAM].TextureId = TextureIds[0];
    Pictures[PICTURE_UNTRACKED].TextureId = TextureIds[0];
    Pictures[PICTURE_TOKYO_MEGAPLEX].TextureId = TextureIds[0];
    Pictures[PICTURE_BIG_AIR_DOME].TextureId = TextureIds[0];
    Pictures[PICTURE_TRICK_TUTORIAL].TextureId = TextureIds[0];
    Pictures[PICTURE_ALASKA].TextureId = TextureIds[0];
    Pictures[81].TextureId = TextureIds[0];
    Pictures[82].TextureId = TextureIds[1];
    Pictures[83].TextureId = TextureIds[1];
    Pictures[84].TextureId = TextureIds[1];
    Pictures[85].TextureId = TextureIds[1];
    Pictures[PICTURE_BAR_EMPTY].TextureId = TextureIds[0];
    Pictures[PICTURE_BAR_FILLED].TextureId = TextureIds[0];
    Pictures[PICTURE_SHOWOFF_COURSE].TextureId = TextureIds[2];
    Pictures[PICTURE_SSX_COURSE].TextureId = TextureIds[2];
    Pictures[PICTURE_CHARACTER].TextureId = TextureIds[2];
    Pictures[PICTURE_BOARD].TextureId = TextureIds[2];
    Pictures[PICTURE_OUTFIT].TextureId = TextureIds[2];
    Pictures[PICTURE_STATUS_LEVEL].TextureId = TextureIds[2];
    Pictures[PICTURE_TRICK_BOOK].TextureId = TextureIds[2];
    Pictures[PICTURE_TRICK_BOOK_COMPLETED].TextureId = TextureIds[2];
    Pictures[96].TextureId = TextureIds[2];
    Pictures[PICTURE_DPAD].TextureId = TextureIds[2];
    Pictures[PICTURE_DPAD_LEFT].TextureId = TextureIds[2];
    Pictures[PICTURE_DPAD_RIGHT].TextureId = TextureIds[2];
    Pictures[PICTURE_DPAD_UP].TextureId = TextureIds[2];
    Pictures[PICTURE_DPAD_DOWN].TextureId = TextureIds[2];
    Pictures[102].TextureId = TextureIds[2];
    Pictures[103].TextureId = TextureIds[2];
    Pictures[104].TextureId = TextureIds[2];
    Pictures[105].TextureId = TextureIds[2];
    Pictures[PICTURE_SELECT].TextureId = TextureIds[2];
    Pictures[PICTURE_START].TextureId = TextureIds[2];
    Pictures[PICTURE_STICK].TextureId = TextureIds[2];
    Pictures[109].TextureId = TextureIds[2];
    Pictures[PICTURE_LSHIFT].TextureId = TextureIds[2];
    Pictures[PICTURE_LSHIFT2].TextureId = TextureIds[2];
    Pictures[PICTURE_RSHIFT].TextureId = TextureIds[2];
    Pictures[PICTURE_RSHIFT2].TextureId = TextureIds[2];
    Pictures[PICTURE_CIRCLE].TextureId = TextureIds[2];
    Pictures[PICTURE_TRIANGLE].TextureId = TextureIds[2];
    Pictures[PICTURE_X].TextureId = TextureIds[2];
    Pictures[PICTURE_SQUARE].TextureId = TextureIds[2];
    Pictures[118].TextureId = TextureIds[2];
    Pictures[119].TextureId = TextureIds[2];
    Pictures[120].TextureId = TextureIds[2];
    Pictures[121].TextureId = TextureIds[2];
    Pictures[122].TextureId = TextureIds[2];
    Pictures[123].TextureId = TextureIds[2];
    Pictures[124].TextureId = TextureIds[2];
    Pictures[125].TextureId = TextureIds[2];
    Pictures[126].TextureId = TextureIds[2];
    Pictures[127].TextureId = TextureIds[2];
    Pictures[128].TextureId = TextureIds[2];
    Pictures[129].TextureId = TextureIds[2];
    Pictures[130].TextureId = TextureIds[2];
    Pictures[131].TextureId = TextureIds[2];
    Pictures[132].TextureId = TextureIds[2];
    Pictures[133].TextureId = TextureIds[2];
    Pictures[134].TextureId = TextureIds[2];
    Pictures[135].TextureId = TextureIds[2];
    Pictures[136].TextureId = TextureIds[2];
    Pictures[137].TextureId = TextureIds[2];
    Pictures[138].TextureId = TextureIds[2];
}
#endif

INCLUDE_ASM("render/pictureman", setLoadingPictures__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setLoadingPictures(void* shapes)
{
    SHAPE* shape = SHAPE_locatez(shapes, "loa1");
    if (shape) {
        TextureIds[0] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "loa1", GM_TEXTYPE_DYNAMIC);
    }
    LOAD_TEXTURE(1, "loa2")
    LOAD_TEXTURE(2, "lcon")

    Pictures[0].TextureId = TextureIds[0];
    Pictures[1].TextureId = TextureIds[0];
    Pictures[2].TextureId = TextureIds[0];
    Pictures[3].TextureId = TextureIds[0];
    Pictures[4].TextureId = TextureIds[0];
    Pictures[5].TextureId = TextureIds[0];
    Pictures[6].TextureId = TextureIds[1];
    Pictures[7].TextureId = TextureIds[1];
    Pictures[8].TextureId = TextureIds[1];
    Pictures[9].TextureId = TextureIds[1];
    Pictures[10].TextureId = TextureIds[1];
    Pictures[11].TextureId = TextureIds[1];
    Pictures[12].TextureId = TextureIds[1];
    Pictures[13].TextureId = TextureIds[1];
    Pictures[14].TextureId = TextureIds[1];
    Pictures[15].TextureId = TextureIds[1];
    Pictures[16].TextureId = TextureIds[1];
    Pictures[17].TextureId = TextureIds[0];
    Pictures[18].TextureId = TextureIds[0];
    Pictures[19].TextureId = TextureIds[0];
    Pictures[20].TextureId = TextureIds[2];
    Pictures[21].TextureId = TextureIds[0];
    Pictures[22].TextureId = TextureIds[0];
    Pictures[23].TextureId = TextureIds[0];
    Pictures[24].TextureId = TextureIds[0];
    Pictures[25].TextureId = TextureIds[0];
    Pictures[26].TextureId = TextureIds[0];
    Pictures[27].TextureId = TextureIds[0];
}
#endif

INCLUDE_ASM("render/pictureman", setTrickPagePictures__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setTrickPagePictures(void* shapes)
{
    for (int i = 0; i < 30; i++) {
        SHAPE* shape = SHAPE_locatez(shapes, kReloadedPictures[i].Name);
        if (shape) {
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(SparePictures[kReloadedPictures[i].Index].TextureId,
                shape);
        }
    }
}
#endif

INCLUDE_ASM("render/pictureman", setTrickBookPicture__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setTrickBookPicture(void* shapes)
{
    SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(shapes, 0));
    if (shape) {
        cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[134].TextureId, shape);
    }
}
#endif

INCLUDE_RODATA("render/pictureman", D_0039A530);

INCLUDE_RODATA("render/pictureman", D_0039A538);

INCLUDE_RODATA("render/pictureman", D_0039A540);

INCLUDE_RODATA("render/pictureman", D_0039A548);

INCLUDE_ASM("render/pictureman", setProfilePictures__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setProfilePictures(void* shapes)
{
    tPictureShape pictures[] = {
        { 124, "rpb1" },
        { 125, "rpb2" },
        { 126, "rpb3" },
        { 127, "rpb4" },
    };
    int used = 0;
    for (int i = 0; i < 4; i++) {
        int index = 124 + used;
        SHAPE* shape = SHAPE_locatez(shapes, pictures[i].Name);
        if (shape) {
            used++;
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[index].TextureId, shape);
            Pictures[pictures[i].Index].TextureId = Pictures[index].TextureId;
        }
    }
}
#endif

INCLUDE_ASM("render/pictureman", setDVDPictures__11cPictureManPv);
#ifdef SKIP_ASM
void cPictureMan::setDVDPictures(void* shapes)
{
    tPictureShape pictures[] = {
        { 113, "dved" },
        { 114, "dvlu" },
        { 115, "dvmc" },
        { 116, "dvmo" },
        { 117, "dvzo" },
        { 118, "dvel" },
        { 119, "dvps" },
        { 120, "dvse" },
        { 121, "dvbr" },
        { 122, "dvma" },
        { 104, "dssx" },
        { 105, "dtra" },
        { 106, "dtrk" },
        { 107, "dcha" },
        { 108, "dvoi" },
        { 109, "dmus" },
        { 110, "daud" },
        { 111, "djuk" },
        { 112, "ddem" },
    };
    int used = 0;
    for (int i = 0; i < 19; i++) {
        int index = 124 + used;
        SHAPE* shape = SHAPE_locatez(shapes, pictures[i].Name);
        if (shape) {
            used++;
            cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[index].TextureId, shape);
            Pictures[pictures[i].Index].TextureId = Pictures[index].TextureId;
        }
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadFrontEndPictures__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::loadFrontEndPictures(int file, int async)
{
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, MEMF_FROMTOP);
        setFrontEndPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        LoadingSet = PICTURES_FRONT_END;
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadOverlayPictures__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::loadOverlayPictures(int file, int async)
{
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setOverlayPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        LoadingSet = PICTURES_OVERLAY;
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadLoadingPictures__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::loadLoadingPictures(int file, int async)
{
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setLoadingPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        LoadingSet = PICTURES_LOADING;
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadTrickPagePictures__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::loadTrickPagePictures(int file, int async)
{
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setTrickPagePictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        LoadingSet = PICTURES_TRICK_PAGE;
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadTrickBookPicture__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::loadTrickBookPicture(int file, int async)
{
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setTrickBookPicture(shapes);
        REAL__MEM_free(shapes);
    } else {
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        LoadingSet = PICTURES_TRICK_BOOK;
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadProfilePictures__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::loadProfilePictures(int file, int async)
{
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        setProfilePictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        LoadingSet = PICTURES_PROFILE;
    }
}
#endif

INCLUDE_ASM("render/pictureman", loadDVDPictures__FPvii);
#ifdef SKIP_ASM
void loadDVDPictures(void* pictures, int file, int async)
{
    cPictureMan* self = static_cast<cPictureMan*>(pictures);
    const tTextureFile* entry = &kPictureFiles[file];
    if (!async) {
        void* shapes = FILE_loadpack(entry->Path, entry->Flags);
        self->setDVDPictures(shapes);
        REAL__MEM_free(shapes);
    } else {
        self->LoadHandle = ASYNCFILE_load(entry->Path, entry->Flags);
        self->LoadingSet = PICTURES_DVD;
    }
}
#endif

INCLUDE_ASM("render/pictureman", finishPictureLoad__FPv);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md.
int finishPictureLoad(void* pictures)
{
    cPictureMan* self = static_cast<cPictureMan*>(pictures);
    if (self->LoadHandle) {
        int status = ASYNCFILE_getstatus(self->LoadHandle);
        if (status != 1) {
            return 0;
        }
        void* shapes;
        ASYNCFILE_release(self->LoadHandle, &shapes, 0);
        if (self->LoadingSet == PICTURES_FRONT_END) {
            self->setFrontEndPictures(shapes);
        } else if (self->LoadingSet == PICTURES_OVERLAY) {
            self->setOverlayPictures(shapes);
        } else if (self->LoadingSet == PICTURES_LOADING) {
            self->setLoadingPictures(shapes);
        } else if (self->LoadingSet == PICTURES_TRICK_PAGE) {
            self->setTrickPagePictures(shapes);
        } else if (self->LoadingSet == PICTURES_TRICK_BOOK) {
            self->setTrickBookPicture(shapes);
        } else if (self->LoadingSet == PICTURES_PROFILE) {
            self->setProfilePictures(shapes);
        } else if (self->LoadingSet == PICTURES_DVD) {
            self->setDVDPictures(shapes);
        }
        REAL__MEM_free(shapes);
        self->LoadHandle = 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("render/pictureman", getPicture__FPvi);
#ifdef SKIP_ASM
void* getPicture(void* base, int index)
{
    if (index < 0) {
        return &gNoPicture;
    }
    return &static_cast<cPictureMan*>(base)->Pictures[index];
}
#endif

INCLUDE_ASM("render/pictureman", getSparePicture__11cPictureMani);
#ifdef SKIP_ASM
tOverlayPicture* cPictureMan::getSparePicture(int index)
{
    return &Pictures[124 + index];
}
#endif

INCLUDE_ASM("render/pictureman", copyPicture__11cPictureManii);
#ifdef SKIP_ASM
void cPictureMan::copyPicture(int to, int from)
{
    Pictures[to] = Pictures[from];
}
#endif

INCLUDE_ASM("render/pictureman", setPicture__11cPictureManiRC15tOverlayPicture);
#ifdef SKIP_ASM
void cPictureMan::setPicture(int index, const tOverlayPicture& picture)
{
    Pictures[index] = picture;
}
#endif

INCLUDE_RODATA("render/pictureman", D_0039A570);

INCLUDE_RODATA("render/pictureman", D_0039A578);

INCLUDE_RODATA("render/pictureman", D_0039A580);

INCLUDE_RODATA("render/pictureman", D_0039A588);

INCLUDE_RODATA("render/pictureman", D_0039A590);

INCLUDE_RODATA("render/pictureman", D_0039A598);

INCLUDE_RODATA("render/pictureman", D_0039A5A0);

INCLUDE_RODATA("render/pictureman", D_0039A5A8);

INCLUDE_RODATA("render/pictureman", D_0039A5B0);

INCLUDE_RODATA("render/pictureman", D_0039A5B8);

INCLUDE_RODATA("render/pictureman", D_0039A5C0);

INCLUDE_RODATA("render/pictureman", D_0039A5C8);

INCLUDE_RODATA("render/pictureman", D_0039A5D0);

INCLUDE_RODATA("render/pictureman", D_0039A5D8);

INCLUDE_RODATA("render/pictureman", D_0039A5E0);

INCLUDE_RODATA("render/pictureman", D_0039A5E8);

INCLUDE_RODATA("render/pictureman", D_0039A5F0);

INCLUDE_RODATA("render/pictureman", D_0039A5F8);

INCLUDE_RODATA("render/pictureman", D_0039A600);

INCLUDE_RODATA("render/pictureman", D_0039A608);

INCLUDE_ASM("render/pictureman", createSpareTextures__11cPictureMan);
#ifdef SKIP_ASM
void cPictureMan::createSpareTextures()
{
    char* data = new ("dummy", MEMF_FROMTOP) char[128 * 128];
    for (int i = 0; i < 10; i++) {
        SparePictures[i].TextureId =
            cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 0, GM_TEXEL_INDEX8,
                GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    }
    Pictures[134].TextureId =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 0, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("render/pictureman", _GLOBAL_$I$setFrontEndPictures__11cPictureManPv);

INCLUDE_ASM("render/pictureman", func_001FA0C8);
