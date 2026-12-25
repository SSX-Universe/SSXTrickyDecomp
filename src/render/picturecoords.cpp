#include "common.h"
#ifdef SKIP_ASM
#include "render/pictureman.h"
#include "ui/overlaypictures.h"
#include "fe/fe3dpictures.h"

// The places of the pictures in their textures: size, then the coordinates of two corners in texels of a 256 x 256 texture. A
// swapped pair mirrors the picture. The texture ids stay -1 until setFrontEndPictures and its neighbours load the
// files.
#endif

INCLUDE_ASM("render/picturecoords", clearPictures__11cPictureMan);
#ifdef SKIP_ASM
void cPictureMan::clearPictures()
{
    for (int i = 0; i < NUM_PICTURES; i++) {
        Pictures[i].TextureId = -1;
    }
    for (int i = 0; i < MAX_PICTURE_TEXTURES; i++) {
        TextureIds[i] = -1;
    }
    SparePictures = 0;
}
#endif

// Descriptive name: a picture's width and height, and its top, left, right and bottom edge in a texture of that size.
#define PLACE_PICTURE(index, width, height, size, top, left, right, bottom) \
    Pictures[index] = tOverlayPicture(-1, width, height, top / size, left / size, right / size, bottom / size)

INCLUDE_ASM("render/picturecoords", placeFrontEndPictures__11cPictureMan);
#ifdef SKIP_ASM
// The pictures of the menus.
void cPictureMan::placeFrontEndPictures()
{
    PLACE_PICTURE(3, 24.0f, 29.0f, 256.0f, 140.5f, 170.5f, 193.5f, 168.5f);
    PLACE_PICTURE(4, 24.0f, 29.0f, 256.0f, 140.5f, 193.5f, 170.5f, 168.5f);
    PLACE_PICTURE(kFEPicture_TopPanelEdgeLeft, 256.0f, 40.0f, 256.0f, 48.5f, 0.5f, 255.5f, 87.5f);
    PLACE_PICTURE(kFEPicture_TopPanelEdgeRight, 256.0f, 40.0f, 256.0f, 48.5f, 255.5f, 0.5f, 87.5f);
    PLACE_PICTURE(kFEPicture_BottomPanelEdgeLeft, 256.0f, 40.0f, 256.0f, 87.5f, 0.5f, 255.5f, 48.5f);
    PLACE_PICTURE(kFEPicture_BottomPanelEdgeRight, 256.0f, 40.0f, 256.0f, 87.5f, 255.5f, 0.5f, 48.5f);
    PLACE_PICTURE(9, 256.0f, 9.0f, 256.0f, 0.5f, 0.5f, 255.5f, 8.5f);
    PLACE_PICTURE(10, 256.0f, 9.0f, 256.0f, 0.5f, 255.5f, 0.5f, 8.5f);
    PLACE_PICTURE(kFEPicture_BottomPanelLeft, 256.0f, 9.0f, 256.0f, 8.5f, 0.5f, 255.5f, 0.5f);
    PLACE_PICTURE(kFEPicture_BottomPanelRight, 256.0f, 9.0f, 256.0f, 8.5f, 255.5f, 0.5f, 0.5f);
    PLACE_PICTURE(kFEPicture_TopPanelLeft, 256.0f, 39.0f, 256.0f, 9.5f, 0.5f, 255.5f, 47.5f);
    PLACE_PICTURE(kFEPicture_TopPanelRight, 256.0f, 39.0f, 256.0f, 9.5f, 255.5f, 0.5f, 47.5f);
    PLACE_PICTURE(15, 256.0f, 39.0f, 256.0f, 47.5f, 0.5f, 255.5f, 9.5f);
    PLACE_PICTURE(16, 256.0f, 39.0f, 256.0f, 47.5f, 255.5f, 0.5f, 9.5f);
    PLACE_PICTURE(kFEPicture_TopDialogBottomLeft, 256.0f, 42.0f, 256.0f, 89.5f, 0.5f, 255.5f, 130.5f);
    PLACE_PICTURE(kFEPicture_TopDialogBottomRight, 256.0f, 42.0f, 256.0f, 89.5f, 255.5f, 0.5f, 130.5f);
    PLACE_PICTURE(19, 256.0f, 42.0f, 256.0f, 130.5f, 0.5f, 255.5f, 89.5f);
    PLACE_PICTURE(20, 256.0f, 42.0f, 256.0f, 130.5f, 255.5f, 0.5f, 89.5f);
    PLACE_PICTURE(kFEPicture_DialogBottomLeft, 256.0f, 33.0f, 256.0f, 223.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(kFEPicture_DialogBottomRight, 256.0f, 33.0f, 256.0f, 223.5f, 255.5f, 0.5f, 255.5f);
    PLACE_PICTURE(kFEPicture_DialogTopLeft, 256.0f, 33.0f, 256.0f, 255.5f, 0.5f, 255.5f, 223.5f);
    PLACE_PICTURE(kFEPicture_DialogTopRight, 256.0f, 33.0f, 256.0f, 255.5f, 255.5f, 0.5f, 223.5f);
    PLACE_PICTURE(kFEPicture_OptionBarEmpty, 220.0f, 22.0f, 256.0f, 200.5f, 0.5f, 219.5f, 221.5f);
    PLACE_PICTURE(kFEPicture_OptionBarFilled, 220.0f, 22.0f, 256.0f, 178.5f, 0.5f, 219.5f, 199.5f);
    PLACE_PICTURE(kFEPicture_RankReached, 19.0f, 14.0f, 256.0f, 194.5f, 237.5f, 255.5f, 207.5f);
    PLACE_PICTURE(kFEPicture_Rank, 19.0f, 14.0f, 256.0f, 208.5f, 237.5f, 255.5f, 221.5f);
    PLACE_PICTURE(kFEPicture_BarFilled, 9.0f, 11.0f, 256.0f, 152.5f, 239.5f, 247.5f, 162.5f);
    PLACE_PICTURE(kFEPicture_BarEnd, 7.0f, 11.0f, 256.0f, 152.5f, 249.5f, 255.5f, 162.5f);
    PLACE_PICTURE(kFEPicture_BarEmpty, 1.0f, 11.0f, 256.0f, 152.5f, 248.5f, 248.5f, 162.5f);
    PLACE_PICTURE(kFEPicture_TitleEnd, 29.0f, 40.0f, 256.0f, 138.5f, 139.5f, 167.5f, 177.5f);
    PLACE_PICTURE(kFEPicture_TitleBar, 3.0f, 40.0f, 256.0f, 138.5f, 136.5f, 138.5f, 177.5f);
    PLACE_PICTURE(34, 14.0f, 13.0f, 256.0f, 140.5f, 199.5f, 212.5f, 152.5f);
    PLACE_PICTURE(35, 14.0f, 13.0f, 256.0f, 140.5f, 212.5f, 199.5f, 152.5f);
    PLACE_PICTURE(36, 14.0f, 13.0f, 256.0f, 152.5f, 199.5f, 212.5f, 140.5f);
    PLACE_PICTURE(37, 14.0f, 13.0f, 256.0f, 152.5f, 212.5f, 199.5f, 140.5f);
    PLACE_PICTURE(38, 48.0f, 38.0f, 256.0f, 146.5f, 189.5f, 236.5f, 183.5f);
    PLACE_PICTURE(39, 38.0f, 48.0f, 256.0f, 136.5f, 151.5f, 188.5f, 183.5f);
    PLACE_PICTURE(kFEPicture_ProfileEdge, 13.0f, 30.0f, 256.0f, 163.5f, 243.5f, 255.5f, 192.5f);
    PLACE_PICTURE(kFEPicture_TrickBookFrame, 134.0f, 14.0f, 256.0f, 164.5f, 0.5f, 133.5f, 177.5f);
    PLACE_PICTURE(kFEPicture_LetterCursor, 25.0f, 20.0f, 256.0f, 140.5f, 29.5f, 53.5f, 159.5f);
    PLACE_PICTURE(kFEPicture_TrickNameBack, 97.0f, 33.0f, 256.0f, 0.5f, 144.5f, 240.5f, 32.5f);
    PLACE_PICTURE(kFEPicture_NameEdge, 6.0f, 23.0f, 256.0f, 139.5f, 18.5f, 23.5f, 161.5f);
    PLACE_PICTURE(45, 18.0f, 18.0f, 256.0f, 142.5f, 238.5f, 255.5f, 159.5f);
    PLACE_PICTURE(kFEPicture_TrickCursor, 67.0f, 50.0f, 256.0f, 131.5f, 84.5f, 150.5f, 180.5f);
    PLACE_PICTURE(kFEPicture_DVDBackground, 256.0f, 256.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(kFEPicture_DVDLogo, 126.0f, 78.0f, 256.0f, 2.5f, 3.5f, 128.5f, 79.5f);
    PLACE_PICTURE(49, 84.0f, 72.0f, 256.0f, 184.5f, 0.5f, 83.5f, 255.5f);
    PLACE_PICTURE(50, 84.0f, 72.0f, 256.0f, 184.5f, 85.5f, 168.5f, 255.5f);
    PLACE_PICTURE(51, 84.0f, 72.0f, 256.0f, 184.5f, 170.5f, 253.5f, 255.5f);
    PLACE_PICTURE(52, 84.0f, 72.0f, 256.0f, 112.5f, 0.5f, 83.5f, 183.5f);
    PLACE_PICTURE(kFEPicture_DVDArrow, 17.0f, 20.0f, 256.0f, 164.5f, 237.5f, 253.5f, 183.5f);
    PLACE_PICTURE(54, 27.0f, 27.0f, 256.0f, 107.5f, 229.5f, 255.5f, 133.5f);
    PLACE_PICTURE(kFEPicture_DVDPlaying, 32.0f, 30.0f, 256.0f, 70.5f, 213.5f, 244.5f, 99.5f);
    PLACE_PICTURE(kFEPicture_MedalBronze, 40.0f, 30.0f, 256.0f, 101.5f, 84.5f, 123.5f, 130.5f);
    PLACE_PICTURE(kFEPicture_MedalSilver, 40.0f, 30.0f, 256.0f, 101.5f, 164.5f, 203.5f, 130.5f);
    PLACE_PICTURE(kFEPicture_MedalGold, 40.0f, 30.0f, 256.0f, 101.5f, 124.5f, 163.5f, 130.5f);
    PLACE_PICTURE(kFEPicture_DeleteKey, 7.0f, 11.0f, 256.0f, 123.5f, 222.5f, 228.5f, 133.5f);
    PLACE_PICTURE(kFEPicture_TrickBookTile, 65.0f, 54.0f, 256.0f, 44.5f, 143.5f, 207.5f, 97.5f);
    PLACE_PICTURE(kFEPicture_Controller, 256.0f, 177.0f, 256.0f, 0.5f, 0.5f, 255.5f, 176.5f);
    PLACE_PICTURE(62, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(63, 255.0f, 255.0f, 256.0f, 0.5f, 255.5f, 0.5f, 255.5f);
    PLACE_PICTURE(64, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(65, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(66, 255.0f, 255.0f, 256.0f, 255.5f, 0.5f, 255.5f, 0.5f);
    PLACE_PICTURE(67, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(68, 255.0f, 255.0f, 256.0f, 0.5f, 255.5f, 0.5f, 255.5f);
    PLACE_PICTURE(69, 255.0f, 255.0f, 256.0f, 255.5f, 0.5f, 255.5f, 0.5f);
    PLACE_PICTURE(70, 255.0f, 255.0f, 256.0f, 255.5f, 255.5f, 0.5f, 0.5f);
    PLACE_PICTURE(71, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(72, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(73, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(74, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(75, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(76, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(77, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(78, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(kFEPicture_Circle, 20.0f, 20.0f, 256.0f, 207.5f, 3.5f, 22.5f, 226.5f);
    PLACE_PICTURE(kFEPicture_Triangle, 20.0f, 20.0f, 256.0f, 207.5f, 63.5f, 82.5f, 226.5f);
    PLACE_PICTURE(kFEPicture_Cross, 20.0f, 20.0f, 256.0f, 207.5f, 43.5f, 62.5f, 226.5f);
    PLACE_PICTURE(kFEPicture_Square, 20.0f, 20.0f, 256.0f, 207.5f, 23.5f, 42.5f, 226.5f);
    PLACE_PICTURE(83, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(84, 255.0f, 255.0f, 256.0f, 0.5f, 255.5f, 0.5f, 255.5f);
    PLACE_PICTURE(85, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(86, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(87, 255.0f, 255.0f, 256.0f, 255.5f, 0.5f, 255.5f, 0.5f);
    PLACE_PICTURE(88, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(89, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(90, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(91, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(92, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(93, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(94, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(95, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(96, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(97, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(98, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(99, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(100, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    PLACE_PICTURE(101, 255.0f, 255.0f, 256.0f, 255.5f, 0.5f, 255.5f, 0.5f);
    PLACE_PICTURE(102, 255.0f, 255.0f, 256.0f, 0.5f, 255.5f, 0.5f, 255.5f);
    PLACE_PICTURE(103, 255.0f, 255.0f, 256.0f, 0.5f, 0.5f, 255.5f, 255.5f);
    Pictures[kFEPicture_TrickVideo] = tOverlayPicture(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    SparePictures = &Pictures[kFEPicture_FirstTrick];
    for (int i = 0; i < NUM_SPARE_PICTURES; i++) {
        SparePictures[i] = tOverlayPicture(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    Pictures[kFEPicture_TrickBookPortrait] = tOverlayPicture(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    PLACE_PICTURE(kFEPicture_DVDSSX, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDTracks, 128.0f, 115.0f, 256.0f, 1.0f, 1.0f, 255.0f, 229.0f);
    PLACE_PICTURE(kFEPicture_DVDTricks, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDCharacters, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDVoices, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDMusic, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDAudio, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDJukebox, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDDemos, 128.0f, 113.0f, 256.0f, 1.0f, 1.0f, 255.0f, 225.0f);
    PLACE_PICTURE(kFEPicture_DVDEddie, 128.0f, 128.0f, 256.0f, 1.0f, 1.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDLuther, 128.0f, 124.0f, 256.0f, 9.0f, 1.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDMac, 128.0f, 127.0f, 256.0f, 3.0f, 1.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDMoby, 128.0f, 127.0f, 256.0f, 3.0f, 1.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDZoe, 120.0f, 124.0f, 256.0f, 9.0f, 17.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDElise, 123.0f, 125.0f, 256.0f, 7.0f, 11.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDPsymon, 128.0f, 128.0f, 256.0f, 1.0f, 1.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDSeeiah, 128.0f, 124.0f, 256.0f, 9.0f, 1.0f, 255.0f, 255.0f);
    PLACE_PICTURE(kFEPicture_DVDBrodi, 129.0f, 128.0f, 256.0f, 3.0f, 1.0f, 257.0f, 257.0f);
    PLACE_PICTURE(kFEPicture_DVDMarisol, 123.0f, 126.0f, 256.0f, 5.0f, 11.0f, 255.0f, 255.0f);
}
#endif

INCLUDE_ASM("render/picturecoords", placeOverlayPictures__11cPictureMan);
#ifdef SKIP_ASM
// The pictures of the race display.
void cPictureMan::placeOverlayPictures()
{
    PLACE_PICTURE(0, 25.0f, 28.0f, 256.0f, 182.5f, 179.5f, 203.5f, 209.5f);
    PLACE_PICTURE(PICTURE_PLAYER_RIGHT, 25.0f, 26.0f, 256.0f, 0.5f, 101.5f, 125.5f, 25.5f);
    PLACE_PICTURE(PICTURE_PROGRESS_BAR_LEFT, 25.0f, 28.0f, 256.0f, 25.5f, 101.5f, 125.5f, 52.5f);
    PLACE_PICTURE(PICTURE_PROGRESS_BAR, 25.0f, 25.0f, 256.0f, 1.5f, 75.5f, 99.5f, 25.5f);
    PLACE_PICTURE(PICTURE_PLAYER_LEFT, 25.0f, 26.0f, 256.0f, 25.5f, 75.5f, 99.5f, 50.5f);
    PLACE_PICTURE(PICTURE_RIDER_RIGHT, 20.0f, 20.0f, 256.0f, 18.5f, 130.5f, 149.5f, 37.5f);
    PLACE_PICTURE(PICTURE_RIDER_LEFT, 20.0f, 20.0f, 256.0f, 18.5f, 149.5f, 130.5f, 37.5f);
    PLACE_PICTURE(PICTURE_FINISH, 19.0f, 8.0f, 256.0f, 39.5f, 129.5f, 147.5f, 46.5f);
    PLACE_PICTURE(PICTURE_CHECKPOINT, 18.0f, 8.0f, 256.0f, 47.5f, 130.5f, 147.5f, 54.5f);
    PLACE_PICTURE(PICTURE_PROGRESS_END, 30.0f, 24.0f, 256.0f, 203.5f, 51.5f, 80.5f, 226.5f);
    PLACE_PICTURE(PICTURE_PROGRESS_MIDDLE, 10.0f, 1.0f, 256.0f, 83.5f, 120.5f, 129.5f, 83.5f);
    PLACE_PICTURE(11, 26.0f, 25.0f, 256.0f, 57.5f, 103.5f, 128.5f, 81.5f);
    PLACE_PICTURE(12, 14.0f, 14.0f, 256.0f, 69.5f, 133.5f, 146.5f, 82.5f);
    PLACE_PICTURE(PICTURE_SPARK_0, 38.0f, 27.0f, 256.0f, 87.5f, 74.5f, 111.5f, 113.5f);
    PLACE_PICTURE(PICTURE_SPARK_1, 21.0f, 27.0f, 256.0f, 47.5f, 149.5f, 169.5f, 73.5f);
    PLACE_PICTURE(PICTURE_SPARK_2, 20.0f, 28.0f, 256.0f, 19.5f, 150.5f, 169.5f, 46.5f);
    PLACE_PICTURE(PICTURE_SPARK_3, 23.0f, 28.0f, 256.0f, 86.5f, 115.5f, 137.5f, 113.5f);
    PLACE_PICTURE(PICTURE_SPARK_4, 27.0f, 22.0f, 256.0f, 91.5f, 142.5f, 168.5f, 112.5f);
    PLACE_PICTURE(PICTURE_METER_RED, 49.0f, 12.0f, 256.0f, 208.5f, 0.5f, 48.5f, 219.5f);
    PLACE_PICTURE(PICTURE_METER_ORANGE, 49.0f, 12.0f, 256.0f, 220.5f, 0.5f, 48.5f, 231.5f);
    PLACE_PICTURE(PICTURE_METER_YELLOW, 49.0f, 12.0f, 256.0f, 232.5f, 0.5f, 48.5f, 243.5f);
    PLACE_PICTURE(PICTURE_METER_EMPTY, 49.0f, 12.0f, 256.0f, 244.5f, 0.5f, 48.5f, 255.5f);
    PLACE_PICTURE(22, 22.0f, 18.0f, 256.0f, 114.5f, 74.5f, 95.5f, 131.5f);
    PLACE_PICTURE(PICTURE_METER_FRAME, 5.0f, 1.0f, 256.0f, 83.5f, 111.5f, 115.5f, 83.5f);
    PLACE_PICTURE(PICTURE_FAKIE, 22.0f, 18.0f, 256.0f, 92.5f, 208.5f, 229.5f, 109.5f);
    PLACE_PICTURE(PICTURE_LETTER_T_OFF, 39.0f, 27.0f, 256.0f, 229.5f, 49.5f, 87.5f, 255.5f);
    PLACE_PICTURE(PICTURE_LETTER_R_OFF, 22.0f, 29.0f, 256.0f, 227.5f, 88.5f, 109.5f, 255.5f);
    PLACE_PICTURE(PICTURE_LETTER_I_OFF, 19.0f, 33.0f, 256.0f, 223.5f, 111.5f, 129.5f, 255.5f);
    PLACE_PICTURE(PICTURE_LETTER_C_OFF, 21.0f, 24.0f, 256.0f, 203.5f, 90.5f, 110.5f, 226.5f);
    PLACE_PICTURE(PICTURE_LETTER_K_OFF, 28.0f, 36.0f, 256.0f, 220.5f, 133.5f, 160.5f, 255.5f);
    PLACE_PICTURE(PICTURE_LETTER_Y_OFF, 32.0f, 36.0f, 256.0f, 219.5f, 165.5f, 196.5f, 254.5f);
    PLACE_PICTURE(PICTURE_LETTER_T, 38.0f, 25.0f, 256.0f, 187.5f, 0.5f, 37.5f, 211.5f);
    PLACE_PICTURE(PICTURE_LETTER_R, 21.0f, 28.0f, 256.0f, 185.5f, 39.5f, 59.5f, 212.5f);
    PLACE_PICTURE(PICTURE_LETTER_I, 19.0f, 32.0f, 256.0f, 187.5f, 226.5f, 244.5f, 218.5f);
    PLACE_PICTURE(PICTURE_LETTER_C, 20.0f, 24.0f, 256.0f, 188.5f, 73.5f, 92.5f, 211.5f);
    PLACE_PICTURE(PICTURE_LETTER_K, 30.0f, 36.0f, 256.0f, 176.5f, 135.5f, 164.5f, 211.5f);
    PLACE_PICTURE(PICTURE_LETTER_Y, 32.0f, 31.0f, 256.0f, 224.5f, 224.5f, 255.5f, 254.5f);
    PLACE_PICTURE(PICTURE_UBER_ICON, 35.0f, 32.0f, 256.0f, 134.5f, 137.5f, 171.5f, 165.5f);
    PLACE_PICTURE(PICTURE_UBER_ICON_OFF, 35.0f, 32.0f, 256.0f, 221.5f, 201.5f, 235.5f, 252.5f);
    PLACE_PICTURE(PICTURE_MEDAL_BRONZE, 74.0f, 56.0f, 256.0f, 112.5f, 0.5f, 73.5f, 167.5f);
    PLACE_PICTURE(PICTURE_MEDAL_SILVER, 74.0f, 56.0f, 256.0f, 56.5f, 0.5f, 73.5f, 111.5f);
    PLACE_PICTURE(PICTURE_MEDAL_GOLD, 74.0f, 56.0f, 256.0f, 0.5f, 0.5f, 73.5f, 55.5f);
    PLACE_PICTURE(PICTURE_BOX_FILLING, 1.0f, 31.0f, 256.0f, 219.5f, 245.5f, 245.5f, 249.5f);
    PLACE_PICTURE(PICTURE_ARROW_LEFT, 17.0f, 20.0f, 256.0f, 92.5f, 197.5f, 181.5f, 111.5f);
    PLACE_PICTURE(PICTURE_ARROW_RIGHT, 17.0f, 20.0f, 256.0f, 92.5f, 181.5f, 197.5f, 111.5f);
    PLACE_PICTURE(45, 32.0f, 17.0f, 256.0f, 0.5f, 131.5f, 162.5f, 16.5f);
    PLACE_PICTURE(PICTURE_MULTIPLIER, 25.0f, 28.0f, 256.0f, 182.5f, 179.5f, 203.5f, 209.5f);
    PLACE_PICTURE(PICTURE_ARROWS, 32.0f, 17.0f, 256.0f, 0.5f, 131.5f, 162.5f, 16.5f);
    PLACE_PICTURE(48, 4.0f, 1.0f, 256.0f, 83.5f, 116.5f, 119.5f, 83.5f);
    PLACE_PICTURE(49, 7.0f, 11.0f, 256.0f, 56.5f, 141.5f, 147.5f, 66.5f);
    PLACE_PICTURE(PICTURE_NAME_CURSOR, 7.0f, 11.0f, 256.0f, 56.5f, 133.5f, 139.5f, 66.5f);
    PLACE_PICTURE(51, 10.0f, 6.0f, 256.0f, 78.5f, 88.5f, 97.5f, 83.5f);
    PLACE_PICTURE(52, 10.0f, 7.0f, 256.0f, 77.5f, 75.5f, 84.5f, 83.5f);
    PLACE_PICTURE(PICTURE_TRICK_GOAL, 80.0f, 61.0f, 256.0f, 10.5f, 175.5f, 254.5f, 70.5f);
    PLACE_PICTURE(PICTURE_LETTER_CURSOR, 25.0f, 20.0f, 256.0f, 57.5f, 75.5f, 99.5f, 76.5f);
    PLACE_PICTURE(PICTURE_PANEL_CORNER, 256.0f, 33.0f, 256.0f, 170.5f, 0.5f, 255.5f, 202.5f);
    PLACE_PICTURE(PICTURE_NUMBER_BOX_LEFT, 25.0f, 56.0f, 256.0f, 178.5f, 244.5f, 220.5f, 123.5f);
    PLACE_PICTURE(PICTURE_NUMBER_BOX_RIGHT, 25.0f, 56.0f, 256.0f, 123.5f, 220.5f, 244.5f, 178.5f);
    PLACE_PICTURE(PICTURE_NUMBER_BOX_MIDDLE, 4.0f, 56.0f, 256.0f, 123.5f, 216.5f, 219.5f, 178.5f);
    PLACE_PICTURE(59, 25.0f, 56.0f, 256.0f, 178.5f, 212.5f, 188.5f, 123.5f);
    PLACE_PICTURE(60, 25.0f, 56.0f, 256.0f, 123.5f, 188.5f, 212.5f, 178.5f);
    PLACE_PICTURE(61, 4.0f, 56.0f, 256.0f, 123.5f, 184.5f, 187.5f, 178.5f);
    PLACE_PICTURE(PICTURE_TITLE_LEFT, 82.0f, 54.0f, 256.0f, 114.5f, 98.5f, 179.5f, 167.5f);
    PLACE_PICTURE(PICTURE_TITLE_MIDDLE, 1.0f, 54.0f, 256.0f, 114.5f, 180.5f, 180.5f, 167.5f);
    PLACE_PICTURE(PICTURE_TITLE_RIGHT, 75.0f, 54.0f, 256.0f, 114.5f, 181.5f, 255.5f, 167.5f);
    PLACE_PICTURE(65, 1.0f, 20.0f, 256.0f, 148.5f, 97.5f, 97.5f, 167.5f);
    PLACE_PICTURE(66, 9.0f, 11.0f, 256.0f, 99.5f, 232.5f, 240.5f, 109.5f);
    PLACE_PICTURE(67, 7.0f, 11.0f, 256.0f, 99.5f, 242.5f, 248.5f, 109.5f);
    PLACE_PICTURE(68, 1.0f, 11.0f, 256.0f, 99.5f, 241.5f, 241.5f, 109.5f);
    PLACE_PICTURE(PICTURE_GARIBALDI, 61.0f, 61.0f, 256.0f, 0.5f, 0.5f, 60.5f, 60.5f);
    PLACE_PICTURE(PICTURE_SNOWDREAM, 61.0f, 61.0f, 256.0f, 0.5f, 63.5f, 123.5f, 60.5f);
    PLACE_PICTURE(PICTURE_ELYSIUM_ALPS, 61.0f, 61.0f, 256.0f, 0.5f, 126.5f, 186.5f, 60.5f);
    PLACE_PICTURE(PICTURE_MESABLANCA, 61.0f, 60.0f, 256.0f, 62.5f, 0.5f, 60.5f, 121.5f);
    PLACE_PICTURE(PICTURE_MERQURY_CITY, 61.0f, 60.0f, 256.0f, 0.5f, 190.5f, 250.5f, 59.5f);
    PLACE_PICTURE(PICTURE_ALOHA_ICE_JAM, 61.0f, 61.0f, 256.0f, 61.5f, 125.5f, 185.5f, 121.5f);
    PLACE_PICTURE(PICTURE_PIPEDREAM, 60.0f, 60.0f, 256.0f, 125.5f, 1.5f, 60.5f, 184.5f);
    PLACE_PICTURE(PICTURE_UNTRACKED, 61.0f, 61.0f, 256.0f, 124.5f, 64.5f, 124.5f, 184.5f);
    PLACE_PICTURE(PICTURE_TOKYO_MEGAPLEX, 61.0f, 62.0f, 256.0f, 61.5f, 63.5f, 123.5f, 122.5f);
    PLACE_PICTURE(PICTURE_BIG_AIR_DOME, 61.0f, 61.0f, 256.0f, 0.5f, 63.5f, 123.5f, 60.5f);
    PLACE_PICTURE(PICTURE_TRICK_TUTORIAL, 61.0f, 61.0f, 256.0f, 0.5f, 63.5f, 123.5f, 60.5f);
    PLACE_PICTURE(PICTURE_ALASKA, 61.0f, 61.0f, 256.0f, 62.5f, 188.5f, 248.5f, 122.5f);
    PLACE_PICTURE(81, 61.0f, 61.0f, 256.0f, 0.5f, 63.5f, 123.5f, 60.5f);
    PLACE_PICTURE(82, 6.0f, 6.0f, 256.0f, 95.5f, 255.5f, 250.5f, 90.5f);
    PLACE_PICTURE(83, 6.0f, 6.0f, 256.0f, 95.5f, 250.5f, 255.5f, 90.5f);
    PLACE_PICTURE(84, 6.0f, 6.0f, 256.0f, 90.5f, 255.5f, 250.5f, 95.5f);
    PLACE_PICTURE(85, 6.0f, 6.0f, 256.0f, 90.5f, 250.5f, 255.5f, 95.5f);
    PLACE_PICTURE(PICTURE_BAR_EMPTY, 220.0f, 22.0f, 256.0f, 234.5f, 0.5f, 219.5f, 255.5f);
    PLACE_PICTURE(PICTURE_BAR_FILLED, 220.0f, 22.0f, 256.0f, 212.5f, 0.5f, 219.5f, 233.5f);
    PLACE_PICTURE(PICTURE_SHOWOFF_COURSE, 62.0f, 54.0f, 256.0f, 0.5f, 0.5f, 61.5f, 53.5f);
    PLACE_PICTURE(PICTURE_SSX_COURSE, 62.0f, 54.0f, 256.0f, 0.5f, 65.5f, 126.5f, 53.5f);
    PLACE_PICTURE(PICTURE_CHARACTER, 62.0f, 54.0f, 256.0f, 57.5f, 65.5f, 126.5f, 110.5f);
    PLACE_PICTURE(PICTURE_BOARD, 62.0f, 54.0f, 256.0f, 57.5f, 0.5f, 61.5f, 110.5f);
    PLACE_PICTURE(PICTURE_OUTFIT, 62.0f, 54.0f, 256.0f, 0.5f, 193.5f, 254.5f, 53.5f);
    PLACE_PICTURE(PICTURE_STATUS_LEVEL, 62.0f, 54.0f, 256.0f, 0.5f, 129.5f, 190.5f, 53.5f);
    PLACE_PICTURE(PICTURE_TRICK_BOOK, 62.0f, 53.0f, 256.0f, 58.5f, 129.5f, 190.5f, 110.5f);
    PLACE_PICTURE(PICTURE_TRICK_BOOK_COMPLETED, 62.0f, 54.0f, 256.0f, 58.5f, 193.5f, 254.5f, 111.5f);
    PLACE_PICTURE(96, 254.0f, 134.0f, 256.0f, 0.5f, 2.5f, 255.5f, 133.5f);
    PLACE_PICTURE(PICTURE_DPAD, 35.0f, 35.0f, 256.0f, 193.5f, 0.5f, 34.5f, 227.5f);
    PLACE_PICTURE(PICTURE_DPAD_LEFT, 13.0f, 13.0f, 256.0f, 180.5f, 144.5f, 132.5f, 192.5f);
    PLACE_PICTURE(PICTURE_DPAD_RIGHT, 13.0f, 13.0f, 256.0f, 180.5f, 132.5f, 144.5f, 192.5f);
    PLACE_PICTURE(PICTURE_DPAD_UP, 12.0f, 14.0f, 256.0f, 179.5f, 117.5f, 128.5f, 192.5f);
    PLACE_PICTURE(PICTURE_DPAD_DOWN, 12.0f, 14.0f, 256.0f, 192.5f, 117.5f, 128.5f, 179.5f);
    PLACE_PICTURE(102, 24.0f, 35.0f, 256.0f, 193.5f, 36.5f, 59.5f, 227.5f);
    PLACE_PICTURE(103, 24.0f, 35.0f, 256.0f, 193.5f, 59.5f, 36.5f, 227.5f);
    PLACE_PICTURE(104, 24.0f, 35.0f, 256.0f, 227.5f, 36.5f, 59.5f, 193.5f);
    PLACE_PICTURE(105, 24.0f, 35.0f, 256.0f, 227.5f, 59.5f, 36.5f, 193.5f);
    PLACE_PICTURE(PICTURE_SELECT, 15.0f, 10.0f, 256.0f, 193.5f, 163.5f, 177.5f, 202.5f);
    PLACE_PICTURE(PICTURE_START, 17.0f, 12.0f, 256.0f, 196.5f, 144.5f, 160.5f, 207.5f);
    PLACE_PICTURE(PICTURE_STICK, 35.0f, 35.0f, 256.0f, 155.5f, 82.5f, 116.5f, 189.5f);
    PLACE_PICTURE(109, 35.0f, 35.0f, 256.0f, 155.5f, 82.5f, 116.5f, 189.5f);
    PLACE_PICTURE(PICTURE_LSHIFT, 28.0f, 15.0f, 256.0f, 152.5f, 200.5f, 227.5f, 166.5f);
    PLACE_PICTURE(PICTURE_LSHIFT2, 28.0f, 32.0f, 256.0f, 167.5f, 200.5f, 227.5f, 198.5f);
    PLACE_PICTURE(PICTURE_RSHIFT, 28.0f, 15.0f, 256.0f, 152.5f, 228.5f, 255.5f, 166.5f);
    PLACE_PICTURE(PICTURE_RSHIFT2, 28.0f, 32.0f, 256.0f, 167.5f, 228.5f, 255.5f, 198.5f);
    PLACE_PICTURE(PICTURE_CIRCLE, 20.0f, 20.0f, 256.0f, 152.5f, 120.5f, 139.5f, 171.5f);
    PLACE_PICTURE(PICTURE_TRIANGLE, 20.0f, 20.0f, 256.0f, 152.5f, 180.5f, 199.5f, 171.5f);
    PLACE_PICTURE(PICTURE_X, 20.0f, 20.0f, 256.0f, 152.5f, 160.5f, 179.5f, 171.5f);
    PLACE_PICTURE(PICTURE_SQUARE, 20.0f, 20.0f, 256.0f, 152.5f, 140.5f, 159.5f, 171.5f);
    PLACE_PICTURE(118, 34.0f, 34.0f, 256.0f, 155.5f, 4.5f, 37.5f, 188.5f);
    PLACE_PICTURE(119, 19.0f, 16.0f, 256.0f, 194.5f, 116.5f, 98.5f, 209.5f);
    PLACE_PICTURE(120, 19.0f, 16.0f, 256.0f, 194.5f, 98.5f, 116.5f, 209.5f);
    PLACE_PICTURE(121, 16.0f, 19.0f, 256.0f, 192.5f, 78.5f, 93.5f, 210.5f);
    PLACE_PICTURE(122, 16.0f, 19.0f, 256.0f, 210.5f, 78.5f, 93.5f, 192.5f);
    PLACE_PICTURE(123, 16.0f, 11.0f, 256.0f, 182.5f, 162.5f, 177.5f, 192.5f);
    PLACE_PICTURE(124, 16.0f, 12.0f, 256.0f, 181.5f, 145.5f, 160.5f, 192.5f);
    PLACE_PICTURE(125, 34.0f, 34.0f, 256.0f, 155.5f, 4.5f, 37.5f, 188.5f);
    PLACE_PICTURE(126, 34.0f, 34.0f, 256.0f, 155.5f, 4.5f, 37.5f, 188.5f);
    PLACE_PICTURE(127, 30.0f, 8.0f, 256.0f, 213.5f, 255.5f, 226.5f, 220.5f);
    PLACE_PICTURE(128, 33.0f, 10.0f, 256.0f, 200.5f, 255.5f, 223.5f, 209.5f);
    PLACE_PICTURE(129, 30.0f, 8.0f, 256.0f, 213.5f, 226.5f, 255.5f, 220.5f);
    PLACE_PICTURE(130, 33.0f, 10.0f, 256.0f, 200.5f, 223.5f, 255.5f, 209.5f);
    PLACE_PICTURE(131, 19.0f, 19.0f, 256.0f, 174.5f, 180.5f, 198.5f, 192.5f);
    PLACE_PICTURE(132, 19.0f, 19.0f, 256.0f, 174.5f, 180.5f, 198.5f, 192.5f);
    PLACE_PICTURE(133, 19.0f, 19.0f, 256.0f, 174.5f, 180.5f, 198.5f, 192.5f);
    PLACE_PICTURE(134, 19.0f, 19.0f, 256.0f, 174.5f, 180.5f, 198.5f, 192.5f);
    PLACE_PICTURE(135, 34.0f, 34.0f, 256.0f, 156.5f, 43.5f, 76.5f, 189.5f);
    PLACE_PICTURE(136, 34.0f, 34.0f, 256.0f, 189.5f, 43.5f, 76.5f, 156.5f);
    PLACE_PICTURE(137, 34.0f, 34.0f, 256.0f, 155.5f, 37.5f, 4.5f, 188.5f);
    PLACE_PICTURE(138, 34.0f, 34.0f, 256.0f, 155.5f, 4.5f, 37.5f, 188.5f);
    SparePictures = 0;
}
#endif

INCLUDE_ASM("render/picturecoords", placeLoadingPictures__11cPictureMan);
#ifdef SKIP_ASM
// The pictures of the loading screens.
void cPictureMan::placeLoadingPictures()
{
    PLACE_PICTURE(0, 178.0f, 114.0f, 256.0f, 0.5f, 0.5f, 177.5f, 113.5f);
    PLACE_PICTURE(1, 159.0f, 63.0f, 256.0f, 193.5f, 66.5f, 224.5f, 255.5f);
    PLACE_PICTURE(2, 33.0f, 31.0f, 256.0f, 5.5f, 220.5f, 252.5f, 35.5f);
    PLACE_PICTURE(3, 65.0f, 107.0f, 256.0f, 149.5f, 0.5f, 64.5f, 255.5f);
    PLACE_PICTURE(4, 19.0f, 20.0f, 256.0f, 154.5f, 122.5f, 140.5f, 173.5f);
    PLACE_PICTURE(5, 23.0f, 25.0f, 256.0f, 153.5f, 77.5f, 99.5f, 177.5f);
    PLACE_PICTURE(6, 39.0f, 27.0f, 256.0f, 161.5f, 6.5f, 44.5f, 187.5f);
    PLACE_PICTURE(7, 31.0f, 28.0f, 256.0f, 158.5f, 56.5f, 86.5f, 185.5f);
    PLACE_PICTURE(8, 41.0f, 28.0f, 256.0f, 161.5f, 98.5f, 138.5f, 188.5f);
    PLACE_PICTURE(9, 44.0f, 25.0f, 256.0f, 162.5f, 154.5f, 197.5f, 186.5f);
    PLACE_PICTURE(10, 33.0f, 45.0f, 256.0f, 153.5f, 209.5f, 241.5f, 197.5f);
    PLACE_PICTURE(11, 26.0f, 39.0f, 256.0f, 192.5f, 11.5f, 36.5f, 230.5f);
    PLACE_PICTURE(12, 39.0f, 48.0f, 256.0f, 194.5f, 54.5f, 92.5f, 241.5f);
    PLACE_PICTURE(13, 40.0f, 50.0f, 256.0f, 195.5f, 106.5f, 145.5f, 244.5f);
    PLACE_PICTURE(14, 47.0f, 49.0f, 256.0f, 203.5f, 152.5f, 198.5f, 251.5f);
    PLACE_PICTURE(15, 34.0f, 44.0f, 256.0f, 205.5f, 209.5f, 242.5f, 248.5f);
    PLACE_PICTURE(16, 256.0f, 154.0f, 256.0f, 2.5f, 1.5f, 256.5f, 155.5f);
    PLACE_PICTURE(17, 9.0f, 11.0f, 256.0f, 152.5f, 239.5f, 247.5f, 162.5f);
    PLACE_PICTURE(18, 1.0f, 11.0f, 256.0f, 152.5f, 248.5f, 248.5f, 162.5f);
    PLACE_PICTURE(19, 7.0f, 11.0f, 256.0f, 152.5f, 249.5f, 255.5f, 162.5f);
    PLACE_PICTURE(20, 256.0f, 186.0f, 256.0f, 0.5f, 0.5f, 255.5f, 185.5f);
    PLACE_PICTURE(21, 38.0f, 48.0f, 256.0f, 136.5f, 147.5f, 184.5f, 183.5f);
    PLACE_PICTURE(22, 48.0f, 38.0f, 256.0f, 142.5f, 185.5f, 232.5f, 179.5f);
    PLACE_PICTURE(23, 24.0f, 24.0f, 256.0f, 114.5f, 225.5f, 248.5f, 137.5f);
    PLACE_PICTURE(24, 24.0f, 24.0f, 256.0f, 114.5f, 198.5f, 221.5f, 137.5f);
    PLACE_PICTURE(25, 9.0f, 11.0f, 256.0f, 152.5f, 247.5f, 239.5f, 162.5f);
    PLACE_PICTURE(26, 1.0f, 11.0f, 256.0f, 152.5f, 248.5f, 248.5f, 162.5f);
    PLACE_PICTURE(27, 7.0f, 11.0f, 256.0f, 152.5f, 255.5f, 249.5f, 162.5f);
    SparePictures = 0;
}
#endif
