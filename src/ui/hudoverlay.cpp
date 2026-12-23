// Descriptive file name (the real one isn't known).
#include "common.h"
#include "stdio.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "math/eamath.h"
#include "path/pathsys.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "sound/bxaudio.h"
#include "ui/hudoverlay.h"
#include "ui/overlayman_callees.h"
#include "ui/overlayrecord.h"

extern tHUDScale D_00338008[14];
extern int D_003381E4;
extern tHUDTable D_0033CA40[];
extern tHUDLetter D_00338198[6];
extern tScoreColour D_00338120[6];

int func_0019E7A0(int points, tARGB* colour); // the colour for a score and its index
char* func_0017CCF8(char* dest, const unsigned short* src); // narrows a string
void func_001FC178(void* record, float a, float b, int arg, float c, float d);
void func_001FC728(void* record, float a, float b, int arg, float c, float d, float tileWidth, float tileHeight);

inline tHUDEntry* cHUDOverlay::getEntry(int index)
{
    return &D_0033CA40[D_003381E4].Entries[index];
}

inline const unsigned short* cHUDOverlay::getText(int id)
{
    return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id);
}
#endif

INCLUDE_ASM("ui/hudoverlay", __11cHUDOverlay);
#ifdef SKIP_ASM
cHUDOverlay::cHUDOverlay()
{
    D_00338008[0].Unknown08 = 0x14;
    D_00338008[0].Unknown10 = 288.0f;
    float position = 1.0f / 14.0f;
    for (int i = 1; i < 14; i++) {
        float next = position + 1.0f / 14.0f;
        if (next >= 0.66599226f) {
            D_00338008[i].Unknown08 = 0x12;
            if (position >= 0.66599226f) {
                D_00338008[i].Unknown10 = D_00338008[i - 1].Unknown10 - 18.0f;
            } else {
                D_00338008[i].Unknown10 = D_00338008[i - 1].Unknown10 - 28.0f;
            }
        } else if (next >= 0.33362994f) {
            D_00338008[i].Unknown08 = 0x13;
            if (position >= 0.33362994f) {
                D_00338008[i].Unknown10 = D_00338008[i - 1].Unknown10 - 18.0f;
            } else {
                D_00338008[i].Unknown10 = D_00338008[i - 1].Unknown10 - 28.0f;
            }
        } else {
            D_00338008[i].Unknown08 = 0x14;
            D_00338008[i].Unknown10 = D_00338008[i - 1].Unknown10 - 18.0f;
        }
        position = next;
    }
    func_001A1968();
    Unknown614 = D_00337C58->Unknown730->Unknown1C->Unknown08;
    D_0033CA40[0].Entries[0] = (tHUDEntry){320.0f, 240.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[1] = (tHUDEntry){66.0f, 27.0f, 0x8, 1.9f, 2.0f};
    D_0033CA40[0].Entries[2] = (tHUDEntry){71.0f, 30.0f, 0x0, 0.7f, 1.0f};
    D_0033CA40[0].Entries[3] = (tHUDEntry){66.0f, 49.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[4] = (tHUDEntry){620.0f, 24.0f, 0x8, 1.1f, 1.0f};
    D_0033CA40[0].Entries[5] = (tHUDEntry){26.0f, 460.0f, 0x0, 0.9f, 1.0f};
    D_0033CA40[0].Entries[6] = (tHUDEntry){90.0f, 430.0f, 0x0, 0.9f, 0.7f};
    D_0033CA40[0].Entries[7] = (tHUDEntry){55.0f, 90.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[8] = (tHUDEntry){0.0f, 150.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[9] = (tHUDEntry){0.0f, 0.0f, 0x20, 0.75f, 0.75f};
    D_0033CA40[0].Entries[10] = (tHUDEntry){0.0f, 18.0f, 0x20, 1.0f, 264.0f};
    D_0033CA40[0].Entries[11] = (tHUDEntry){0.0f, 282.0f, 0x23, 0.75f, 0.75f};
    D_0033CA40[0].Entries[12] = (tHUDEntry){570.0f, 450.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[13] = (tHUDEntry){320.0f, 45.0f, 0xE0, 0.9f, 0.9f};
    D_0033CA40[0].Entries[14] = (tHUDEntry){570.0f, 140.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[15] = (tHUDEntry){0.0f, 34.0f, 0x20, 1.0f, 254.0f};
    D_0033CA40[0].Entries[16] = (tHUDEntry){-45.0f, 0.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[17] = (tHUDEntry){0.0f, 0.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[18] = (tHUDEntry){21.0f, -8.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[19] = (tHUDEntry){38.0f, -10.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[20] = (tHUDEntry){50.0f, -6.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[21] = (tHUDEntry){61.0f, 4.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[22] = (tHUDEntry){0.0f, 10.0f, 0x60, 1.25f, 1.25f};
    D_0033CA40[0].Entries[23] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[24] = (tHUDEntry){-42.0f, -25.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[25] = (tHUDEntry){-27.0f, -35.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[26] = (tHUDEntry){-13.0f, -43.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[27] = (tHUDEntry){2.0f, -42.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[28] = (tHUDEntry){20.0f, -41.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[29] = (tHUDEntry){35.0f, -24.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[30] = (tHUDEntry){320.0f, 80.0f, 0xA0, 0.75f, 1.4f};
    D_0033CA40[0].Entries[31] = (tHUDEntry){320.0f, 110.0f, 0x60, 1.9f, 1.0f};
    D_0033CA40[0].Entries[32] = (tHUDEntry){320.0f, 38.0f, 0x3, 1.0f, 1.0f};
    D_0033CA40[0].Entries[33] = (tHUDEntry){320.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    D_0033CA40[0].Entries[34] = (tHUDEntry){320.0f, 240.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[0].Entries[35] = (tHUDEntry){320.0f, 160.0f, 0x60, 2.0f, 1.3f};
    D_0033CA40[0].Entries[36] = (tHUDEntry){40.0f, 46.0f, 0x60, 0.7f, 0.7f};
    D_0033CA40[0].Entries[37] = (tHUDEntry){70.0f, 50.0f, 0x60, 0.9f, 0.6f};
    D_0033CA40[0].Entries[38] = (tHUDEntry){30.0f, 46.0f, 0x0, 0.6f, 0.8f};
    D_0033CA40[0].Entries[39] = (tHUDEntry){70.0f, 46.0f, 0x0, 0.6f, 0.8f};
    D_0033CA40[0].Entries[40] = (tHUDEntry){320.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    D_0033CA40[0].Entries[41] = (tHUDEntry){320.0f, 240.0f, 0xE0, 1.0f, 1.0f};
    D_0033CA40[0].Entries[42] = (tHUDEntry){210.0f, 440.0f, 0x0, 0.7f, 1.0f};
    D_0033CA40[0].Entries[43] = (tHUDEntry){0.0f, 0.0f, 0x40, 1.7f, 0.4f};
    D_0033CA40[0].Entries[44] = (tHUDEntry){65.0f, 0.0f, 0x40, 2.2f, 0.4f};
    D_0033CA40[0].Entries[45] = (tHUDEntry){171.0f, 0.0f, 0x40, 1.7f, 0.4f};
    D_0033CA40[0].Entries[46] = (tHUDEntry){180.0f, 140.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[0].Entries[47] = (tHUDEntry){320.0f, 140.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[0].Entries[48] = (tHUDEntry){460.0f, 140.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[0].Entries[49] = (tHUDEntry){250.0f, 140.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[0].Entries[50] = (tHUDEntry){390.0f, 140.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[0].Entries[51] = (tHUDEntry){247.0f, 120.0f, 0x0, 1.2f, 1.2f};
    D_0033CA40[0].Entries[52] = (tHUDEntry){110.0f, 365.0f, 0x0, 0.6f, 0.6f};
    for (int i = 0; i < 53; i++) {
        D_0033CA40[1].Entries[i] = D_0033CA40[0].Entries[i];
        D_0033CA40[2].Entries[i] = D_0033CA40[0].Entries[i];
    }
    D_0033CA40[1].Entries[1] = (tHUDEntry){274.0f, 24.0f, 0x8, 1.8f, 1.0f};
    D_0033CA40[1].Entries[2] = (tHUDEntry){274.0f, 24.0f, 0x0, 0.5f, 1.0f};
    D_0033CA40[1].Entries[3] = (tHUDEntry){274.0f, 42.0f, 0x0, 1.1f, 1.0f};
    D_0033CA40[1].Entries[4] = (tHUDEntry){24.0f, 20.0f, 0x0, 0.9f, 1.0f};
    D_0033CA40[1].Entries[5] = (tHUDEntry){241.0f, 440.0f, 0x0, 1.1f, 1.0f};
    D_0033CA40[1].Entries[6] = (tHUDEntry){100.0f, 460.0f, 0x8, 0.9f, 0.6f};
    D_0033CA40[1].Entries[7] = (tHUDEntry){320.0f, 100.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[1].Entries[12] = (tHUDEntry){60.0f, 426.0f, 0x60, 0.8f, 0.8f};
    D_0033CA40[1].Entries[13] = (tHUDEntry){140.0f, 55.0f, 0xE0, 0.6f, 0.6f};
    D_0033CA40[1].Entries[14] = (tHUDEntry){60.0f, 120.0f, 0x0, 0.75f, 1.0f};
    D_0033CA40[1].Entries[22] = (tHUDEntry){0.0f, 13.0f, 0x60, 0.9f, 0.9f};
    D_0033CA40[1].Entries[23] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[24] = (tHUDEntry){-29.4f, -17.5f, 0x60, 0.7f, 0.7f};
    D_0033CA40[1].Entries[25] = (tHUDEntry){-18.9f, -24.5f, 0x60, 0.7f, 0.7f};
    D_0033CA40[1].Entries[26] = (tHUDEntry){-9.1f, -30.1f, 0x60, 0.7f, 0.7f};
    D_0033CA40[1].Entries[27] = (tHUDEntry){1.4f, -29.4f, 0x60, 0.7f, 0.7f};
    D_0033CA40[1].Entries[28] = (tHUDEntry){14.0f, -28.7f, 0x60, 0.7f, 0.7f};
    D_0033CA40[1].Entries[29] = (tHUDEntry){24.5f, -16.8f, 0x60, 0.7f, 0.7f};
    D_0033CA40[1].Entries[30] = (tHUDEntry){160.0f, 80.0f, 0xE0, 0.75f, 1.5f};
    D_0033CA40[1].Entries[31] = (tHUDEntry){160.0f, 110.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[1].Entries[32] = (tHUDEntry){160.0f, 70.0f, 0x3, 0.8f, 1.0f};
    D_0033CA40[1].Entries[33] = (tHUDEntry){160.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    D_0033CA40[1].Entries[34] = (tHUDEntry){160.0f, 240.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[35] = (tHUDEntry){160.0f, 160.0f, 0x60, 0.6f, 0.3f};
    D_0033CA40[1].Entries[36] = (tHUDEntry){294.0f, 65.0f, 0x60, 0.5f, 0.5f};
    D_0033CA40[1].Entries[37] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[1].Entries[38] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[1].Entries[39] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[1].Entries[40] = (tHUDEntry){160.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    D_0033CA40[1].Entries[41] = (tHUDEntry){160.0f, 240.0f, 0xE0, 0.75f, 0.75f};
    D_0033CA40[1].Entries[46] = (tHUDEntry){90.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[47] = (tHUDEntry){160.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[48] = (tHUDEntry){230.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[49] = (tHUDEntry){125.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[50] = (tHUDEntry){195.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[1].Entries[52] = (tHUDEntry){287.0f, 372.0f, 0x0, 0.47f, 0.47f};
    D_0033CA40[2].Entries[1] = (tHUDEntry){49.0f, 24.0f, 0x8, 1.8f, 1.0f};
    D_0033CA40[2].Entries[2] = (tHUDEntry){49.0f, 24.0f, 0x0, 0.5f, 1.0f};
    D_0033CA40[2].Entries[3] = (tHUDEntry){49.0f, 42.0f, 0x0, 1.1f, 1.0f};
    D_0033CA40[2].Entries[4] = (tHUDEntry){296.0f, 20.0f, 0x8, 0.9f, 1.0f};
    D_0033CA40[2].Entries[5] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[2].Entries[6] = (tHUDEntry){215.0f, 460.0f, 0x8, 0.9f, 0.6f};
    D_0033CA40[2].Entries[7] = (tHUDEntry){0.0f, 100.0f, 0x0, 1.0f, 1.0f};
    D_0033CA40[2].Entries[9] = (tHUDEntry){0.0f, 0.0f, 0x20, 0.0f, 0.0f};
    D_0033CA40[2].Entries[12] = (tHUDEntry){260.0f, 426.0f, 0x60, 0.8f, 0.8f};
    D_0033CA40[2].Entries[13] = (tHUDEntry){170.0f, 55.0f, 0xE0, 0.6f, 0.6f};
    D_0033CA40[2].Entries[14] = (tHUDEntry){260.0f, 120.0f, 0x0, 0.75f, 1.0f};
    D_0033CA40[2].Entries[22] = (tHUDEntry){0.0f, 13.0f, 0x60, 0.9f, 0.9f};
    D_0033CA40[2].Entries[23] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[24] = (tHUDEntry){-29.4f, -17.5f, 0x60, 0.7f, 0.7f};
    D_0033CA40[2].Entries[25] = (tHUDEntry){-18.9f, -24.5f, 0x60, 0.7f, 0.7f};
    D_0033CA40[2].Entries[26] = (tHUDEntry){-9.1f, -30.1f, 0x60, 0.7f, 0.7f};
    D_0033CA40[2].Entries[27] = (tHUDEntry){1.4f, -29.4f, 0x60, 0.7f, 0.7f};
    D_0033CA40[2].Entries[28] = (tHUDEntry){14.0f, -28.7f, 0x60, 0.7f, 0.7f};
    D_0033CA40[2].Entries[29] = (tHUDEntry){24.5f, -16.8f, 0x60, 0.7f, 0.7f};
    D_0033CA40[2].Entries[30] = (tHUDEntry){160.0f, 80.0f, 0xE0, 0.75f, 1.5f};
    D_0033CA40[2].Entries[31] = (tHUDEntry){160.0f, 110.0f, 0x60, 2.0f, 2.0f};
    D_0033CA40[2].Entries[32] = (tHUDEntry){160.0f, 70.0f, 0x3, 0.8f, 1.0f};
    D_0033CA40[2].Entries[33] = (tHUDEntry){160.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    D_0033CA40[2].Entries[34] = (tHUDEntry){160.0f, 240.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[35] = (tHUDEntry){160.0f, 160.0f, 0x60, 0.6f, 0.3f};
    D_0033CA40[2].Entries[36] = (tHUDEntry){68.0f, 65.0f, 0x60, 0.5f, 0.5f};
    D_0033CA40[2].Entries[37] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[2].Entries[38] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[2].Entries[39] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    D_0033CA40[2].Entries[40] = (tHUDEntry){160.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    D_0033CA40[2].Entries[41] = (tHUDEntry){160.0f, 240.0f, 0xE0, 0.75f, 0.75f};
    D_0033CA40[2].Entries[46] = (tHUDEntry){410.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[47] = (tHUDEntry){480.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[48] = (tHUDEntry){550.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[49] = (tHUDEntry){445.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[50] = (tHUDEntry){515.0f, 140.0f, 0x60, 1.0f, 1.0f};
    D_0033CA40[2].Entries[52] = (tHUDEntry){351.0f, 372.0f, 0x0, 0.47f, 0.47f};
    int course = D_0032B390.getRoster().getCourse();
    int mode = D_0032B390.getRoster().getMode();
    if (mode == 3 && course == 6) {
        Unknown0F8[0] = 800000;
        Unknown0F8[1] = 500000;
        Unknown0F8[2] = 250000;
    } else {
        if (course == 0) {
            Unknown0F8[0] = 55000;
            Unknown0F8[1] = 40000;
            Unknown0F8[2] = 25000;
        }
        if (course == 1) {
            Unknown0F8[0] = 95000;
            Unknown0F8[1] = 65000;
            Unknown0F8[2] = 35000;
        }
        if (course == 2) {
            Unknown0F8[0] = 225000;
            Unknown0F8[1] = 150000;
            Unknown0F8[2] = 75000;
        }
        if (course == 3) {
            Unknown0F8[0] = 225000;
            Unknown0F8[1] = 150000;
            Unknown0F8[2] = 75000;
        }
        if (course == 4) {
            Unknown0F8[0] = 275000;
            Unknown0F8[1] = 175000;
            Unknown0F8[2] = 125000;
        }
        if (course == 8) {
            Unknown0F8[0] = 350000;
            Unknown0F8[1] = 225000;
            Unknown0F8[2] = 100000;
        }
        if (course == 5) {
            Unknown0F8[0] = 175000;
            Unknown0F8[1] = 115000;
            Unknown0F8[2] = 75000;
        }
        if (course == 11) {
            Unknown0F8[0] = 500000;
            Unknown0F8[1] = 300000;
            Unknown0F8[2] = 150000;
        }
    }
    int raceCourse = D_0032B390.getRoster().getCourse();
    Unknown108 = 0xB000;
    Unknown10C = 0x4002B9C0;
    Unknown104 = 0;
    Unknown110 = 0;
    if (raceCourse == 8) {
        Unknown108 = 0xB400;
        Unknown10C = 0x4002BDC0;
    }
    if (D_0032B390.Roster.Count >= 2) {
        Unknown108 |= 0x200;
        Unknown10C |= 0x300;
    }
    int raceMode = D_0032B390.getRoster().getMode();
    if (raceMode == 6) {
        Unknown108 &= ~0x40000000;
        Unknown10C &= ~0x40000000;
    }
    switch (raceMode) {
    case 0:
        break;
    case 1:
    case 6:
        Unknown110 &= ~0x300;
        Unknown108 &= ~0x300;
        Unknown10C &= ~0x300;
        Unknown108 |= 0x10000000;
        Unknown10C |= 0x10000000;
        break;
    case 2:
    case 4:
    case 9:
        Unknown108 |= 0x1C410009;
        Unknown10C |= 0x1C410009;
        break;
    case 7:
        Unknown108 |= 0x30000000;
        Unknown10C |= 0x30000000;
        Unknown108 &= ~0x100;
        Unknown10C &= ~0x100;
        break;
    case 3:
    case 5:
        Unknown108 |= 0x1CD10009;
        if (D_00337C58->Unknown730->Unknown1C->Unknown7C + D_00337C58->Unknown730->Unknown1C->Unknown84 == 2) {
            Unknown10C |= 0x1CD10009;
        } else {
            Unknown10C |= 0x1DD10009;
        }
        break;
    case 8:
        Unknown110 = 0x80000;
        Unknown108 = 0x80000;
        Unknown10C = 0x80000;
        break;
    }
    Unknown108 |= 0x2000000;
    Unknown10C |= 0x2000000;
    Unknown110 |= 0x2000000;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001C0050__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001C0050(int arg)
{
    func_001A1968();
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001C0048__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001C0048(int arg)
{
    func_001A1968();
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A1968__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A1968()
{
    NumMarkers = 0;
    for (int i = 0; i < 25; i++) {
        MarkerPositions[i] = 0.0f;
        MarkerTypes[i] = -1;
    }
    MarkerTypes[0] = NumMarkers = 1;
    MarkerPositions[0] = 0.0f;
    int count = 1;
    for (int i = 0; i < D_00337FB8.getNumTrackPaths(); i++) {
        cEventPath* path = &D_00337FB8.TrackPaths[i];
        float length = path->Unknown38;
        tPathEventNode* event = path->Events;
        for (int j = 0; j < path->NumEvents; j++, event++) {
            switch (event->Type) {
            case 12:
                if (D_0032B390.Roster.Unknown31C == 8) {
                    float lapLength = D_00337FB8.func_00197EF0()->Unknown38;
                    for (int lap = 0; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!func_001A1E50(position, 0)) {
                            MarkerTypes[count] = 0;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!func_001A1E50(position, 0)) {
                        MarkerTypes[count] = 0;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            case 13:
                if (D_0032B390.Roster.Unknown31C == 8) {
                    float lapLength = D_00337FB8.func_00197EF0()->Unknown38;
                    for (int lap = 1; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!func_001A1E50(position, 2)) {
                            MarkerTypes[count] = 2;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!func_001A1E50(position, 2)) {
                        MarkerTypes[count] = 2;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            }
        }
    }
    NumMarkers = count;
    for (int i = 0; i < 4; i++) {
        tHUDRider* rider = &Riders[i];
        cBoarder* boarder = reinterpret_cast<cBoarder*>((&D_00337C58->Unknown730->Views[i])->Unknown14);
        if (boarder) {
            rider->Unknown07C = 0.0f;
            rider->Unknown080 = 0.0f;
            for (int j = 0; j < 14; j++) {
                rider->Unknown00C[j].Unknown4 = 0;
                rider->Unknown00C[j].Unknown0 = D_00338008[j].Unknown00;
            }
            rider->Unknown09C = 0;
            rider->Unknown094 = 0;
            rider->Unknown0A0 = 0;
            rider->Unknown000 = 1.0f;
            rider->Unknown084 = 1.0f;
            rider->Unknown08C = false;
            rider->Unknown090 = 0.0f;
            rider->Unknown098 = 0.0f;
            rider->Unknown088 = 0.0f;
            rider->Unknown0A4 = false;
            rider->Unknown0A8 = false;
            rider->Unknown0AC = 0.0f;
            rider->Unknown0B0 = 1.0f;
            rider->Unknown0B4 = -1;
            rider->Unknown0B8 = 0.0f;
            rider->Unknown0BC = 1.0f;
            rider->Unknown0C0 = false;
            for (int j = 0; j < D_00337C58->Unknown730->Unknown1C->getNumBoarders(); j++) {
                rider->Unknown0C4[j] = 0.0f;
            }
            for (int j = 0; j < 25; j++) {
                rider->MarkerDistances[j] = MarkerPositions[j] - boarder->func_0011EA20();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A1E50__11cHUDOverlayfi);
#ifdef SKIP_ASM
// 96.8%, see doc/problematic_functions.md
bool cHUDOverlay::func_001A1E50(float position, int type)
{
    for (int i = 0; i < 25; i++) {
        if (MarkerTypes[i] == type) {
            float distance = position - MarkerPositions[i];
            if (__builtin_fabsf(distance) < 500.0f) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A1EB0__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A1EB0()
{
    if (func_0017F158(D_00337C58->Unknown730) == 0) {
        Unknown104 = Unknown10C;
    } else if (func_0017F158(D_00337C58->Unknown730) == 1) {
        Unknown104 = Unknown108;
    } else {
        Unknown104 = Unknown110;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name.
inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A88F8__11cHUDOverlay);
#ifdef SKIP_ASM
// 97.6%, see doc/problematic_functions.md
void cHUDOverlay::func_001A88F8()
{
    func_001A1EB0();
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        cScreenOverlay::func_001A88F8();
        return;
    }
    switch (D_0032DE8C) {
    case 1:
    case 2:
    case 4:
    case 6:
    case 7:
        break;
    case 3:
    case 5: {
        int last = EA::Math::floatToInt(Unknown614);
        int time = EA::Math::floatToInt(D_00337C58->Unknown730->Unknown1C->Unknown08);
        if (time >= 1 && time <= 10 && time == last - 1) {
            int i = 0;
            do {
                cBoarder* boarder = reinterpret_cast<cBoarder*>((&D_00337C58->Unknown730->Views[i])->Unknown14);
                if (boarder && boarder->Unknown418 < 0) {
                    if (time == 10) {
                        func_00233FF0(D_00343050, boarder);
                    }
                    D_00343050->func_00216930();
                    break;
                }
                i++;
            } while (i < 4);
        }
        break;
    }
    }
    Unknown614 = EA::Math::floatToInt(D_00337C58->Unknown730->Unknown1C->Unknown08);
    for (int i = 0; i < 4; i++) {
        cBoarder* boarder = reinterpret_cast<cBoarder*>((&D_00337C58->Unknown730->Views[i])->Unknown14);
        if (boarder) {
            tHUDRider* rider = &Riders[i];
            int state = boarder->Unknown428;
            rider->Unknown09C = (rider->Unknown09C + 1) % 54;
            rider->Unknown0A0 = 0;
            rider->Unknown0A4 = false;
            if (state == 0x13 || boarder->Unknown290 == 0) {
                if (rider->Unknown09C >= 0x13) {
                    rider->Unknown0A0 = 1;
                }
            } else {
                rider->Unknown09C = 0;
            }
            cAIUnknown5820& score = boarder->Unknown5820;
            int points = score.func_00155440();
            if (points > 0 && points >= rider->Unknown004) {
                float previous = rider->Unknown004;
                rider->Unknown004 = rateslide(rider->Unknown004, points, 50);
                rider->Unknown008 = score.func_001554C0();
                if (Unknown104 & 0x10000) {
                    if (rider->Unknown004 % 100 < EA::Math::floatToInt(previous) % 100) {
                        D_00343050->func_0021A210();
                    }
                }
            } else {
                rider->Unknown004 = 0;
                rider->Unknown008 = 0;
            }
            rider->Unknown07C = rateslide(rider->Unknown07C, boarder->Unknown1C, 0.3f * (1.0f / 60.0f));
            rider->Unknown080 = rateslide(rider->Unknown080, score.func_00155410(), 0.3f * (1.0f / 60.0f));
            if (D_0032B390.Roster.getMode() == 6 && D_00337C58->Unknown730->LessonMan->func_0014EF00()) {
                rider->Unknown07C = boarder->Unknown1C;
                if (boarder->Unknown24 >= 20.0f) {
                    for (int j = 0; j < 14; j++) {
                        rider->Unknown00C[j].Unknown4 = 1;
                        rider->Unknown00C[j].Unknown0 = D_00338008[j].Unknown04;
                    }
                }
            }
            float first = rider->Unknown07C;
            float second = rider->Unknown080;
            for (int j = 0; j < 14; j++) {
                float part;
                if (first > 0.0f) {
                    rider->Unknown00C[j].Unknown4 = 1;
                    part = first / (1.0f / 14.0f);
                } else {
                    rider->Unknown00C[j].Unknown4 = 0;
                    part = (second + first) / (1.0f / 14.0f);
                }
                part = clamp(part, 0.0f, 1.0f);
                rider->Unknown00C[j].Unknown0 = part * D_00338008[j].Unknown04 + (1.0f - part) * D_00338008[j].Unknown00;
                first -= 1.0f / 14.0f;
            }
            rider->Unknown084 = 1.0f;
            rider->Unknown088 = 0.0f;
            for (int j = 0; j < 12; j++) {
                const tRiderScoreEvent& event = score.Events[j];
                if (event.getType() == 2 || event.getType() == 3) {
                    rider->Unknown084 = func_001A68F8(event.Time / event.Duration, 1.4f) + 1.0f;
                    rider->Unknown088 = event.Time / event.Duration;
                }
            }
            if (rider->Unknown090 > 0.0f) {
                rider->Unknown090 += 1.0f / 120.0f;
                if (rider->Unknown090 > 1.0f) {
                    rider->Unknown090 = 0.0f;
                }
            }
            if (~static_cast<const t4Vector&>(boarder->Unknown150) >= 3319.4443f) {
                if (!rider->Unknown08C) {
                    rider->Unknown090 = 1.0f / 120.0f;
                    rider->Unknown08C = true;
                }
            } else {
                rider->Unknown08C = false;
            }
            float position = boarder->func_001170D0();
            if (boarder->Unknown418 >= 0) {
                position = 0.0f;
            }
            for (int j = 0; j < D_00337C58->Unknown730->Unknown1C->getNumBoarders(); j++) {
                float distance = D_00337C58->Unknown730->func_001814A8(j)->func_001170D0() - position;
                rider->Unknown0C4[j] -= (rider->Unknown0C4[j] - distance) / 36.0f;
            }
            for (int j = 0; j < NumMarkers; j++) {
                float distance = MarkerPositions[j] - position;
                rider->MarkerDistances[j] -= (rider->MarkerDistances[j] - distance) / 36.0f;
            }
            if (!boarder->Unknown110) {
                if (rider->Unknown000 < 1.0f) {
                    rider->Unknown000 += 1.0f / 180.0f;
                } else {
                    rider->Unknown000 = 1.0f;
                }
            } else {
                rider->Unknown000 = 0.0f;
            }
            if (boarder->Unknown1B4 != boarder->Unknown464->Unknown40) {
                rider->Unknown0A4 = true;
            }
            if (D_0032B390.Roster.getMode() == 3 || D_0032B390.Roster.getMode() == 5) {
                if (rider->Unknown098 > 0.0f) {
                    rider->Unknown098 += 1.0f / 120.0f;
                    if (rider->Unknown098 > 1.0f) {
                        rider->Unknown098 = 0.0f;
                    }
                } else {
                    int total = boarder->Unknown5820.UnknownF0;
                    if (total >= Unknown0F8[0] && rider->Unknown094 == 2) {
                        rider->Unknown094 = 3;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (total >= Unknown0F8[1] && rider->Unknown094 == 1) {
                        rider->Unknown094 = 2;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (total >= Unknown0F8[2] && rider->Unknown094 == 0) {
                        rider->Unknown094 = 1;
                        rider->Unknown098 += 1.0f / 120.0f;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001C0060__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001C0058__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001A2C40__11cHUDOverlayiffff);

INCLUDE_ASM("ui/hudoverlay", func_001A4F70);

INCLUDE_ASM("ui/hudoverlay", func_001A6860__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A6860(int index)
{
    switch (D_00337C58->Unknown730->Unknown298) {
    case 1:
        D_003381E4 = 0;
        break;
    case 2:
        if (!D_00337C58->Unknown730->func_0017F190()) {
            if (index == 0) {
                D_003381E4 = 1;
            } else if (index == 1) {
                D_003381E4 = 2;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A68F8__11cHUDOverlayff);
#ifdef SKIP_ASM
float cHUDOverlay::func_001A68F8(float time, float scale)
{
    if (time > 0.25f) {
        return 0.0f;
    }
    float angle = time * EA::Math::kPi * 4.0f;
    float size = (1.0f - time) * 0.5f;
    if (size < 0.05f) {
        return 0.0f;
    }
    return func_00250D60(angle) * size * scale;
}
#endif

INCLUDE_ASM("ui/hudoverlay", _GLOBAL_$I$__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001A6AB8__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001A6AB8(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6AD0__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A6AD0(int index)
{
    D_003381E4 = index;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6AE0__11cHUDOverlay);
#ifdef SKIP_ASM
int cHUDOverlay::func_001A6AE0()
{
    return D_003381E4;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6AF0__11cHUDOverlayi);
#ifdef SKIP_ASM
tHUDEntry* cHUDOverlay::func_001A6AF0(int index)
{
    return &D_0033CA40[D_003381E4].Entries[index];
}
#endif

INCLUDE_ASM("ui/hudoverlay", _$_11cHUDOverlay);
#ifdef SKIP_ASM
cHUDOverlay::~cHUDOverlay()
{
}
#endif

#ifdef SKIP_ASM
// Last, so that the static initialiser comes after the file's functions.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// The file's own colours (descriptive names). Nothing but the static initialiser touches them.
static tRGB HUDMagenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB HUDPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB HUDBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB HUDDarkBlue = tRGB(0.0f, 0.0f, 0.5f);
#endif
