// Descriptive file name (the real one isn't known).
#include "common.h"
#include "stdio.h"
// Keep the order of the includes (doc/decomp_workflow.md).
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
#include "ui/medalpoints.h"
#include "ui/overlayman_callees.h"
#include "ui/overlayrecord.h"
#include "ui/replayoverlay.h"
#include "ui/resultsoverlay.h"
#include "ui/pausemenuoverlay.h"
#include "ui/saveoverlay.h"
#include "render/2drender.h"

// Descriptive name: the 14 parts of the boost meter, from the bottom.
extern tHUDMeterPart gHUDMeterParts[NUM_HUD_METER_PARTS];
// Descriptive name: The HUD's six letters: their entry of the layout and their two pictures.
extern tHUDLetter kHUDLetters[6];

// Descriptive name: the title font.
inline cFont* getFont()
{
    return cAppMan::TheAppMan->TitleFont;
}
#endif

INCLUDE_ASM("ui/hudoverlay", getScoreColour__FiP5tARGB);
#ifdef SKIP_ASM
// Descriptive name: the colour for a score, and its index: the last one whose points it reaches.
int getScoreColour(int points, tARGB* colour)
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

INCLUDE_ASM("ui/hudoverlay", getScoreColourAt__FiP5tARGB);
#ifdef SKIP_ASM
// The colour at an index, its alpha first.
void getScoreColourAt(int index, tARGB* colour)
{
    colour->A = kScoreColours[index].A;
    colour->R = kScoreColours[index].R;
    colour->G = kScoreColours[index].G;
    colour->B = kScoreColours[index].B;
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
    // The parts of the boost meter from the bottom: 18 from one to the next, 28 where the colour changes.
    gHUDMeterParts[0].Picture = PICTURE_METER_YELLOW;
    gHUDMeterParts[0].Y = 288.0f;
    float position = 1.0f / 14.0f;
    for (int i = 1; i < NUM_HUD_METER_PARTS; i++) {
        float next = position + 1.0f / 14.0f;
        if (next >= kBoostLevelHigh) {
            gHUDMeterParts[i].Picture = PICTURE_METER_RED;
            if (position >= kBoostLevelHigh) {
                gHUDMeterParts[i].Y = gHUDMeterParts[i - 1].Y - 18.0f;
            } else {
                gHUDMeterParts[i].Y = gHUDMeterParts[i - 1].Y - 28.0f;
            }
        } else if (next >= kBoostLevelMedium) {
            gHUDMeterParts[i].Picture = PICTURE_METER_ORANGE;
            if (position >= kBoostLevelMedium) {
                gHUDMeterParts[i].Y = gHUDMeterParts[i - 1].Y - 18.0f;
            } else {
                gHUDMeterParts[i].Y = gHUDMeterParts[i - 1].Y - 28.0f;
            }
        } else {
            gHUDMeterParts[i].Picture = PICTURE_METER_YELLOW;
            gHUDMeterParts[i].Y = gHUDMeterParts[i - 1].Y - 18.0f;
        }
        position = next;
    }
    findTrackMarkers();
    LastTime = cAppMan::TheAppMan->Game->AI->EventTimer;
    // For each part: x, y, how it is drawn (ePictureFlags), and the scale across and down. Nothing draws at the places
    // that are given by number.
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[0] = (tHUDEntry){320.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PLACE] = (tHUDEntry){66.0f, 27.0f, 0x8, 1.9f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PLACE_SUFFIX] = (tHUDEntry){71.0f, 30.0f, 0x0, 0.7f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_NUM_RIDERS] = (tHUDEntry){66.0f, 49.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_POINTS] = (tHUDEntry){620.0f, 24.0f, 0x8, 1.1f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_RACE_TIME] = (tHUDEntry){26.0f, 460.0f, 0x0, 0.9f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_SPEED] = (tHUDEntry){90.0f, 430.0f, 0x0, 0.9f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PROGRESS] = (tHUDEntry){55.0f, 90.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PROGRESS_BAR] = (tHUDEntry){0.0f, 150.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PROGRESS_TOP] = (tHUDEntry){0.0f, 0.0f, 0x20, 0.75f, 0.75f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PROGRESS_MIDDLE] = (tHUDEntry){0.0f, 18.0f, 0x20, 1.0f, 264.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_PROGRESS_BOTTOM] = (tHUDEntry){0.0f, 282.0f, 0x23, 0.75f, 0.75f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_FAKIE] = (tHUDEntry){570.0f, 450.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_CHECKPOINT] = (tHUDEntry){320.0f, 45.0f, 0xE0, 0.9f, 0.9f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_METER] = (tHUDEntry){570.0f, 140.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_METER_FRAME] = (tHUDEntry){0.0f, 34.0f, 0x20, 1.0f, 254.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_METER_SPARKS] = (tHUDEntry){-45.0f, 0.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_SPARK_0] = (tHUDEntry){0.0f, 0.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_SPARK_1] = (tHUDEntry){21.0f, -8.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_SPARK_2] = (tHUDEntry){38.0f, -10.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_SPARK_3] = (tHUDEntry){50.0f, -6.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_SPARK_4] = (tHUDEntry){61.0f, 4.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_UBER_ICON] = (tHUDEntry){0.0f, 10.0f, 0x60, 1.25f, 1.25f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_UBER_LETTERS] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LETTER_T] = (tHUDEntry){-42.0f, -25.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LETTER_R] = (tHUDEntry){-27.0f, -35.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LETTER_I] = (tHUDEntry){-13.0f, -43.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LETTER_C] = (tHUDEntry){2.0f, -42.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LETTER_K] = (tHUDEntry){20.0f, -41.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LETTER_Y] = (tHUDEntry){35.0f, -24.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_TRICK_POINTS] = (tHUDEntry){320.0f, 80.0f, 0xA0, 0.75f, 1.4f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_MULTIPLIER] = (tHUDEntry){320.0f, 110.0f, 0x60, 1.9f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_TRICK_NAME] = (tHUDEntry){320.0f, 38.0f, 0x3, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[33] = (tHUDEntry){320.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[34] = (tHUDEntry){320.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LAPS_LEFT] = (tHUDEntry){320.0f, 160.0f, 0x60, 2.0f, 1.3f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_MEDAL] = (tHUDEntry){40.0f, 46.0f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_MEDAL_NAME] = (tHUDEntry){70.0f, 50.0f, 0x60, 0.9f, 0.6f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_FIRST_GOAL] = (tHUDEntry){30.0f, 46.0f, 0x0, 0.6f, 0.8f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_NEXT_GOAL] = (tHUDEntry){70.0f, 46.0f, 0x0, 0.6f, 0.8f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_LAST_SECONDS] = (tHUDEntry){320.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_COMBO] = (tHUDEntry){320.0f, 240.0f, 0xE0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[42] = (tHUDEntry){210.0f, 440.0f, 0x0, 0.7f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[43] = (tHUDEntry){0.0f, 0.0f, 0x40, 1.7f, 0.4f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[44] = (tHUDEntry){65.0f, 0.0f, 0x40, 2.2f, 0.4f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[45] = (tHUDEntry){171.0f, 0.0f, 0x40, 1.7f, 0.4f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[46] = (tHUDEntry){180.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[47] = (tHUDEntry){320.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[48] = (tHUDEntry){460.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[49] = (tHUDEntry){250.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[50] = (tHUDEntry){390.0f, 140.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_TIME_TO_BEAT] = (tHUDEntry){247.0f, 120.0f, 0x0, 1.2f, 1.2f};
    gHUDLayouts[HUD_LAYOUT_FULL].Entries[HUD_AT_TRICK_GOAL] = (tHUDEntry){110.0f, 365.0f, 0x0, 0.6f, 0.6f};
    // Two views side by side: the same, but for the parts below.
    for (int i = 0; i < NUM_HUD_PLACES; i++) {
        gHUDLayouts[HUD_LAYOUT_LEFT].Entries[i] = gHUDLayouts[HUD_LAYOUT_FULL].Entries[i];
        gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[i] = gHUDLayouts[HUD_LAYOUT_FULL].Entries[i];
    }
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_PLACE] = (tHUDEntry){274.0f, 24.0f, 0x8, 1.8f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_PLACE_SUFFIX] = (tHUDEntry){274.0f, 24.0f, 0x0, 0.5f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_NUM_RIDERS] = (tHUDEntry){274.0f, 42.0f, 0x0, 1.1f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_POINTS] = (tHUDEntry){24.0f, 20.0f, 0x0, 0.9f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_RACE_TIME] = (tHUDEntry){241.0f, 440.0f, 0x0, 1.1f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_SPEED] = (tHUDEntry){100.0f, 460.0f, 0x8, 0.9f, 0.6f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_PROGRESS] = (tHUDEntry){320.0f, 100.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_FAKIE] = (tHUDEntry){60.0f, 426.0f, 0x60, 0.8f, 0.8f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_CHECKPOINT] = (tHUDEntry){140.0f, 55.0f, 0xE0, 0.6f, 0.6f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_METER] = (tHUDEntry){60.0f, 120.0f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_UBER_ICON] = (tHUDEntry){0.0f, 13.0f, 0x60, 0.9f, 0.9f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_UBER_LETTERS] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LETTER_T] = (tHUDEntry){-29.4f, -17.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LETTER_R] = (tHUDEntry){-18.9f, -24.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LETTER_I] = (tHUDEntry){-9.1f, -30.1f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LETTER_C] = (tHUDEntry){1.4f, -29.4f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LETTER_K] = (tHUDEntry){14.0f, -28.7f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LETTER_Y] = (tHUDEntry){24.5f, -16.8f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_TRICK_POINTS] = (tHUDEntry){160.0f, 80.0f, 0xE0, 0.75f, 1.5f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_MULTIPLIER] = (tHUDEntry){160.0f, 110.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_TRICK_NAME] = (tHUDEntry){160.0f, 70.0f, 0x3, 0.8f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[33] = (tHUDEntry){160.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[34] = (tHUDEntry){160.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LAPS_LEFT] = (tHUDEntry){160.0f, 160.0f, 0x60, 0.6f, 0.3f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_MEDAL] = (tHUDEntry){294.0f, 65.0f, 0x60, 0.5f, 0.5f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_MEDAL_NAME] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_FIRST_GOAL] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_NEXT_GOAL] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_LAST_SECONDS] = (tHUDEntry){160.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_COMBO] = (tHUDEntry){160.0f, 240.0f, 0xE0, 0.75f, 0.75f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[46] = (tHUDEntry){90.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[47] = (tHUDEntry){160.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[48] = (tHUDEntry){230.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[49] = (tHUDEntry){125.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[50] = (tHUDEntry){195.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_LEFT].Entries[HUD_AT_TRICK_GOAL] = (tHUDEntry){287.0f, 372.0f, 0x0, 0.47f, 0.47f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_PLACE] = (tHUDEntry){49.0f, 24.0f, 0x8, 1.8f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_PLACE_SUFFIX] = (tHUDEntry){49.0f, 24.0f, 0x0, 0.5f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_NUM_RIDERS] = (tHUDEntry){49.0f, 42.0f, 0x0, 1.1f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_POINTS] = (tHUDEntry){296.0f, 20.0f, 0x8, 0.9f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_RACE_TIME] = (tHUDEntry){0.0f, 0.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_SPEED] = (tHUDEntry){215.0f, 460.0f, 0x8, 0.9f, 0.6f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_PROGRESS] = (tHUDEntry){0.0f, 100.0f, 0x0, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_PROGRESS_TOP] = (tHUDEntry){0.0f, 0.0f, 0x20, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_FAKIE] = (tHUDEntry){260.0f, 426.0f, 0x60, 0.8f, 0.8f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_CHECKPOINT] = (tHUDEntry){170.0f, 55.0f, 0xE0, 0.6f, 0.6f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_METER] = (tHUDEntry){260.0f, 120.0f, 0x0, 0.75f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_UBER_ICON] = (tHUDEntry){0.0f, 13.0f, 0x60, 0.9f, 0.9f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_UBER_LETTERS] = (tHUDEntry){0.0f, 5.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LETTER_T] = (tHUDEntry){-29.4f, -17.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LETTER_R] = (tHUDEntry){-18.9f, -24.5f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LETTER_I] = (tHUDEntry){-9.1f, -30.1f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LETTER_C] = (tHUDEntry){1.4f, -29.4f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LETTER_K] = (tHUDEntry){14.0f, -28.7f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LETTER_Y] = (tHUDEntry){24.5f, -16.8f, 0x60, 0.7f, 0.7f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_TRICK_POINTS] = (tHUDEntry){160.0f, 80.0f, 0xE0, 0.75f, 1.5f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_MULTIPLIER] = (tHUDEntry){160.0f, 110.0f, 0x60, 2.0f, 2.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_TRICK_NAME] = (tHUDEntry){160.0f, 70.0f, 0x3, 0.8f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[33] = (tHUDEntry){160.0f, 38.0f, 0xE0, 1.0f, 1.3f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[34] = (tHUDEntry){160.0f, 240.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LAPS_LEFT] = (tHUDEntry){160.0f, 160.0f, 0x60, 0.6f, 0.3f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_MEDAL] = (tHUDEntry){68.0f, 65.0f, 0x60, 0.5f, 0.5f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_MEDAL_NAME] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_FIRST_GOAL] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_NEXT_GOAL] = (tHUDEntry){-1.0f, -1.0f, 0x0, 0.0f, 0.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_LAST_SECONDS] = (tHUDEntry){160.0f, 240.0f, 0xE0, 2.0f, 1.8f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_COMBO] = (tHUDEntry){160.0f, 240.0f, 0xE0, 0.75f, 0.75f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[46] = (tHUDEntry){410.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[47] = (tHUDEntry){480.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[48] = (tHUDEntry){550.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[49] = (tHUDEntry){445.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[50] = (tHUDEntry){515.0f, 140.0f, 0x60, 1.0f, 1.0f};
    gHUDLayouts[HUD_LAYOUT_RIGHT].Entries[HUD_AT_TRICK_GOAL] = (tHUDEntry){351.0f, 372.0f, 0x0, 0.47f, 0.47f};
    // The points for the medals. Pipedream needs more than any other course.
    int course = gGameData.getRoster()->getCourse();
    int mode = gGameData.getRoster()->getMode();
    if (mode == kGameModePracticeShowoff && course == kVenuePipedream) {
        MedalPoints[0] = 800000;
        MedalPoints[1] = 500000;
        MedalPoints[2] = 250000;
    } else {
        SET_MEDAL_POINTS(MedalPoints, course, kVenueGaribaldi, 55000, 40000, 25000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueSnowdream, 95000, 65000, 35000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueElysiumAlps, 225000, 150000, 75000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueMesablanca, 225000, 150000, 75000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueMerquryCity, 275000, 175000, 125000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueTokyoMegaplex, 350000, 225000, 100000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueAlohaIceJam, 175000, 115000, 75000)
        SET_MEDAL_POINTS(MedalPoints, course, kVenueAlaska, 500000, 300000, 150000)
    }
    // What each detail of the HUD shows: the same everywhere at first, then by the course, the number of riders and
    // the kind of event.
    int raceCourse = gGameData.getRoster()->getCourse();
    MediumParts = HUD_METER | HUD_UBER_ICON | HUD_UBER_LETTERS;
    // Nothing reads 0x40.
    HighParts = 0x40 | HUD_FAKIE | HUD_PROGRESS | HUD_SPEED | HUD_METER | HUD_UBER_ICON | HUD_UBER_LETTERS |
                HUD_TRICK_NAME | HUD_TRICK_GOAL;
    ShownParts = 0;
    LowParts = 0;
    if (raceCourse == kVenueTokyoMegaplex) {
        MediumParts = HUD_LAPS_LEFT | HUD_METER | HUD_UBER_ICON | HUD_UBER_LETTERS;
        HighParts = 0x40 | HUD_FAKIE | HUD_PROGRESS | HUD_LAPS_LEFT | HUD_SPEED | HUD_METER | HUD_UBER_ICON |
                    HUD_UBER_LETTERS | HUD_TRICK_NAME | HUD_TRICK_GOAL;
    }
    if (gGameData.Roster.Count >= 2) {
        MediumParts |= HUD_PLACE;
        HighParts |= HUD_PROGRESS | HUD_PLACE;
    }
    int raceMode = gGameData.getRoster()->getMode();
    if (raceMode == kGameModeLesson) {
        MediumParts &= ~HUD_TRICK_GOAL;
        HighParts &= ~HUD_TRICK_GOAL;
    }
    switch (raceMode) {
    case kGameModePracticeKnockdown:
        break;
    case kGameModePracticeFreeride:
    case kGameModeLesson:
        LowParts &= ~(HUD_PROGRESS | HUD_PLACE);
        MediumParts &= ~(HUD_PROGRESS | HUD_PLACE);
        HighParts &= ~(HUD_PROGRESS | HUD_PLACE);
        MediumParts |= HUD_KNOCKDOWN;
        HighParts |= HUD_KNOCKDOWN;
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeTest:
        MediumParts |= HUD_RACE_PARTS;
        HighParts |= HUD_RACE_PARTS;
        break;
    case kGameModePracticeTimedRace:
        MediumParts |= HUD_KNOCKDOWN | HUD_TIME_TO_BEAT;
        HighParts |= HUD_KNOCKDOWN | HUD_TIME_TO_BEAT;
        MediumParts &= ~HUD_PROGRESS;
        HighParts &= ~HUD_PROGRESS;
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        MediumParts |= HUD_SHOWOFF_PARTS;
        if (cAppMan::TheAppMan->getGame()->AI->NumberOfPlayersAllocated +
                cAppMan::TheAppMan->Game->AI->NumberOfExtraPlayers == 2) {
            HighParts |= HUD_SHOWOFF_PARTS;
        } else {
            HighParts |= HUD_SHOWOFF_PARTS | HUD_MEDAL;
        }
        break;
    case kGameModeDemo:
        LowParts = HUD_DEMO;
        MediumParts = HUD_DEMO;
        HighParts = HUD_DEMO;
        break;
    }
    MediumParts |= HUD_TRICK_POINTS_BOX;
    HighParts |= HUD_TRICK_POINTS_BOX;
    LowParts |= HUD_TRICK_POINTS_BOX;
}
#endif

INCLUDE_ASM("ui/hudoverlay", onShow__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::onShow(int view)
{
    findTrackMarkers();
}
#endif

INCLUDE_ASM("ui/hudoverlay", onHide__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::onHide(int view)
{
    findTrackMarkers();
}
#endif

INCLUDE_ASM("ui/hudoverlay", findTrackMarkers__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::findTrackMarkers()
{
    NumMarkers = 0;
    for (int i = 0; i < MAX_HUD_MARKERS; i++) {
        MarkerPositions[i] = 0.0f;
        MarkerTypes[i] = MARKER_NONE;
    }
    // A marker's position is the distance left there, so the finish is at 0.
    NumMarkers = 1;
    MarkerTypes[0] = MARKER_FINISH;
    MarkerPositions[0] = 0.0f;
    int count = 1;
    // The checkpoints and laps from the events of all paths. Tokyo Megaplex has three laps, so its markers come again
    // in each of them.
    for (int i = 0; i < gPaths.getNumTrackPaths(); i++) {
        cEventPath* path = &gPaths.TrackPaths[i];
        float length = path->BaseDistanceLeft;
        tPathEventNode* event = path->Events;
        for (int j = 0; j < path->NumEvents; j++, event++) {
            switch (event->Type) {
            case PE_Checkpoint:
                if (gGameData.Roster.Course == kVenueTokyoMegaplex) {
                    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
                    for (int lap = 0; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!hasMarkerNear(position, MARKER_CHECKPOINT)) {
                            MarkerTypes[count] = MARKER_CHECKPOINT;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!hasMarkerNear(position, MARKER_CHECKPOINT)) {
                        MarkerTypes[count] = MARKER_CHECKPOINT;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            case PE_Lap:
                if (gGameData.Roster.Course == kVenueTokyoMegaplex) {
                    float lapLength = gPaths.getMainPath()->BaseDistanceLeft;
                    for (int lap = 1; lap < 3; lap++) {
                        float position = length - event->ParamStart + lap * lapLength;
                        if (!hasMarkerNear(position, MARKER_LAP)) {
                            MarkerTypes[count] = MARKER_LAP;
                            MarkerPositions[count] = position;
                            count++;
                        }
                    }
                } else {
                    float position = length - event->ParamStart;
                    if (!hasMarkerNear(position, MARKER_LAP)) {
                        MarkerTypes[count] = MARKER_LAP;
                        MarkerPositions[count] = position;
                        count++;
                    }
                }
                break;
            }
        }
    }
    NumMarkers = count;
    // Nothing is shown yet for the riders.
    for (int i = 0; i < 4; i++) {
        tHUDRider* rider = &Riders[i];
        cBoarder* boarder = (&cAppMan::TheAppMan->Game->Views[i])->Boarder;
        if (boarder) {
            rider->Boost = 0.0f;
            rider->TrickPower = 0.0f;
            for (int j = 0; j < NUM_HUD_METER_PARTS; j++) {
                rider->MeterParts[j].IsLit = 0;
                rider->MeterParts[j].Scale = gHUDMeterParts[j].EmptyScale;
            }
            rider->WipeoutFrames = 0;
            rider->Medal = kHUDMedal_None;
            rider->WipeoutBlink = 0;
            rider->LeadTime = 1.0f;
            rider->PointsScale = 1.0f;
            rider->IsFast = false;
            rider->SpeedBounceTime = 0.0f;
            rider->MedalBounceTime = 0.0f;
            rider->LandingTime = 0.0f;
            rider->IsFakie = false;
            rider->ShowsUberIcon = false;
            rider->UberIconHeight = 0.0f;
            rider->UberIconSpin = 1.0f;
            rider->PointsColour = -1;
            rider->PointsGrowth = 0.0f;
            rider->PointsGrowthStart = 1.0f;
            rider->ShowsUberLetters = false;
            for (int j = 0; j < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; j++) {
                rider->RiderDistances[j] = 0.0f;
            }
            for (int j = 0; j < MAX_HUD_MARKERS; j++) {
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
    for (int i = 0; i < MAX_HUD_MARKERS; i++) {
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

INCLUDE_ASM("ui/hudoverlay", chooseShownParts__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::chooseShownParts()
{
    if (getHUDDetail(cAppMan::TheAppMan->Game) == HUD_DETAIL_HIGH) {
        ShownParts = HighParts;
    } else if (getHUDDetail(cAppMan::TheAppMan->Game) == HUD_DETAIL_MEDIUM) {
        ShownParts = MediumParts;
    } else {
        ShownParts = LowParts;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", updateOverlay__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::updateOverlay()
{
    chooseShownParts();
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        cScreenOverlay::updateOverlay();
        return;
    }
    // A showoff counts its last ten seconds with a beep each, as long as somebody is still riding.
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeFreeride:
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeLesson:
    case kGameModePracticeTimedRace:
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff: {
        int last = EA::Math::floatToInt(LastTime);
        int time = EA::Math::floatToInt(cAppMan::TheAppMan->Game->AI->EventTimer);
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
    LastTime = EA::Math::floatToInt(cAppMan::TheAppMan->Game->AI->EventTimer);
    for (int i = 0; i < 4; i++) {
        cBoarder* boarder = (&cAppMan::TheAppMan->Game->Views[i])->Boarder;
        if (boarder) {
            tHUDRider* rider = &Riders[i];
            eControlState state = boarder->ControlState;
            // Whether the rider is down.
            rider->WipeoutFrames = (rider->WipeoutFrames + 1) % 54;
            rider->WipeoutBlink = 0;
            rider->IsFakie = false;
            if (state == CS_Wipeout || boarder->SurfaceType == eST_Reset) {
                if (rider->WipeoutFrames >= 19) {
                    rider->WipeoutBlink = 1;
                }
            } else {
                rider->WipeoutFrames = 0;
            }
            cRiderMetrix& score = boarder->RiderMetrix;
            // The trick's points count up, with a sound at every hundred.
            int points = score.getCurTrickPointsWithMult();
            if (points > 0 && points >= rider->CountedPoints) {
                float previous = rider->CountedPoints;
                rider->CountedPoints = rateslide(rider->CountedPoints, points, 50);
                rider->TrickPoints = score.getCurTrickPoints();
                if (ShownParts & HUD_TRICK_POINTS) {
                    if (rider->CountedPoints % 100 < EA::Math::floatToInt(previous) % 100) {
                        gpBXAudio->PlayPointsCount();
                    }
                }
            } else {
                rider->CountedPoints = 0;
                rider->TrickPoints = 0;
            }
            // The meter follows the boost slowly. In a lesson about uber tricks it is there at once.
            rider->Boost = rateslide(rider->Boost, boarder->BoostPowerBar, 0.3f * (1.0f / 60.0f));
            rider->TrickPower = rateslide(rider->TrickPower, score.getCurTrickPower(), 0.3f * (1.0f / 60.0f));
            if (gGameData.getRoster()->getMode() == kGameModeLesson &&
                cAppMan::TheAppMan->Game->LessonMan->isOnLastPage()) {
                rider->Boost = boarder->BoostPowerBar;
                if (boarder->UberStateSec >= 20.0f) {
                    for (int j = 0; j < NUM_HUD_METER_PARTS; j++) {
                        rider->MeterParts[j].IsLit = 1;
                        rider->MeterParts[j].Scale = gHUDMeterParts[j].FullScale;
                    }
                }
            }
            // The lit parts show the boost; those above them grow by what the trick will add.
            float boostLeft = rider->Boost;
            float trickPower = rider->TrickPower;
            for (int j = 0; j < NUM_HUD_METER_PARTS; j++) {
                float part;
                if (boostLeft > 0.0f) {
                    rider->MeterParts[j].IsLit = 1;
                    part = boostLeft / (1.0f / 14.0f);
                } else {
                    rider->MeterParts[j].IsLit = 0;
                    part = (trickPower + boostLeft) / (1.0f / 14.0f);
                }
                part = bracket(0.0f, part, 1.0f);
                rider->MeterParts[j].Scale = part * gHUDMeterParts[j].FullScale +
                    (1.0f - part) * gHUDMeterParts[j].EmptyScale;
                boostLeft -= 1.0f / 14.0f;
            }
            // After a landing the points and the meter bounce.
            rider->PointsScale = 1.0f;
            rider->LandingTime = 0.0f;
            for (int j = 0; j < cRiderMetrix::kNumHUDfx; j++) {
                const tRiderScoreEvent& event = score.Events[j];
                if (event.getType() == kHFX_EarnPoints || event.getType() == kHFX_EarnRepeatPoints) {
                    rider->PointsScale = getBounceOffset(event.Time / event.Duration, 1.4f) + 1.0f;
                    rider->LandingTime = event.Time / event.Duration;
                }
            }
            // The speed bounces when it gets over 119.5 km/h.
            if (rider->SpeedBounceTime > 0.0f) {
                rider->SpeedBounceTime += 1.0f / 120.0f;
                if (rider->SpeedBounceTime > 1.0f) {
                    rider->SpeedBounceTime = 0.0f;
                }
            }
            if (~static_cast<const t4Vector&>(boarder->Velocity) >= kph2cps(119.5f)) {
                if (!rider->IsFast) {
                    rider->SpeedBounceTime = 1.0f / 120.0f;
                    rider->IsFast = true;
                }
            } else {
                rider->IsFast = false;
            }
            // How far the others and the markers are from this rider. The bar follows them slowly.
            float position = boarder->getDistanceLeft();
            if (boarder->FinishTime >= 0) {
                position = 0.0f;
            }
            for (int j = 0; j < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; j++) {
                float distance = cAppMan::TheAppMan->Game->getRider(j)->getDistanceLeft() - position;
                rider->RiderDistances[j] -= (rider->RiderDistances[j] - distance) / 36.0f;
            }
            for (int j = 0; j < NumMarkers; j++) {
                float distance = MarkerPositions[j] - position;
                rider->MarkerDistances[j] -= (rider->MarkerDistances[j] - distance) / 36.0f;
            }
            if (!boarder->RaceRanking) {
                if (rider->LeadTime < 1.0f) {
                    rider->LeadTime += 1.0f / 180.0f;
                } else {
                    rider->LeadTime = 1.0f;
                }
            } else {
                rider->LeadTime = 0.0f;
            }
            if (boarder->IsRidingFakie != boarder->Entry->IsGoofy) {
                rider->IsFakie = true;
            }
            // The medal so far goes up one at a time, with a bounce for each.
            if (gGameData.getRoster()->getMode() == kGameModePracticeShowoff ||
                gGameData.getRoster()->getMode() == kGameModeCircuitShowoff) {
                const tRiderStats& totals = boarder->RiderMetrix.Totals;
                if (rider->MedalBounceTime > 0.0f) {
                    rider->MedalBounceTime += 1.0f / 120.0f;
                    if (rider->MedalBounceTime > 1.0f) {
                        rider->MedalBounceTime = 0.0f;
                    }
                } else {
                    if (totals.TotalPoints >= MedalPoints[0] && rider->Medal == kHUDMedal_Silver) {
                        rider->Medal = kHUDMedal_Gold;
                        rider->MedalBounceTime += 1.0f / 120.0f;
                    } else if (totals.TotalPoints >= MedalPoints[1] && rider->Medal == kHUDMedal_Bronze) {
                        rider->Medal = kHUDMedal_Silver;
                        rider->MedalBounceTime += 1.0f / 120.0f;
                    } else if (totals.TotalPoints >= MedalPoints[2] && rider->Medal == kHUDMedal_None) {
                        rider->Medal = kHUDMedal_Bronze;
                        rider->MedalBounceTime += 1.0f / 120.0f;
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
    if (cAppMan::TheAppMan->Game->LessonMan && cAppMan::TheAppMan->Game->LessonMan->isOffCourse()) {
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
    if (cAppMan::TheAppMan->Game->LessonMan && cAppMan::TheAppMan->Game->LessonMan->isOffCourse()) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(5); // nothing is drawn in it: drawText sets HUD_LAYER_TEXT
    float scaleX = 640.0f / graphics->GetScreenWidth();
    float scaleY = 480.0f / graphics->GetScreenHeight();
    for (int i = 0; i < cAppMan::TheAppMan->Game->NumViews; i++) {
        selectLayout(i);
        tGameView* view = &cAppMan::TheAppMan->Game->Views[i];
        drawText(i, view->Window.Y * scaleY, view->Window.X * scaleX, view->Window.W * scaleX, view->Window.H * scaleY);
    }
}
#endif

// Descriptive name: draws one of the five sparks of the boost meter at its place.
#define DRAW_SPARK(picture, place, x, y) \
    { \
        const tHUDEntry& part = *getEntry(place); \
        drawPicture(picture, x + part.X, y + part.Y, part.Flags, part.ScaleX, part.ScaleY); \
    }

INCLUDE_ASM("ui/hudoverlay", drawPictures__11cHUDOverlayiffff);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
// Draws one view's pictures and the texts of the score events, part by part: the medal, the boost meter, the progress
// and the points. The places are the layout's, moved by the view's.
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
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    graphics->SetDrawLayer(HUD_LAYER_PICTURES);
    if (ShownParts & HUD_MEDAL) {
        int medal = rider->Medal;
        if (medal != kHUDMedal_None) {
            int shape = medal + PICTURE_MEDAL_BRONZE - kHUDMedal_Bronze;
            const tHUDEntry& entry = *getEntry(HUD_AT_MEDAL);
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            float scale = entry.ScaleX + getBounceOffset(rider->MedalBounceTime, 0.7f);
            drawPicture(shape, left + entry.X, top + entry.Y, entry.Flags, scale, scale);
        }
    }
    if (ShownParts & HUD_METER) {
        float meterAlpha = alpha;
        int layer = graphics->GetDrawLayer();
        if (rider->MeterParts[0].Scale == gHUDMeterParts[0].EmptyScale) {
            meterAlpha = 0.5f;
        }
        const tHUDEntry& meter = *getEntry(HUD_AT_METER);
        float x = meter.X + left;
        float y = meter.Y + top;
        graphics->SetDrawLayer(HUD_LAYER_METER);
        // The parts of the meter. The lit ones are larger right after a landing.
        int topLitPart = -1;
        for (int i = 0; i < NUM_HUD_METER_PARTS; i++) {
            float size = rider->MeterParts[i].Scale;
            float scale = meter.ScaleX;
            int shape = PICTURE_METER_EMPTY;
            gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
            if (rider->MeterParts[i].IsLit) {
                topLitPart = i;
                shape = gHUDMeterParts[i].Picture;
                scale *= rider->PointsScale;
            }
            drawPicture(shape, x + gHUDMeterParts[i].X, y + gHUDMeterParts[i].Y, PICTURE_CENTRED,
                        scale * size, size);
        }
        graphics->SetDrawLayer(layer);
        gShapeRenderer.setColour(meterAlpha, 1.0f, 1.0f, 1.0f);
        {
            const tHUDEntry& part = *getEntry(HUD_AT_METER_FRAME);
            drawPicture(PICTURE_METER_FRAME, x + part.X, y + part.Y, part.Flags, part.ScaleX, part.ScaleY);
        }
        if (ShownParts & HUD_UBER_ICON) {
            const tHUDEntry& entry = *getEntry(HUD_AT_UBER_ICON);
            rider->ShowsUberIcon = true;
            float entryX = x + entry.X;
            float entryY = y + entry.Y;
            float time = boarder->UberStateSec;
            if (time > 0.0f) {
                // In the 20 seconds of the uber time the picture jumps up, spins and sinks back.
                float elapsed = 20.0f - time;
                float part;
                if (elapsed < 0.7f) {
                    part = elapsed / 0.7f;
                } else {
                    part = time / 19.3f;
                }
                rider->UberIconHeight = part * 40.0f;
                float speed = (1.0f - rider->UberIconHeight / 40.0f) * 0.15f;
                float spin = rider->UberIconSpin;
                if (boarder->FinishTime < 0) {
                    rider->UberIconSpin = spin - speed;
                }
                if (spin <= -3.0f) {
                    spin = 1.0f - EA::Math::fAbs(spin + 3.0f);
                    rider->UberIconSpin = spin;
                } else if (spin <= -2.0f) {
                    spin = EA::Math::fAbs(spin + 2.0f);
                } else if (spin < -1.0f) {
                    spin = -(spin + 2.0f);
                }
                gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                gShapeRenderer.Colour.A *= meterAlpha;
                drawPicture(PICTURE_UBER_ICON, entryX, entryY - rider->UberIconHeight, entry.Flags,
                    entry.ScaleX * spin, entry.ScaleY);
            } else {
                rider->UberIconSpin = 1.0f;
                rider->UberIconHeight = 0.0f;
                gShapeRenderer.setColour(tARGB(0.7f, 1.0f, 1.0f, 1.0f));
                gShapeRenderer.Colour.A *= meterAlpha;
                drawPicture(PICTURE_UBER_ICON_OFF, entryX, entryY - rider->UberIconHeight, entry.Flags, entry.ScaleX,
                    entry.ScaleY);
            }
        }
        if (ShownParts & HUD_UBER_LETTERS) {
            const tHUDEntry& letters = *getEntry(HUD_AT_UBER_LETTERS);
            const tHUDEntry& icon = *getEntry(HUD_AT_UBER_ICON);
            rider->ShowsUberLetters = true;
            float entryX = x + letters.X + icon.X;
            float entryY = y + letters.Y + icon.Y - rider->UberIconHeight;
            gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            gShapeRenderer.Colour.A *= alpha;
            // A letter is lit for each uber trick that was done.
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
            rider->ShowsUberLetters = false;
        }
        if (ShownParts & HUD_METER_SPARKS) {
            if (rider->LandingTime > 0.0f && !rider->ShowsUberLetters && !rider->ShowsUberIcon) {
                int frame = static_cast<int>(rider->LandingTime * 14.0f) % 7;
                const tHUDEntry& entry = *getEntry(HUD_AT_METER_SPARKS);
                float entryX = x + entry.X;
                float entryY = y + entry.Y;
                int layer = graphics->GetDrawLayer();
                graphics->SetDrawLayer(HUD_LAYER_METER);
                if (gHUDMeterParts[topLitPart].Picture == PICTURE_METER_RED) {
                    gShapeRenderer.setColour(1.0f, 246.0f / 255.0f, 56.0f / 255.0f, 36.0f / 255.0f);
                } else if (gHUDMeterParts[topLitPart].Picture == PICTURE_METER_ORANGE) {
                    gShapeRenderer.setColour(1.0f, 243.0f / 255.0f, 168.0f / 255.0f, 16.0f / 255.0f);
                } else {
                    gShapeRenderer.setColour(1.0f, 251.0f / 255.0f, 251.0f / 255.0f, 86.0f / 255.0f);
                }
                // One spark more with each frame: every case goes on into the next.
                switch (frame) {
                case 5:
                case 6:
                    DRAW_SPARK(PICTURE_SPARK_4, HUD_AT_SPARK_4, entryX, entryY)
                case 4:
                    DRAW_SPARK(PICTURE_SPARK_3, HUD_AT_SPARK_3, entryX, entryY)
                case 3:
                    DRAW_SPARK(PICTURE_SPARK_2, HUD_AT_SPARK_2, entryX, entryY)
                case 2:
                    DRAW_SPARK(PICTURE_SPARK_1, HUD_AT_SPARK_1, entryX, entryY)
                case 1:
                    DRAW_SPARK(PICTURE_SPARK_0, HUD_AT_SPARK_0, entryX, entryY)
                case 0:
                    break;
                }
                graphics->SetDrawLayer(layer);
            }
        }
    }
    if (ShownParts & HUD_FAKIE) {
        const tHUDEntry& entry = *getEntry(HUD_AT_FAKIE);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        if (rider->IsFakie) {
            drawPicture(PICTURE_FAKIE, left + entry.X, top + entry.Y, entry.Flags, entry.ScaleX, entry.ScaleY);
        }
    }
    if (ShownParts & HUD_PROGRESS) {
        int layer = graphics->GetDrawLayer();
        // The bar shows 20000 units ahead and behind, 150 on the screen each. What is far away fades.
        float length = gPaths.getMainPath()->BaseDistanceLeft;
        const tHUDEntry& bar = *getEntry(HUD_AT_PROGRESS);
        const tHUDEntry& track = *getEntry(HUD_AT_PROGRESS_BAR);
        graphics->SetDrawLayer(HUD_LAYER_PROGRESS_BAR);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        float x = left + bar.X + track.X;
        float y = top + bar.Y + track.Y;
        if (layout == HUD_LAYOUT_FULL || layout == HUD_LAYOUT_LEFT) {
            drawPicture(PICTURE_PROGRESS_BAR, x, y, PICTURE_FROM_RIGHT | PICTURE_CENTRED_Y, track.ScaleX, bar.ScaleY);
        } else {
            drawPicture(PICTURE_PROGRESS_BAR_LEFT, x, y, PICTURE_CENTRED_Y, bar.ScaleX, bar.ScaleY);
        }
        for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
            cBoarder* other = cAppMan::TheAppMan->Game->getRider(i);
            if (other != boarder && length > 0.0f) {
                float distance = rider->RiderDistances[i] / 20000.0f;
                // A rider in the finish isn't on the bar until this one gets there.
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
                        graphics->SetDrawLayer(HUD_LAYER_PLAYERS);
                        if (layout == HUD_LAYOUT_RIGHT) {
                            drawPicture(PICTURE_PLAYER_RIGHT, x, y + offset, PICTURE_CENTRED_Y, bar.ScaleX, bar.ScaleY);
                        } else if (layout == HUD_LAYOUT_LEFT) {
                            drawPicture(PICTURE_PLAYER_LEFT, x, y + offset, PICTURE_FROM_RIGHT | PICTURE_CENTRED_Y,
                                        bar.ScaleX, bar.ScaleY);
                        }
                    } else {
                        graphics->SetDrawLayer(HUD_LAYER_RIDERS);
                        if (layout == HUD_LAYOUT_FULL || layout == HUD_LAYOUT_RIGHT) {
                            drawPicture(PICTURE_RIDER_RIGHT, x, y + offset, PICTURE_CENTRED_Y, bar.ScaleX, bar.ScaleY);
                        } else {
                            drawPicture(PICTURE_RIDER_LEFT, x, y + offset, PICTURE_FROM_RIGHT | PICTURE_CENTRED_Y,
                                        bar.ScaleX, bar.ScaleY);
                        }
                    }
                }
            }
        }
        graphics->SetDrawLayer(HUD_LAYER_MARKERS);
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
                // The finish stays at the middle once the rider is past it.
                int shape = 0;
                switch (MarkerTypes[i]) {
                case MARKER_FINISH:
                    if (offset > 0.0f) {
                        offset = 0.0f;
                    }
                    shape = PICTURE_FINISH;
                    break;
                case MARKER_CHECKPOINT:
                    shape = PICTURE_CHECKPOINT;
                    break;
                case MARKER_LAP:
                    shape = PICTURE_CHECKPOINT;
                    break;
                }
                float markerX = left + bar.X + track.X;
                float markerY = top + bar.Y + track.Y + offset;
                switch (layout) {
                case HUD_LAYOUT_FULL:
                    drawPicture(shape, markerX, markerY, PICTURE_FROM_RIGHT, bar.ScaleX, bar.ScaleY);
                    drawPicture(shape, markerX, markerY, PICTURE_MIRRORED, bar.ScaleX, bar.ScaleY);
                    break;
                case HUD_LAYOUT_LEFT:
                    drawPicture(shape, markerX, markerY, PICTURE_FROM_RIGHT, bar.ScaleX, bar.ScaleY);
                    break;
                case HUD_LAYOUT_RIGHT:
                    drawPicture(shape, markerX, markerY, PICTURE_MIRRORED, bar.ScaleX, bar.ScaleY);
                    break;
                }
            }
        }
        graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_NONE, 0.08f);
        graphics->SetDrawLayer(layer);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        // The frame: two ends and a middle. The right view has none, it is between the two.
        const tHUDEntry& topEnd = *getEntry(HUD_AT_PROGRESS_TOP);
        if (topEnd.ScaleX > 0.0f) {
            const tHUDEntry& bottomEnd = *getEntry(HUD_AT_PROGRESS_BOTTOM);
            const tHUDEntry& middle = *getEntry(HUD_AT_PROGRESS_MIDDLE);
            float barX = left + bar.X;
            float barY = top + bar.Y;
            drawPicture(PICTURE_PROGRESS_END, barX + topEnd.X, barY + topEnd.Y, topEnd.Flags, topEnd.ScaleX,
                        topEnd.ScaleY);
            drawPicture(PICTURE_PROGRESS_MIDDLE, barX + middle.X, barY + middle.Y, middle.Flags, middle.ScaleX,
                middle.ScaleY);
            drawPicture(PICTURE_PROGRESS_END, barX + bottomEnd.X, barY + bottomEnd.Y, bottomEnd.Flags, bottomEnd.ScaleX,
                bottomEnd.ScaleY);
        }
        graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    bool showsCombo = false;
    // The bonuses and the knockdown: large texts in the middle that fade. A combo is on top, the next one below it.
    if (ShownParts & HUD_COMBO_BONUS) {
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
            if (event.Type == kHFX_EarnComboPoints) {
                char name[32];
                char points[32];
                float textX = width * 0.5f;
                showsCombo = true;
                float nameY = 175.0f;
                float pointsY = 225.0f;
                float scale = 0.94f;
                if (layout != HUD_LAYOUT_FULL) {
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
    bool showsAirBonus = false;
    if (ShownParts & HUD_AIR_BONUS) {
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
            if (event.Type == kHFX_EarnAirTimePoints) {
                char name[32];
                char points[32];
                float textX = width * 0.5f;
                showsAirBonus = true;
                float nameY = 175.0f;
                float pointsY = 225.0f;
                if (showsCombo) {
                    nameY = 275.0f;
                    pointsY = 325.0f;
                }
                float scale = 0.94f;
                if (layout != HUD_LAYOUT_FULL) {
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
    if (ShownParts & HUD_KNOCKDOWN) {
        if (!showsCombo || !showsAirBonus) {
            for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
                const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
                if (event.Type == kHFX_Frag) {
                    float textX = width * 0.5f;
                    float textY = 210.0f;
                    if (showsCombo || showsAirBonus) {
                        textY = 300.0f;
                    }
                    float scale = 1.0f;
                    if (layout != HUD_LAYOUT_FULL) {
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
    if (ShownParts & HUD_TRICK_GOAL) {
        const tHUDEntry& entry = *getEntry(HUD_AT_TRICK_GOAL);
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            if (boarder->RiderMetrix.getEvent(i).Type == kHFX_TrickGoal) {
                float x = entry.X;
                float y = entry.Y;
                float scale = entry.ScaleX;
                int layer = graphics->GetDrawLayer();
                graphics->SetDrawLayer(HUD_LAYER_TRICK_GOAL);
                gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                gShapeRenderer.Colour.A = alpha;
                drawPicture(PICTURE_TRICK_GOAL, x, y, PICTURE_CENTRED, scale, scale);
                graphics->SetDrawLayer(layer);
            }
        }
    }
    if (ShownParts & HUD_TRICK_POINTS) {
        const tHUDEntry& entry = *getEntry(HUD_AT_TRICK_POINTS);
        if (rider->TrickPoints > 0) {
            float scale = entry.ScaleX;
            if (ShownParts & HUD_TRICK_POINTS_BOX) {
                float y = top + entry.Y;
                float x = left + entry.X;
                int layer = graphics->GetDrawLayer();
                if (rider->TrickPoints < kScoreColours[0].Points) {
                    rider->PointsColour = 0;
                    rider->PointsGrowth = 0.0f;
                }
                tARGB colour;
                int level = getScoreColour(rider->TrickPoints, &colour);
                // With each new colour the number grows and shrinks again.
                if (level != rider->PointsColour) {
                    if (rider->PointsGrowth != 0.0f) {
                        rider->PointsGrowthStart = cAppMan::TheAppMan->TimerTick - rider->PointsGrowth / 0.8f * 18.0f;
                    } else {
                        rider->PointsGrowth = 0.0f;
                        rider->PointsGrowthStart = cAppMan::TheAppMan->TimerTick;
                    }
                    rider->PointsColour = level;
                } else {
                    float age = cAppMan::TheAppMan->TimerTick - rider->PointsGrowthStart;
                    if (age <= 36.0f) {
                        if (age < 18.0f) {
                            rider->PointsGrowth = scale * 0.8f * age / 18.0f;
                        } else {
                            rider->PointsGrowth = scale * 0.8f * (1.0f - (age - 18.0f) / 36.0f);
                        }
                    } else {
                        rider->PointsGrowth = 0.0f;
                    }
                }
                scale += rider->PointsGrowth;
                gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
                graphics->SetDrawLayer(layer + 2);
                // The number, then the coloured box behind it: a middle as wide as the number and two ends.
                float textWidth = drawNumber(this, rider->TrickPoints, entry.Flags, x, y, scale, 0.0f);
                graphics->SetDrawLayer(layer);
                gShapeRenderer.setColour(alpha * colour.A, colour.R, colour.G, colour.B);
                float boxHeight = getFont()->MaxCharHeight * scale + scale * 14.0f;
                float endWidth = getOverlayPicture(PICTURE_NUMBER_BOX_LEFT)->Width +
                    boxHeight * 0.37f;
                y -= scale * 7.0f;
                drawPictureTiled(getOverlayPicture(PICTURE_NUMBER_BOX_MIDDLE), x, y, textWidth, boxHeight,
                                 PICTURE_CENTRED_X, textWidth, 1.0f);
                drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_LEFT), x - textWidth * 0.5f, y, endWidth,
                    boxHeight, PICTURE_FROM_RIGHT);
                drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_RIGHT), x + textWidth * 0.5f, y, endWidth,
                    boxHeight, 0);
            } else {
                gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
                drawNumber(this, rider->TrickPoints, entry.Flags, left + entry.X, top + entry.Y, scale, 0.0f);
            }
        } else {
            rider->PointsColour = -1;
        }
        // What became of the last trick: points earned, lost, or a trick that joins a combo.
        if (boarder->FinishTime < 0) {
            for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
                const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
                if (event.getType() == kHFX_EarnPoints || event.getType() == kHFX_EarnRepeatPoints) {
                    float time = event.Time / event.Duration;
                    // The landed points fly to the total, shrink and fade.
                    const tHUDEntry& target = *getEntry(HUD_AT_POINTS);
                    float way = time * time + time;
                    float x = left + entry.X + (target.X - entry.X) * way;
                    float scale = 1.0f - time * 0.5f;
                    scale *= rider->PointsScale * entry.ScaleY * entry.ScaleX;
                    float y = top + entry.Y + (target.Y - entry.Y) * way;
                    float fade = (1.0f - time) * alpha;
                    if (event.getType() == kHFX_EarnRepeatPoints) {
                        gShapeRenderer.setColour(fade, 1.0f, 0.5f, 0.5f);
                    } else {
                        gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
                    }
                    int layer = graphics->GetDrawLayer();
                    if (ShownParts & HUD_TRICK_POINTS_BOX) {
                        graphics->SetDrawLayer(layer + 2);
                    }
                    float textWidth = drawNumber(this, event.getValue(), entry.Flags, x, y, scale, 0.0f);
                    if (ShownParts & HUD_TRICK_POINTS_BOX) {
                        tARGB colour;
                        graphics->SetDrawLayer(layer);
                        getScoreColour(event.BasePoints, &colour);
                        gShapeRenderer.setColour(fade * colour.A, colour.R, colour.G, colour.B);
                        float boxHeight = getFont()->MaxCharHeight * scale + scale * 14.0f;
                        float endWidth =
                            getOverlayPicture(PICTURE_NUMBER_BOX_LEFT)->Width +
                            boxHeight * 0.37f;
                        y -= scale * 7.0f;
                        drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_MIDDLE), x, y, textWidth, boxHeight,
                            PICTURE_CENTRED_X);
                        drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_LEFT), x - textWidth * 0.5f, y, endWidth,
                            boxHeight, PICTURE_FROM_RIGHT);
                        drawPictureSized(getOverlayPicture(PICTURE_NUMBER_BOX_RIGHT), x + textWidth * 0.5f, y,
                            endWidth, boxHeight, 0);
                    }
                } else if (event.getType() == kHFX_LosePoints) {
                    float time = event.Time / event.Duration;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    drawNumber(this, event.getValue(), entry.Flags, left + entry.X, top + entry.Y, entry.ScaleX, time);
                } else if (event.getType() == kHFX_Combo) {
                    float time = event.Time / event.Duration;
                    const tHUDEntry& target = *getEntry(HUD_AT_COMBO);
                    float scale = target.ScaleX + time * 0.75f;
                    float x = left + target.X;
                    float y = top + target.Y;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 1.0f, 1.0f, 1.0f);
                    getFont()->textCentred(scale, x, y, appText(kOvCombo));
                }
            }
        }
    }
    if (ShownParts & HUD_CHECKPOINT) {
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            const tRiderScoreEvent& event = boarder->RiderMetrix.getEvent(i);
            const tHUDEntry& entry = *getEntry(HUD_AT_CHECKPOINT);
            // The first half of the time only says what it is; drawText writes the number in the second half.
            if (event.Type == kHFX_CheckpointTime) {
                float time = event.Time / event.Duration * 2.0f;
                float x = left + entry.X;
                float y = top + entry.Y;
                if (time < 1.0f) {
                    gShapeRenderer.setColour((1.0f - time) * alpha, 0.0f, 1.0f, 1.0f);
                    getFont()->textCentred(entry.ScaleX, x, y, appText(kOvTimeBonus));
                }
            } else if (event.Type == kHFX_CheckpointLead) {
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
    if (ShownParts & HUD_LAST_SECONDS) {
        if (!boarder->hasFinishedWaiting() && boarder->FinishTime < 0) {
            float time = cAppMan::TheAppMan->Game->AI->EventTimer;
            if (time < 11.0f && time > 1.0f) {
                const tHUDEntry& entry = *getEntry(HUD_AT_LAST_SECONDS);
                // Each second grows and fades.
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
    graphics->SetDrawLayer(HUD_LAYER_TEXT);
    if (ShownParts & HUD_PLACE) {
        const tHUDEntry& entry = *getEntry(HUD_AT_PLACE);
        const tHUDEntry& suffix = *getEntry(HUD_AT_PLACE_SUFFIX);
        int position = boarder->RaceRanking;
        int suffixes[4] = {kOvFirst, kOvSecond, kOvThird, kOvFourth};
        int place = position + 1;
        // The first place is yellow.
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
    if (ShownParts & HUD_RACE_TIME) {
        if (cAppMan::TheAppMan->Game->AI->CurrentAIState != AIS_Countdown) {
            const tHUDEntry& entry = *getEntry(HUD_AT_RACE_TIME);
            if (entry.ScaleX > 0.0f) {
                float fade = alpha;
                int time = boarder->getRaceTime();
                // Two players have one clock, which runs until both are in the finish.
                if (boarder->FinishTime >= 0 && layout == HUD_LAYOUT_LEFT) {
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
                if (entry.Flags & PICTURE_CENTRED) {
                    font->textExtent(text, &extent, entry.ScaleX);
                    float x = left + entry.X;
                    float y = top + entry.Y;
                    if (entry.Flags & PICTURE_CENTRED_X) {
                        x -= extent.W * 0.5f;
                    }
                    if (entry.Flags & PICTURE_CENTRED_Y) {
                        y -= extent.H * 0.5f;
                    }
                    font->textShadowed(entry.ScaleX, x, y, text);
                } else {
                    font->textShadowed(entry.ScaleX, left + entry.X, top + entry.Y - lineHeight * entry.ScaleX, text);
                }
            }
        }
    }
    if (ShownParts & HUD_TIME_TO_BEAT) {
        const tHUDEntry& entry = *getEntry(HUD_AT_TIME_TO_BEAT);
        if (entry.ScaleX > 0.0f && (layout == HUD_LAYOUT_FULL || layout == HUD_LAYOUT_LEFT)) {
            // How much is left of the time to beat: green, and red below zero. The last ten seconds pulse.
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
            if (layout != HUD_LAYOUT_FULL || boarder->FinishTime < 0) {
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
                if (entry.Flags & PICTURE_CENTRED) {
                    font->textExtent(text, &extent, scale);
                    float x = left + entry.X;
                    float y = top + entry.Y;
                    if (entry.Flags & PICTURE_CENTRED_X) {
                        x -= extent.W * 0.5f;
                    }
                    if (entry.Flags & PICTURE_CENTRED_Y) {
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
    if (ShownParts & HUD_SPEED) {
        char speedText[16];
        char unit[16];
        // The speed is in cm/s.
        float speed = ~static_cast<const t4Vector&>(boarder->Velocity);
        if (gGameData.Options.Settings.UseMph) {
            sprintf(speedText, "%d", static_cast<int>(speed * 0.0223693624f));
            sprintf(unit, " mph");
        } else {
            sprintf(speedText, "%d", static_cast<int>(speed * (0.01f * 0.001f * 3600.0f)));
            sprintf(unit, " km/h");
        }
        const tHUDEntry& entry = *getEntry(HUD_AT_SPEED);
        float bounce = getBounceOffset(rider->SpeedBounceTime, 1.5f);
        float textWidth = font->textExtent(speedText, 0, entry.ScaleX + bounce);
        float scale = entry.ScaleX + bounce;
        float x = left + entry.X;
        float y = top + entry.Y;
        float unitHeight = lineHeight * (entry.ScaleY + bounce);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(scale, x - textWidth, y - lineHeight * scale, speedText);
        font->textShadowed(entry.ScaleY + bounce, x, y - unitHeight, unit);
    }
    if ((ShownParts & (HUD_PLACE | HUD_MEDAL)) == HUD_PLACE) {
        char text[4];
        text[0] = '/';
        text[1] = '0' + cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated;
        text[2] = 0;
        const tHUDEntry& entry = *getEntry(HUD_AT_NUM_RIDERS);
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        font->textShadowed(entry.ScaleX, left + entry.X, top + entry.Y, text);
    }
    if (ShownParts & HUD_LAPS_LEFT) {
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            cRiderMetrix& score = boarder->RiderMetrix;
            const tRiderScoreEvent& event = score.Events[i];
            if (event.Type == kHFX_LapsLeft) {
                const tHUDEntry& entry = *getEntry(HUD_AT_LAPS_LEFT);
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
    if (ShownParts & HUD_POINTS) {
        const tHUDEntry& entry = *getEntry(HUD_AT_POINTS);
        char text[16];
        sprintf(text, "%d", boarder->RiderMetrix.Totals.TotalPoints);
        float x = left + entry.X;
        float scale = entry.ScaleX * rider->PointsScale;
        if (entry.Flags & PICTURE_FROM_RIGHT) {
            x -= font->textExtent(text, 0, scale);
        }
        // Green for a moment after a landing.
        if (rider->PointsScale != 1.0f) {
            gShapeRenderer.setColour(alpha, 0.0f, 1.0f, 0.0f);
        } else {
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        }
        font->textShadowed(scale, x, top + entry.Y, text);
    }
    if (ShownParts & HUD_MULTIPLIER) {
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            cRiderMetrix& score = boarder->RiderMetrix;
            const tRiderScoreEvent& event = score.Events[i];
            if (event.Type == kHFX_TrickMultiplier) {
                const tHUDEntry& entry = *getEntry(HUD_AT_MULTIPLIER);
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
    if (ShownParts & HUD_TRICK_NAME) {
        int isRepeat;
        const char* text = boarder->RiderMetrix.getShownTrickName(&isRepeat);
        const tHUDEntry& entry = *getEntry(HUD_AT_TRICK_NAME);
        tARGB colour(alpha, 1.0f, 221.0f / 255.0f, 0.0f);
        if (text) {
            drawWrappedText(text, left + entry.X, top + height - entry.Y, width * 0.4f, entry.ScaleX, colour,
                entry.Flags);
        } else if (!cAppMan::TheAppMan->Game->LessonMan && boarder->UberStateSec > 0.0f &&
                   gGameData.getRank(boarder->Entry->SlotId) >= 8 && boarder->FinishTime < 0) {
            // In the uber time the two lowest ranks are shown how an uber trick is done, below a title that blinks.
            cPlayer* player = cAppMan::TheAppMan->Game->AI->getPlayerByPad(boarder->Entry->SlotId);
            float part = boarder->UberStateSec / 5.0f;
            if (part > 1.0f) {
                part = 1.0f;
            }
            if (boarder->hasAllUberTricks()) {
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
            int trick = boarder->NextUberTrick + 25; // the trick book's last page has the uber tricks
            if (cAppMan::TheAppMan->Game->AI->Tick & 0x20) {
                gShapeRenderer.setColour(titleColour);
                cFont* titleFont = cAppMan::TheAppMan->MenuFont;
                titleFont->textCentred(entry.ScaleX, left + entry.X, top + titleY, appText(kHUD_ubertrick));
            }
            cPauseMenuOverlay* overlay = cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay();
            cGameTrickInfo* info = overlay->getTrickInfo();
            info->setTrick(player->Input, boarder->Entry->Rider, trick);
            gShapeRenderer.setColour(fade, 1.0f, 1.0f, 1.0f);
            info->draw(player->Input, left + width * 0.5f, top + trickY);
        }
    }
    if (ShownParts & HUD_CHECKPOINT) {
        for (int i = 0; i < cRiderMetrix::kNumHUDfx; i++) {
            cRiderMetrix& score = boarder->RiderMetrix;
            const tRiderScoreEvent& event = score.Events[i];
            unsigned short text[32];
            // The bonus in seconds, or the time ahead of or behind the others.
            if (event.Type == kHFX_CheckpointTime) {
                const tHUDEntry& entry = *getEntry(HUD_AT_CHECKPOINT);
                float time = event.Time / event.Duration * 2.0f;
                if (time > 1.0f) {
                    int seconds = event.getValue();
                    time -= 1.0f;
                    gShapeRenderer.setColour((1.0f - time) * alpha, 0.0f, 1.0f, 0.0f);
                    formatText(text, appText(kHUD_numseconds), seconds);
                    float x = left + entry.X;
                    float textWidth = font->textExtent(text, 0, entry.ScaleY);
                    font->textShadowed(entry.ScaleY, x - textWidth * 0.5f,
                        top + entry.Y - lineHeight * entry.ScaleY * 0.5f, text);
                }
                break;
            } else if (event.Type == kHFX_CheckpointLead) {
                const tHUDEntry& entry = *getEntry(HUD_AT_CHECKPOINT);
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
    if (ShownParts & HUD_PROGRESS) {
        gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
        const tHUDEntry& bar = *getEntry(HUD_AT_PROGRESS);
        const tHUDEntry& track = *getEntry(HUD_AT_PROGRESS_BAR);
        for (int i = 0; i < NumMarkers; i++) {
            // The names beside the marks that drawPictures draws; they move and fade alike.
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
                case MARKER_CHECKPOINT:
                case MARKER_FINISH:
                case MARKER_LAP: {
                    int id = kHUD_finish;
                    if (MarkerTypes[i] != MARKER_FINISH) {
                        if (MarkerTypes[i] == MARKER_CHECKPOINT) {
                            id = kHUD_checkpoint;
                        } else if (MarkerTypes[i] == MARKER_LAP) {
                            id = kHUD_lap;
                        }
                    }
                    float textWidth = font->textExtent(appText(id), 0, scale);
                    if (offset > 0.0f && MarkerTypes[i] == MARKER_FINISH) {
                        offset = 0.0f;
                    }
                    if (layout == HUD_LAYOUT_FULL) {
                        x -= 20.0f;
                    } else if (layout == HUD_LAYOUT_LEFT) {
                        x -= textWidth + 3.0f;
                    } else {
                        x += 3.0f;
                    }
                    font->textShadowed(scale, x, y + offset, appText(id));
                    break;
                }
                case MARKER_NONE:
                    break;
                }
            }
        }
    }
    if (ShownParts & HUD_MEDAL) {
        if (cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated == 1) {
            const tHUDEntry& entry = *getEntry(HUD_AT_MEDAL_NAME);
            unsigned short goal[32];
            unsigned short points[32];
            unsigned short name[32];
            unsigned short title[32];
            // The medal so far right after it is won, else what the next one takes.
            formatText(title, appText(kHUD_medal));
            switch (rider->Medal) {
            case kHUDMedal_Gold:
                formatText(name, appText(kMEDAL_gold_caps_tf));
                break;
            case kHUDMedal_Silver:
                formatText(name, appText(kMEDAL_silver_caps_tf));
                formatText(goal, appText(kHUD_forgold));
                usprintf(points, "%d", MedalPoints[0]);
                break;
            case kHUDMedal_Bronze:
                formatText(name, appText(kMEDAL_bronze_caps_tf));
                formatText(goal, appText(kHUD_forsilver));
                usprintf(points, "%d", MedalPoints[1]);
                break;
            case kHUDMedal_None:
                formatText(goal, appText(kMEDAL_bronze_caps_tf));
                usprintf(points, "%d", MedalPoints[2]);
                break;
            }
            gShapeRenderer.setColour(alpha, 1.0f, 1.0f, 1.0f);
            if (rider->MedalBounceTime != 0.0f) {
                float bounce = getBounceOffset(rider->MedalBounceTime, 0.7f);
                float nameScale = entry.ScaleX + bounce;
                float titleScale = entry.ScaleY + bounce;
                font->textShadowed(nameScale, left + entry.X, top + entry.Y - lineHeight * nameScale, name);
                font->textShadowed(titleScale, left + entry.X, top + entry.Y, title);
            } else if (rider->Medal < kHUDMedal_Gold) {
                const tHUDEntry& next = rider->Medal == kHUDMedal_None ? *getEntry(HUD_AT_FIRST_GOAL)
                                                                         : *getEntry(HUD_AT_NEXT_GOAL);
                font->textShadowed(next.ScaleX, left + next.X, top + next.Y - lineHeight * next.ScaleX, goal);
                font->textShadowed(next.ScaleY, left + next.X, top + next.Y, points);
            }
        }
    }
    // Says for a while that the race is too long for the replay.
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (replay && replay->ReplayError && replay->State == kGameRecording) {
        cFont* errorFont = cAppMan::TheAppMan->MenuFont;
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
        gHUDLayout = HUD_LAYOUT_FULL;
        break;
    case 2:
        if (!cAppMan::TheAppMan->Game->getSplitMode()) {
            if (index == 0) {
                gHUDLayout = HUD_LAYOUT_LEFT;
            } else if (index == 1) {
                gHUDLayout = HUD_LAYOUT_RIGHT;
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
    float amplitude = (1.0f - time) * 0.5f;
    if (amplitude < 0.05f) {
        return 0.0f;
    }
    return fSin(angle) * amplitude * scale;
}
#endif

INCLUDE_ASM("ui/hudoverlay", _GLOBAL_$I$getScoreColour__FiP5tARGB);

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

// The file's variables with values. They have to follow the functions (doc/decomp_workflow.md).

// Descriptive name: the 14 parts of the boost meter, from the bottom. The constructor sets the picture and the y again.
tHUDMeterPart gHUDMeterParts[NUM_HUD_METER_PARTS] = {
    { 0.2f, 1.0f, PICTURE_METER_YELLOW, 0.0f, 288.0f },
    { 0.2f, 1.0f, PICTURE_METER_YELLOW, 0.0f, 270.0f },
    { 0.2f, 1.0f, PICTURE_METER_YELLOW, 0.0f, 252.0f },
    { 0.2f, 1.0f, PICTURE_METER_YELLOW, 0.0f, 234.0f },
    { 0.2f, 1.0f, PICTURE_METER_YELLOW, 0.0f, 216.0f },
    { 0.2f, 1.0f, PICTURE_METER_ORANGE, 0.0f, 188.0f },
    { 0.2f, 1.0f, PICTURE_METER_ORANGE, 0.0f, 170.0f },
    { 0.2f, 1.0f, PICTURE_METER_ORANGE, 0.0f, 152.0f },
    { 0.2f, 1.0f, PICTURE_METER_ORANGE, 0.0f, 134.0f },
    { 0.2f, 1.0f, PICTURE_METER_RED, 0.0f, 106.0f },
    { 0.2f, 1.0f, PICTURE_METER_RED, 0.0f, 88.0f },
    { 0.2f, 1.0f, PICTURE_METER_RED, 0.0f, 70.0f },
    { 0.2f, 1.0f, PICTURE_METER_RED, 0.0f, 52.0f },
    { 0.2f, 1.0f, PICTURE_METER_RED, 0.0f, 34.0f },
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
    { HUD_AT_LETTER_T, PICTURE_LETTER_T_OFF, PICTURE_LETTER_T },
    { HUD_AT_LETTER_R, PICTURE_LETTER_R_OFF, PICTURE_LETTER_R },
    { HUD_AT_LETTER_I, PICTURE_LETTER_I_OFF, PICTURE_LETTER_I },
    { HUD_AT_LETTER_C, PICTURE_LETTER_C_OFF, PICTURE_LETTER_C },
    { HUD_AT_LETTER_K, PICTURE_LETTER_K_OFF, PICTURE_LETTER_K },
    { HUD_AT_LETTER_Y, PICTURE_LETTER_Y_OFF, PICTURE_LETTER_Y },
};

// The variables without values. gHUDLayouts is in ui/overlayman.cpp.
cPadDevice* gOverlayInputPad;
int gHUDLayout;
