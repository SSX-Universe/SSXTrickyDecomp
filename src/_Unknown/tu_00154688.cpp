#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "tu_00154688.h"
#include "_Unknown/tu_00154688.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "input/input.h"
#include "render/font.h"
#include "stdio.h"
#include "string.h"
#include "ui/overlayman.h"

#endif

// descriptive name
struct tTrickInfoEntry {
    /* 0x00 */ char Character;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ int OffsetX;
    /* 0x0C */ int OffsetY;
    /* 0x10 */ int Advance;
    /* 0x14 */ int RecordIndex;
};

#ifdef SKIP_ASM
// Descriptive name: The characters of a trick text that are drawn as pictures, with offsets and width.
extern tTrickInfoEntry kTrickTextPictures[12]; // the characters that are drawn as pictures

#endif

// descriptive name: how a trick is done
struct tTrickKeys {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ unsigned int Unknown04; // half turns of its rail part in bits 4-7
    /* 0x08 */ short Spins;   // descriptive names: full turns and half turns, below zero the other way
    /* 0x0A */ short Flips;
    /* 0x0C */ short Rail;
    /* 0x0E */ short Unknown0E;
    /* 0x10 */ short Unknown10; // whether the first grab takes the tweak buttons
    /* 0x12 */ short Unknown12; // the same for the second
    /* 0x14 */ int Grab;        // descriptive names: inputs, 26 for none
    /* 0x18 */ int NextGrab;
};

#ifdef SKIP_ASM
// Descriptive name: The keys of each lesson trick, by rider and trick ([12][30]).
extern tTrickKeys gTrickKeys[][30];

#endif

// descriptive name: the character that stands for a button
struct tButtonCharacter {
    /* 0x0 */ int Mask;
    /* 0x4 */ char Character;
};

#ifdef SKIP_ASM
extern tButtonCharacter D_0031E090[12];
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("_Unknown/tu_00154688", setTrick__10cTrickInfoP6cInputii);
#ifdef SKIP_ASM
void cTrickInfo::setTrick(cInput* input, int arg0, int arg1)
{
    Unknown08 = arg0;
    Unknown0C = arg1;
    Unknown10 = getWidth(input);
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", getTrickKeysText__FP6cInputPcPC10tTrickKeys);
#ifdef SKIP_ASM
// Writes how a trick is done, with a character for each button.
// Descriptive name: writes how a trick is done, with a character for each button.
void getTrickKeysText(cInput* input, char* text, const tTrickKeys* trick)
{
    int length = 0;
    MEM_fill(text, 0, 0x30);
    int flips = trick->Flips;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown7C; i++) {
        if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[i]->Unknown870 == input) {
            if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[i]->Unknown464->Unknown40) {
                flips = -flips;
            }
            break;
        }
    }
    if (flips) {
        if (flips < 0) {
            text[0] = 'a';
            length = sprintf(text + 1, "%d", -flips * 180) + 1;
        } else {
            text[0] = 'd';
            length = sprintf(text + 1, "%d", flips * 180) + 1;
        }
    }
    if (trick->Spins) {
        if (trick->Flips) {
            text[length++] = '+';
        }
        if (trick->Spins < 0) {
            text[length++] = 'x';
            length += sprintf(text + length, "%d", -trick->Spins * 360);
        } else {
            text[length++] = 'w';
            length += sprintf(text + length, "%d", trick->Spins * 360);
        }
    }
    if (trick->Rail) {
        length += sprintf(text + length, " RAIL");
        if (trick->Unknown04 & 0xF0) {
            length += sprintf(text + length, " %d", ((trick->Unknown04 >> 4) & 0xF) * 180);
        }
    }
    text[length++] = ' ';
    if (trick->Grab != 26) {
        int buttons = input->Unknown1CC[trick->Grab];
        if (buttons != -1) {
            for (unsigned int i = 0; i < 12; i++) {
                if (buttons & D_0031E090[i].Mask) {
                    text[length++] = D_0031E090[i].Character;
                }
            }
        }
    }
    if (trick->Unknown10) {
        length += sprintf(text + length, "+");
        int count = 0;
        int buttons = input->Unknown1CC[32];
        for (unsigned int i = 0; i < 12; i++) {
            if (buttons & D_0031E090[i].Mask) {
                if (count == 1) {
                    text[length] = text[length - 1];
                    text[length - 1] = '(';
                    length++;
                }
                count++;
                if (count != 1) {
                    length += sprintf(text + length, "OR");
                }
                text[length++] = D_0031E090[i].Character;
            }
        }
        if (count > 1) {
            text[length++] = ')';
        }
    }
    if (trick->NextGrab != 26) {
        length += sprintf(text + length, " TO ");
        int buttons = input->Unknown1CC[trick->NextGrab];
        if (buttons != -1) {
            for (unsigned int i = 0; i < 12; i++) {
                if (buttons & D_0031E090[i].Mask) {
                    text[length++] = D_0031E090[i].Character;
                }
            }
        }
    }
    if (trick->Unknown12) {
        length += sprintf(text + length, "+");
        int count = 0;
        int buttons = input->Unknown1CC[32];
        for (unsigned int i = 0; i < 12; i++) {
            if (buttons & D_0031E090[i].Mask) {
                if (count == 1) {
                    text[length] = text[length - 1];
                    text[length - 1] = '(';
                    length++;
                }
                count++;
                if (count != 1) {
                    length += sprintf(text + length, "OR");
                }
                text[length++] = D_0031E090[i].Character;
            }
        }
        if (count > 1) {
            text[length] = ')';
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", draw__14cGameTrickInfoP6cInputff);
#ifdef SKIP_ASM
// Draws the trick, centred on x.
void cGameTrickInfo::draw(cInput* input, float x, float y)
{
    func_001550E8();
    float left = x - Unknown10 * 0.5f;
    char text[0x30];
    getTrickKeysText(input, text, &gTrickKeys[Unknown08][Unknown0C]);
    for (char* c = text; *c; c++) {
        unsigned int i;
        for (i = 0; i < 12; i++) {
            if (*c == kTrickTextPictures[i].Character) {
                drawIcon(&left, i, y);
                break;
            }
        }
        if (i < 12) {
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
            Font->textShadowed(1.0f, left / Unknown20 + dx, y / Unknown20 + dy, buffer);
            left += Font->getScaleX() * Font->charAdvance(*c) * Unknown20 + 1.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", __14cGameTrickInfo);
#ifdef SKIP_ASM
cGameTrickInfo::cGameTrickInfo()
{
    Unknown14 = 240.0f;
    Unknown18 = 20.0f;
    Unknown20 = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", drawIcon__14cGameTrickInfoPfif);
#ifdef SKIP_ASM
void cGameTrickInfo::drawIcon(float* x, int index, float y)
{
    float dx = kTrickTextPictures[index].OffsetX;
    y += kTrickTextPictures[index].OffsetY;
    func_0014EED0(getPicture(cAppMan::TheAppMan->Unknown728, kTrickTextPictures[index].RecordIndex),
                  *x + dx, y, 0, 1.0f, 1.0f);
    *x += kTrickTextPictures[index].Advance;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", getWidth__14cGameTrickInfoP6cInput);
#ifdef SKIP_ASM
// How wide the trick is drawn.
float cGameTrickInfo::getWidth(cInput* input)
{
    float width = 0.0f;
    char text[0x30];
    getTrickKeysText(input, text, &gTrickKeys[Unknown08][Unknown0C]);
    for (char* c = text; *c; c++) {
        unsigned int i;
        for (i = 0; i < 12; i++) {
            if (*c == kTrickTextPictures[i].Character) {
                width += kTrickTextPictures[i].Advance;
                break;
            }
        }
        if (i < 12) {
            continue;
        }
        if (*c == ' ') {
            width += 8.0f;
        } else {
            width += Font->getScaleX() * Font->charAdvance(*c) * Unknown20 + 1.0f;
        }
    }
    return width;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", _GLOBAL_$I$setTrick__10cTrickInfoP6cInputii);

INCLUDE_ASM("_Unknown/tu_00154688", func_00155040__FPvffiff);
#ifdef SKIP_ASM
#include "ui/overlayrecord.h"

void func_00155040(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    drawPictureSized(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", _$_14cGameTrickInfo);
#ifdef SKIP_ASM
cGameTrickInfo::~cGameTrickInfo()
{
}
#endif

INCLUDE_RODATA("_Unknown/tu_00154688", D_0036FA80);

INCLUDE_RODATA("_Unknown/tu_00154688", D_0036FA88);

INCLUDE_RODATA("_Unknown/tu_00154688", D_0036FA90);

INCLUDE_RODATA("_Unknown/tu_00154688", _vt$14cGameTrickInfo);

INCLUDE_RODATA("_Unknown/tu_00154688", _vt$10cTrickInfo);

INCLUDE_ASM("_Unknown/tu_00154688", __tf14cGameTrickInfo);

INCLUDE_ASM("_Unknown/tu_00154688", func_001550C0__14cGameTrickInfoi);
#ifdef SKIP_ASM
void cGameTrickInfo::func_001550C0(int value)
{
    Unknown04 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", draw__10cTrickInfoP6cInputff);
#ifdef SKIP_ASM
void cTrickInfo::draw(cInput* input, float x, float y)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", getWidth__10cTrickInfoP6cInput);
#ifdef SKIP_ASM
float cTrickInfo::getWidth(cInput* input)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", drawIcon__10cTrickInfoPfif);
#ifdef SKIP_ASM
void cTrickInfo::drawIcon(float* x, int index, float y)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", func_001550E8__10cTrickInfo);
#ifdef SKIP_ASM
void cTrickInfo::func_001550E8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", setFont__10cTrickInfoP5cFont);
#ifdef SKIP_ASM
void cTrickInfo::setFont(cFont* font)
{
    Font = font;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", _$_10cTrickInfo);
#ifdef SKIP_ASM
cTrickInfo::~cTrickInfo()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", __10cTrickInfo);

INCLUDE_ASM("_Unknown/tu_00154688", __tf10cTrickInfo);

INCLUDE_ASM("_Unknown/tu_00154688", func_00155180);

// The unit's .data, at the end of the file (doc/data_sections.md).
tButtonCharacter D_0031E090[12] = {
    { 512, '@' },
    { 1024, '!' },
    { 4096, '$' },
    { 8192, '#' },
    { 16, '%' },
    { 32, '^' },
    { 64, '&' },
    { 2048, '*' },
    { 8, 'a' },
    { 4, 'd' },
    { 1, 'w' },
    { 2, 'x' },
};
tTrickInfoEntry kTrickTextPictures[12] = {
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
// The trick keys, by rider and trick.
tTrickKeys gTrickKeys[12][30] = { { { 0 } } };
