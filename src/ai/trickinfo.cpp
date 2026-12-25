#include "common.h"
#include "ai/trickname.h"
#include "input/padcache.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "ai/trickinfo.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "ui/resultsoverlay.h"
#include "main/memcard.h"
#include "ai/aimanager.h"
#include "main/game.h"
#include "ai/player.h"
#include "input/input.h"
#include "render/font.h"
#include "stdio.h"
#include "string.h"
#endif

// Descriptive names, in all of this file but the class. The text that shows how a trick is done has a character for each
// button; these are drawn as pictures.
enum { kNumButtonCharacters = 12, kTrickTextSize = 48 };

struct tTrickPicture {
    /* 0x00 */ char Character;
    /* 0x04 */ float Unknown04; // 1 for all; nothing reads it
    /* 0x08 */ int OffsetX;
    /* 0x0C */ int OffsetY;
    /* 0x10 */ int Advance;
    /* 0x14 */ int Picture; // the number of an overlay picture
};

#ifdef SKIP_ASM
extern tTrickPicture kTrickTextPictures[kNumButtonCharacters];
#endif

struct tButtonCharacter {
    /* 0x0 */ int Mask; // the button's bit
    /* 0x4 */ char Character;
};

#ifdef SKIP_ASM
extern tButtonCharacter kButtonCharacters[kNumButtonCharacters];
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("ai/trickinfo", setTrick__10cTrickInfoP6cInputii);
#ifdef SKIP_ASM
void cTrickInfo::setTrick(cInput* input, int rider, int trick)
{
    Rider = rider;
    Trick = trick;
    Width = getWidth(input);
}
#endif

INCLUDE_ASM("ai/trickinfo", getTrickKeysText__FP6cInputPcPC10tTrickKeys);
#ifdef SKIP_ASM
// Writes how a trick is done: the spins and flips in degrees, then the grab's buttons, the tweak's, and the same for a second
// grab.
void getTrickKeysText(cInput* input, char* text, const tTrickKeys* trick)
{
    int length = 0;
    MEM_fill(text, 0, kTrickTextSize);
    int spins = trick->Spins;
    for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfPlayersAllocated; i++) {
        if (cAppMan::TheAppMan->Game->AI->Players[i]->Input == input) {
            if (cAppMan::TheAppMan->Game->AI->Players[i]->Entry->IsGoofy) {
                spins = -spins; // left and right are the other way round
            }
            break;
        }
    }
    // The letters a, d, x and w stand for the pictures of the directions left, right, down and up (kTrickTextPictures).
    if (spins) {
        if (spins < 0) {
            text[0] = 'a';
            length = sprintf(text + 1, "%d", -spins * 180) + 1;
        } else {
            text[0] = 'd';
            length = sprintf(text + 1, "%d", spins * 180) + 1;
        }
    }
    if (trick->Flips) {
        if (trick->Spins) {
            text[length++] = '+';
        }
        if (trick->Flips < 0) {
            text[length++] = 'x';
            length += sprintf(text + length, "%d", -trick->Flips * 360);
        } else {
            text[length++] = 'w';
            length += sprintf(text + length, "%d", trick->Flips * 360);
        }
    }
    if (trick->Rail) {
        length += sprintf(text + length, " RAIL");
        if (trick->Name.railSpin) {
            length += sprintf(text + length, " %d", trick->Name.railSpin * 180);
        }
    }
    text[length++] = ' ';
    if (trick->Grab != kIS_NoGrab) {
        int buttons = input->ShownButtons[trick->Grab];
        if (buttons != -1) {
            for (unsigned int i = 0; i < kNumButtonCharacters; i++) {
                if (buttons & kButtonCharacters[i].Mask) {
                    text[length++] = kButtonCharacters[i].Character;
                }
            }
        }
    }
    // The buttons for the tweak, more than one as "(xORy)".
    if (trick->Tweak) {
        length += sprintf(text + length, "+");
        int count = 0;
        int buttons = input->ShownButtons[kIS_Tweak];
        for (unsigned int i = 0; i < kNumButtonCharacters; i++) {
            if (buttons & kButtonCharacters[i].Mask) {
                if (count == 1) {
                    text[length] = text[length - 1];
                    text[length - 1] = '(';
                    length++;
                }
                count++;
                if (count != 1) {
                    length += sprintf(text + length, "OR");
                }
                text[length++] = kButtonCharacters[i].Character;
            }
        }
        if (count > 1) {
            text[length++] = ')';
        }
    }
    // A second grab in the same air.
    if (trick->NextGrab != kIS_NoGrab) {
        length += sprintf(text + length, " TO ");
        int buttons = input->ShownButtons[trick->NextGrab];
        if (buttons != -1) {
            for (unsigned int i = 0; i < kNumButtonCharacters; i++) {
                if (buttons & kButtonCharacters[i].Mask) {
                    text[length++] = kButtonCharacters[i].Character;
                }
            }
        }
    }
    // The same for the second grab's tweak.
    if (trick->NextTweak) {
        length += sprintf(text + length, "+");
        int count = 0;
        int buttons = input->ShownButtons[kIS_Tweak];
        for (unsigned int i = 0; i < kNumButtonCharacters; i++) {
            if (buttons & kButtonCharacters[i].Mask) {
                if (count == 1) {
                    text[length] = text[length - 1];
                    text[length - 1] = '(';
                    length++;
                }
                count++;
                if (count != 1) {
                    length += sprintf(text + length, "OR");
                }
                text[length++] = kButtonCharacters[i].Character;
            }
        }
        if (count > 1) {
            text[length] = ')';
        }
    }
}
#endif

INCLUDE_ASM("ai/trickinfo", draw__14cGameTrickInfoP6cInputff);
#ifdef SKIP_ASM
void cGameTrickInfo::draw(cInput* input, float x, float y)
{
    func_001550E8();
    float left = x - Width * 0.5f;
    char text[kTrickTextSize];
    getTrickKeysText(input, text, &gTrickKeys[Rider][Trick]);
    for (char* c = text; *c; c++) {
        // A letter that stands for a button is drawn as its picture, the others as text.
        unsigned int i;
        for (i = 0; i < kNumButtonCharacters; i++) {
            if (*c == kTrickTextPictures[i].Character) {
                drawIcon(&left, i, y);
                break;
            }
        }
        if (i < kNumButtonCharacters) {
            continue;
        }
        float dx = 0.0f;
        float dy = 0.0f;
        if (*c == '(' || *c == ')') {
            dy = -1.0f;
        } else if (*c == '+') {
            dy = -2.0f;
        }
        char buffer[2];
        buffer[0] = *c;
        buffer[1] = 0;
        if (*c == ' ') {
            left += 8.0f;
        } else {
            Font->textShadowed(1.0f, left / Scale + dx, y / Scale + dy, buffer);
            left += Font->getScaleX() * Font->charAdvance(*c) * Scale + 1.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/trickinfo", __14cGameTrickInfo);
#ifdef SKIP_ASM
cGameTrickInfo::cGameTrickInfo()
{
    Unknown14 = 240.0f;
    Unknown18 = 20.0f;
    Scale = 1.0f;
}
#endif

INCLUDE_ASM("ai/trickinfo", drawIcon__14cGameTrickInfoPfif);
#ifdef SKIP_ASM
void cGameTrickInfo::drawIcon(float* x, int index, float y)
{
    float dx = kTrickTextPictures[index].OffsetX;
    y += kTrickTextPictures[index].OffsetY;
    drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, kTrickTextPictures[index].Picture), *x + dx, y, 0, 1.0f, 1.0f);
    *x += kTrickTextPictures[index].Advance;
}
#endif

INCLUDE_ASM("ai/trickinfo", getWidth__14cGameTrickInfoP6cInput);
#ifdef SKIP_ASM
float cGameTrickInfo::getWidth(cInput* input)
{
    float width = 0.0f;
    char text[kTrickTextSize];
    getTrickKeysText(input, text, &gTrickKeys[Rider][Trick]);
    for (char* c = text; *c; c++) {
        unsigned int i;
        for (i = 0; i < kNumButtonCharacters; i++) {
            if (*c == kTrickTextPictures[i].Character) {
                width += kTrickTextPictures[i].Advance;
                break;
            }
        }
        if (i < kNumButtonCharacters) {
            continue;
        }
        if (*c == ' ') {
            width += 8.0f;
        } else {
            width += Font->getScaleX() * Font->charAdvance(*c) * Scale + 1.0f;
        }
    }
    return width;
}
#endif

INCLUDE_ASM("ai/trickinfo", _GLOBAL_$I$setTrick__10cTrickInfoP6cInputii);

INCLUDE_ASM("ai/trickinfo", func_00155040__FPvffiff);

INCLUDE_ASM("ai/trickinfo", _$_14cGameTrickInfo);

INCLUDE_ASM("ai/trickinfo", __tf14cGameTrickInfo);

INCLUDE_ASM("ai/trickinfo", func_001550C0__10cTrickInfoi);

INCLUDE_ASM("ai/trickinfo", draw__10cTrickInfoP6cInputff);

INCLUDE_ASM("ai/trickinfo", getWidth__10cTrickInfoP6cInput);

INCLUDE_ASM("ai/trickinfo", drawIcon__10cTrickInfoPfif);

INCLUDE_ASM("ai/trickinfo", func_001550E8__10cTrickInfo);

INCLUDE_ASM("ai/trickinfo", setFont__10cTrickInfoP5cFont);

INCLUDE_ASM("ai/trickinfo", _$_10cTrickInfo);

INCLUDE_ASM("ai/trickinfo", __10cTrickInfo);

INCLUDE_ASM("ai/trickinfo", __tf10cTrickInfo);

INCLUDE_ASM("ai/trickinfo", func_00155180);

// The tables stand after the functions, so that the file's start function is named after a function.
tButtonCharacter kButtonCharacters[kNumButtonCharacters] = {
    { PAD_LSHIFT, '@' },
    { PAD_RSHIFT, '!' },
    { PAD_LSHIFT2, '$' },
    { PAD_RSHIFT2, '#' },
    { PAD_SQUARE, '%' },
    { PAD_TRIANGLE, '^' },
    { PAD_CIRCLE, '&' },
    { PAD_X, '*' },
    { PAD_DPAD_LEFT, 'a' },
    { PAD_DPAD_RIGHT, 'd' },
    { PAD_DPAD_UP, 'w' },
    { PAD_DPAD_DOWN, 'x' },
};
tTrickPicture kTrickTextPictures[kNumButtonCharacters] = {
    { '@', 1.0f, 4, 1, 32, 110 },
    { '!', 1.0f, 4, 1, 32, 112 },
    { '$', 1.0f, 4, -8, 32, 111 },
    { '#', 1.0f, 4, -8, 32, 113 },
    { '%', 1.0f, 3, 0, 26, 117 },
    { '^', 1.0f, 3, 0, 26, 115 },
    { '&', 1.0f, 3, 0, 26, 114 },
    { '*', 1.0f, 3, 0, 26, 116 },
    { 'a', 1.0f, 5, 5, 22, 98 },
    { 'd', 1.0f, 5, 5, 22, 99 },
    { 'w', 1.0f, 5, 4, 18, 100 },
    { 'x', 1.0f, 5, 4, 18, 101 },
};

// Filled from data/tutorial/trickdef.dat (ai/trickdefs).
tTrickKeys gTrickKeys[RIDER_COUNT][TRICKS_PER_RIDER] = { { { 0 } } };
