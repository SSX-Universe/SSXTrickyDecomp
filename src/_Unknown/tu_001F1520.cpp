#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_001F8C98.h"

// The places of the pictures in their textures: size, then the coordinates of two corners in texels of a 256 x 256 texture. A
// swapped pair mirrors the picture. The texture ids stay -1 until setFrontEndPictures and its neighbours load the
// files.
#endif

INCLUDE_ASM("_Unknown/tu_001F1520", func_001F1520__14cUnknown1F8C98);
#ifdef SKIP_ASM
void cUnknown1F8C98::func_001F1520()
{
    for (int i = 0; i < 200; i++) {
        Unknown0008[i].Unknown00 = -1;
    }
    for (int i = 0; i < 10; i++) {
        Unknown15E8[i] = -1;
    }
    Unknown1610 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F1520", func_001F1580__14cUnknown1F8C98);
#ifdef SKIP_ASM
// The pictures of the menus.
void cUnknown1F8C98::func_001F1580()
{
    Unknown0008[3] = tOverlayRecord(-1, 24.0f, 29.0f, 140.5f / 256.0f, 170.5f / 256.0f, 193.5f / 256.0f, 168.5f / 256.0f);
    Unknown0008[4] = tOverlayRecord(-1, 24.0f, 29.0f, 140.5f / 256.0f, 193.5f / 256.0f, 170.5f / 256.0f, 168.5f / 256.0f);
    Unknown0008[5] = tOverlayRecord(-1, 256.0f, 40.0f, 48.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 87.5f / 256.0f);
    Unknown0008[6] = tOverlayRecord(-1, 256.0f, 40.0f, 48.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 87.5f / 256.0f);
    Unknown0008[7] = tOverlayRecord(-1, 256.0f, 40.0f, 87.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 48.5f / 256.0f);
    Unknown0008[8] = tOverlayRecord(-1, 256.0f, 40.0f, 87.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f);
    Unknown0008[9] = tOverlayRecord(-1, 256.0f, 9.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 8.5f / 256.0f);
    Unknown0008[10] = tOverlayRecord(-1, 256.0f, 9.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 8.5f / 256.0f);
    Unknown0008[11] = tOverlayRecord(-1, 256.0f, 9.0f, 8.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[12] = tOverlayRecord(-1, 256.0f, 9.0f, 8.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[13] = tOverlayRecord(-1, 256.0f, 39.0f, 9.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 47.5f / 256.0f);
    Unknown0008[14] = tOverlayRecord(-1, 256.0f, 39.0f, 9.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 47.5f / 256.0f);
    Unknown0008[15] = tOverlayRecord(-1, 256.0f, 39.0f, 47.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 9.5f / 256.0f);
    Unknown0008[16] = tOverlayRecord(-1, 256.0f, 39.0f, 47.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 9.5f / 256.0f);
    Unknown0008[17] = tOverlayRecord(-1, 256.0f, 42.0f, 89.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 130.5f / 256.0f);
    Unknown0008[18] = tOverlayRecord(-1, 256.0f, 42.0f, 89.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 130.5f / 256.0f);
    Unknown0008[19] = tOverlayRecord(-1, 256.0f, 42.0f, 130.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 89.5f / 256.0f);
    Unknown0008[20] = tOverlayRecord(-1, 256.0f, 42.0f, 130.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 89.5f / 256.0f);
    Unknown0008[21] = tOverlayRecord(-1, 256.0f, 33.0f, 223.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[22] = tOverlayRecord(-1, 256.0f, 33.0f, 223.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[23] = tOverlayRecord(-1, 256.0f, 33.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 223.5f / 256.0f);
    Unknown0008[24] = tOverlayRecord(-1, 256.0f, 33.0f, 255.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 223.5f / 256.0f);
    Unknown0008[25] = tOverlayRecord(-1, 220.0f, 22.0f, 200.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 221.5f / 256.0f);
    Unknown0008[26] = tOverlayRecord(-1, 220.0f, 22.0f, 178.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 199.5f / 256.0f);
    Unknown0008[27] = tOverlayRecord(-1, 19.0f, 14.0f, 194.5f / 256.0f, 237.5f / 256.0f, 255.5f / 256.0f, 207.5f / 256.0f);
    Unknown0008[28] = tOverlayRecord(-1, 19.0f, 14.0f, 208.5f / 256.0f, 237.5f / 256.0f, 255.5f / 256.0f, 221.5f / 256.0f);
    Unknown0008[29] = tOverlayRecord(-1, 9.0f, 11.0f, 152.5f / 256.0f, 239.5f / 256.0f, 247.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[30] = tOverlayRecord(-1, 7.0f, 11.0f, 152.5f / 256.0f, 249.5f / 256.0f, 255.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[31] = tOverlayRecord(-1, 1.0f, 11.0f, 152.5f / 256.0f, 248.5f / 256.0f, 248.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[32] = tOverlayRecord(-1, 29.0f, 40.0f, 138.5f / 256.0f, 139.5f / 256.0f, 167.5f / 256.0f, 177.5f / 256.0f);
    Unknown0008[33] = tOverlayRecord(-1, 3.0f, 40.0f, 138.5f / 256.0f, 136.5f / 256.0f, 138.5f / 256.0f, 177.5f / 256.0f);
    Unknown0008[34] = tOverlayRecord(-1, 14.0f, 13.0f, 140.5f / 256.0f, 199.5f / 256.0f, 212.5f / 256.0f, 152.5f / 256.0f);
    Unknown0008[35] = tOverlayRecord(-1, 14.0f, 13.0f, 140.5f / 256.0f, 212.5f / 256.0f, 199.5f / 256.0f, 152.5f / 256.0f);
    Unknown0008[36] = tOverlayRecord(-1, 14.0f, 13.0f, 152.5f / 256.0f, 199.5f / 256.0f, 212.5f / 256.0f, 140.5f / 256.0f);
    Unknown0008[37] = tOverlayRecord(-1, 14.0f, 13.0f, 152.5f / 256.0f, 212.5f / 256.0f, 199.5f / 256.0f, 140.5f / 256.0f);
    Unknown0008[38] = tOverlayRecord(-1, 48.0f, 38.0f, 146.5f / 256.0f, 189.5f / 256.0f, 236.5f / 256.0f, 183.5f / 256.0f);
    Unknown0008[39] = tOverlayRecord(-1, 38.0f, 48.0f, 136.5f / 256.0f, 151.5f / 256.0f, 188.5f / 256.0f, 183.5f / 256.0f);
    Unknown0008[40] = tOverlayRecord(-1, 13.0f, 30.0f, 163.5f / 256.0f, 243.5f / 256.0f, 255.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[41] = tOverlayRecord(-1, 134.0f, 14.0f, 164.5f / 256.0f, 0.5f / 256.0f, 133.5f / 256.0f, 177.5f / 256.0f);
    Unknown0008[42] = tOverlayRecord(-1, 25.0f, 20.0f, 140.5f / 256.0f, 29.5f / 256.0f, 53.5f / 256.0f, 159.5f / 256.0f);
    Unknown0008[43] = tOverlayRecord(-1, 97.0f, 33.0f, 0.5f / 256.0f, 144.5f / 256.0f, 240.5f / 256.0f, 32.5f / 256.0f);
    Unknown0008[44] = tOverlayRecord(-1, 6.0f, 23.0f, 139.5f / 256.0f, 18.5f / 256.0f, 23.5f / 256.0f, 161.5f / 256.0f);
    Unknown0008[45] = tOverlayRecord(-1, 18.0f, 18.0f, 142.5f / 256.0f, 238.5f / 256.0f, 255.5f / 256.0f, 159.5f / 256.0f);
    Unknown0008[46] = tOverlayRecord(-1, 67.0f, 50.0f, 131.5f / 256.0f, 84.5f / 256.0f, 150.5f / 256.0f, 180.5f / 256.0f);
    Unknown0008[47] = tOverlayRecord(-1, 256.0f, 256.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[48] = tOverlayRecord(-1, 126.0f, 78.0f, 2.5f / 256.0f, 3.5f / 256.0f, 128.5f / 256.0f, 79.5f / 256.0f);
    Unknown0008[49] = tOverlayRecord(-1, 84.0f, 72.0f, 184.5f / 256.0f, 0.5f / 256.0f, 83.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[50] = tOverlayRecord(-1, 84.0f, 72.0f, 184.5f / 256.0f, 85.5f / 256.0f, 168.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[51] = tOverlayRecord(-1, 84.0f, 72.0f, 184.5f / 256.0f, 170.5f / 256.0f, 253.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[52] = tOverlayRecord(-1, 84.0f, 72.0f, 112.5f / 256.0f, 0.5f / 256.0f, 83.5f / 256.0f, 183.5f / 256.0f);
    Unknown0008[53] = tOverlayRecord(-1, 17.0f, 20.0f, 164.5f / 256.0f, 237.5f / 256.0f, 253.5f / 256.0f, 183.5f / 256.0f);
    Unknown0008[54] = tOverlayRecord(-1, 27.0f, 27.0f, 107.5f / 256.0f, 229.5f / 256.0f, 255.5f / 256.0f, 133.5f / 256.0f);
    Unknown0008[55] = tOverlayRecord(-1, 32.0f, 30.0f, 70.5f / 256.0f, 213.5f / 256.0f, 244.5f / 256.0f, 99.5f / 256.0f);
    Unknown0008[56] = tOverlayRecord(-1, 40.0f, 30.0f, 101.5f / 256.0f, 84.5f / 256.0f, 123.5f / 256.0f, 130.5f / 256.0f);
    Unknown0008[57] = tOverlayRecord(-1, 40.0f, 30.0f, 101.5f / 256.0f, 164.5f / 256.0f, 203.5f / 256.0f, 130.5f / 256.0f);
    Unknown0008[58] = tOverlayRecord(-1, 40.0f, 30.0f, 101.5f / 256.0f, 124.5f / 256.0f, 163.5f / 256.0f, 130.5f / 256.0f);
    Unknown0008[59] = tOverlayRecord(-1, 7.0f, 11.0f, 123.5f / 256.0f, 222.5f / 256.0f, 228.5f / 256.0f, 133.5f / 256.0f);
    Unknown0008[60] = tOverlayRecord(-1, 65.0f, 54.0f, 44.5f / 256.0f, 143.5f / 256.0f, 207.5f / 256.0f, 97.5f / 256.0f);
    Unknown0008[61] = tOverlayRecord(-1, 256.0f, 177.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 176.5f / 256.0f);
    Unknown0008[62] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[63] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[64] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[65] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[66] = tOverlayRecord(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[67] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[68] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[69] = tOverlayRecord(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[70] = tOverlayRecord(-1, 255.0f, 255.0f, 255.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[71] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[72] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[73] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[74] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[75] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[76] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[77] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[78] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[79] = tOverlayRecord(-1, 20.0f, 20.0f, 207.5f / 256.0f, 3.5f / 256.0f, 22.5f / 256.0f, 226.5f / 256.0f);
    Unknown0008[80] = tOverlayRecord(-1, 20.0f, 20.0f, 207.5f / 256.0f, 63.5f / 256.0f, 82.5f / 256.0f, 226.5f / 256.0f);
    Unknown0008[81] = tOverlayRecord(-1, 20.0f, 20.0f, 207.5f / 256.0f, 43.5f / 256.0f, 62.5f / 256.0f, 226.5f / 256.0f);
    Unknown0008[82] = tOverlayRecord(-1, 20.0f, 20.0f, 207.5f / 256.0f, 23.5f / 256.0f, 42.5f / 256.0f, 226.5f / 256.0f);
    Unknown0008[83] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[84] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[85] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[86] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[87] = tOverlayRecord(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[88] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[89] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[90] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[91] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[92] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[93] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[94] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[95] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[96] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[97] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[98] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[99] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[100] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[101] = tOverlayRecord(-1, 255.0f, 255.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f);
    Unknown0008[102] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 255.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[103] = tOverlayRecord(-1, 255.0f, 255.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[123] = tOverlayRecord(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    Unknown1610 = &Unknown0008[124];
    for (int i = 0; i < 10; i++) {
        Unknown1610[i] = tOverlayRecord(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    }
    Unknown0008[134] = tOverlayRecord(-1, 128.0f, 128.0f, 0.0f, 0.0f, 1.0f, 1.0f);
    Unknown0008[104] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[105] = tOverlayRecord(-1, 128.0f, 115.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 229.0f / 256.0f);
    Unknown0008[106] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[107] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[108] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[109] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[110] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[111] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[112] = tOverlayRecord(-1, 128.0f, 113.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 225.0f / 256.0f);
    Unknown0008[113] = tOverlayRecord(-1, 128.0f, 128.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[114] = tOverlayRecord(-1, 128.0f, 124.0f, 9.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[115] = tOverlayRecord(-1, 128.0f, 127.0f, 3.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[116] = tOverlayRecord(-1, 128.0f, 127.0f, 3.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[117] = tOverlayRecord(-1, 120.0f, 124.0f, 9.0f / 256.0f, 17.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[118] = tOverlayRecord(-1, 123.0f, 125.0f, 7.0f / 256.0f, 11.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[119] = tOverlayRecord(-1, 128.0f, 128.0f, 1.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[120] = tOverlayRecord(-1, 128.0f, 124.0f, 9.0f / 256.0f, 1.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
    Unknown0008[121] = tOverlayRecord(-1, 129.0f, 128.0f, 3.0f / 256.0f, 1.0f / 256.0f, 257.0f / 256.0f, 257.0f / 256.0f);
    Unknown0008[122] = tOverlayRecord(-1, 123.0f, 126.0f, 5.0f / 256.0f, 11.0f / 256.0f, 255.0f / 256.0f, 255.0f / 256.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001F1520", func_001F4440__14cUnknown1F8C98);
#ifdef SKIP_ASM
// The pictures of the race display.
void cUnknown1F8C98::func_001F4440()
{
    Unknown0008[0] = tOverlayRecord(-1, 25.0f, 28.0f, 182.5f / 256.0f, 179.5f / 256.0f, 203.5f / 256.0f, 209.5f / 256.0f);
    Unknown0008[1] = tOverlayRecord(-1, 25.0f, 26.0f, 0.5f / 256.0f, 101.5f / 256.0f, 125.5f / 256.0f, 25.5f / 256.0f);
    Unknown0008[2] = tOverlayRecord(-1, 25.0f, 28.0f, 25.5f / 256.0f, 101.5f / 256.0f, 125.5f / 256.0f, 52.5f / 256.0f);
    Unknown0008[3] = tOverlayRecord(-1, 25.0f, 25.0f, 1.5f / 256.0f, 75.5f / 256.0f, 99.5f / 256.0f, 25.5f / 256.0f);
    Unknown0008[4] = tOverlayRecord(-1, 25.0f, 26.0f, 25.5f / 256.0f, 75.5f / 256.0f, 99.5f / 256.0f, 50.5f / 256.0f);
    Unknown0008[5] = tOverlayRecord(-1, 20.0f, 20.0f, 18.5f / 256.0f, 130.5f / 256.0f, 149.5f / 256.0f, 37.5f / 256.0f);
    Unknown0008[6] = tOverlayRecord(-1, 20.0f, 20.0f, 18.5f / 256.0f, 149.5f / 256.0f, 130.5f / 256.0f, 37.5f / 256.0f);
    Unknown0008[7] = tOverlayRecord(-1, 19.0f, 8.0f, 39.5f / 256.0f, 129.5f / 256.0f, 147.5f / 256.0f, 46.5f / 256.0f);
    Unknown0008[8] = tOverlayRecord(-1, 18.0f, 8.0f, 47.5f / 256.0f, 130.5f / 256.0f, 147.5f / 256.0f, 54.5f / 256.0f);
    Unknown0008[9] = tOverlayRecord(-1, 30.0f, 24.0f, 203.5f / 256.0f, 51.5f / 256.0f, 80.5f / 256.0f, 226.5f / 256.0f);
    Unknown0008[10] = tOverlayRecord(-1, 10.0f, 1.0f, 83.5f / 256.0f, 120.5f / 256.0f, 129.5f / 256.0f, 83.5f / 256.0f);
    Unknown0008[11] = tOverlayRecord(-1, 26.0f, 25.0f, 57.5f / 256.0f, 103.5f / 256.0f, 128.5f / 256.0f, 81.5f / 256.0f);
    Unknown0008[12] = tOverlayRecord(-1, 14.0f, 14.0f, 69.5f / 256.0f, 133.5f / 256.0f, 146.5f / 256.0f, 82.5f / 256.0f);
    Unknown0008[13] = tOverlayRecord(-1, 38.0f, 27.0f, 87.5f / 256.0f, 74.5f / 256.0f, 111.5f / 256.0f, 113.5f / 256.0f);
    Unknown0008[14] = tOverlayRecord(-1, 21.0f, 27.0f, 47.5f / 256.0f, 149.5f / 256.0f, 169.5f / 256.0f, 73.5f / 256.0f);
    Unknown0008[15] = tOverlayRecord(-1, 20.0f, 28.0f, 19.5f / 256.0f, 150.5f / 256.0f, 169.5f / 256.0f, 46.5f / 256.0f);
    Unknown0008[16] = tOverlayRecord(-1, 23.0f, 28.0f, 86.5f / 256.0f, 115.5f / 256.0f, 137.5f / 256.0f, 113.5f / 256.0f);
    Unknown0008[17] = tOverlayRecord(-1, 27.0f, 22.0f, 91.5f / 256.0f, 142.5f / 256.0f, 168.5f / 256.0f, 112.5f / 256.0f);
    Unknown0008[18] = tOverlayRecord(-1, 49.0f, 12.0f, 208.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 219.5f / 256.0f);
    Unknown0008[19] = tOverlayRecord(-1, 49.0f, 12.0f, 220.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 231.5f / 256.0f);
    Unknown0008[20] = tOverlayRecord(-1, 49.0f, 12.0f, 232.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 243.5f / 256.0f);
    Unknown0008[21] = tOverlayRecord(-1, 49.0f, 12.0f, 244.5f / 256.0f, 0.5f / 256.0f, 48.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[22] = tOverlayRecord(-1, 22.0f, 18.0f, 114.5f / 256.0f, 74.5f / 256.0f, 95.5f / 256.0f, 131.5f / 256.0f);
    Unknown0008[23] = tOverlayRecord(-1, 5.0f, 1.0f, 83.5f / 256.0f, 111.5f / 256.0f, 115.5f / 256.0f, 83.5f / 256.0f);
    Unknown0008[24] = tOverlayRecord(-1, 22.0f, 18.0f, 92.5f / 256.0f, 208.5f / 256.0f, 229.5f / 256.0f, 109.5f / 256.0f);
    Unknown0008[25] = tOverlayRecord(-1, 39.0f, 27.0f, 229.5f / 256.0f, 49.5f / 256.0f, 87.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[26] = tOverlayRecord(-1, 22.0f, 29.0f, 227.5f / 256.0f, 88.5f / 256.0f, 109.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[27] = tOverlayRecord(-1, 19.0f, 33.0f, 223.5f / 256.0f, 111.5f / 256.0f, 129.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[28] = tOverlayRecord(-1, 21.0f, 24.0f, 203.5f / 256.0f, 90.5f / 256.0f, 110.5f / 256.0f, 226.5f / 256.0f);
    Unknown0008[29] = tOverlayRecord(-1, 28.0f, 36.0f, 220.5f / 256.0f, 133.5f / 256.0f, 160.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[30] = tOverlayRecord(-1, 32.0f, 36.0f, 219.5f / 256.0f, 165.5f / 256.0f, 196.5f / 256.0f, 254.5f / 256.0f);
    Unknown0008[31] = tOverlayRecord(-1, 38.0f, 25.0f, 187.5f / 256.0f, 0.5f / 256.0f, 37.5f / 256.0f, 211.5f / 256.0f);
    Unknown0008[32] = tOverlayRecord(-1, 21.0f, 28.0f, 185.5f / 256.0f, 39.5f / 256.0f, 59.5f / 256.0f, 212.5f / 256.0f);
    Unknown0008[33] = tOverlayRecord(-1, 19.0f, 32.0f, 187.5f / 256.0f, 226.5f / 256.0f, 244.5f / 256.0f, 218.5f / 256.0f);
    Unknown0008[34] = tOverlayRecord(-1, 20.0f, 24.0f, 188.5f / 256.0f, 73.5f / 256.0f, 92.5f / 256.0f, 211.5f / 256.0f);
    Unknown0008[35] = tOverlayRecord(-1, 30.0f, 36.0f, 176.5f / 256.0f, 135.5f / 256.0f, 164.5f / 256.0f, 211.5f / 256.0f);
    Unknown0008[36] = tOverlayRecord(-1, 32.0f, 31.0f, 224.5f / 256.0f, 224.5f / 256.0f, 255.5f / 256.0f, 254.5f / 256.0f);
    Unknown0008[37] = tOverlayRecord(-1, 35.0f, 32.0f, 134.5f / 256.0f, 137.5f / 256.0f, 171.5f / 256.0f, 165.5f / 256.0f);
    Unknown0008[38] = tOverlayRecord(-1, 35.0f, 32.0f, 221.5f / 256.0f, 201.5f / 256.0f, 235.5f / 256.0f, 252.5f / 256.0f);
    Unknown0008[39] = tOverlayRecord(-1, 74.0f, 56.0f, 112.5f / 256.0f, 0.5f / 256.0f, 73.5f / 256.0f, 167.5f / 256.0f);
    Unknown0008[40] = tOverlayRecord(-1, 74.0f, 56.0f, 56.5f / 256.0f, 0.5f / 256.0f, 73.5f / 256.0f, 111.5f / 256.0f);
    Unknown0008[41] = tOverlayRecord(-1, 74.0f, 56.0f, 0.5f / 256.0f, 0.5f / 256.0f, 73.5f / 256.0f, 55.5f / 256.0f);
    Unknown0008[42] = tOverlayRecord(-1, 1.0f, 31.0f, 219.5f / 256.0f, 245.5f / 256.0f, 245.5f / 256.0f, 249.5f / 256.0f);
    Unknown0008[43] = tOverlayRecord(-1, 17.0f, 20.0f, 92.5f / 256.0f, 197.5f / 256.0f, 181.5f / 256.0f, 111.5f / 256.0f);
    Unknown0008[44] = tOverlayRecord(-1, 17.0f, 20.0f, 92.5f / 256.0f, 181.5f / 256.0f, 197.5f / 256.0f, 111.5f / 256.0f);
    Unknown0008[45] = tOverlayRecord(-1, 32.0f, 17.0f, 0.5f / 256.0f, 131.5f / 256.0f, 162.5f / 256.0f, 16.5f / 256.0f);
    Unknown0008[46] = tOverlayRecord(-1, 25.0f, 28.0f, 182.5f / 256.0f, 179.5f / 256.0f, 203.5f / 256.0f, 209.5f / 256.0f);
    Unknown0008[47] = tOverlayRecord(-1, 32.0f, 17.0f, 0.5f / 256.0f, 131.5f / 256.0f, 162.5f / 256.0f, 16.5f / 256.0f);
    Unknown0008[48] = tOverlayRecord(-1, 4.0f, 1.0f, 83.5f / 256.0f, 116.5f / 256.0f, 119.5f / 256.0f, 83.5f / 256.0f);
    Unknown0008[49] = tOverlayRecord(-1, 7.0f, 11.0f, 56.5f / 256.0f, 141.5f / 256.0f, 147.5f / 256.0f, 66.5f / 256.0f);
    Unknown0008[50] = tOverlayRecord(-1, 7.0f, 11.0f, 56.5f / 256.0f, 133.5f / 256.0f, 139.5f / 256.0f, 66.5f / 256.0f);
    Unknown0008[51] = tOverlayRecord(-1, 10.0f, 6.0f, 78.5f / 256.0f, 88.5f / 256.0f, 97.5f / 256.0f, 83.5f / 256.0f);
    Unknown0008[52] = tOverlayRecord(-1, 10.0f, 7.0f, 77.5f / 256.0f, 75.5f / 256.0f, 84.5f / 256.0f, 83.5f / 256.0f);
    Unknown0008[53] = tOverlayRecord(-1, 80.0f, 61.0f, 10.5f / 256.0f, 175.5f / 256.0f, 254.5f / 256.0f, 70.5f / 256.0f);
    Unknown0008[54] = tOverlayRecord(-1, 25.0f, 20.0f, 57.5f / 256.0f, 75.5f / 256.0f, 99.5f / 256.0f, 76.5f / 256.0f);
    Unknown0008[55] = tOverlayRecord(-1, 256.0f, 33.0f, 170.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 202.5f / 256.0f);
    Unknown0008[56] = tOverlayRecord(-1, 25.0f, 56.0f, 178.5f / 256.0f, 244.5f / 256.0f, 220.5f / 256.0f, 123.5f / 256.0f);
    Unknown0008[57] = tOverlayRecord(-1, 25.0f, 56.0f, 123.5f / 256.0f, 220.5f / 256.0f, 244.5f / 256.0f, 178.5f / 256.0f);
    Unknown0008[58] = tOverlayRecord(-1, 4.0f, 56.0f, 123.5f / 256.0f, 216.5f / 256.0f, 219.5f / 256.0f, 178.5f / 256.0f);
    Unknown0008[59] = tOverlayRecord(-1, 25.0f, 56.0f, 178.5f / 256.0f, 212.5f / 256.0f, 188.5f / 256.0f, 123.5f / 256.0f);
    Unknown0008[60] = tOverlayRecord(-1, 25.0f, 56.0f, 123.5f / 256.0f, 188.5f / 256.0f, 212.5f / 256.0f, 178.5f / 256.0f);
    Unknown0008[61] = tOverlayRecord(-1, 4.0f, 56.0f, 123.5f / 256.0f, 184.5f / 256.0f, 187.5f / 256.0f, 178.5f / 256.0f);
    Unknown0008[62] = tOverlayRecord(-1, 82.0f, 54.0f, 114.5f / 256.0f, 98.5f / 256.0f, 179.5f / 256.0f, 167.5f / 256.0f);
    Unknown0008[63] = tOverlayRecord(-1, 1.0f, 54.0f, 114.5f / 256.0f, 180.5f / 256.0f, 180.5f / 256.0f, 167.5f / 256.0f);
    Unknown0008[64] = tOverlayRecord(-1, 75.0f, 54.0f, 114.5f / 256.0f, 181.5f / 256.0f, 255.5f / 256.0f, 167.5f / 256.0f);
    Unknown0008[65] = tOverlayRecord(-1, 1.0f, 20.0f, 148.5f / 256.0f, 97.5f / 256.0f, 97.5f / 256.0f, 167.5f / 256.0f);
    Unknown0008[66] = tOverlayRecord(-1, 9.0f, 11.0f, 99.5f / 256.0f, 232.5f / 256.0f, 240.5f / 256.0f, 109.5f / 256.0f);
    Unknown0008[67] = tOverlayRecord(-1, 7.0f, 11.0f, 99.5f / 256.0f, 242.5f / 256.0f, 248.5f / 256.0f, 109.5f / 256.0f);
    Unknown0008[68] = tOverlayRecord(-1, 1.0f, 11.0f, 99.5f / 256.0f, 241.5f / 256.0f, 241.5f / 256.0f, 109.5f / 256.0f);
    Unknown0008[69] = tOverlayRecord(-1, 61.0f, 61.0f, 0.5f / 256.0f, 0.5f / 256.0f, 60.5f / 256.0f, 60.5f / 256.0f);
    Unknown0008[70] = tOverlayRecord(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Unknown0008[71] = tOverlayRecord(-1, 61.0f, 61.0f, 0.5f / 256.0f, 126.5f / 256.0f, 186.5f / 256.0f, 60.5f / 256.0f);
    Unknown0008[72] = tOverlayRecord(-1, 61.0f, 60.0f, 62.5f / 256.0f, 0.5f / 256.0f, 60.5f / 256.0f, 121.5f / 256.0f);
    Unknown0008[73] = tOverlayRecord(-1, 61.0f, 60.0f, 0.5f / 256.0f, 190.5f / 256.0f, 250.5f / 256.0f, 59.5f / 256.0f);
    Unknown0008[74] = tOverlayRecord(-1, 61.0f, 61.0f, 61.5f / 256.0f, 125.5f / 256.0f, 185.5f / 256.0f, 121.5f / 256.0f);
    Unknown0008[75] = tOverlayRecord(-1, 60.0f, 60.0f, 125.5f / 256.0f, 1.5f / 256.0f, 60.5f / 256.0f, 184.5f / 256.0f);
    Unknown0008[76] = tOverlayRecord(-1, 61.0f, 61.0f, 124.5f / 256.0f, 64.5f / 256.0f, 124.5f / 256.0f, 184.5f / 256.0f);
    Unknown0008[77] = tOverlayRecord(-1, 61.0f, 62.0f, 61.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 122.5f / 256.0f);
    Unknown0008[78] = tOverlayRecord(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Unknown0008[79] = tOverlayRecord(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Unknown0008[80] = tOverlayRecord(-1, 61.0f, 61.0f, 62.5f / 256.0f, 188.5f / 256.0f, 248.5f / 256.0f, 122.5f / 256.0f);
    Unknown0008[81] = tOverlayRecord(-1, 61.0f, 61.0f, 0.5f / 256.0f, 63.5f / 256.0f, 123.5f / 256.0f, 60.5f / 256.0f);
    Unknown0008[82] = tOverlayRecord(-1, 6.0f, 6.0f, 95.5f / 256.0f, 255.5f / 256.0f, 250.5f / 256.0f, 90.5f / 256.0f);
    Unknown0008[83] = tOverlayRecord(-1, 6.0f, 6.0f, 95.5f / 256.0f, 250.5f / 256.0f, 255.5f / 256.0f, 90.5f / 256.0f);
    Unknown0008[84] = tOverlayRecord(-1, 6.0f, 6.0f, 90.5f / 256.0f, 255.5f / 256.0f, 250.5f / 256.0f, 95.5f / 256.0f);
    Unknown0008[85] = tOverlayRecord(-1, 6.0f, 6.0f, 90.5f / 256.0f, 250.5f / 256.0f, 255.5f / 256.0f, 95.5f / 256.0f);
    Unknown0008[86] = tOverlayRecord(-1, 220.0f, 22.0f, 234.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[87] = tOverlayRecord(-1, 220.0f, 22.0f, 212.5f / 256.0f, 0.5f / 256.0f, 219.5f / 256.0f, 233.5f / 256.0f);
    Unknown0008[88] = tOverlayRecord(-1, 62.0f, 54.0f, 0.5f / 256.0f, 0.5f / 256.0f, 61.5f / 256.0f, 53.5f / 256.0f);
    Unknown0008[89] = tOverlayRecord(-1, 62.0f, 54.0f, 0.5f / 256.0f, 65.5f / 256.0f, 126.5f / 256.0f, 53.5f / 256.0f);
    Unknown0008[90] = tOverlayRecord(-1, 62.0f, 54.0f, 57.5f / 256.0f, 65.5f / 256.0f, 126.5f / 256.0f, 110.5f / 256.0f);
    Unknown0008[91] = tOverlayRecord(-1, 62.0f, 54.0f, 57.5f / 256.0f, 0.5f / 256.0f, 61.5f / 256.0f, 110.5f / 256.0f);
    Unknown0008[92] = tOverlayRecord(-1, 62.0f, 54.0f, 0.5f / 256.0f, 193.5f / 256.0f, 254.5f / 256.0f, 53.5f / 256.0f);
    Unknown0008[93] = tOverlayRecord(-1, 62.0f, 54.0f, 0.5f / 256.0f, 129.5f / 256.0f, 190.5f / 256.0f, 53.5f / 256.0f);
    Unknown0008[94] = tOverlayRecord(-1, 62.0f, 53.0f, 58.5f / 256.0f, 129.5f / 256.0f, 190.5f / 256.0f, 110.5f / 256.0f);
    Unknown0008[95] = tOverlayRecord(-1, 62.0f, 54.0f, 58.5f / 256.0f, 193.5f / 256.0f, 254.5f / 256.0f, 111.5f / 256.0f);
    Unknown0008[96] = tOverlayRecord(-1, 254.0f, 134.0f, 0.5f / 256.0f, 2.5f / 256.0f, 255.5f / 256.0f, 133.5f / 256.0f);
    Unknown0008[97] = tOverlayRecord(-1, 35.0f, 35.0f, 193.5f / 256.0f, 0.5f / 256.0f, 34.5f / 256.0f, 227.5f / 256.0f);
    Unknown0008[98] = tOverlayRecord(-1, 13.0f, 13.0f, 180.5f / 256.0f, 144.5f / 256.0f, 132.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[99] = tOverlayRecord(-1, 13.0f, 13.0f, 180.5f / 256.0f, 132.5f / 256.0f, 144.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[100] = tOverlayRecord(-1, 12.0f, 14.0f, 179.5f / 256.0f, 117.5f / 256.0f, 128.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[101] = tOverlayRecord(-1, 12.0f, 14.0f, 192.5f / 256.0f, 117.5f / 256.0f, 128.5f / 256.0f, 179.5f / 256.0f);
    Unknown0008[102] = tOverlayRecord(-1, 24.0f, 35.0f, 193.5f / 256.0f, 36.5f / 256.0f, 59.5f / 256.0f, 227.5f / 256.0f);
    Unknown0008[103] = tOverlayRecord(-1, 24.0f, 35.0f, 193.5f / 256.0f, 59.5f / 256.0f, 36.5f / 256.0f, 227.5f / 256.0f);
    Unknown0008[104] = tOverlayRecord(-1, 24.0f, 35.0f, 227.5f / 256.0f, 36.5f / 256.0f, 59.5f / 256.0f, 193.5f / 256.0f);
    Unknown0008[105] = tOverlayRecord(-1, 24.0f, 35.0f, 227.5f / 256.0f, 59.5f / 256.0f, 36.5f / 256.0f, 193.5f / 256.0f);
    Unknown0008[106] = tOverlayRecord(-1, 15.0f, 10.0f, 193.5f / 256.0f, 163.5f / 256.0f, 177.5f / 256.0f, 202.5f / 256.0f);
    Unknown0008[107] = tOverlayRecord(-1, 17.0f, 12.0f, 196.5f / 256.0f, 144.5f / 256.0f, 160.5f / 256.0f, 207.5f / 256.0f);
    Unknown0008[108] = tOverlayRecord(-1, 35.0f, 35.0f, 155.5f / 256.0f, 82.5f / 256.0f, 116.5f / 256.0f, 189.5f / 256.0f);
    Unknown0008[109] = tOverlayRecord(-1, 35.0f, 35.0f, 155.5f / 256.0f, 82.5f / 256.0f, 116.5f / 256.0f, 189.5f / 256.0f);
    Unknown0008[110] = tOverlayRecord(-1, 28.0f, 15.0f, 152.5f / 256.0f, 200.5f / 256.0f, 227.5f / 256.0f, 166.5f / 256.0f);
    Unknown0008[111] = tOverlayRecord(-1, 28.0f, 32.0f, 167.5f / 256.0f, 200.5f / 256.0f, 227.5f / 256.0f, 198.5f / 256.0f);
    Unknown0008[112] = tOverlayRecord(-1, 28.0f, 15.0f, 152.5f / 256.0f, 228.5f / 256.0f, 255.5f / 256.0f, 166.5f / 256.0f);
    Unknown0008[113] = tOverlayRecord(-1, 28.0f, 32.0f, 167.5f / 256.0f, 228.5f / 256.0f, 255.5f / 256.0f, 198.5f / 256.0f);
    Unknown0008[114] = tOverlayRecord(-1, 20.0f, 20.0f, 152.5f / 256.0f, 120.5f / 256.0f, 139.5f / 256.0f, 171.5f / 256.0f);
    Unknown0008[115] = tOverlayRecord(-1, 20.0f, 20.0f, 152.5f / 256.0f, 180.5f / 256.0f, 199.5f / 256.0f, 171.5f / 256.0f);
    Unknown0008[116] = tOverlayRecord(-1, 20.0f, 20.0f, 152.5f / 256.0f, 160.5f / 256.0f, 179.5f / 256.0f, 171.5f / 256.0f);
    Unknown0008[117] = tOverlayRecord(-1, 20.0f, 20.0f, 152.5f / 256.0f, 140.5f / 256.0f, 159.5f / 256.0f, 171.5f / 256.0f);
    Unknown0008[118] = tOverlayRecord(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Unknown0008[119] = tOverlayRecord(-1, 19.0f, 16.0f, 194.5f / 256.0f, 116.5f / 256.0f, 98.5f / 256.0f, 209.5f / 256.0f);
    Unknown0008[120] = tOverlayRecord(-1, 19.0f, 16.0f, 194.5f / 256.0f, 98.5f / 256.0f, 116.5f / 256.0f, 209.5f / 256.0f);
    Unknown0008[121] = tOverlayRecord(-1, 16.0f, 19.0f, 192.5f / 256.0f, 78.5f / 256.0f, 93.5f / 256.0f, 210.5f / 256.0f);
    Unknown0008[122] = tOverlayRecord(-1, 16.0f, 19.0f, 210.5f / 256.0f, 78.5f / 256.0f, 93.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[123] = tOverlayRecord(-1, 16.0f, 11.0f, 182.5f / 256.0f, 162.5f / 256.0f, 177.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[124] = tOverlayRecord(-1, 16.0f, 12.0f, 181.5f / 256.0f, 145.5f / 256.0f, 160.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[125] = tOverlayRecord(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Unknown0008[126] = tOverlayRecord(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Unknown0008[127] = tOverlayRecord(-1, 30.0f, 8.0f, 213.5f / 256.0f, 255.5f / 256.0f, 226.5f / 256.0f, 220.5f / 256.0f);
    Unknown0008[128] = tOverlayRecord(-1, 33.0f, 10.0f, 200.5f / 256.0f, 255.5f / 256.0f, 223.5f / 256.0f, 209.5f / 256.0f);
    Unknown0008[129] = tOverlayRecord(-1, 30.0f, 8.0f, 213.5f / 256.0f, 226.5f / 256.0f, 255.5f / 256.0f, 220.5f / 256.0f);
    Unknown0008[130] = tOverlayRecord(-1, 33.0f, 10.0f, 200.5f / 256.0f, 223.5f / 256.0f, 255.5f / 256.0f, 209.5f / 256.0f);
    Unknown0008[131] = tOverlayRecord(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[132] = tOverlayRecord(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[133] = tOverlayRecord(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[134] = tOverlayRecord(-1, 19.0f, 19.0f, 174.5f / 256.0f, 180.5f / 256.0f, 198.5f / 256.0f, 192.5f / 256.0f);
    Unknown0008[135] = tOverlayRecord(-1, 34.0f, 34.0f, 156.5f / 256.0f, 43.5f / 256.0f, 76.5f / 256.0f, 189.5f / 256.0f);
    Unknown0008[136] = tOverlayRecord(-1, 34.0f, 34.0f, 189.5f / 256.0f, 43.5f / 256.0f, 76.5f / 256.0f, 156.5f / 256.0f);
    Unknown0008[137] = tOverlayRecord(-1, 34.0f, 34.0f, 155.5f / 256.0f, 37.5f / 256.0f, 4.5f / 256.0f, 188.5f / 256.0f);
    Unknown0008[138] = tOverlayRecord(-1, 34.0f, 34.0f, 155.5f / 256.0f, 4.5f / 256.0f, 37.5f / 256.0f, 188.5f / 256.0f);
    Unknown1610 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001F1520", func_001F7F28__14cUnknown1F8C98);
#ifdef SKIP_ASM
// The pictures of the loading screens.
void cUnknown1F8C98::func_001F7F28()
{
    Unknown0008[0] = tOverlayRecord(-1, 178.0f, 114.0f, 0.5f / 256.0f, 0.5f / 256.0f, 177.5f / 256.0f, 113.5f / 256.0f);
    Unknown0008[1] = tOverlayRecord(-1, 159.0f, 63.0f, 193.5f / 256.0f, 66.5f / 256.0f, 224.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[2] = tOverlayRecord(-1, 33.0f, 31.0f, 5.5f / 256.0f, 220.5f / 256.0f, 252.5f / 256.0f, 35.5f / 256.0f);
    Unknown0008[3] = tOverlayRecord(-1, 65.0f, 107.0f, 149.5f / 256.0f, 0.5f / 256.0f, 64.5f / 256.0f, 255.5f / 256.0f);
    Unknown0008[4] = tOverlayRecord(-1, 19.0f, 20.0f, 154.5f / 256.0f, 122.5f / 256.0f, 140.5f / 256.0f, 173.5f / 256.0f);
    Unknown0008[5] = tOverlayRecord(-1, 23.0f, 25.0f, 153.5f / 256.0f, 77.5f / 256.0f, 99.5f / 256.0f, 177.5f / 256.0f);
    Unknown0008[6] = tOverlayRecord(-1, 39.0f, 27.0f, 161.5f / 256.0f, 6.5f / 256.0f, 44.5f / 256.0f, 187.5f / 256.0f);
    Unknown0008[7] = tOverlayRecord(-1, 31.0f, 28.0f, 158.5f / 256.0f, 56.5f / 256.0f, 86.5f / 256.0f, 185.5f / 256.0f);
    Unknown0008[8] = tOverlayRecord(-1, 41.0f, 28.0f, 161.5f / 256.0f, 98.5f / 256.0f, 138.5f / 256.0f, 188.5f / 256.0f);
    Unknown0008[9] = tOverlayRecord(-1, 44.0f, 25.0f, 162.5f / 256.0f, 154.5f / 256.0f, 197.5f / 256.0f, 186.5f / 256.0f);
    Unknown0008[10] = tOverlayRecord(-1, 33.0f, 45.0f, 153.5f / 256.0f, 209.5f / 256.0f, 241.5f / 256.0f, 197.5f / 256.0f);
    Unknown0008[11] = tOverlayRecord(-1, 26.0f, 39.0f, 192.5f / 256.0f, 11.5f / 256.0f, 36.5f / 256.0f, 230.5f / 256.0f);
    Unknown0008[12] = tOverlayRecord(-1, 39.0f, 48.0f, 194.5f / 256.0f, 54.5f / 256.0f, 92.5f / 256.0f, 241.5f / 256.0f);
    Unknown0008[13] = tOverlayRecord(-1, 40.0f, 50.0f, 195.5f / 256.0f, 106.5f / 256.0f, 145.5f / 256.0f, 244.5f / 256.0f);
    Unknown0008[14] = tOverlayRecord(-1, 47.0f, 49.0f, 203.5f / 256.0f, 152.5f / 256.0f, 198.5f / 256.0f, 251.5f / 256.0f);
    Unknown0008[15] = tOverlayRecord(-1, 34.0f, 44.0f, 205.5f / 256.0f, 209.5f / 256.0f, 242.5f / 256.0f, 248.5f / 256.0f);
    Unknown0008[16] = tOverlayRecord(-1, 256.0f, 154.0f, 2.5f / 256.0f, 1.5f / 256.0f, 256.5f / 256.0f, 155.5f / 256.0f);
    Unknown0008[17] = tOverlayRecord(-1, 9.0f, 11.0f, 152.5f / 256.0f, 239.5f / 256.0f, 247.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[18] = tOverlayRecord(-1, 1.0f, 11.0f, 152.5f / 256.0f, 248.5f / 256.0f, 248.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[19] = tOverlayRecord(-1, 7.0f, 11.0f, 152.5f / 256.0f, 249.5f / 256.0f, 255.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[20] = tOverlayRecord(-1, 256.0f, 186.0f, 0.5f / 256.0f, 0.5f / 256.0f, 255.5f / 256.0f, 185.5f / 256.0f);
    Unknown0008[21] = tOverlayRecord(-1, 38.0f, 48.0f, 136.5f / 256.0f, 147.5f / 256.0f, 184.5f / 256.0f, 183.5f / 256.0f);
    Unknown0008[22] = tOverlayRecord(-1, 48.0f, 38.0f, 142.5f / 256.0f, 185.5f / 256.0f, 232.5f / 256.0f, 179.5f / 256.0f);
    Unknown0008[23] = tOverlayRecord(-1, 24.0f, 24.0f, 114.5f / 256.0f, 225.5f / 256.0f, 248.5f / 256.0f, 137.5f / 256.0f);
    Unknown0008[24] = tOverlayRecord(-1, 24.0f, 24.0f, 114.5f / 256.0f, 198.5f / 256.0f, 221.5f / 256.0f, 137.5f / 256.0f);
    Unknown0008[25] = tOverlayRecord(-1, 9.0f, 11.0f, 152.5f / 256.0f, 247.5f / 256.0f, 239.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[26] = tOverlayRecord(-1, 1.0f, 11.0f, 152.5f / 256.0f, 248.5f / 256.0f, 248.5f / 256.0f, 162.5f / 256.0f);
    Unknown0008[27] = tOverlayRecord(-1, 7.0f, 11.0f, 152.5f / 256.0f, 255.5f / 256.0f, 249.5f / 256.0f, 162.5f / 256.0f);
    Unknown1610 = 0;
}
#endif
