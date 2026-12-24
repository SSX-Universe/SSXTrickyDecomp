#include "common.h"
#ifdef SKIP_ASM
#include "render/pictureman.h"

// The places of the pictures in their textures: size, then the coordinates of two corners in texels of a 256 x 256 texture. A
// swapped pair mirrors the picture. The texture ids stay -1 until setFrontEndPictures and its neighbours load the
// files.
#endif

INCLUDE_ASM("render/picturecoords", clearPictures__11cPictureMan);
#ifdef SKIP_ASM
void cPictureMan::clearPictures()
{
    for (int i = 0; i < 200; i++) {
        Pictures[i].TextureId = -1;
    }
    for (int i = 0; i < 10; i++) {
        TextureIds[i] = -1;
    }
    SparePictures = 0;
}
#endif

INCLUDE_ASM("render/picturecoords", placeFrontEndPictures__11cPictureMan);
#ifdef SKIP_ASM
// The pictures of the menus.
void cPictureMan::placeFrontEndPictures()
{
    Pictures[3] = tOverlayPicture(-1, 24.0f, 29.0f, 140.5f / 256.0f, 170.5f / 256.0f, 193.5f / 256.0f, 168.5f / 256.0f);
    Pictures[4] = tOverlayPicture(-1, 24.0f, 29.0f, 140.5f / 256.0f, 193.5f / 256.0f, 170.5f / 256.0f, 168.5f / 256.0f);
    Pictures[5] = tOverlayPicture(-1, 256.0f, 40.0f, 48.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 87.5f / 256.0f);
    Pictures[6] = tOverlayPicture(-1, 256.0f, 40.0f, 48.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 87.5f / 256.0f);
    Pictures[7] = tOverlayPicture(-1, 256.0f, 40.0f, 87.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 48.5f / 256.0f);
    Pictures[8] = tOverlayPicture(-1, 256.0f, 40.0f, 87.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f);
    Pictures[9] = tOverlayPicture(-1, 256.0f, 9.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 8.5f / 256.0f);
    Pictures[10] = tOverlayPicture(-1, 256.0f, 9.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 8.5f / 256.0f);
    Pictures[11] = tOverlayPicture(-1, 256.0f, 9.0f, 8.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Pictures[12] = tOverlayPicture(-1, 256.0f, 9.0f, 8.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 0.5f / 256.0f);
    Pictures[13] = tOverlayPicture(-1, 256.0f, 39.0f, 9.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 47.5f / 256.0f);
    Pictures[14] = tOverlayPicture(-1, 256.0f, 39.0f, 9.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 47.5f / 256.0f);
    Pictures[15] = tOverlayPicture(-1, 256.0f, 39.0f, 47.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 9.5f / 256.0f);
    Pictures[16] = tOverlayPicture(-1, 256.0f, 39.0f, 47.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 9.5f / 256.0f);
    Pictures[17] = tOverlayPicture(-1, 256.0f, 42.0f, 89.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 130.5f / 256.0f);
    Pictures[18] = tOverlayPicture(-1, 256.0f, 42.0f, 89.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 130.5f / 256.0f);
    Pictures[19] = tOverlayPicture(-1, 256.0f, 42.0f, 130.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 89.5f / 256.0f);
    Pictures[20] = tOverlayPicture(-1, 256.0f, 42.0f, 130.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 89.5f / 256.0f);
    Pictures[21] = tOverlayPicture(-1, 256.0f, 33.0f, 223.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[22] = tOverlayPicture(-1, 256.0f, 33.0f, 223.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Pictures[23] = tOverlayPicture(-1, 256.0f, 33.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 223.5f / 256.0f);
    Pictures[24] = tOverlayPicture(-1, 256.0f, 33.0f, 255.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 223.5f / 256.0f);
    Pictures[25] = tOverlayPicture(-1, 220.0f, 22.0f, 200.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 221.5f / 256.0f);
    Pictures[26] = tOverlayPicture(-1, 220.0f, 22.0f, 178.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 199.5f / 256.0f);
    Pictures[27] = tOverlayPicture(-1, 19.0f, 14.0f, 194.5f / 256.0f, 237.5f / 256.0f, 255.5f / 256.0f, 207.5f / 256.0f);
    Pictures[28] = tOverlayPicture(-1, 19.0f, 14.0f, 208.5f / 256.0f, 237.5f / 256.0f, 255.5f / 256.0f, 221.5f / 256.0f);
    Pictures[29] = tOverlayPicture(-1, 9.0f, 11.0f, 152.5f / 256.0f, 239.5f / 256.0f, 247.5f / 256.0f, 162.5f / 256.0f);
    Pictures[30] = tOverlayPicture(-1, 7.0f, 11.0f, 152.5f / 256.0f, 249.5f / 256.0f, 255.5f / 256.0f, 162.5f / 256.0f);
    Pictures[31] = tOverlayPicture(-1, 1.0f, 11.0f, 152.5f / 256.0f, 248.5f / 256.0f, 248.5f / 256.0f, 162.5f / 256.0f);
    Pictures[32] = tOverlayPicture(-1, 29.0f, 40.0f, 138.5f / 256.0f, 139.5f / 256.0f, 167.5f / 256.0f, 177.5f / 256.0f);
    Pictures[33] = tOverlayPicture(-1, 3.0f, 40.0f, 138.5f / 256.0f, 136.5f / 256.0f, 138.5f / 256.0f, 177.5f / 256.0f);
    Pictures[34] = tOverlayPicture(-1, 14.0f, 13.0f, 140.5f / 256.0f, 199.5f / 256.0f, 212.5f / 256.0f, 152.5f / 256.0f);
    Pictures[35] = tOverlayPicture(-1, 14.0f, 13.0f, 140.5f / 256.0f, 212.5f / 256.0f, 199.5f / 256.0f, 152.5f / 256.0f);
    Pictures[36] = tOverlayPicture(-1, 14.0f, 13.0f, 152.5f / 256.0f, 199.5f / 256.0f, 212.5f / 256.0f, 140.5f / 256.0f);
    Pictures[37] = tOverlayPicture(-1, 14.0f, 13.0f, 152.5f / 256.0f, 212.5f / 256.0f, 199.5f / 256.0f, 140.5f / 256.0f);
    Pictures[38] = tOverlayPicture(-1, 48.0f, 38.0f, 146.5f / 256.0f, 189.5f / 256.0f, 236.5f / 256.0f, 183.5f / 256.0f);
    Pictures[39] = tOverlayPicture(-1, 38.0f, 48.0f, 136.5f / 256.0f, 151.5f / 256.0f, 188.5f / 256.0f, 183.5f / 256.0f);
    Pictures[40] = tOverlayPicture(-1, 13.0f, 30.0f, 163.5f / 256.0f, 243.5f / 256.0f, 255.5f / 256.0f, 192.5f / 256.0f);
    Pictures[41] = tOverlayPicture(-1, 134.0f, 14.0f, 164.5f / 256.0f, 0.5f / 256.0f, 133.5f / 256.0f, 177.5f / 256.0f);
    Pictures[42] = tOverlayPicture(-1, 25.0f, 20.0f, 140.5f / 256.0f, 29.5f / 256.0f, 53.5f / 256.0f, 159.5f / 256.0f);
    Pictures[43] = tOverlayPicture(-1, 97.0f, 33.0f, 0.5f / 256.0f, 144.5f / 256.0f, 240.5f / 256.0f, 32.5f / 256.0f);
    Pictures[44] = tOverlayPicture(-1, 6.0f, 23.0f, 139.5f / 256.0f, 18.5f / 256.0f, 23.5f / 256.0f, 161.5f / 256.0f);
    Pictures[45] = tOverlayPicture(-1, 18.0f, 18.0f, 142.5f / 256.0f, 238.5f / 256.0f, 255.5f / 256.0f, 159.5f / 256.0f);
    Pictures[46] = tOverlayPicture(-1, 67.0f, 50.0f, 131.5f / 256.0f, 84.5f / 256.0f, 150.5f / 256.0f, 180.5f / 256.0f);
    Pictures[47] = tOverlayPicture(-1, 256.0f, 256.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[48] = tOverlayPicture(-1, 126.0f, 78.0f, 2.5f / 256.0f, 3.5f / 256.0f, 128.5f / 256.0f, 79.5f / 256.0f);
    Pictures[49] = tOverlayPicture(-1, 84.0f, 72.0f, 184.5f / 256.0f, 0.5f / 256.0f, 83.5f / 256.0f, 255.5f / 256.0f);
    Pictures[50] = tOverlayPicture(-1, 84.0f, 72.0f, 184.5f / 256.0f, 85.5f / 256.0f, 168.5f / 256.0f, 255.5f / 256.0f);
    Pictures[51] = tOverlayPicture(-1, 84.0f, 72.0f, 184.5f / 256.0f, 170.5f / 256.0f, 253.5f / 256.0f, 255.5f / 256.0f);
    Pictures[52] = tOverlayPicture(-1, 84.0f, 72.0f, 112.5f / 256.0f, 0.5f / 256.0f, 83.5f / 256.0f, 183.5f / 256.0f);
    Pictures[53] = tOverlayPicture(-1, 17.0f, 20.0f, 164.5f / 256.0f, 237.5f / 256.0f, 253.5f / 256.0f, 183.5f / 256.0f);
    Pictures[54] = tOverlayPicture(-1, 27.0f, 27.0f, 107.5f / 256.0f, 229.5f / 256.0f, 255.5f / 256.0f, 133.5f / 256.0f);
    Pictures[55] = tOverlayPicture(-1, 32.0f, 30.0f, 70.5f / 256.0f, 213.5f / 256.0f, 244.5f / 256.0f, 99.5f / 256.0f);
    Pictures[56] = tOverlayPicture(-1, 40.0f, 30.0f, 101.5f / 256.0f, 84.5f / 256.0f, 123.5f / 256.0f, 130.5f / 256.0f);
    Pictures[57] = tOverlayPicture(-1, 40.0f, 30.0f, 101.5f / 256.0f, 164.5f / 256.0f, 203.5f / 256.0f, 130.5f / 256.0f);
    Pictures[58] = tOverlayPicture(-1, 40.0f, 30.0f, 101.5f / 256.0f, 124.5f / 256.0f, 163.5f / 256.0f, 130.5f / 256.0f);
    Pictures[59] = tOverlayPicture(-1, 7.0f, 11.0f, 123.5f / 256.0f, 222.5f / 256.0f, 228.5f / 256.0f, 133.5f / 256.0f);
    Pictures[60] = tOverlayPicture(-1, 65.0f, 54.0f, 44.5f / 256.0f, 143.5f / 256.0f, 207.5f / 256.0f, 97.5f / 256.0f);
    Pictures[61] = tOverlayPicture(-1, 256.0f, 177.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 176.5f / 256.0f);
    Pictures[62] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[63] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Pictures[64] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[65] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[66] = tOverlayPicture(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Pictures[67] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[68] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Pictures[69] = tOverlayPicture(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Pictures[70] = tOverlayPicture(-1, 255.0f, 255.0f, 255.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 0.5f / 256.0f);
    Pictures[71] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[72] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[73] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[74] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[75] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[76] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[77] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[78] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[79] = tOverlayPicture(-1, 20.0f, 20.0f, 207.5f / 256.0f, 3.5f / 256.0f, 22.5f / 256.0f, 226.5f / 256.0f);
    Pictures[80] = tOverlayPicture(-1, 20.0f, 20.0f, 207.5f / 256.0f, 63.5f / 256.0f, 82.5f / 256.0f, 226.5f / 256.0f);
    Pictures[81] = tOverlayPicture(-1, 20.0f, 20.0f, 207.5f / 256.0f, 43.5f / 256.0f, 62.5f / 256.0f, 226.5f / 256.0f);
    Pictures[82] = tOverlayPicture(-1, 20.0f, 20.0f, 207.5f / 256.0f, 23.5f / 256.0f, 42.5f / 256.0f, 226.5f / 256.0f);
    Pictures[83] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[84] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Pictures[85] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[86] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[87] = tOverlayPicture(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Pictures[88] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[89] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[90] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[91] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[92] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[93] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[94] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[95] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[96] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[97] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[98] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[99] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[100] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[101] = tOverlayPicture(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Pictures[102] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Pictures[103] = tOverlayPicture(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Pictures[123] = tOverlayPicture(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    SparePictures = &Pictures[124];
    for (int i = 0; i < 10; i++) {
        SparePictures[i] = tOverlayPicture(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    Pictures[134] = tOverlayPicture(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    Pictures[104] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[105] = tOverlayPicture(-1, 128.0f, 115.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 229.0f / 256.0f);
    Pictures[106] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[107] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[108] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[109] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[110] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[111] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[112] = tOverlayPicture(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Pictures[113] = tOverlayPicture(-1, 128.0f, 128.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[114] = tOverlayPicture(-1, 128.0f, 124.0f, 9.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[115] = tOverlayPicture(-1, 128.0f, 127.0f, 3.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[116] = tOverlayPicture(-1, 128.0f, 127.0f, 3.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[117] = tOverlayPicture(-1, 120.0f, 124.0f, 9.0f / 256.0f, 17.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[118] = tOverlayPicture(-1, 123.0f, 125.0f, 7.0f / 256.0f, 11.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[119] = tOverlayPicture(-1, 128.0f, 128.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[120] = tOverlayPicture(-1, 128.0f, 124.0f, 9.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Pictures[121] = tOverlayPicture(-1, 129.0f, 128.0f, 3.0f / 256.0f, 1.0f / 256.0f, 257.0f / 256.0f, 257.0f / 256.0f);
    Pictures[122] = tOverlayPicture(-1, 123.0f, 126.0f, 5.0f / 256.0f, 11.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
}
#endif

INCLUDE_ASM("render/picturecoords", placeOverlayPictures__11cPictureMan);
#ifdef SKIP_ASM
// The pictures of the race display.
void cPictureMan::placeOverlayPictures()
{
    Pictures[0] = tOverlayPicture(-1, 25.0f, 28.0f, 182.5f / 256.0f, 179.5f / 256.0f, 203.5f / 256.0f, 209.5f / 256.0f);
    Pictures[1] = tOverlayPicture(-1, 25.0f, 26.0f, 0.5f / 256.0f, 101.5f / 256.0f, 125.5f / 256.0f, 25.5f / 256.0f);
    Pictures[2] = tOverlayPicture(-1, 25.0f, 28.0f, 25.5f / 256.0f, 101.5f / 256.0f, 125.5f / 256.0f, 52.5f / 256.0f);
    Pictures[3] = tOverlayPicture(-1, 25.0f, 25.0f, 1.5f / 256.0f, 75.5f / 256.0f, 99.5f / 256.0f, 25.5f / 256.0f);
    Pictures[4] = tOverlayPicture(-1, 25.0f, 26.0f, 25.5f / 256.0f, 75.5f / 256.0f, 99.5f / 256.0f, 50.5f / 256.0f);
    Pictures[5] = tOverlayPicture(-1, 20.0f, 20.0f, 18.5f / 256.0f, 130.5f / 256.0f, 149.5f / 256.0f, 37.5f / 256.0f);
    Pictures[6] = tOverlayPicture(-1, 20.0f, 20.0f, 18.5f / 256.0f, 149.5f / 256.0f, 130.5f / 256.0f, 37.5f / 256.0f);
    Pictures[7] = tOverlayPicture(-1, 19.0f, 8.0f, 39.5f / 256.0f, 129.5f / 256.0f, 147.5f / 256.0f, 46.5f / 256.0f);
    Pictures[8] = tOverlayPicture(-1, 18.0f, 8.0f, 47.5f / 256.0f, 130.5f / 256.0f, 147.5f / 256.0f, 54.5f / 256.0f);
    Pictures[9] = tOverlayPicture(-1, 30.0f, 24.0f, 203.5f / 256.0f, 51.5f / 256.0f, 80.5f / 256.0f, 226.5f / 256.0f);
    Pictures[10] = tOverlayPicture(-1, 10.0f, 1.0f, 83.5f / 256.0f, 120.5f / 256.0f, 129.5f / 256.0f, 83.5f / 256.0f);
    Pictures[11] = tOverlayPicture(-1, 26.0f, 25.0f, 57.5f / 256.0f, 103.5f / 256.0f, 128.5f / 256.0f, 81.5f / 256.0f);
    Pictures[12] = tOverlayPicture(-1, 14.0f, 14.0f, 69.5f / 256.0f, 133.5f / 256.0f, 146.5f / 256.0f, 82.5f / 256.0f);
    Pictures[13] = tOverlayPicture(-1, 38.0f, 27.0f, 87.5f / 256.0f, 74.5f / 256.0f, 111.5f / 256.0f, 113.5f / 256.0f);
    Pictures[14] = tOverlayPicture(-1, 21.0f, 27.0f, 47.5f / 256.0f, 149.5f / 256.0f, 169.5f / 256.0f, 73.5f / 256.0f);
    Pictures[15] = tOverlayPicture(-1, 20.0f, 28.0f, 19.5f / 256.0f, 150.5f / 256.0f, 169.5f / 256.0f, 46.5f / 256.0f);
    Pictures[16] = tOverlayPicture(-1, 23.0f, 28.0f, 86.5f / 256.0f, 115.5f / 256.0f, 137.5f / 256.0f, 113.5f / 256.0f);
    Pictures[17] = tOverlayPicture(-1, 27.0f, 22.0f, 91.5f / 256.0f, 142.5f / 256.0f, 168.5f / 256.0f, 112.5f / 256.0f);
    Pictures[18] = tOverlayPicture(-1, 49.0f, 12.0f, 208.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 219.5f / 256.0f);
    Pictures[19] = tOverlayPicture(-1, 49.0f, 12.0f, 220.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 231.5f / 256.0f);
    Pictures[20] = tOverlayPicture(-1, 49.0f, 12.0f, 232.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 243.5f / 256.0f);
    Pictures[21] = tOverlayPicture(-1, 49.0f, 12.0f, 244.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 255.5f / 256.0f);
    Pictures[22] = tOverlayPicture(-1, 22.0f, 18.0f, 114.5f / 256.0f, 74.5f / 256.0f, 95.5f / 256.0f, 131.5f / 256.0f);
    Pictures[23] = tOverlayPicture(-1, 5.0f, 1.0f, 83.5f / 256.0f, 111.5f / 256.0f, 115.5f / 256.0f, 83.5f / 256.0f);
    Pictures[24] = tOverlayPicture(-1, 22.0f, 18.0f, 92.5f / 256.0f, 208.5f / 256.0f, 229.5f / 256.0f, 109.5f / 256.0f);
    Pictures[25] = tOverlayPicture(-1, 39.0f, 27.0f, 229.5f / 256.0f, 49.5f / 256.0f, 87.5f / 256.0f, 255.5f / 256.0f);
    Pictures[26] = tOverlayPicture(-1, 22.0f, 29.0f, 227.5f / 256.0f, 88.5f / 256.0f, 109.5f / 256.0f, 255.5f / 256.0f);
    Pictures[27] = tOverlayPicture(-1, 19.0f, 33.0f, 223.5f / 256.0f, 111.5f / 256.0f, 129.5f / 256.0f, 255.5f / 256.0f);
    Pictures[28] = tOverlayPicture(-1, 21.0f, 24.0f, 203.5f / 256.0f, 90.5f / 256.0f, 110.5f / 256.0f, 226.5f / 256.0f);
    Pictures[29] = tOverlayPicture(-1, 28.0f, 36.0f, 220.5f / 256.0f, 133.5f / 256.0f, 160.5f / 256.0f, 255.5f / 256.0f);
    Pictures[30] = tOverlayPicture(-1, 32.0f, 36.0f, 219.5f / 256.0f, 165.5f / 256.0f, 196.5f / 256.0f, 254.5f / 256.0f);
    Pictures[31] = tOverlayPicture(-1, 38.0f, 25.0f, 187.5f / 256.0f, 0.5f / 256.0f, 37.5f / 256.0f, 211.5f / 256.0f);
    Pictures[32] = tOverlayPicture(-1, 21.0f, 28.0f, 185.5f / 256.0f, 39.5f / 256.0f, 59.5f / 256.0f, 212.5f / 256.0f);
    Pictures[33] = tOverlayPicture(-1, 19.0f, 32.0f, 187.5f / 256.0f, 226.5f / 256.0f, 244.5f / 256.0f, 218.5f / 256.0f);
    Pictures[34] = tOverlayPicture(-1, 20.0f, 24.0f, 188.5f / 256.0f, 73.5f / 256.0f, 92.5f / 256.0f, 211.5f / 256.0f);
    Pictures[35] = tOverlayPicture(-1, 30.0f, 36.0f, 176.5f / 256.0f, 135.5f / 256.0f, 164.5f / 256.0f, 211.5f / 256.0f);
    Pictures[36] = tOverlayPicture(-1, 32.0f, 31.0f, 224.5f / 256.0f, 224.5f / 256.0f, 255.5f / 256.0f, 254.5f / 256.0f);
    Pictures[37] = tOverlayPicture(-1, 35.0f, 32.0f, 134.5f / 256.0f, 137.5f / 256.0f, 171.5f / 256.0f, 165.5f / 256.0f);
    Pictures[38] = tOverlayPicture(-1, 35.0f, 32.0f, 221.5f / 256.0f, 201.5f / 256.0f, 235.5f / 256.0f, 252.5f / 256.0f);
    Pictures[39] = tOverlayPicture(-1, 74.0f, 56.0f, 112.5f / 256.0f, 0.5f / 256.0f, 73.5f / 256.0f, 167.5f / 256.0f);
    Pictures[40] = tOverlayPicture(-1, 74.0f, 56.0f, 56.5f / 256.0f, 0.5f / 256.0f, 73.5f / 256.0f, 111.5f / 256.0f);
    Pictures[41] = tOverlayPicture(-1, 74.0f, 56.0f, 0.5f / 256.0f, 0.5f / 256.0f, 73.5f / 256.0f, 55.5f / 256.0f);
    Pictures[42] = tOverlayPicture(-1, 1.0f, 31.0f, 219.5f / 256.0f, 245.5f / 256.0f, 245.5f / 256.0f, 249.5f / 256.0f);
    Pictures[43] = tOverlayPicture(-1, 17.0f, 20.0f, 92.5f / 256.0f, 197.5f / 256.0f, 181.5f / 256.0f, 111.5f / 256.0f);
    Pictures[44] = tOverlayPicture(-1, 17.0f, 20.0f, 92.5f / 256.0f, 181.5f / 256.0f, 197.5f / 256.0f, 111.5f / 256.0f);
    Pictures[45] = tOverlayPicture(-1, 32.0f, 17.0f, 0.5f / 256.0f, 131.5f / 256.0f, 162.5f / 256.0f, 16.5f / 256.0f);
    Pictures[46] = tOverlayPicture(-1, 25.0f, 28.0f, 182.5f / 256.0f, 179.5f / 256.0f, 203.5f / 256.0f, 209.5f / 256.0f);
    Pictures[47] = tOverlayPicture(-1, 32.0f, 17.0f, 0.5f / 256.0f, 131.5f / 256.0f, 162.5f / 256.0f, 16.5f / 256.0f);
    Pictures[48] = tOverlayPicture(-1, 4.0f, 1.0f, 83.5f / 256.0f, 116.5f / 256.0f, 119.5f / 256.0f, 83.5f / 256.0f);
    Pictures[49] = tOverlayPicture(-1, 7.0f, 11.0f, 56.5f / 256.0f, 141.5f / 256.0f, 147.5f / 256.0f, 66.5f / 256.0f);
    Pictures[50] = tOverlayPicture(-1, 7.0f, 11.0f, 56.5f / 256.0f, 133.5f / 256.0f, 139.5f / 256.0f, 66.5f / 256.0f);
    Pictures[51] = tOverlayPicture(-1, 10.0f, 6.0f, 78.5f / 256.0f, 88.5f / 256.0f, 97.5f / 256.0f, 83.5f / 256.0f);
    Pictures[52] = tOverlayPicture(-1, 10.0f, 7.0f, 77.5f / 256.0f, 75.5f / 256.0f, 84.5f / 256.0f, 83.5f / 256.0f);
    Pictures[53] = tOverlayPicture(-1, 80.0f, 61.0f, 10.5f / 256.0f, 175.5f / 256.0f, 254.5f / 256.0f, 70.5f / 256.0f);
    Pictures[54] = tOverlayPicture(-1, 25.0f, 20.0f, 57.5f / 256.0f, 75.5f / 256.0f, 99.5f / 256.0f, 76.5f / 256.0f);
    Pictures[55] = tOverlayPicture(-1, 256.0f, 33.0f, 170.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 202.5f / 256.0f);
    Pictures[56] = tOverlayPicture(-1, 25.0f, 56.0f, 178.5f / 256.0f, 244.5f / 256.0f, 220.5f / 256.0f, 123.5f / 256.0f);
    Pictures[57] = tOverlayPicture(-1, 25.0f, 56.0f, 123.5f / 256.0f, 220.5f / 256.0f, 244.5f / 256.0f, 178.5f / 256.0f);
    Pictures[58] = tOverlayPicture(-1, 4.0f, 56.0f, 123.5f / 256.0f, 216.5f / 256.0f, 219.5f / 256.0f, 178.5f / 256.0f);
    Pictures[59] = tOverlayPicture(-1, 25.0f, 56.0f, 178.5f / 256.0f, 212.5f / 256.0f, 188.5f / 256.0f, 123.5f / 256.0f);
    Pictures[60] = tOverlayPicture(-1, 25.0f, 56.0f, 123.5f / 256.0f, 188.5f / 256.0f, 212.5f / 256.0f, 178.5f / 256.0f);
    Pictures[61] = tOverlayPicture(-1, 4.0f, 56.0f, 123.5f / 256.0f, 184.5f / 256.0f, 187.5f / 256.0f, 178.5f / 256.0f);
    Pictures[62] = tOverlayPicture(-1, 82.0f, 54.0f, 114.5f / 256.0f, 98.5f / 256.0f, 179.5f / 256.0f, 167.5f / 256.0f);
    Pictures[63] = tOverlayPicture(-1, 1.0f, 54.0f, 114.5f / 256.0f, 180.5f / 256.0f, 180.5f / 256.0f, 167.5f / 256.0f);
    Pictures[64] = tOverlayPicture(-1, 75.0f, 54.0f, 114.5f / 256.0f, 181.5f / 256.0f, 255.5f / 256.0f, 167.5f / 256.0f);
    Pictures[65] = tOverlayPicture(-1, 1.0f, 20.0f, 148.5f / 256.0f, 97.5f / 256.0f, 97.5f / 256.0f, 167.5f / 256.0f);
    Pictures[66] = tOverlayPicture(-1, 9.0f, 11.0f, 99.5f / 256.0f, 232.5f / 256.0f, 240.5f / 256.0f, 109.5f / 256.0f);
    Pictures[67] = tOverlayPicture(-1, 7.0f, 11.0f, 99.5f / 256.0f, 242.5f / 256.0f, 248.5f / 256.0f, 109.5f / 256.0f);
    Pictures[68] = tOverlayPicture(-1, 1.0f, 11.0f, 99.5f / 256.0f, 241.5f / 256.0f, 241.5f / 256.0f, 109.5f / 256.0f);
    Pictures[69] = tOverlayPicture(-1, 61.0f, 61.0f, 0.5f / 256.0f, 0.5f / 256.0f, 60.5f / 256.0f, 60.5f / 256.0f);
    Pictures[70] = tOverlayPicture(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Pictures[71] = tOverlayPicture(-1, 61.0f, 61.0f, 0.5f / 256.0f, 126.5f / 256.0f, 186.5f / 256.0f, 60.5f / 256.0f);
    Pictures[72] = tOverlayPicture(-1, 61.0f, 60.0f, 62.5f / 256.0f, 0.5f / 256.0f, 60.5f / 256.0f, 121.5f / 256.0f);
    Pictures[73] = tOverlayPicture(-1, 61.0f, 60.0f, 0.5f / 256.0f, 190.5f / 256.0f, 250.5f / 256.0f, 59.5f / 256.0f);
    Pictures[74] = tOverlayPicture(-1, 61.0f, 61.0f, 61.5f / 256.0f, 125.5f / 256.0f, 185.5f / 256.0f, 121.5f / 256.0f);
    Pictures[75] = tOverlayPicture(-1, 60.0f, 60.0f, 125.5f / 256.0f, 1.5f / 256.0f, 60.5f / 256.0f, 184.5f / 256.0f);
    Pictures[76] = tOverlayPicture(-1, 61.0f, 61.0f, 124.5f / 256.0f, 64.5f / 256.0f, 124.5f / 256.0f, 184.5f / 256.0f);
    Pictures[77] = tOverlayPicture(-1, 61.0f, 62.0f, 61.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 122.5f / 256.0f);
    Pictures[78] = tOverlayPicture(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Pictures[79] = tOverlayPicture(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Pictures[80] = tOverlayPicture(-1, 61.0f, 61.0f, 62.5f / 256.0f, 188.5f / 256.0f, 248.5f / 256.0f, 122.5f / 256.0f);
    Pictures[81] = tOverlayPicture(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Pictures[82] = tOverlayPicture(-1, 6.0f, 6.0f, 95.5f / 256.0f, 255.5f / 256.0f, 250.5f / 256.0f, 90.5f / 256.0f);
    Pictures[83] = tOverlayPicture(-1, 6.0f, 6.0f, 95.5f / 256.0f, 250.5f / 256.0f, 255.5f / 256.0f, 90.5f / 256.0f);
    Pictures[84] = tOverlayPicture(-1, 6.0f, 6.0f, 90.5f / 256.0f, 255.5f / 256.0f, 250.5f / 256.0f, 95.5f / 256.0f);
    Pictures[85] = tOverlayPicture(-1, 6.0f, 6.0f, 90.5f / 256.0f, 250.5f / 256.0f, 255.5f / 256.0f, 95.5f / 256.0f);
    Pictures[86] = tOverlayPicture(-1, 220.0f, 22.0f, 234.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 255.5f / 256.0f);
    Pictures[87] = tOverlayPicture(-1, 220.0f, 22.0f, 212.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 233.5f / 256.0f);
    Pictures[88] = tOverlayPicture(-1, 62.0f, 54.0f, 0.5f / 256.0f, 0.5f / 256.0f, 61.5f / 256.0f, 53.5f / 256.0f);
    Pictures[89] = tOverlayPicture(-1, 62.0f, 54.0f, 0.5f / 256.0f, 65.5f / 256.0f, 126.5f / 256.0f, 53.5f / 256.0f);
    Pictures[90] = tOverlayPicture(-1, 62.0f, 54.0f, 57.5f / 256.0f, 65.5f / 256.0f, 126.5f / 256.0f, 110.5f / 256.0f);
    Pictures[91] = tOverlayPicture(-1, 62.0f, 54.0f, 57.5f / 256.0f, 0.5f / 256.0f, 61.5f / 256.0f, 110.5f / 256.0f);
    Pictures[92] = tOverlayPicture(-1, 62.0f, 54.0f, 0.5f / 256.0f, 193.5f / 256.0f, 254.5f / 256.0f, 53.5f / 256.0f);
    Pictures[93] = tOverlayPicture(-1, 62.0f, 54.0f, 0.5f / 256.0f, 129.5f / 256.0f, 190.5f / 256.0f, 53.5f / 256.0f);
    Pictures[94] = tOverlayPicture(-1, 62.0f, 53.0f, 58.5f / 256.0f, 129.5f / 256.0f, 190.5f / 256.0f, 110.5f / 256.0f);
    Pictures[95] = tOverlayPicture(-1, 62.0f, 54.0f, 58.5f / 256.0f, 193.5f / 256.0f, 254.5f / 256.0f, 111.5f / 256.0f);
    Pictures[96] = tOverlayPicture(-1, 254.0f, 134.0f, 0.5f / 256.0f, 2.5f / 256.0f, 255.5f / 256.0f, 133.5f / 256.0f);
    Pictures[97] = tOverlayPicture(-1, 35.0f, 35.0f, 193.5f / 256.0f, 0.5f / 256.0f, 34.5f / 256.0f, 227.5f / 256.0f);
    Pictures[98] = tOverlayPicture(-1, 13.0f, 13.0f, 180.5f / 256.0f, 144.5f / 256.0f, 132.5f / 256.0f, 192.5f / 256.0f);
    Pictures[99] = tOverlayPicture(-1, 13.0f, 13.0f, 180.5f / 256.0f, 132.5f / 256.0f, 144.5f / 256.0f, 192.5f / 256.0f);
    Pictures[100] =
        tOverlayPicture(-1, 12.0f, 14.0f, 179.5f / 256.0f, 117.5f / 256.0f, 128.5f / 256.0f, 192.5f / 256.0f);
    Pictures[101] =
        tOverlayPicture(-1, 12.0f, 14.0f, 192.5f / 256.0f, 117.5f / 256.0f, 128.5f / 256.0f, 179.5f / 256.0f);
    Pictures[102] = tOverlayPicture(-1, 24.0f, 35.0f, 193.5f / 256.0f, 36.5f / 256.0f, 59.5f / 256.0f, 227.5f / 256.0f);
    Pictures[103] = tOverlayPicture(-1, 24.0f, 35.0f, 193.5f / 256.0f, 59.5f / 256.0f, 36.5f / 256.0f, 227.5f / 256.0f);
    Pictures[104] = tOverlayPicture(-1, 24.0f, 35.0f, 227.5f / 256.0f, 36.5f / 256.0f, 59.5f / 256.0f, 193.5f / 256.0f);
    Pictures[105] = tOverlayPicture(-1, 24.0f, 35.0f, 227.5f / 256.0f, 59.5f / 256.0f, 36.5f / 256.0f, 193.5f / 256.0f);
    Pictures[106] =
        tOverlayPicture(-1, 15.0f, 10.0f, 193.5f / 256.0f, 163.5f / 256.0f, 177.5f / 256.0f, 202.5f / 256.0f);
    Pictures[107] =
        tOverlayPicture(-1, 17.0f, 12.0f, 196.5f / 256.0f, 144.5f / 256.0f, 160.5f / 256.0f, 207.5f / 256.0f);
    Pictures[108] = tOverlayPicture(-1, 35.0f, 35.0f, 155.5f / 256.0f, 82.5f / 256.0f, 116.5f / 256.0f, 189.5f / 256.0f);
    Pictures[109] = tOverlayPicture(-1, 35.0f, 35.0f, 155.5f / 256.0f, 82.5f / 256.0f, 116.5f / 256.0f, 189.5f / 256.0f);
    Pictures[110] =
        tOverlayPicture(-1, 28.0f, 15.0f, 152.5f / 256.0f, 200.5f / 256.0f, 227.5f / 256.0f, 166.5f / 256.0f);
    Pictures[111] =
        tOverlayPicture(-1, 28.0f, 32.0f, 167.5f / 256.0f, 200.5f / 256.0f, 227.5f / 256.0f, 198.5f / 256.0f);
    Pictures[112] =
        tOverlayPicture(-1, 28.0f, 15.0f, 152.5f / 256.0f, 228.5f / 256.0f, 255.5f / 256.0f, 166.5f / 256.0f);
    Pictures[113] =
        tOverlayPicture(-1, 28.0f, 32.0f, 167.5f / 256.0f, 228.5f / 256.0f, 255.5f / 256.0f, 198.5f / 256.0f);
    Pictures[114] =
        tOverlayPicture(-1, 20.0f, 20.0f, 152.5f / 256.0f, 120.5f / 256.0f, 139.5f / 256.0f, 171.5f / 256.0f);
    Pictures[115] =
        tOverlayPicture(-1, 20.0f, 20.0f, 152.5f / 256.0f, 180.5f / 256.0f, 199.5f / 256.0f, 171.5f / 256.0f);
    Pictures[116] =
        tOverlayPicture(-1, 20.0f, 20.0f, 152.5f / 256.0f, 160.5f / 256.0f, 179.5f / 256.0f, 171.5f / 256.0f);
    Pictures[117] =
        tOverlayPicture(-1, 20.0f, 20.0f, 152.5f / 256.0f, 140.5f / 256.0f, 159.5f / 256.0f, 171.5f / 256.0f);
    Pictures[118] = tOverlayPicture(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Pictures[119] = tOverlayPicture(-1, 19.0f, 16.0f, 194.5f / 256.0f, 116.5f / 256.0f, 98.5f / 256.0f, 209.5f / 256.0f);
    Pictures[120] = tOverlayPicture(-1, 19.0f, 16.0f, 194.5f / 256.0f, 98.5f / 256.0f, 116.5f / 256.0f, 209.5f / 256.0f);
    Pictures[121] = tOverlayPicture(-1, 16.0f, 19.0f, 192.5f / 256.0f, 78.5f / 256.0f, 93.5f / 256.0f, 210.5f / 256.0f);
    Pictures[122] = tOverlayPicture(-1, 16.0f, 19.0f, 210.5f / 256.0f, 78.5f / 256.0f, 93.5f / 256.0f, 192.5f / 256.0f);
    Pictures[123] =
        tOverlayPicture(-1, 16.0f, 11.0f, 182.5f / 256.0f, 162.5f / 256.0f, 177.5f / 256.0f, 192.5f / 256.0f);
    Pictures[124] =
        tOverlayPicture(-1, 16.0f, 12.0f, 181.5f / 256.0f, 145.5f / 256.0f, 160.5f / 256.0f, 192.5f / 256.0f);
    Pictures[125] = tOverlayPicture(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Pictures[126] = tOverlayPicture(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Pictures[127] = tOverlayPicture(-1, 30.0f, 8.0f, 213.5f / 256.0f, 255.5f / 256.0f, 226.5f / 256.0f, 220.5f / 256.0f);
    Pictures[128] =
        tOverlayPicture(-1, 33.0f, 10.0f, 200.5f / 256.0f, 255.5f / 256.0f, 223.5f / 256.0f, 209.5f / 256.0f);
    Pictures[129] = tOverlayPicture(-1, 30.0f, 8.0f, 213.5f / 256.0f, 226.5f / 256.0f, 255.5f / 256.0f, 220.5f / 256.0f);
    Pictures[130] =
        tOverlayPicture(-1, 33.0f, 10.0f, 200.5f / 256.0f, 223.5f / 256.0f, 255.5f / 256.0f, 209.5f / 256.0f);
    Pictures[131] =
        tOverlayPicture(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Pictures[132] =
        tOverlayPicture(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Pictures[133] =
        tOverlayPicture(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Pictures[134] =
        tOverlayPicture(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Pictures[135] = tOverlayPicture(-1, 34.0f, 34.0f, 156.5f / 256.0f, 43.5f / 256.0f, 76.5f / 256.0f, 189.5f / 256.0f);
    Pictures[136] = tOverlayPicture(-1, 34.0f, 34.0f, 189.5f / 256.0f, 43.5f / 256.0f, 76.5f / 256.0f, 156.5f / 256.0f);
    Pictures[137] = tOverlayPicture(-1, 34.0f, 34.0f, 155.5f / 256.0f, 37.5f / 256.0f, 4.5f / 256.0f, 188.5f / 256.0f);
    Pictures[138] = tOverlayPicture(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    SparePictures = 0;
}
#endif

INCLUDE_ASM("render/picturecoords", placeLoadingPictures__11cPictureMan);
#ifdef SKIP_ASM
// The pictures of the loading screens.
void cPictureMan::placeLoadingPictures()
{
    Pictures[0] = tOverlayPicture(-1, 178.0f, 114.0f, 0.5f / 256.0f, 0.5f / 256.0f, 177.5f / 256.0f, 113.5f / 256.0f);
    Pictures[1] = tOverlayPicture(-1, 159.0f, 63.0f, 193.5f / 256.0f, 66.5f / 256.0f, 224.5f / 256.0f, 255.5f / 256.0f);
    Pictures[2] = tOverlayPicture(-1, 33.0f, 31.0f, 5.5f / 256.0f, 220.5f / 256.0f, 252.5f / 256.0f, 35.5f / 256.0f);
    Pictures[3] = tOverlayPicture(-1, 65.0f, 107.0f, 149.5f / 256.0f, 0.5f / 256.0f, 64.5f / 256.0f, 255.5f / 256.0f);
    Pictures[4] = tOverlayPicture(-1, 19.0f, 20.0f, 154.5f / 256.0f, 122.5f / 256.0f, 140.5f / 256.0f, 173.5f / 256.0f);
    Pictures[5] = tOverlayPicture(-1, 23.0f, 25.0f, 153.5f / 256.0f, 77.5f / 256.0f, 99.5f / 256.0f, 177.5f / 256.0f);
    Pictures[6] = tOverlayPicture(-1, 39.0f, 27.0f, 161.5f / 256.0f, 6.5f / 256.0f, 44.5f / 256.0f, 187.5f / 256.0f);
    Pictures[7] = tOverlayPicture(-1, 31.0f, 28.0f, 158.5f / 256.0f, 56.5f / 256.0f, 86.5f / 256.0f, 185.5f / 256.0f);
    Pictures[8] = tOverlayPicture(-1, 41.0f, 28.0f, 161.5f / 256.0f, 98.5f / 256.0f, 138.5f / 256.0f, 188.5f / 256.0f);
    Pictures[9] = tOverlayPicture(-1, 44.0f, 25.0f, 162.5f / 256.0f, 154.5f / 256.0f, 197.5f / 256.0f, 186.5f / 256.0f);
    Pictures[10] = tOverlayPicture(-1, 33.0f, 45.0f, 153.5f / 256.0f, 209.5f / 256.0f, 241.5f / 256.0f, 197.5f / 256.0f);
    Pictures[11] = tOverlayPicture(-1, 26.0f, 39.0f, 192.5f / 256.0f, 11.5f / 256.0f, 36.5f / 256.0f, 230.5f / 256.0f);
    Pictures[12] = tOverlayPicture(-1, 39.0f, 48.0f, 194.5f / 256.0f, 54.5f / 256.0f, 92.5f / 256.0f, 241.5f / 256.0f);
    Pictures[13] = tOverlayPicture(-1, 40.0f, 50.0f, 195.5f / 256.0f, 106.5f / 256.0f, 145.5f / 256.0f, 244.5f / 256.0f);
    Pictures[14] = tOverlayPicture(-1, 47.0f, 49.0f, 203.5f / 256.0f, 152.5f / 256.0f, 198.5f / 256.0f, 251.5f / 256.0f);
    Pictures[15] = tOverlayPicture(-1, 34.0f, 44.0f, 205.5f / 256.0f, 209.5f / 256.0f, 242.5f / 256.0f, 248.5f / 256.0f);
    Pictures[16] = tOverlayPicture(-1, 256.0f, 154.0f, 2.5f / 256.0f, 1.5f / 256.0f, 256.5f / 256.0f, 155.5f / 256.0f);
    Pictures[17] = tOverlayPicture(-1, 9.0f, 11.0f, 152.5f / 256.0f, 239.5f / 256.0f, 247.5f / 256.0f, 162.5f / 256.0f);
    Pictures[18] = tOverlayPicture(-1, 1.0f, 11.0f, 152.5f / 256.0f, 248.5f / 256.0f, 248.5f / 256.0f, 162.5f / 256.0f);
    Pictures[19] = tOverlayPicture(-1, 7.0f, 11.0f, 152.5f / 256.0f, 249.5f / 256.0f, 255.5f / 256.0f, 162.5f / 256.0f);
    Pictures[20] = tOverlayPicture(-1, 256.0f, 186.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 185.5f / 256.0f);
    Pictures[21] = tOverlayPicture(-1, 38.0f, 48.0f, 136.5f / 256.0f, 147.5f / 256.0f, 184.5f / 256.0f, 183.5f / 256.0f);
    Pictures[22] = tOverlayPicture(-1, 48.0f, 38.0f, 142.5f / 256.0f, 185.5f / 256.0f, 232.5f / 256.0f, 179.5f / 256.0f);
    Pictures[23] = tOverlayPicture(-1, 24.0f, 24.0f, 114.5f / 256.0f, 225.5f / 256.0f, 248.5f / 256.0f, 137.5f / 256.0f);
    Pictures[24] = tOverlayPicture(-1, 24.0f, 24.0f, 114.5f / 256.0f, 198.5f / 256.0f, 221.5f / 256.0f, 137.5f / 256.0f);
    Pictures[25] = tOverlayPicture(-1, 9.0f, 11.0f, 152.5f / 256.0f, 247.5f / 256.0f, 239.5f / 256.0f, 162.5f / 256.0f);
    Pictures[26] = tOverlayPicture(-1, 1.0f, 11.0f, 152.5f / 256.0f, 248.5f / 256.0f, 248.5f / 256.0f, 162.5f / 256.0f);
    Pictures[27] = tOverlayPicture(-1, 7.0f, 11.0f, 152.5f / 256.0f, 255.5f / 256.0f, 249.5f / 256.0f, 162.5f / 256.0f);
    SparePictures = 0;
}
#endif
