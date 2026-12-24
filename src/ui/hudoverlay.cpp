// Descriptive file name (the real one isn't known).
#include "common.h"
#include "stdio.h"
// In the order of the type names at the end of retail's .rodata, which is the reverse of the classes' declarations.
#include "bx/appman.h"
#ifdef SKIP_ASM
#include "object/objunknown346488.h"
#include "main/memcard.h"
#endif
#include "render/bxps2tex.h"
#include "ui/hudoverlay.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "main/textids.h"
#include "math/eamath.h"
#include "path/pathsys.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "replay/replay.h"
#include "ui/overlayman_callees.h"
#include "ui/overlayrecord.h"
#include "ui/replayoverlay.h"
#include "ui/resultsoverlay.h"
#include "ui/pausemenuoverlay.h"
#include "ui/saveoverlay.h"
#include "render/2drender.h"

// Descriptive name: How each of the HUD's 14 numbers is drawn.
extern tHUDScale gHUDNumberScales[14];
// Descriptive name: The HUD's six letters: their entry of the layout and their two pictures.
extern tHUDLetter kHUDLetters[6];

// Descriptive name: the title font.
inline cFont* getFont()
{
    return cAppMan::TheAppMan->TitleFont;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_0019E7A0__FiP5tARGB);
#ifdef SKIP_ASM
// The colour for a score and its index: the last one whose points it reaches.
int func_0019E7A0(int points, tARGB* colour)
{
    int index = 0;
    if (colour != 0) {
        colour->A = kScoreColours[0].A;
        colour->R = kScoreColours[0].R;
        colour->G = kScoreColours[0].G;
        colour->B = kScoreColours[0].B;
    }
    for (int i = 5; i >= 0; i--) {
        if (points >= kScoreColours[i].Points) {
            index = i;
            if (colour != 0) {
                colour->A = kScoreColours[i].A;
                colour->R = kScoreColours[i].R;
                colour->G = kScoreColours[i].G;
                colour->B = kScoreColours[i].B;
            }
            break;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_0019E840__FiP6tVec4F);
#ifdef SKIP_ASM
// The colour at an index, its alpha first.
void func_0019E840(int index, tVec4F* colour)
{
    colour->X = kScoreColours[index].A;
    colour->Y = kScoreColours[index].R;
    colour->Z = kScoreColours[index].G;
    colour->W = kScoreColours[index].B;
}
#endif

INCLUDE_RODATA("ui/hudoverlay", D_0038D020);

INCLUDE_RODATA("ui/hudoverlay", D_0038D060);

INCLUDE_RODATA("ui/hudoverlay", D_0038D078);

INCLUDE_RODATA("ui/hudoverlay", D_0038D090);

INCLUDE_RODATA("ui/hudoverlay", D_0038D0A8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D0C0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D0D8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D0F0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D108);

INCLUDE_RODATA("ui/hudoverlay", D_0038D120);

INCLUDE_RODATA("ui/hudoverlay", D_0038D138);

INCLUDE_RODATA("ui/hudoverlay", D_0038D150);

INCLUDE_RODATA("ui/hudoverlay", D_0038D168);

INCLUDE_RODATA("ui/hudoverlay", D_0038D180);

INCLUDE_RODATA("ui/hudoverlay", D_0038D198);

INCLUDE_RODATA("ui/hudoverlay", D_0038D1B0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D1C8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D1E0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D1F8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D210);

INCLUDE_RODATA("ui/hudoverlay", D_0038D228);

INCLUDE_RODATA("ui/hudoverlay", D_0038D240);

INCLUDE_RODATA("ui/hudoverlay", D_0038D258);

INCLUDE_RODATA("ui/hudoverlay", D_0038D270);

INCLUDE_RODATA("ui/hudoverlay", D_0038D288);

INCLUDE_RODATA("ui/hudoverlay", D_0038D2A0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D2B8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D2D0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D2E8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D300);

INCLUDE_RODATA("ui/hudoverlay", D_0038D318);

INCLUDE_RODATA("ui/hudoverlay", D_0038D330);

INCLUDE_RODATA("ui/hudoverlay", D_0038D348);

INCLUDE_RODATA("ui/hudoverlay", D_0038D360);

INCLUDE_RODATA("ui/hudoverlay", D_0038D378);

INCLUDE_RODATA("ui/hudoverlay", D_0038D390);

INCLUDE_RODATA("ui/hudoverlay", D_0038D3A8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D3C0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D3D8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D3F0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D408);

INCLUDE_RODATA("ui/hudoverlay", D_0038D420);

INCLUDE_RODATA("ui/hudoverlay", D_0038D438);

INCLUDE_RODATA("ui/hudoverlay", D_0038D450);

INCLUDE_RODATA("ui/hudoverlay", D_0038D468);

INCLUDE_RODATA("ui/hudoverlay", D_0038D480);

INCLUDE_RODATA("ui/hudoverlay", D_0038D498);

INCLUDE_RODATA("ui/hudoverlay", D_0038D4B0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D4C8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D4E0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D4F8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D510);

INCLUDE_RODATA("ui/hudoverlay", D_0038D528);

INCLUDE_RODATA("ui/hudoverlay", D_0038D540);

INCLUDE_RODATA("ui/hudoverlay", D_0038D558);

INCLUDE_RODATA("ui/hudoverlay", D_0038D570);

INCLUDE_RODATA("ui/hudoverlay", D_0038D588);

INCLUDE_RODATA("ui/hudoverlay", D_0038D5A0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D5B8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D5D0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D5E8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D600);

INCLUDE_RODATA("ui/hudoverlay", D_0038D618);

INCLUDE_RODATA("ui/hudoverlay", D_0038D630);

INCLUDE_RODATA("ui/hudoverlay", D_0038D648);

INCLUDE_RODATA("ui/hudoverlay", D_0038D660);

INCLUDE_RODATA("ui/hudoverlay", D_0038D678);

INCLUDE_RODATA("ui/hudoverlay", D_0038D690);

INCLUDE_RODATA("ui/hudoverlay", D_0038D6A8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D6C0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D6D8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D6F0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D708);

INCLUDE_RODATA("ui/hudoverlay", D_0038D720);

INCLUDE_RODATA("ui/hudoverlay", D_0038D738);

INCLUDE_RODATA("ui/hudoverlay", D_0038D750);

INCLUDE_RODATA("ui/hudoverlay", D_0038D768);

INCLUDE_RODATA("ui/hudoverlay", D_0038D780);

INCLUDE_RODATA("ui/hudoverlay", D_0038D798);

INCLUDE_RODATA("ui/hudoverlay", D_0038D7B0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D7C8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D7E0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D7F8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D810);

INCLUDE_RODATA("ui/hudoverlay", D_0038D828);

INCLUDE_RODATA("ui/hudoverlay", D_0038D840);

INCLUDE_RODATA("ui/hudoverlay", D_0038D858);

INCLUDE_RODATA("ui/hudoverlay", D_0038D870);

INCLUDE_RODATA("ui/hudoverlay", D_0038D888);

INCLUDE_RODATA("ui/hudoverlay", D_0038D8A0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D8B8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D8D0);

INCLUDE_RODATA("ui/hudoverlay", D_0038D8E8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D900);

INCLUDE_RODATA("ui/hudoverlay", D_0038D918);

INCLUDE_RODATA("ui/hudoverlay", D_0038D930);

INCLUDE_RODATA("ui/hudoverlay", D_0038D948);

INCLUDE_RODATA("ui/hudoverlay", D_0038D960);

INCLUDE_RODATA("ui/hudoverlay", D_0038D978);

INCLUDE_RODATA("ui/hudoverlay", D_0038D990);

INCLUDE_RODATA("ui/hudoverlay", D_0038D9A8);

INCLUDE_RODATA("ui/hudoverlay", D_0038D9C0);

INCLUDE_ASM("ui/hudoverlay", __11cHUDOverlay);
#ifdef SKIP_ASM
cHUDOverlay::cHUDOverlay()
{
    gHUDNumberScales[0].Unknown08 = 0x14;
    gHUDNumberScales[0].Unknown10 = 288.0f;
    float position = 1.0f / 14.0f;
    for (int i = 1; i < 14; i++) {
        float next = position + 1.0f / 14.0f;
        if (next >= 0.66599226f) {
            gHUDNumberScales[i].Unknown08 = 0x12;
            if (position >= 0.66599226f) {
                gHUDNumberScales[i].Unknown10 = gHUDNumberScales[i - 1].Unknown10 - 18.0f;
            } else {
                gHUDNumberScales[i].Unknown10 = gHUDNumberScales[i - 1].Unknown10 - 28.0f;
            }
        } else if (next >= 0.33362994f) {
            gHUDNumberScales[i].Unknown08 = 0x13;
            if (position >= 0.33362994f) {
                gHUDNumberScales[i].Unknown10 = gHUDNumberScales[i - 1].Unknown10 - 18.0f;
            } else {
                gHUDNumberScales[i].Unknown10 = gHUDNumberScales[i - 1].Unknown10 - 28.0f;
            }
        } else {
            gHUDNumberScales[i].Unknown08 = 0x14;
            gHUDNumberScales[i].Unknown10 = gHUDNumberScales[i - 1].Unknown10 - 18.0f;
        }
        position = next;
    }
    findTrackMarkers();
    Unknown614 = cAppMan::TheAppMan->Game->AI->Unknown08;
    gHUDLayouts[0].Entries[0] = (tHUDEntry){320.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[1] = (tHUDEntry){66.0f, 27.0f, 0x8, 1.9f, 2.0f};
    gHUDLayouts[0].Entries[2] = (tHUDEntry){71.0f, 30.0f, 0x0, 0.7f, 1.0f};
    gHUDLayouts[0].Entries[3] = (tHUDEntry){66.0f, 49.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[4] = (tHUDEntry){620.0f, 24.0f, 0x8, 1.1f, 1.0f};
    gHUDLayouts[0].Entries[5] = (tHUDEntry){26.0f, 460.0f, 0x0, 0.9f, 1.0f};
    gHUDLayouts[0].Entries[6] = (tHUDEntry){90.0f, 430.0f, 0x0, 0.9f, 0.7f};
    gHUDLayouts[0].Entries[7] = (tHUDEntry){55.0f, 90.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[8] = (tHUDEntry){0.0f, 150.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[9] = (tHUDEntry){0.0f, 0.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[0].Entries[10] = (tHUDEntry){0.0f, 18.0f, 0x20, 1.0f, 264.0f};
    gHUDLayouts[0].Entries[11] = (tHUDEntry){0.0f, 282.0f, 0x23, 0.75f, 0.75f};
    gHUDLayouts[0].Entries[12] = (tHUDEntry){570.0f, 450.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[13] = (tHUDEntry){320.0f, 45.0f, 0xE0, 0.9f, 0.9f};
    gHUDLayouts[0].Entries[14] = (tHUDEntry){570.0f, 140.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[15] = (tHUDEntry){0.0f, 34.0f, 0x20, 1.0f, 254.0f};
    gHUDLayouts[0].Entries[16] = (tHUDEntry){-45.0f, 0.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[17] = (tHUDEntry){0.0f, 0.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[18] = (tHUDEntry){21.0f, -8.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[19] = (tHUDEntry){38.0f, -10.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[20] = (tHUDEntry){50.0f, -6.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[21] = (tHUDEntry){61.0f, 4.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[22] = (tHUDEntry){0.0f, 10.0f, 0x60, 1.25f, 1.25f};
    gHUDLayouts[0].Entries[23] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[24] = (tHUDEntry){-42.0f, -25.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[25] = (tHUDEntry){-27.0f, -35.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[26] = (tHUDEntry){-13.0f, -43.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[27] = (tHUDEntry){2.0f, -42.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[28] = (tHUDEntry){20.0f, -41.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[29] = (tHUDEntry){35.0f, -24.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[30] = (tHUDEntry){320.0f, 80.0f, 0xA0, 0.75f, 1.4f};
    gHUDLayouts[0].Entries[31] = (tHUDEntry){320.0f, 110.0f, 0x60, 1.9f, 1.0f};
    gHUDLayouts[0].Entries[32] = (tHUDEntry){320.0f, 38.0f, 0x3, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[33] = (tHUDEntry){320.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    gHUDLayouts[0].Entries[34] = (tHUDEntry){320.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[35] = (tHUDEntry){320.0f, 160.0f, 0x60, 2.0f, 1.3f};
    gHUDLayouts[0].Entries[36] = (tHUDEntry){40.0f, 46.0f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[0].Entries[37] = (tHUDEntry){70.0f, 50.0f, 0x60, 0.9f, 0.6f};
    gHUDLayouts[0].Entries[38] = (tHUDEntry){30.0f, 46.0f, 0x0, 0.6f, 0.8f};
    gHUDLayouts[0].Entries[39] = (tHUDEntry){70.0f, 46.0f, 0x0, 0.6f, 0.8f};
    gHUDLayouts[0].Entries[40] = (tHUDEntry){320.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    gHUDLayouts[0].Entries[41] = (tHUDEntry){320.0f, 240.0f, 0xE0, 1.0f, 1.0f};
    gHUDLayouts[0].Entries[42] = (tHUDEntry){210.0f, 440.0f, 0x0, 0.7f, 1.0f};
    gHUDLayouts[0].Entries[43] = (tHUDEntry){0.0f, 0.0f, 0x40, 1.7f, 0.4f};
    gHUDLayouts[0].Entries[44] = (tHUDEntry){65.0f, 0.0f, 0x40, 2.2f, 0.4f};
    gHUDLayouts[0].Entries[45] = (tHUDEntry){171.0f, 0.0f, 0x40, 1.7f, 0.4f};
    gHUDLayouts[0].Entries[46] = (tHUDEntry){180.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[0].Entries[47] = (tHUDEntry){320.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[0].Entries[48] = (tHUDEntry){460.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[0].Entries[49] = (tHUDEntry){250.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[0].Entries[50] = (tHUDEntry){390.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[0].Entries[51] = (tHUDEntry){247.0f, 120.0f, 0x0, 1.2f, 1.2f};
    gHUDLayouts[0].Entries[52] = (tHUDEntry){110.0f, 365.0f, 0x0, 0.6f, 0.6f};
    for (int i = 0; i < 53; i++) {
        gHUDLayouts[1].Entries[i] = gHUDLayouts[0].Entries[i];
        gHUDLayouts[2].Entries[i] = gHUDLayouts[0].Entries[i];
    }
    gHUDLayouts[1].Entries[1] = (tHUDEntry){274.0f, 24.0f, 0x8, 1.8f, 1.0f};
    gHUDLayouts[1].Entries[2] = (tHUDEntry){274.0f, 24.0f, 0x0, 0.5f, 1.0f};
    gHUDLayouts[1].Entries[3] = (tHUDEntry){274.0f, 42.0f, 0x0, 1.1f, 1.0f};
    gHUDLayouts[1].Entries[4] = (tHUDEntry){24.0f, 20.0f, 0x0, 0.9f, 1.0f};
    gHUDLayouts[1].Entries[5] = (tHUDEntry){241.0f, 440.0f, 0x0, 1.1f, 1.0f};
    gHUDLayouts[1].Entries[6] = (tHUDEntry){100.0f, 460.0f, 0x8, 0.9f, 0.6f};
    gHUDLayouts[1].Entries[7] = (tHUDEntry){320.0f, 100.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[12] = (tHUDEntry){60.0f, 426.0f, 0x60, 0.8f, 0.8f};
    gHUDLayouts[1].Entries[13] = (tHUDEntry){140.0f, 55.0f, 0xE0, 0.6f, 0.6f};
    gHUDLayouts[1].Entries[14] = (tHUDEntry){60.0f, 120.0f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[1].Entries[22] = (tHUDEntry){0.0f, 13.0f, 0x60, 0.9f, 0.9f};
    gHUDLayouts[1].Entries[23] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[24] = (tHUDEntry){-29.4f, -17.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[1].Entries[25] = (tHUDEntry){-18.9f, -24.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[1].Entries[26] = (tHUDEntry){-9.1f, -30.1f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[1].Entries[27] = (tHUDEntry){1.4f, -29.4f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[1].Entries[28] = (tHUDEntry){14.0f, -28.7f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[1].Entries[29] = (tHUDEntry){24.5f, -16.8f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[1].Entries[30] = (tHUDEntry){160.0f, 80.0f, 0xE0, 0.75f, 1.5f};
    gHUDLayouts[1].Entries[31] = (tHUDEntry){160.0f, 110.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[1].Entries[32] = (tHUDEntry){160.0f, 70.0f, 0x3, 0.8f, 1.0f};
    gHUDLayouts[1].Entries[33] = (tHUDEntry){160.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    gHUDLayouts[1].Entries[34] = (tHUDEntry){160.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[35] = (tHUDEntry){160.0f, 160.0f, 0x60, 0.6f, 0.3f};
    gHUDLayouts[1].Entries[36] = (tHUDEntry){294.0f, 65.0f, 0x60, 0.5f, 0.5f};
    gHUDLayouts[1].Entries[37] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[1].Entries[38] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[1].Entries[39] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[1].Entries[40] = (tHUDEntry){160.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    gHUDLayouts[1].Entries[41] = (tHUDEntry){160.0f, 240.0f, 0xE0, 0.75f, 0.75f};
    gHUDLayouts[1].Entries[46] = (tHUDEntry){90.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[47] = (tHUDEntry){160.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[48] = (tHUDEntry){230.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[49] = (tHUDEntry){125.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[50] = (tHUDEntry){195.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[1].Entries[52] = (tHUDEntry){287.0f, 372.0f, 0x0, 0.47f, 0.47f};
    gHUDLayouts[2].Entries[1] = (tHUDEntry){49.0f, 24.0f, 0x8, 1.8f, 1.0f};
    gHUDLayouts[2].Entries[2] = (tHUDEntry){49.0f, 24.0f, 0x0, 0.5f, 1.0f};
    gHUDLayouts[2].Entries[3] = (tHUDEntry){49.0f, 42.0f, 0x0, 1.1f, 1.0f};
    gHUDLayouts[2].Entries[4] = (tHUDEntry){296.0f, 20.0f, 0x8, 0.9f, 1.0f};
    gHUDLayouts[2].Entries[5] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[2].Entries[6] = (tHUDEntry){215.0f, 460.0f, 0x8, 0.9f, 0.6f};
    gHUDLayouts[2].Entries[7] = (tHUDEntry){0.0f, 100.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[9] = (tHUDEntry){0.0f, 0.0f, 0x20, 0.0f, 0.0f};
    gHUDLayouts[2].Entries[12] = (tHUDEntry){260.0f, 426.0f, 0x60, 0.8f, 0.8f};
    gHUDLayouts[2].Entries[13] = (tHUDEntry){170.0f, 55.0f, 0xE0, 0.6f, 0.6f};
    gHUDLayouts[2].Entries[14] = (tHUDEntry){260.0f, 120.0f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[2].Entries[22] = (tHUDEntry){0.0f, 13.0f, 0x60, 0.9f, 0.9f};
    gHUDLayouts[2].Entries[23] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[24] = (tHUDEntry){-29.4f, -17.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[2].Entries[25] = (tHUDEntry){-18.9f, -24.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[2].Entries[26] = (tHUDEntry){-9.1f, -30.1f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[2].Entries[27] = (tHUDEntry){1.4f, -29.4f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[2].Entries[28] = (tHUDEntry){14.0f, -28.7f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[2].Entries[29] = (tHUDEntry){24.5f, -16.8f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[2].Entries[30] = (tHUDEntry){160.0f, 80.0f, 0xE0, 0.75f, 1.5f};
    gHUDLayouts[2].Entries[31] = (tHUDEntry){160.0f, 110.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[2].Entries[32] = (tHUDEntry){160.0f, 70.0f, 0x3, 0.8f, 1.0f};
    gHUDLayouts[2].Entries[33] = (tHUDEntry){160.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    gHUDLayouts[2].Entries[34] = (tHUDEntry){160.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[35] = (tHUDEntry){160.0f, 160.0f, 0x60, 0.6f, 0.3f};
    gHUDLayouts[2].Entries[36] = (tHUDEntry){68.0f, 65.0f, 0x60, 0.5f, 0.5f};
    gHUDLayouts[2].Entries[37] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[2].Entries[38] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[2].Entries[39] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[2].Entries[40] = (tHUDEntry){160.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    gHUDLayouts[2].Entries[41] = (tHUDEntry){160.0f, 240.0f, 0xE0, 0.75f, 0.75f};
    gHUDLayouts[2].Entries[46] = (tHUDEntry){410.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[47] = (tHUDEntry){480.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[48] = (tHUDEntry){550.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[49] = (tHUDEntry){445.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[50] = (tHUDEntry){515.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[2].Entries[52] = (tHUDEntry){351.0f, 372.0f, 0x0, 0.47f, 0.47f};
    int course = gGameData.getRoster()->getCourse();
    int mode = gGameData.getRoster()->getMode();
    if (mode == kGameModePracticeShowoff && course == 6) {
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
    int raceCourse = gGameData.getRoster()->getCourse();
    Unknown108 = 0xB000;
    Unknown10C = 0x4002B9C0;
    Unknown104 = 0;
    Unknown110 = 0;
    if (raceCourse == 8) {
        Unknown108 = 0xB400;
        Unknown10C = 0x4002BDC0;
    }
    if (gGameData.Roster.Count >= 2) {
        Unknown108 |= 0x200;
        Unknown10C |= 0x300;
    }
    int raceMode = gGameData.getRoster()->getMode();
    if (raceMode == kGameModeLesson) {
        Unknown108 &= ~0x40000000;
        Unknown10C &= ~0x40000000;
    }
    switch (raceMode) {
    case kGameModePracticeKnockdown:
        break;
    case kGameModePracticeFreeride:
    case kGameModeLesson:
        Unknown110 &= ~0x300;
        Unknown108 &= ~0x300;
        Unknown10C &= ~0x300;
        Unknown108 |= 0x10000000;
        Unknown10C |= 0x10000000;
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeTest:
        Unknown108 |= 0x1C410009;
        Unknown10C |= 0x1C410009;
        break;
    case kGameModePracticeTimedRace:
        Unknown108 |= 0x30000000;
        Unknown10C |= 0x30000000;
        Unknown108 &= ~0x100;
        Unknown10C &= ~0x100;
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        Unknown108 |= 0x1CD10009;
        if (cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated + cAppMan::TheAppMan->Game->AI->Unknown84 == 2) {
            Unknown10C |= 0x1CD10009;
        } else {
            Unknown10C |= 0x1DD10009;
        }
        break;
    case kGameModeDemo:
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

INCLUDE_ASM("ui/hudoverlay", onShow__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::onShow(int arg)
{
    findTrackMarkers();
}
#endif

INCLUDE_ASM("ui/hudoverlay", onHide__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::onHide(int arg)
{
    findTrackMarkers();
}
#endif

INCLUDE_ASM("ui/hudoverlay", findTrackMarkers__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::findTrackMarkers()
{
    NumMarkers = 0;
    for (int i = 0; i < 25; i++) {
        MarkerPositions[i] = 0.0f;
        MarkerTypes[i] = -1;
    }
    MarkerTypes[0] = NumMarkers = 1;
    MarkerPositions[0] = 0.0f;
    int count = 1;
    for (int i = 0; i < gPaths.getNumTrackPaths(); i++) {
        cEventPath* path = &gPaths.TrackPaths[i];
        float length = path->BaseDistanceLeft;
        tPathEventNode* event = path->Events;
        for (int j = 0; j < path->NumEvents; j++, event++) {
            switch (event->Type) {
            case 12:
                if (gGameData.Roster.Course == 8) {
                    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
                    for (int lap = 0; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!hasMarkerNear(position, 0)) {
                            MarkerTypes[count] = 0;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!hasMarkerNear(position, 0)) {
                        MarkerTypes[count] = 0;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            case 13:
                if (gGameData.Roster.Course == 8) {
                    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
                    for (int lap = 1; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!hasMarkerNear(position, 2)) {
                            MarkerTypes[count] = 2;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!hasMarkerNear(position, 2)) {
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
        cBoarder* boarder = (&cAppMan::TheAppMan->Game->Views[i])->Boarder;
        if (boarder) {
            rider->Unknown07C = 0.0f;
            rider->Unknown080 = 0.0f;
            for (int j = 0; j < 14; j++) {
                rider->Unknown00C[j].Unknown4 = 0;
                rider->Unknown00C[j].Unknown0 = gHUDNumberScales[j].Unknown00;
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
            for (int j = 0; j < cAppMan::TheAppMan->Game->AI->getNumRiders(); j++) {
                rider->Unknown0C4[j] = 0.0f;
            }
            for (int j = 0; j < 25; j++) {
                rider->MarkerDistances[j] = MarkerPositions[j] - boarder->getTotalPathDistance();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", hasMarkerNear__11cHUDOverlayfi);
#ifdef SKIP_ASM
bool cHUDOverlay::hasMarkerNear(float position, int type)
{
    for (int i = 0; i < 25; i++) {
        if (MarkerTypes[i] == type) {
            float distance = position - MarkerPositions[i];
            if (EA::Math::fAbs(distance) < 500.0f) {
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
    if (func_0017F158(cAppMan::TheAppMan->Game) == 0) {
        Unknown104 = Unknown10C;
    } else if (func_0017F158(cAppMan::TheAppMan->Game) == 1) {
        Unknown104 = Unknown108;
    } else {
        Unknown104 = Unknown110;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", updateOverlay__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::updateOverlay()
{
    func_001A1EB0();
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        cScreenOverlay::updateOverlay();
        return;
    }
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeFreeride:
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeLesson:
    case kGameModePracticeTimedRace:
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff: {
        int last = EA::Math::floatToInt(Unknown614);
        int time = EA::Math::floatToInt(cAppMan::TheAppMan->Game->AI->Unknown08);
        if (time >= 1 && time <= 10 && time == last - 1) {
            int i = 0;
            do {
                cBoarder* boarder = (&cAppMan::TheAppMan->Game->Views[i])->Boarder;
                if (boarder && boarder->FinishTime < 0) {
                    if (time == 10) {
                        SayTenSecondsLeft(gpBXAudio, boarder);
                    }
                    gpBXAudio->CountdownBeep();
                    break;
                }
                i++;
            } while (i < 4);
        }
        break;
    }
    }
    Unknown614 = EA::Math::floatToInt(cAppMan::TheAppMan->Game->AI->Unknown08);
    for (int i = 0; i < 4; i++) {
        cBoarder* boarder = (&cAppMan::TheAppMan->Game->Views[i])->Boarder;
        if (boarder) {
            tHUDRider* rider = &Riders[i];
            eControlState state = boarder->ControlState;
            rider->Unknown09C = (rider->Unknown09C + 1) % 54;
            rider->Unknown0A0 = 0;
            rider->Unknown0A4 = false;
            if (state == CS_Wipeout || boarder->SurfaceType == 0) {
                if (rider->Unknown09C >= 0x13) {
                    rider->Unknown0A0 = 1;
                }
            } else {
                rider->Unknown09C = 0;
            }
            cRiderMetrix& score = boarder->RiderMetrix;
            int points = score.getCurTrickPointsWithMult();
            if (points > 0 && points >= rider->Unknown004) {
                float previous = rider->Unknown004;
                rider->Unknown004 = rateslide(rider->Unknown004, points, 50);
                rider->Unknown008 = score.getCurTrickPoints();
                if (Unknown104 & 0x10000) {
                    if (rider->Unknown004 % 100 < EA::Math::floatToInt(previous) % 100) {
                        gpBXAudio->PlayPointsCount();
                    }
                }
            } else {
                rider->Unknown004 = 0;
                rider->Unknown008 = 0;
            }
            rider->Unknown07C = rateslide(rider->Unknown07C, boarder->BoostPowerBar, 0.3f * (1.0f / 60.0f));
            rider->Unknown080 = rateslide(rider->Unknown080, score.getCurTrickPower(), 0.3f * (1.0f / 60.0f));
            if (gGameData.getRoster()->getMode() == 6 && cAppMan::TheAppMan->Game->LessonMan->isOnLastPage()) {
                rider->Unknown07C = boarder->BoostPowerBar;
                if (boarder->UberStateSec >= 20.0f) {
                    for (int j = 0; j < 14; j++) {
                        rider->Unknown00C[j].Unknown4 = 1;
                        rider->Unknown00C[j].Unknown0 = gHUDNumberScales[j].Unknown04;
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
                part = bracket(0.0f, part, 1.0f);
                rider->Unknown00C[j].Unknown0 = part * gHUDNumberScales[j].Unknown04 +
                    (1.0f - part) * gHUDNumberScales[j].Unknown00;
                first -= 1.0f / 14.0f;
            }
            rider->Unknown084 = 1.0f;
            rider->Unknown088 = 0.0f;
            for (int j = 0; j < 12; j++) {
                const tRiderScoreEvent& event = score.Events[j];
                if (event.getType() == 2 || event.getType() == 3) {
                    rider->Unknown084 = getBounceOffset(event.Time / event.Duration, 1.4f) + 1.0f;
                    rider->Unknown088 = event.Time / event.Duration;
                }
            }
            if (rider->Unknown090 > 0.0f) {
                rider->Unknown090 += 1.0f / 120.0f;
                if (rider->Unknown090 > 1.0f) {
                    rider->Unknown090 = 0.0f;
                }
            }
            if (~static_cast<const t4Vector&>(boarder->Velocity) >= 3319.4443f) {
                if (!rider->Unknown08C) {
                    rider->Unknown090 = 1.0f / 120.0f;
                    rider->Unknown08C = true;
                }
            } else {
                rider->Unknown08C = false;
            }
            float position = boarder->getDistanceLeft();
            if (boarder->FinishTime >= 0) {
                position = 0.0f;
            }
            for (int j = 0; j < cAppMan::TheAppMan->Game->AI->getNumRiders(); j++) {
                float distance = cAppMan::TheAppMan->Game->getRider(j)->getDistanceLeft() - position;
                rider->Unknown0C4[j] -= (rider->Unknown0C4[j] - distance) / 36.0f;
            }
            for (int j = 0; j < NumMarkers; j++) {
                float distance = MarkerPositions[j] - position;
                rider->MarkerDistances[j] -= (rider->MarkerDistances[j] - distance) / 36.0f;
            }
            if (!boarder->RaceRanking) {
                if (rider->Unknown000 < 1.0f) {
                    rider->Unknown000 += 1.0f / 180.0f;
                } else {
                    rider->Unknown000 = 1.0f;
                }
            } else {
                rider->Unknown000 = 0.0f;
            }
            if (boarder->IsRidingFakie != boarder->Entry->IsGoofy) {
                rider->Unknown0A4 = true;
            }
            if (gGameData.getRoster()->getMode() == 3 || gGameData.getRoster()->getMode() == 5) {
                // Retail forms the address of the totals here (0x1A26D8) and reads the points from it.
                const tRiderStats& totals = boarder->RiderMetrix.Totals;
                if (rider->Unknown098 > 0.0f) {
                    rider->Unknown098 += 1.0f / 120.0f;
                    if (rider->Unknown098 > 1.0f) {
                        rider->Unknown098 = 0.0f;
                    }
                } else {
                    if (totals.TotalPoints >= Unknown0F8[0] && rider->Unknown094 == 2) {
                        rider->Unknown094 = 3;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (totals.TotalPoints >= Unknown0F8[1] && rider->Unknown094 == 1) {
                        rider->Unknown094 = 2;
                        rider->Unknown098 += 1.0f / 120.0f;
                    } else if (totals.TotalPoints >= Unknown0F8[2] && rider->Unknown094 == 0) {
                        rider->Unknown094 = 1;
                        rider->Unknown098 += 1.0f / 120.0f;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", renderBack__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::renderBack()
{
    if (cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->Flags) {
        return;
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->getRaceResultsOverlay()->isManagerActive()) {
        return;
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay()->isManagerActive()) {
        return;
    }
    if (cAppMan::TheAppMan->Game->LessonMan && cAppMan::TheAppMan->Game->LessonMan->func_0014EF38()) {
        return;
    }
    float scaleX = 640.0f / cAppMan::TheAppMan->GraphicsMan->GetScreenWidth();
    float scaleY = 480.0f / cAppMan::TheAppMan->GraphicsMan->GetScreenHeight();
    for (int i = 0; i < cAppMan::TheAppMan->Game->NumViews; i++) {
        selectLayout(i);
        tGameView* view = &cAppMan::TheAppMan->Game->Views[i];
        drawPictures(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX,
            view->Window.H * scaleY);
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", renderFront__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::renderFront()
{
    if (cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->Flags) {
        return;
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->getRaceResultsOverlay()->isManagerActive()) {
        return;
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay()->isManagerActive()) {
        return;
    }
    if (cAppMan::TheAppMan->Game->LessonMan && cAppMan::TheAppMan->Game->LessonMan->func_0014EF38()) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(5);
    float scaleX = 640.0f / graphics->GetScreenWidth();
    float scaleY = 480.0f / graphics->GetScreenHeight();
    for (int i = 0; i < cAppMan::TheAppMan->Game->NumViews; i++) {
        selectLayout(i);
        tGameView* view = &cAppMan::TheAppMan->Game->Views[i];
        drawText(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX, view->Window.H * scaleY);
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", drawPictures__11cHUDOverlayiffff);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
// Draws one view's shapes and the texts of the score events. The panel positions are the layout's, moved by the view's.
void cHUDOverlay::drawPictures(int index, float top, float left, float width, float height)
{
    int layout = gHUDLayout;
    cBoarder* boarder = cAppMan::TheAppMan->Game->getView(index)->Boarder;
    tHUDRider* rider = &Riders[index];
    float alpha;
    if (cAppMan::TheAppMan->Game->OverlayMan->isInputBlocked() || boarder->FinishTime >= 0) {
        alpha = 0.5f;
    } else {
        alpha = 1.0f;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    graphics->SetDrawLayer(6);
    if (Unknown104 & 0x1000000) {
        int medal = rider->Unknown094;
        if (medal) {
            int shape = medal + 0x26;
            const tHUDEntry& entry = *getEntry(36);
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            float scale = entry.ScaleX + getBounceOffset(rider->Unknown098, 0.7f);
            drawPicture(shape, left + entry.X, top + entry.Y, entry.Flags, scale, scale);
        }
    }
    if (Unknown104 & 0x1000) {
        float meterAlpha = alpha;
        int layer = graphics->GetDrawLayer();
        if (rider->Unknown00C[0].Unknown0 == gHUDNumberScales[0].Unknown00) {
            meterAlpha = 0.5f;
        }
        const tHUDEntry& meter = *getEntry(14);
        float x = meter.X + left;
        float y = meter.Y + top;
        graphics->SetDrawLayer(8);
        int last = -1;
        for (int i = 0; i < 14; i++) {
            float size = rider->Unknown00C[i].Unknown0;
            float scale = meter.ScaleX;
            int shape = 0x15;
            gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
            if (rider->Unknown00C[i].Unknown4) {
                last = i;
                shape = gHUDNumberScales[i].Unknown08;
                scale *= rider->Unknown084;
            }
            drawPicture(shape, x + gHUDNumberScales[i].Unknown0C, y + gHUDNumberScales[i].Unknown10, 0x60,
                          scale * size, size);
        }
        graphics->SetDrawLayer(layer);
        gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
        {
            const tHUDEntry& part = *getEntry(15);
            drawPicture(0x17, x + part.X, y + part.Y, part.Flags, part.ScaleX, part.ScaleY);
        }
        if (Unknown104 & 0x2000) {
            const tHUDEntry& entry = *getEntry(22);
            rider->Unknown0A8 = true;
            float entryX = x + entry.X;
            float entryY = y + entry.Y;
            float time = boarder->UberStateSec;
            if (time > 0.0f) {
                float elapsed = 20.0f - time;
                float part;
                if (elapsed < 0.7f) {
                    part = elapsed / 0.7f;
                } else {
                    part = time / 19.3f;
                }
                rider->Unknown0AC = part * 40.0f;
                float speed = (1.0f - rider->Unknown0AC / 40.0f) * 0.15f;
                float spin = rider->Unknown0B0;
                if (boarder->FinishTime < 0) {
                    rider->Unknown0B0 = spin - speed;
                }
                if (spin <= -3.0f) {
                    spin = 1.0f - EA::Math::fAbs(spin + 3.0f);
                    rider->Unknown0B0 = spin;
                } else if (spin <= -2.0f) {
                    spin = EA::Math::fAbs(spin + 2.0f);
                } else if (spin < -1.0f) {
                    spin = -(spin + 2.0f);
                }
                gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                gShapeRenderer.Colour.A *= meterAlpha;
                drawPicture(0x25, entryX, entryY - rider->Unknown0AC, entry.Flags, entry.ScaleX * spin, entry.ScaleY);
            } else {
                rider->Unknown0B0 = 1.0f;
                rider->Unknown0AC = 0.0f;
                gShapeRenderer.setColour(tARGB(0.7f, 1.0f, 1.0f, 1.0f));
                gShapeRenderer.Colour.A *= meterAlpha;
                drawPicture(0x26, entryX, entryY - rider->Unknown0AC, entry.Flags, entry.ScaleX, entry.ScaleY);
            }
        }
        if (Unknown104 & 0x8000) {
            const tHUDEntry& first = *getEntry(23);
            const tHUDEntry& second = *getEntry(22);
            rider->Unknown0C0 = true;
            float entryX = x + first.X + second.X;
            float entryY = y + first.Y + second.Y - rider->Unknown0AC;
            gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            gShapeRenderer.Colour.A *= alpha;
            int count = boarder->RiderMetrix.Totals.NumUberTricks;
            for (int i = 0; i < 6; i++) {
                const tHUDEntry& entry = *getEntry(kHUDLetters[i].Entry);
                if (i < count) {
                    drawPicture(kHUDLetters[i].OnShape, entryX + entry.X, entryY + entry.Y, entry.Flags,
                                  entry.ScaleX, entry.ScaleY);
                } else {
                    drawPicture(kHUDLetters[i].OffShape, entryX + entry.X, entryY + entry.Y, entry.Flags,
                                  entry.ScaleX, entry.ScaleY);
                }
            }
        } else {
            rider->Unknown0C0 = false;
        }
        if (Unknown104 & 0x4000) {
            if (rider->Unknown088 > 0.0f && !rider->Unknown0C0 && !rider->Unknown0A8) {
                int frame = static_cast<int>(rider->Unknown088 * 14.0f) % 7;
                const tHUDEntry& entry = *getEntry(16);
                float entryX = x + entry.X;
                float entryY = y + entry.Y;
                int layer = graphics->GetDrawLayer();
                graphics->SetDrawLayer(8);
                if (gHUDNumberScales[last].Unknown08 == 0x12) {
                    gShapeRenderer.setColour(1.0f, 246.0f / 255.0f, 56.0f / 255.0f, 36.0f / 255.0f);
                } else if (gHUDNumberScales[last].Unknown08 == 0x13) {
                    gShapeRenderer.setColour(1.0f, 243.0f / 255.0f, 168.0f / 255.0f, 16.0f / 255.0f);
                } else {
                    gShapeRenderer.setColour(1.0f, 251.0f / 255.0f, 251.0f / 255.0f, 86.0f / 255.0f);
                }
                switch (frame) {
                case 5:
                case 6:
                    {
                        const tHUDEntry& part = *getEntry(21);
                        drawPicture(0x11, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 4:
                    {
                        const tHUDEntry& part = *getEntry(20);
                        drawPicture(0x10, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 3:
                    {
                        const tHUDEntry& part = *getEntry(19);
                        drawPicture(0xF, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 2:
                    {
                        const tHUDEntry& part = *getEntry(18);
                        drawPicture(0xE, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 1:
                    {
                        const tHUDEntry& part = *getEntry(17);
                        drawPicture(0xD, entryX + part.X, entryY + part.Y, part.Flags, part.ScaleX, part.ScaleY);
                    }
                case 0:
                    break;
                }
                graphics->SetDrawLayer(layer);
            }
        }
    }
    if (Unknown104 & 0x80) {
        const tHUDEntry& entry = *getEntry(12);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        if (rider->Unknown0A4) {
            drawPicture(0x18, left + entry.X, top + entry.Y, entry.Flags, entry.ScaleX, entry.ScaleY);
        }
    }
    if (Unknown104 & 0x100) {
        int layer = graphics->GetDrawLayer();
        float length = gPaths.getMainPath()->BaseDistanceLeft;
        const tHUDEntry& bar = *getEntry(7);
        const tHUDEntry& track = *getEntry(8);
        graphics->SetDrawLayer(10);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        float x = left + bar.X + track.X;
        float y = top + bar.Y + track.Y;
        if (layout == 0 || layout == 1) {
            drawPicture(3, x, y, 0x48, track.ScaleX, bar.ScaleY);
        } else {
            drawPicture(2, x, y, 0x40, bar.ScaleX, bar.ScaleY);
        }
        for (int i = 0; i < cAppMan::TheAppMan->Game->AI->getNumRiders(); i++) {
            cBoarder* other = cAppMan::TheAppMan->Game->getRider(i);
            if (other != boarder && length > 0.0f) {
                float distance = rider->Unknown0C4[i] / 20000.0f;
                if (other->DistanceLeft < 0.0f) {
                    distance = boarder->getDistanceLeft();
                }
                if (distance > -1.0f && distance < 1.0f) {
                    float offset = distance * 150.0f;
                    float fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                    if (fade < 0.0f) {
                        fade = alpha;
                    } else {
                        fade = (1.0f - fade) * alpha;
                    }
                    gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                    if (other->Entry->SlotId >= 0) {
                        graphics->SetDrawLayer(9);
                        if (layout == 2) {
                            drawPicture(1, x, y + offset, 0x40, bar.ScaleX, bar.ScaleY);
                        } else if (layout == 1) {
                            drawPicture(4, x, y + offset, 0x48, bar.ScaleX, bar.ScaleY);
                        }
                    } else {
                        graphics->SetDrawLayer(8);
                        if (layout == 0 || layout == 2) {
                            drawPicture(5, x, y + offset, 0x40, bar.ScaleX, bar.ScaleY);
                        } else {
                            drawPicture(6, x, y + offset, 0x48, bar.ScaleX, bar.ScaleY);
                        }
                    }
                }
            }
        }
        graphics->SetDrawLayer(7);
        for (int i = 0; i < NumMarkers; i++) {
            float distance = rider->MarkerDistances[i] / 20000.0f;
            if (distance > -1.0f && distance < 1.0f) {
                float offset = distance * 150.0f;
                float fade;
                if (offset > 0.0f) {
                    fade = (EA::Math::fAbs(distance) - 0.25f) * 4.0f;
                } else {
                    fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                }
                if (fade < 0.0f) {
                    fade = alpha;
                } else if (fade > 1.0f) {
                    fade = 0.0f;
                } else {
                    fade = (1.0f - fade) * alpha;
                }
                gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                int shape = 0;
                switch (MarkerTypes[i]) {
                case 1:
                    if (offset > 0.0f) {
                        offset = 0.0f;
                    }
                    shape = 7;
                    break;
                case 0:
                    shape = 8;
                    break;
                case 2:
                    shape = 8;
                    break;
                }
                float markerX = left + bar.X + track.X;
                float markerY = top + bar.Y + track.Y + offset;
                switch (layout) {
                case 0:
                    drawPicture(shape, markerX, markerY, 8, bar.ScaleX, bar.ScaleY);
                    drawPicture(shape, markerX, markerY, 1, bar.ScaleX, bar.ScaleY);
                    break;
                case 1:
                    drawPicture(shape, markerX, markerY, 8, bar.ScaleX, bar.ScaleY);
                    break;
                case 2:
                    drawPicture(shape, markerX, markerY, 1, bar.ScaleX, bar.ScaleY);
                    break;
                }
            }
        }
        graphics->SetPixelTest(1, 0, 0.08f);
        graphics->SetDrawLayer(layer);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        const tHUDEntry& end = *getEntry(9);
        if (end.ScaleX > 0.0f) {
            const tHUDEntry& otherEnd = *getEntry(11);
            const tHUDEntry& middle = *getEntry(10);
            float barX = left + bar.X;
            float barY = top + bar.Y;
            drawPicture(9, barX + end.X, barY + end.Y, end.Flags, end.ScaleX, end.ScaleY);
            drawPicture(10, barX + middle.X, barY + middle.Y, middle.Flags, middle.ScaleX, middle.ScaleY);
            drawPicture(9, barX + otherEnd.X, barY + otherEnd.Y, otherEnd.Flags, otherEnd.ScaleX, otherEnd.ScaleY);
        }
        graphics->SetPixelTest(1, 2, 0.08f);
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    bool shown = false;
    if (Unknown104 & 0x4000000) {
        for (int i = 0; i < 12; i++) {
            const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
            if (event.Type == 15) {
                char name[32];
                char points[32];
                float textX = width * 0.5f;
                shown = true;
                float nameY = 175.0f;
                float pointsY = 225.0f;
                float scale = 0.94f;
                if (layout != 0) {
                    scale = 0.6f;
                }
                float size = scale;
                float fade = (1.0f - event.Time / event.Duration) * alpha;
                float shift = getFont()->MaxCharHeight * (size - scale) * 0.5f;
                int tier = boarder->RiderMetrix.getComboCount(event.getValue());
                if (tier == 2) {
                    narrowText(name, appText(kOvCombo1));
                } else if (tier == 3) {
                    narrowText(name, appText(kOvCombo2));
                } else if (tier == 4) {
                    narrowText(name, appText(kOvCombo3));
                } else if (tier >= 5) {
                    narrowText(name, appText(kOvCombo4));
                }
                sprintf(points, "+%d", event.getValue());
                float x = left + textX;
                gShapeRenderer.setColour(fade, 0.953f, 0.729f, 0.106f);
                getFont()->textCentred(size, x, top + nameY - shift, name);
                getFont()->textCentred(size, x - 15.0f, top + pointsY - shift, points);
            }
        }
    }
    bool shownSecond = false;
    if (Unknown104 & 0x8000000) {
        for (int i = 0; i < 12; i++) {
            const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
            if (event.Type == 16) {
                char name[32];
                char points[32];
                float textX = width * 0.5f;
                shownSecond = true;
                float nameY = 175.0f;
                float pointsY = 225.0f;
                if (shown) {
                    nameY = 275.0f;
                    pointsY = 325.0f;
                }
                float scale = 0.94f;
                if (layout != 0) {
                    scale = 0.6f;
                }
                float size = scale;
                float fade = (1.0f - event.Time / event.Duration) * alpha;
                float shift = getFont()->MaxCharHeight * (size - scale) * 0.5f;
                narrowText(name, appText(kHUDBigAirBonus));
                sprintf(points, "+%d", event.getValue());
                float x = left + textX;
                gShapeRenderer.setColour(fade, 0.953f, 0.729f, 0.106f);
                getFont()->textCentred(size, x, top + nameY - shift, name);
                getFont()->textCentred(size, x - 15.0f, top + pointsY - shift, points);
            }
        }
    }
    if (Unknown104 & 0x10000000) {
        if (!shown || !shownSecond) {
            for (int i = 0; i < 12; i++) {
                const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
                if (event.Type == 4) {
                    float textX = width * 0.5f;
                    float textY = 210.0f;
                    if (shown || shownSecond) {
                        textY = 300.0f;
                    }
                    float scale = 1.0f;
                    if (layout != 0) {
                        scale = 0.7f;
                    }
                    float x = left + textX;
                    float y = top + textY;
                    gShapeRenderer.setColour((1.0f - event.Time / event.Duration) * alpha, 0.953f, 0.729f, 0.106f);
                    getFont()->textCentred(scale, x, y, appText(kHUDKnockdown));
                }
            }
        }
    }
    if (Unknown104 & 0x40000000) {
        const tHUDEntry& entry = *getEntry(52);
        for (int i = 0; i < 12; i++) {
            if (boarder->RiderMetrix.getEvent(i).Type == 17) {
                float x = entry.X;
                float y = entry.Y;
                float scale = entry.ScaleX;
                int layer = graphics->GetDrawLayer();
                graphics->SetDrawLayer(7);
                gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                gShapeRenderer.Colour.A = alpha;
                drawPicture(0x35, x, y, 0x60, scale, scale);
                graphics->SetDrawLayer(layer);
            }
        }
    }
    if (Unknown104 & 0x10000) {
        const tHUDEntry& entry = *getEntry(30);
        if (rider->Unknown008 > 0) {
            float scale = entry.ScaleX;
            if (Unknown104 & 0x2000000) {
                float y = top + entry.Y;
                float x = left + entry.X;
                int layer = graphics->GetDrawLayer();
                if (rider->Unknown008 < kScoreColours[0].Points) {
                    rider->Unknown0B4 = 0;
                    rider->Unknown0B8 = 0.0f;
                }
                tARGB colour;
                int level = func_0019E7A0(rider->Unknown008, &colour);
                if (level != rider->Unknown0B4) {
                    if (rider->Unknown0B8 != 0.0f) {
                        rider->Unknown0BC = cAppMan::TheAppMan->TimerTick - rider->Unknown0B8 / 0.8f * 18.0f;
                    } else {
                        rider->Unknown0B8 = 0.0f;
                        rider->Unknown0BC = cAppMan::TheAppMan->TimerTick;
                    }
                    rider->Unknown0B4 = level;
                } else {
                    float age = cAppMan::TheAppMan->TimerTick - rider->Unknown0BC;
                    if (age <= 36.0f) {
                        if (age < 18.0f) {
                            rider->Unknown0B8 = scale * 0.8f * age / 18.0f;
                        } else {
                            rider->Unknown0B8 = scale * 0.8f * (1.0f - (age - 18.0f) / 36.0f);
                        }
                    } else {
                        rider->Unknown0B8 = 0.0f;
                    }
                }
                scale += rider->Unknown0B8;
                gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
                graphics->SetDrawLayer(layer + 2);
                float textWidth = drawNumber(this, rider->Unknown008, entry.Flags, x, y, scale, 0.0f);
                graphics->SetDrawLayer(layer);
                gShapeRenderer.setColour(alpha * colour.A, colour.R, colour.G, colour.B);
                float boxHeight = getFont()->MaxCharHeight * scale + scale * 14.0f;
                float endWidth = static_cast<tOverlayRecord*>(getPicture(Pictures, PICTURE_NUMBER_BOX_LEFT))->ScaleX +
                    boxHeight * 0.37f;
                y -= scale * 7.0f;
                drawPictureTiled(getOverlayPicture(PICTURE_NUMBER_BOX_MIDDLE), x, y, textWidth, boxHeight, 0x20,
                    textWidth, 1.0f);
                drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_LEFT), x - textWidth * 0.5f, y, endWidth,
                    boxHeight, 8);
                drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_RIGHT), x + textWidth * 0.5f, y, endWidth,
                    boxHeight, 0);
            } else {
                gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
                drawNumber(this, rider->Unknown008, entry.Flags, left + entry.X, top + entry.Y, scale, 0.0f);
            }
        } else {
            rider->Unknown0B4 = -1;
        }
        if (boarder->FinishTime < 0) {
            for (int i = 0; i < 12; i++) {
                const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
                if (event.getType() == 2 || event.getType() == 3) {
                    float time = event.Time / event.Duration;
                    const tHUDEntry& target = *getEntry(4);
                    float path = time * time + time;
                    float x = left + entry.X + (target.X - entry.X) * path;
                    float scale = 1.0f - time * 0.5f;
                    scale *= rider->Unknown084 * entry.ScaleY * entry.ScaleX;
                    float y = top + entry.Y + (target.Y - entry.Y) * path;
                    float fade = (1.0f - time) * alpha;
                    if (event.getType() == 3) {
                        gShapeRenderer.setColour(fade, 1.0f, 0.5f, 0.5f);
                    } else {
                        gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                    }
                    int layer = graphics->GetDrawLayer();
                    if (Unknown104 & 0x2000000) {
                        graphics->SetDrawLayer(layer + 2);
                    }
                    float textWidth = drawNumber(this, event.getValue(), entry.Flags, x, y, scale, 0.0f);
                    if (Unknown104 & 0x2000000) {
                        tARGB colour;
                        graphics->SetDrawLayer(layer);
                        func_0019E7A0(event.Unknown10, &colour);
                        gShapeRenderer.setColour(fade * colour.A, colour.R, colour.G, colour.B);
                        float boxHeight = getFont()->MaxCharHeight * scale + scale * 14.0f;
                        float endWidth =
                            static_cast<tOverlayRecord*>(getPicture(Pictures, PICTURE_NUMBER_BOX_LEFT))->ScaleX +
                            boxHeight * 0.37f;
                        y -= scale * 7.0f;
                        drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_MIDDLE), x, y, textWidth, boxHeight,
                            0x20);
                        drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_LEFT), x - textWidth * 0.5f, y, endWidth,
                            boxHeight, 8);
                        drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_RIGHT), x + textWidth * 0.5f, y,
                            endWidth, boxHeight, 0);
                    }
                } else if (event.getType() == 1) {
                    float time = event.Time / event.Duration;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    drawNumber(this, event.getValue(), entry.Flags, left + entry.X, top + entry.Y, entry.ScaleX, time);
                } else if (event.getType() == 14) {
                    float time = event.Time / event.Duration;
                    const tHUDEntry& target = *getEntry(41);
                    float scale = target.ScaleX + time * 0.75f;
                    float x = left + target.X;
                    float y = top + target.Y;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    getFont()->textCentred(scale, x, y, appText(kOvCombo));
                }
            }
        }
    }
    if (Unknown104 & 0x400000) {
        for (int i = 0; i < 12; i++) {
            const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
            const tHUDEntry& entry = *getEntry(13);
            if (event.Type == 11) {
                float time = event.Time / event.Duration * 2.0f;
                float x = left + entry.X;
                float y = top + entry.Y;
                if (time < 1.0f) {
                    gShapeRenderer.setColour((1.0f - time) * alpha, 0.0f, 1.0f, 1.0f);
                    getFont()->textCentred(entry.ScaleX, x, y, appText(kOvTimeBonus));
                }
            } else if (event.Type == 10) {
                float time = event.Time / event.Duration * 2.0f;
                float x = left + entry.X;
                float y = top + entry.Y;
                if (time < 1.0f) {
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    getFont()->textCentred(entry.ScaleX, x, y, appText(kOvCheckpoint));
                }
            }
        }
    }
    if (Unknown104 & 0x800000) {
        if (!boarder->hasFinishedWaiting() && boarder->FinishTime < 0) {
            float time = cAppMan::TheAppMan->Game->AI->Unknown08;
            if (time < 11.0f && time > 1.0f) {
                const tHUDEntry& entry = *getEntry(40);
                int seconds = EA::Math::floatToInt(time);
                float part = time - seconds;
                gShapeRenderer.setColour(part * alpha, 230.0f / 255.0f, 24.0f / 255.0f, 24.0f / 255.0f);
                drawNumber(this, seconds, entry.Flags, left + entry.X, top + entry.Y, entry.ScaleX + (1.0f - part),
                              0.0f);
            }
        }
    }
}
#endif

INCLUDE_RODATA("ui/hudoverlay", D_0038DA60);

INCLUDE_ASM("ui/hudoverlay", drawText__11cHUDOverlayiffff);
#ifdef SKIP_ASM
void cHUDOverlay::drawText(int index, float top, float left, float width, float height)
{
    cBoarder* boarder = (&cAppMan::TheAppMan->Game->Views[index])->Boarder;
    cFont* font = getFont();
    float lineHeight = font->MaxCharHeight;
    int layout = gHUDLayout;
    tHUDRider* rider = &Riders[index];
    float alpha;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (cAppMan::TheAppMan->Game->OverlayMan->isInputBlocked() || boarder->FinishTime >= 0) {
        alpha = 0.35f;
    } else {
        alpha = 1.0f;
    }
    graphics->SetDrawLayer(7);
    if (Unknown104 & 0x200) {
        const tHUDEntry& entry = *getEntry(1);
        const tHUDEntry& suffix = *getEntry(2);
        int position = boarder->RaceRanking;
        int suffixes[4] = {kOvFirst, kOvSecond, kOvThird, kOvFourth};
        int place = position + 1;
        if (position == 0) {
            gShapeRenderer.setColour(alpha, 243.0f / 255.0f, 186.0f / 255.0f, 27.0f / 255.0f);
        } else {
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        }
        drawNumber(this, place, entry.Flags, left + entry.X, top + entry.Y, entry.ScaleX, 0.0f);
        float x = left + suffix.X;
        float y = top + suffix.Y;
        if (place >= 5) {
            place = 4;
        }
        font->textShadowed(suffix.ScaleX, x, y, appText(suffixes[place - 1]));
    }
    if (Unknown104 & 1) {
        if (cAppMan::TheAppMan->Game->AI->CurrentAIState != 3) {
            const tHUDEntry& entry = *getEntry(5);
            if (entry.ScaleX > 0.0f) {
                float fade = alpha;
                int time = boarder->getRaceTime();
                if (boarder->FinishTime >= 0 && layout == 1) {
                    cBoarder* other = cAppMan::TheAppMan->Game->Views[1].Boarder;
                    if (other->FinishTime < 0 && !cAppMan::TheAppMan->Game->OverlayMan->isInputBlocked()) {
                        fade = 1.0f;
                    }
                    if (time < other->getRaceTime()) {
                        time = other->getRaceTime();
                    }
                }
                tRect extent;
                unsigned short text[24];
                formatRaceTime(time, text);
                gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                if (entry.Flags & 0x60) {
                    font->textExtent(text, &extent, entry.ScaleX);
                    float x = left + entry.X;
                    float y = top + entry.Y;
                    if (entry.Flags & 0x20) {
                        x -= extent.W * 0.5f;
                    }
                    if (entry.Flags & 0x40) {
                        y -= extent.H * 0.5f;
                    }
                    font->textShadowed(entry.ScaleX, x, y, text);
                } else {
                    font->textShadowed(entry.ScaleX, left + entry.X, top + entry.Y - lineHeight * entry.ScaleX, text);
                }
            }
        }
    }
    if (Unknown104 & 0x20000000) {
        const tHUDEntry& entry = *getEntry(51);
        if (entry.ScaleX > 0.0f && (layout == 0 || layout == 1)) {
            int target = gGameData.Roster.TimeToBeat;
            cBoarder* first = cAppMan::TheAppMan->Game->Views[0].Boarder;
            cBoarder* second = cAppMan::TheAppMan->Game->Views[1].Boarder;
            bool finished = first->FinishTime >= 0;
            cBoarder* shown = finished && second ? second : first;
            if (shown->getRaceTime() >= 0) {
                target -= shown->getRaceTime();
            }
            float fade = 1.0f;
            float scale = entry.ScaleX;
            if (first->FinishTime >= 0 && (!second || second->FinishTime >= 0)) {
                fade = alpha;
            }
            if (layout != 0 || boarder->FinishTime < 0) {
                float seconds = target / 100.0f;
                if (seconds > 0.0f && seconds < 10.0f) {
                    float part = seconds - static_cast<int>(seconds);
                    if (part < 0.5f) {
                        scale += part * 2.0f * 0.7f;
                    } else {
                        scale += (1.0f - part) * 2.0f * 0.7f;
                    }
                }
                unsigned short text[24];
                tRect extent;
                formatSignedTime(target, text);
                if (seconds > 0.0f) {
                    gShapeRenderer.setColour(fade, 0.0f, 0.85f, 0.0f);
                } else {
                    gShapeRenderer.setColour(fade, 0.9f, 0.1f, 0.1f);
                }
                if (entry.Flags & 0x60) {
                    font->textExtent(text, &extent, scale);
                    float x = left + entry.X;
                    float y = top + entry.Y;
                    if (entry.Flags & 0x20) {
                        x -= extent.W * 0.5f;
                    }
                    if (entry.Flags & 0x40) {
                        y -= extent.H * 0.5f;
                    }
                    font->textShadowed(scale, x, y, text);
                } else {
                    float grown = scale - entry.ScaleX;
                    font->textShadowed(scale, left + entry.X - grown * 65.0f, top + entry.Y - grown * 10.0f - scale,
                        text);
                }
            }
        }
    }
    if (Unknown104 & 0x800) {
        char speedText[16];
        char unit[16];
        float speed = ~static_cast<const t4Vector&>(boarder->Velocity);
        if (gGameData.Options.Settings.UseMph) {
            sprintf(speedText, "%d", static_cast<int>(speed * 0.0223693624f));
            sprintf(unit, " mph");
        } else {
            sprintf(speedText, "%d", static_cast<int>(speed * (0.01f * 0.001f * 3600.0f)));
            sprintf(unit, " km/h");
        }
        const tHUDEntry& entry = *getEntry(6);
        float bounce = getBounceOffset(rider->Unknown090, 1.5f);
        float textWidth = font->textExtent(speedText, 0, entry.ScaleX + bounce);
        float scale = entry.ScaleX + bounce;
        float x = left + entry.X;
        float y = top + entry.Y;
        float unitHeight = lineHeight * (entry.ScaleY + bounce);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(scale, x - textWidth, y - lineHeight * scale, speedText);
        font->textShadowed(entry.ScaleY + bounce, x, y - unitHeight, unit);
    }
    if ((Unknown104 & 0x1000200) == 0x200) {
        char text[4];
        text[0] = '/';
        text[1] = '0' + cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated;
        text[2] = 0;
        const tHUDEntry& entry = *getEntry(3);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(entry.ScaleX, left + entry.X, top + entry.Y, text);
    }
    if (Unknown104 & 0x400) {
        for (int i = 0; i < 12; i++) {
            cRiderMetrix& score = boarder->RiderMetrix;
            const tRiderScoreEvent& event = score.Events[i];
            if (event.Type == 13) {
                const tHUDEntry& entry = *getEntry(35);
                float time = event.Time / event.Duration;
                float scale = entry.ScaleY + entry.ScaleX * time;
                float fade = (1.0f - time) * alpha;
                unsigned short text[32];
                if (event.getValue() - 1 == 1) {
                    copyText(text, appText(kHUD_finallap));
                } else {
                    formatText(text, appText(kHUD_lapstogo), event.getValue() - 1);
                }
                float textWidth = font->textExtent(text, 0, scale);
                gShapeRenderer.setColour(fade, 1.0f, 224.0f / 255.0f, 35.0f / 255.0f);
                font->textShadowed(scale, left + entry.X - textWidth * 0.5f, top + entry.Y, text);
                break;
            }
        }
    }
    if (Unknown104 & 8) {
        const tHUDEntry& entry = *getEntry(4);
        char text[16];
        sprintf(text, "%d", boarder->RiderMetrix.Totals.TotalPoints);
        float x = left + entry.X;
        float scale = entry.ScaleX * rider->Unknown084;
        if (entry.Flags & 8) {
            x -= font->textExtent(text, 0, scale);
        }
        if (rider->Unknown084 != 1.0f) {
            gShapeRenderer.setColour(alpha, 0.0f, 1.0f, 0.0f);
        } else {
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        }
        font->textShadowed(scale, x, top + entry.Y, text);
    }
    if (Unknown104 & 0x100000) {
        for (int i = 0; i < 12; i++) {
            cRiderMetrix& score = boarder->RiderMetrix;
            const tRiderScoreEvent& event = score.Events[i];
            if (event.Type == 12) {
                const tHUDEntry& entry = *getEntry(31);
                if (event.getValue() == 2) {
                    gShapeRenderer.setColour(alpha, 1.0f, 224.0f / 255.0f, 35.0f / 255.0f);
                } else if (event.getValue() == 3) {
                    gShapeRenderer.setColour(alpha, 1.0f, 120.0f / 255.0f, 10.0f / 255.0f);
                } else if (event.getValue() == 5) {
                    gShapeRenderer.setColour(alpha, 253.0f / 255.0f, 0.0f, 0.0f);
                }
                char text[4];
                text[0] = 'X';
                text[1] = event.getValue() + '0';
                text[2] = 0;
                float textWidth = font->textExtent(text, 0, entry.ScaleX);
                font->textShadowed(entry.ScaleX, left + entry.X - textWidth * 0.5f, top + entry.Y, text);
                break;
            }
        }
    }
    if (Unknown104 & 0x20000) {
        int flag;
        const char* text = boarder->RiderMetrix.getShownTrickName(&flag);
        const tHUDEntry& entry = *getEntry(32);
        tARGB colour(alpha, 1.0f, 221.0f / 255.0f, 0.0f);
        if (text) {
            drawWrappedText(text, left + entry.X, top + height - entry.Y, width * 0.4f, entry.ScaleX, colour,
                entry.Flags);
        } else if (!cAppMan::TheAppMan->Game->LessonMan && boarder->UberStateSec > 0.0f &&
                   gGameData.getRank(boarder->Entry->SlotId) >= 8 && boarder->FinishTime < 0) {
            cPlayer* player = cAppMan::TheAppMan->Game->AI->getPlayerByPad(boarder->Entry->SlotId);
            float part = boarder->UberStateSec / 5.0f;
            if (part > 1.0f) {
                part = 1.0f;
            }
            if (boarder->func_0011F430()) {
                part = 1.0f;
            }
            float fade = part * alpha;
            tARGB titleColour(fade, 1.0f, 0.0f, 0.0f);
            float titleY = height - height * 0.16f;
            float trickY = height - height * 0.09f;
            if (cAppMan::TheAppMan->Game->NumViews == 2) {
                titleY = height - height * 0.2f;
                trickY = height - height * 0.14f;
            }
            int trick = boarder->Unknown28 + 0x19;
            if (cAppMan::TheAppMan->Game->AI->Tick & 0x20) {
                gShapeRenderer.setColour(titleColour);
                cFont* titleFont = reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont);
                titleFont->textCentred(entry.ScaleX, left + entry.X, top + titleY, appText(kHUD_ubertrick));
            }
            cPauseMenuOverlay* overlay = cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay();
            cGameTrickInfo* info = overlay->getTrickInfo();
            info->setTrick(player->Input, boarder->Entry->Rider, trick);
            gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
            info->draw(player->Input, left + width * 0.5f, top + trickY);
        }
    }
    if (Unknown104 & 0x400000) {
        for (int i = 0; i < 12; i++) {
            cRiderMetrix& score = boarder->RiderMetrix;
            const tRiderScoreEvent& event = score.Events[i];
            unsigned short text[32];
            if (event.Type == 11) {
                const tHUDEntry& entry = *getEntry(13);
                float time = event.Time / event.Duration * 2.0f;
                if (time > 1.0f) {
                    int value = event.getValue();
                    time -= 1.0f;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 0.0f, 1.0f, 0.0f);
                    formatText(text, appText(kHUD_numseconds), value);
                    float x = left + entry.X;
                    float textWidth = font->textExtent(text, 0, entry.ScaleY);
                    font->textShadowed(entry.ScaleY, x - textWidth * 0.5f,
                        top + entry.Y - lineHeight * entry.ScaleY * 0.5f, text);
                }
                break;
            } else if (event.Type == 10) {
                const tHUDEntry& entry = *getEntry(13);
                float time = event.Time / event.Duration * 2.0f;
                if (time > 1.0f) {
                    time -= 1.0f;
                    float fade = (1.0f - time) * alpha;
                    if (event.getValue() < 0) {
                        gShapeRenderer.setColour(fade, 1.0f, 0.0f, 0.0f);
                        text[0] = '-';
                        formatRaceTime(-event.getValue(), text + 1);
                    } else {
                        gShapeRenderer.setColour(fade, 0.0f, 1.0f, 0.0f);
                        text[0] = '+';
                        formatRaceTime(event.getValue(), text + 1);
                    }
                    float x = left + entry.X;
                    float textWidth = font->textExtent(text, 0, entry.ScaleY);
                    font->textShadowed(entry.ScaleY, x - textWidth * 0.5f,
                        top + entry.Y - lineHeight * entry.ScaleY * 0.5f, text);
                }
                break;
            }
        }
    }
    if (Unknown104 & 0x100) {
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        const tHUDEntry& bar = *getEntry(7);
        const tHUDEntry& track = *getEntry(8);
        for (int i = 0; i < NumMarkers; i++) {
            float distance = rider->MarkerDistances[i];
            distance /= 20000.0f;
            if (distance > -1.0f && distance < 1.0f) {
                float offset = distance * 150.0f;
                float fade;
                if (offset > 0.0f) {
                    fade = (EA::Math::fAbs(distance) - 0.25f) * 4.0f;
                } else {
                    fade = (EA::Math::fAbs(distance) - 0.5f) * 2.0f;
                }
                if (fade < 0.0f) {
                    fade = alpha;
                } else if (fade > 1.0f) {
                    fade = 0.0f;
                } else {
                    fade = (1.0f - fade) * alpha;
                }
                float x = left + bar.X + track.X;
                float scale = 0.5f;
                float y = bar.Y + track.Y - lineHeight * scale;
                gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                switch (MarkerTypes[i]) {
                case 0:
                case 1:
                case 2: {
                    int id = kHUD_finish;
                    if (MarkerTypes[i] != 1) {
                        if (MarkerTypes[i] == 0) {
                            id = kHUD_checkpoint;
                        } else if (MarkerTypes[i] == 2) {
                            id = kHUD_lap;
                        }
                    }
                    float textWidth = font->textExtent(appText(id), 0, scale);
                    if (offset > 0.0f && MarkerTypes[i] == 1) {
                        offset = 0.0f;
                    }
                    if (layout == 0) {
                        x -= 20.0f;
                    } else if (layout == 1) {
                        x -= textWidth + 3.0f;
                    } else {
                        x += 3.0f;
                    }
                    font->textShadowed(scale, x, y + offset, appText(id));
                    break;
                }
                case -1:
                    break;
                }
            }
        }
    }
    if (Unknown104 & 0x1000000) {
        if (cAppMan::TheAppMan->Game->AI->getNumRiders() == 1) {
            const tHUDEntry& entry = *getEntry(37);
            unsigned short goal[32];
            unsigned short points[32];
            unsigned short name[32];
            unsigned short title[32];
            formatText(title, appText(kHUD_medal));
            switch (rider->Unknown094) {
            case 3:
                formatText(name, appText(kMEDAL_gold_caps_tf));
                break;
            case 2:
                formatText(name, appText(kMEDAL_silver_caps_tf));
                formatText(goal, appText(kHUD_forgold));
                usprintf(points, "%d", Unknown0F8[0]);
                break;
            case 1:
                formatText(name, appText(kMEDAL_bronze_caps_tf));
                formatText(goal, appText(kHUD_forsilver));
                usprintf(points, "%d", Unknown0F8[1]);
                break;
            case 0:
                formatText(goal, appText(kMEDAL_bronze_caps_tf));
                usprintf(points, "%d", Unknown0F8[2]);
                break;
            }
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            if (rider->Unknown098 != 0.0f) {
                float bounce = getBounceOffset(rider->Unknown098, 0.7f);
                float nameScale = entry.ScaleX + bounce;
                float titleScale = entry.ScaleY + bounce;
                font->textShadowed(nameScale, left + entry.X, top + entry.Y - lineHeight * nameScale, name);
                font->textShadowed(titleScale, left + entry.X, top + entry.Y, title);
            } else if (rider->Unknown094 < 3) {
                const tHUDEntry& next = rider->Unknown094 == 0 ? *getEntry(38) : *getEntry(39);
                font->textShadowed(next.ScaleX, left + next.X, top + next.Y - lineHeight * next.ScaleX, goal);
                font->textShadowed(next.ScaleY, left + next.X, top + next.Y, points);
            }
        }
    }
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (replay && replay->ReplayError && replay->State == kGameRecording) {
        cFont* errorFont = reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont);
        if (replay->ShowError > 0) {
            float scale = 1.0f;
            float textWidth = errorFont->textExtent(appText(kOVReplayFull), 0, scale);
            float x = left + width * 0.5f - textWidth * 0.5f;
            float y = top + height - 30.0f;
            gShapeRenderer.setColour(alpha, 1.0f, 198.0f / 255.0f, 0.0f);
            errorFont->textShadowed(scale, x, y, appText(kOVReplayFull));
        }
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", selectLayout__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::selectLayout(int index)
{
    switch (cAppMan::TheAppMan->Game->NumViews) {
    case 1:
        gHUDLayout = 0;
        break;
    case 2:
        if (!cAppMan::TheAppMan->Game->getSplitMode()) {
            if (index == 0) {
                gHUDLayout = 1;
            } else if (index == 1) {
                gHUDLayout = 2;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", getBounceOffset__11cHUDOverlayff);
#ifdef SKIP_ASM
float cHUDOverlay::getBounceOffset(float time, float scale)
{
    if (time > 0.25f) {
        return 0.0f;
    }
    float angle = time * EA::Math::kPi * 4.0f;
    float size = (1.0f - time) * 0.5f;
    if (size < 0.05f) {
        return 0.0f;
    }
    return fSin(angle) * size * scale;
}
#endif

INCLUDE_ASM("ui/hudoverlay", _GLOBAL_$I$func_0019E7A0__FiP5tARGB);

INCLUDE_ASM("ui/hudoverlay", func_001A6AB8__9c2DRenderRC5tARGB);

INCLUDE_ASM("ui/hudoverlay", setLayout__11cHUDOverlayi);

INCLUDE_ASM("ui/hudoverlay", getLayout__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", getEntry__11cHUDOverlayi);

INCLUDE_ASM("ui/hudoverlay", _$_11cHUDOverlay);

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

INCLUDE_RODATA("ui/hudoverlay", _vt$11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", __tf11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001A6B88);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.

// Descriptive name: How each of the HUD's 14 numbers is drawn. The constructor works out the picture and the angle again.
tHUDScale gHUDNumberScales[14] = {
    { 0.2f, 1.0f, 0x14, 0.0f, 288.0f },
    { 0.2f, 1.0f, 0x14, 0.0f, 270.0f },
    { 0.2f, 1.0f, 0x14, 0.0f, 252.0f },
    { 0.2f, 1.0f, 0x14, 0.0f, 234.0f },
    { 0.2f, 1.0f, 0x14, 0.0f, 216.0f },
    { 0.2f, 1.0f, 0x13, 0.0f, 188.0f },
    { 0.2f, 1.0f, 0x13, 0.0f, 170.0f },
    { 0.2f, 1.0f, 0x13, 0.0f, 152.0f },
    { 0.2f, 1.0f, 0x13, 0.0f, 134.0f },
    { 0.2f, 1.0f, 0x12, 0.0f, 106.0f },
    { 0.2f, 1.0f, 0x12, 0.0f, 88.0f },
    { 0.2f, 1.0f, 0x12, 0.0f, 70.0f },
    { 0.2f, 1.0f, 0x12, 0.0f, 52.0f },
    { 0.2f, 1.0f, 0x12, 0.0f, 34.0f },
};

// Descriptive name: The colours of the scores, and the points each starts at. Alpha first.
tScoreColour kScoreColours[6] = {
    { 0.0f, 0.85f, 120.0f / 255.0f, 220.0f / 255.0f, 0.0f },
    { 1001.0f, 0.7f, 45.0f / 255.0f, 196.0f / 255.0f, 1.0f },
    { 2501.0f, 0.85f, 254.0f / 255.0f, 220.0f / 255.0f, 30.0f / 255.0f },
    { 4001.0f, 0.85f, 253.0f / 255.0f, 150.0f / 255.0f, 37.0f / 255.0f },
    { 7501.0f, 0.85f, 189.0f / 255.0f, 60.0f / 255.0f, 60.0f / 255.0f },
    { 11501.0f, 0.7f, 27.0f / 255.0f, 32.0f / 255.0f, 57.0f / 255.0f },
};

// The letters: the part of the layout, and the pictures of the letter that is off and on.
tHUDLetter kHUDLetters[6] = {
    { 24, 0x19, 0x1F },
    { 25, 0x1A, 0x20 },
    { 26, 0x1B, 0x21 },
    { 27, 0x1C, 0x22 },
    { 28, 0x1D, 0x23 },
    { 29, 0x1E, 0x24 },
};

// Without values, so that GCC writes them last. gHUDLayouts is in ui/overlayman.cpp.
cPadDevice* gOverlayInputPad;
int gHUDLayout;
