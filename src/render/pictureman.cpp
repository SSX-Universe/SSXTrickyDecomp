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
#include "fe/fe3dpictures.h"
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

// Descriptive names: the textures of the front end's file, the overlays' and the loading screens' (cPictureMan::TextureIds),
// after the names of their shapes.
enum tFrontEndTexture {
    FE_TEXTURE_GENE, FE_TEXTURE_TRIK, FE_TEXTURE_CONS, FE_TEXTURE_FE1, FE_TEXTURE_FE2, FE_TEXTURE_PS2C, FE_TEXTURE_DVD1
};
enum tOverlayTexture { HUD_TEXTURE_MAP1, HUD_TEXTURE_MAP4, HUD_TEXTURE_HUD1 };
enum tLoadingTexture { LOADING_TEXTURE_LOA1, LOADING_TEXTURE_LOA2, LOADING_TEXTURE_LCON };

// Descriptive name: takes a texture from the shapes, if it is there. The functions below repeat it 10 times.
#define LOAD_TEXTURE(index, name) \
    shape = SHAPE_locatez(shapes, name); \
    if (shape) { \
        TextureIds[index] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, name, GM_TEXTYPE_DYNAMIC); \
    }

INCLUDE_ASM("render/pictureman", setFrontEndPictures__11cPictureManPv);
#ifdef SKIP_ASM
// Each picture is a part of one of the textures (placeFrontEndPictures says which part). No code names those that are numbers.
void cPictureMan::setFrontEndPictures(void* shapes)
{
    SHAPE* shape = SHAPE_locatez(shapes, "gene");
    if (shape) {
        TextureIds[FE_TEXTURE_GENE] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "gene", GM_TEXTYPE_DYNAMIC);
    }
    LOAD_TEXTURE(FE_TEXTURE_TRIK, "trik")
    LOAD_TEXTURE(FE_TEXTURE_CONS, "cons")
    LOAD_TEXTURE(FE_TEXTURE_FE1, "fe_1")
    LOAD_TEXTURE(FE_TEXTURE_FE2, "fe_2")
    LOAD_TEXTURE(FE_TEXTURE_PS2C, "ps2c")
    LOAD_TEXTURE(FE_TEXTURE_DVD1, "dvd1")

    Pictures[0].TextureId = TextureIds[FE_TEXTURE_GENE];
    Pictures[1].TextureId = TextureIds[FE_TEXTURE_TRIK];
    Pictures[2].TextureId = TextureIds[FE_TEXTURE_CONS];
    Pictures[3].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[4].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TopPanelEdgeLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TopPanelEdgeRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BottomPanelEdgeLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BottomPanelEdgeRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[9].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[10].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BottomPanelLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BottomPanelRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TopPanelLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TopPanelRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[15].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[16].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TopDialogBottomLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TopDialogBottomRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[19].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[20].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_DialogBottomLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_DialogBottomRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_DialogTopLeft].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_DialogTopRight].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_OptionBarEmpty].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_OptionBarFilled].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_RankReached].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_Rank].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BarFilled].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BarEnd].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_BarEmpty].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TitleEnd].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TitleBar].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[34].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[35].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[36].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[37].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[38].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[39].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_ProfileEdge].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TrickBookFrame].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_LetterCursor].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_TrickNameBack].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_NameEdge].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[45].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_TrickCursor].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_DVDBackground].TextureId = TextureIds[FE_TEXTURE_DVD1];
    Pictures[kFEPicture_DVDLogo].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[49].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[50].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[51].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[52].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_DVDArrow].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[54].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_DVDPlaying].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_MedalBronze].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_MedalSilver].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_MedalGold].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_DeleteKey].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_TrickBookTile].TextureId = TextureIds[FE_TEXTURE_FE2];
    Pictures[kFEPicture_Controller].TextureId = TextureIds[FE_TEXTURE_PS2C];
    Pictures[62].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[63].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[64].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[65].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[66].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[67].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[68].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[69].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[70].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[71].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[72].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[73].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[74].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[75].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[76].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[77].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[78].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[kFEPicture_Circle].TextureId = TextureIds[FE_TEXTURE_PS2C];
    Pictures[kFEPicture_Triangle].TextureId = TextureIds[FE_TEXTURE_PS2C];
    Pictures[kFEPicture_Cross].TextureId = TextureIds[FE_TEXTURE_PS2C];
    Pictures[kFEPicture_Square].TextureId = TextureIds[FE_TEXTURE_PS2C];
    Pictures[83].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[84].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[85].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[86].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[87].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[88].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[89].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[90].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[91].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[92].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[93].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[94].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[95].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[96].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[97].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[98].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[99].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[100].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[101].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[102].TextureId = TextureIds[FE_TEXTURE_FE1];
    Pictures[103].TextureId = TextureIds[FE_TEXTURE_FE1];
}
#endif

INCLUDE_ASM("render/pictureman", setOverlayPictures__11cPictureManPv);
#ifdef SKIP_ASM
// The same for the overlays.
void cPictureMan::setOverlayPictures(void* shapes)
{
    SHAPE* shape = SHAPE_locatez(shapes, "map1");
    if (shape) {
        TextureIds[HUD_TEXTURE_MAP1] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "map1", GM_TEXTYPE_DYNAMIC);
    }
    LOAD_TEXTURE(HUD_TEXTURE_MAP4, "map4")
    LOAD_TEXTURE(HUD_TEXTURE_HUD1, "hud1")

    Pictures[0].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_PLAYER_RIGHT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_PROGRESS_BAR_LEFT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_PROGRESS_BAR].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_PLAYER_LEFT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_RIDER_RIGHT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_RIDER_LEFT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_FINISH].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_CHECKPOINT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_PROGRESS_END].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_PROGRESS_MIDDLE].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[11].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[12].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_SPARK_0].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_SPARK_1].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_SPARK_2].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_SPARK_3].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_SPARK_4].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_METER_RED].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_METER_ORANGE].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_METER_YELLOW].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_METER_EMPTY].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[22].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_METER_FRAME].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_FAKIE].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_T_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_R_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_I_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_C_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_K_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_Y_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_T].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_LETTER_R].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_LETTER_I].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_LETTER_C].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_LETTER_K].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_LETTER_Y].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_UBER_ICON].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_UBER_ICON_OFF].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_MEDAL_BRONZE].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_MEDAL_SILVER].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_MEDAL_GOLD].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_BOX_FILLING].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_ARROW_LEFT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_ARROW_RIGHT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[45].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_MULTIPLIER].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_ARROWS].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[48].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[49].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_NAME_CURSOR].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[51].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[52].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_TRICK_GOAL].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_LETTER_CURSOR].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_PANEL_CORNER].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_NUMBER_BOX_LEFT].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_NUMBER_BOX_RIGHT].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_NUMBER_BOX_MIDDLE].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[59].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[60].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[61].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_TITLE_LEFT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_TITLE_MIDDLE].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_TITLE_RIGHT].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[65].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[66].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[67].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[68].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_GARIBALDI].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_SNOWDREAM].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_ELYSIUM_ALPS].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_MESABLANCA].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_MERQURY_CITY].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_ALOHA_ICE_JAM].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_PIPEDREAM].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_UNTRACKED].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_TOKYO_MEGAPLEX].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_BIG_AIR_DOME].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_TRICK_TUTORIAL].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_ALASKA].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[81].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[82].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[83].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[84].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[85].TextureId = TextureIds[HUD_TEXTURE_MAP4];
    Pictures[PICTURE_BAR_EMPTY].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_BAR_FILLED].TextureId = TextureIds[HUD_TEXTURE_MAP1];
    Pictures[PICTURE_SHOWOFF_COURSE].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_SSX_COURSE].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_CHARACTER].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_BOARD].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_OUTFIT].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_STATUS_LEVEL].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_TRICK_BOOK].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_TRICK_BOOK_COMPLETED].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[96].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_DPAD].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_DPAD_LEFT].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_DPAD_RIGHT].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_DPAD_UP].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_DPAD_DOWN].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[102].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[103].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[104].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[105].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_SELECT].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_START].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_STICK].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[109].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_LSHIFT].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_LSHIFT2].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_RSHIFT].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_RSHIFT2].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_CIRCLE].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_TRIANGLE].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_X].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[PICTURE_SQUARE].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[118].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[119].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[120].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[121].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[122].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[123].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[124].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[125].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[126].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[127].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[128].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[129].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[130].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[131].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[132].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[133].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[134].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[135].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[136].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[137].TextureId = TextureIds[HUD_TEXTURE_HUD1];
    Pictures[138].TextureId = TextureIds[HUD_TEXTURE_HUD1];
}
#endif

INCLUDE_ASM("render/pictureman", setLoadingPictures__11cPictureManPv);
#ifdef SKIP_ASM
// The same for the loading screens, which know their pictures by number only.
void cPictureMan::setLoadingPictures(void* shapes)
{
    SHAPE* shape = SHAPE_locatez(shapes, "loa1");
    if (shape) {
        TextureIds[LOADING_TEXTURE_LOA1] = cAppMan::TheAppMan->GraphicsMan->AddTexture(shape, "loa1", GM_TEXTYPE_DYNAMIC);
    }
    LOAD_TEXTURE(LOADING_TEXTURE_LOA2, "loa2")
    LOAD_TEXTURE(LOADING_TEXTURE_LCON, "lcon")

    Pictures[0].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[1].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[2].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[3].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[4].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[5].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[6].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[7].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[8].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[9].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[10].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[11].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[12].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[13].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[14].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[15].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[16].TextureId = TextureIds[LOADING_TEXTURE_LOA2];
    Pictures[17].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[18].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[19].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[20].TextureId = TextureIds[LOADING_TEXTURE_LCON];
    Pictures[21].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[22].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[23].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[24].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[25].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[26].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
    Pictures[27].TextureId = TextureIds[LOADING_TEXTURE_LOA1];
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
        cAppMan::TheAppMan->GraphicsMan->SetNewTextureData(Pictures[kFEPicture_TrickBookPortrait].TextureId, shape);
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
        { kFEPicture_ProfileBiography, "rpb1" },
        { kFEPicture_ProfileStatus, "rpb2" },
        { kFEPicture_ProfileBests, "rpb3" },
        { kFEPicture_ProfileInterview, "rpb4" },
    };
    int used = 0;
    for (int i = 0; i < 4; i++) {
        int index = kFEPicture_FirstTrick + used;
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
        { kFEPicture_DVDEddie, "dved" },
        { kFEPicture_DVDLuther, "dvlu" },
        { kFEPicture_DVDMac, "dvmc" },
        { kFEPicture_DVDMoby, "dvmo" },
        { kFEPicture_DVDZoe, "dvzo" },
        { kFEPicture_DVDElise, "dvel" },
        { kFEPicture_DVDPsymon, "dvps" },
        { kFEPicture_DVDSeeiah, "dvse" },
        { kFEPicture_DVDBrodi, "dvbr" },
        { kFEPicture_DVDMarisol, "dvma" },
        { kFEPicture_DVDSSX, "dssx" },
        { kFEPicture_DVDTracks, "dtra" },
        { kFEPicture_DVDTricks, "dtrk" },
        { kFEPicture_DVDCharacters, "dcha" },
        { kFEPicture_DVDVoices, "dvoi" },
        { kFEPicture_DVDMusic, "dmus" },
        { kFEPicture_DVDAudio, "daud" },
        { kFEPicture_DVDJukebox, "djuk" },
        { kFEPicture_DVDDemos, "ddem" },
    };
    int used = 0;
    for (int i = 0; i < 19; i++) {
        int index = kFEPicture_FirstTrick + used;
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
        if (status != kAsyncFile_Done) {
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
    return &Pictures[kFEPicture_FirstTrick + index];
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
    // The texels don't matter: a texture loaded later takes the place.
    char* data = new ("dummy", MEMF_FROMTOP) char[128 * 128];
    for (int i = 0; i < NUM_SPARE_PICTURES; i++) {
        SparePictures[i].TextureId =
            cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 0, GM_TEXEL_INDEX8,
                GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    }
    Pictures[kFEPicture_TrickBookPortrait].TextureId =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(data, "plr", 128, 128, 0, GM_TEXEL_INDEX8,
            GM_CLUT_ARGB8888, data, GM_TEXTYPE_DYNAMIC);
    delete[] data;
}
#endif

INCLUDE_ASM("render/pictureman", _GLOBAL_$I$setFrontEndPictures__11cPictureManPv);

INCLUDE_ASM("render/pictureman", func_001FA0C8);
