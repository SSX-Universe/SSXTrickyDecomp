#ifndef UI_BACKDROPOVERLAY_H
#define UI_BACKDROPOVERLAY_H

// The lesson overlays of the unit `ui/overlayman`, and their base (RTTI name cBackdropOverlay: the string
// "16cBackdropOverlay" in the type-info function at 0x1BFFC8, the one the vtable at 0x38FB78 points to; the
// type-info functions of the two lesson overlays call it). Split from ui/overlayman.h because the base embeds an
// object of the loading screens' header. As there, the inline functions have out-of-line copies in the unit.
#pragma interface

#include "ui/overlayman.h"
#include "main/loadmodules.h"

// An overlay that slides and fades a picture in and out: the floats step by their speed each frame while the
// flags of the matching bit are set. It also holds the texts of a small dialogue: two lines and three button prompts.
// Size 0x348 (the overlays that have it as a virtual base allocate that much for it).
// Descriptive name: The pulsing scale of a list's selected text.
extern float gSelectedTextScale; // the scale of the selected text of a list
// Descriptive name: How much the selected text's scale changes per draw.
extern float gSelectedTextScaleStep; // its change per draw

class cBackdropOverlay : public cScreenOverlay {
public:
    cBackdropOverlay();
    virtual ~cBackdropOverlay() {}
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Tells whether a message is up.
    bool hasMessage() const { return Unknown328[0] != 0; }

    void func_001A8FA0(float x, float y, float time, float unknown);
    void func_001A91C8(float x, float y, float a, float b, float time);
    // Descriptive name: Draws the title of the screen.
    void drawTitle(const unsigned short* text, int value, float y);
    // Descriptive name: Draws the backdrop with the given height on a draw layer.
    void drawBackdrop(float value, int bits);
    void func_001A9F80(int flags, float x, float y, float width, float height);
    // Descriptive name: Sets the message with its two lines and its prompts.
    void setMessage(const unsigned short* line0, const unsigned short* line1, const unsigned short* prompt0,
                       const unsigned short* prompt1, const unsigned short* prompt2);
    // Descriptive name: Draws the message set with setMessage and its prompts.
    void drawPromptMessage();
    // Draws a column of texts under a title (either may be missing). align: 1 right, 4 centred, 2 above y, 8 centred
    // on y. The selected text (-1: none) is drawn in yellow, with the picture (-1: none) beside it; a text whose flag
    // is 0 is grey. With animate set the selected text grows and shrinks.
    // Descriptive name: Draws the lines of a menu and marks the selected one.
    void drawMenu(int align, float x, float y, const unsigned short* title, float scale,
                       const unsigned short** texts, int count, int selected, int picture, int arg, int animate,
                       bool* flags);
    // Descriptive name: Returns the prompt that was chosen for the message and closes the message.
    int getMessageAnswer(int pad);
    void func_001A89B0(int bits, float value);
    void func_001A8AD8(int bits, float value);
    void func_001A8B70(int bits, float unknown);
    void func_001A8C50();
    void func_001A8E10();
    void func_001A8F28();

    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ float Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ float Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ float Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ float Unknown80;
    /* 0x84 */ float Unknown84;
    /* 0x88 */ float Unknown88;
    /* 0x8C */ float Unknown8C;
    /* 0x90 */ int Unknown90;
    /* 0x94 */ cUnknown1F10C0 Unknown94;
    /* 0x328 */ const unsigned short* Unknown328[2];
    /* 0x330 */ const unsigned short* Unknown330;
    /* 0x334 */ const unsigned short* Unknown334;
    /* 0x338 */ const unsigned short* Unknown338;
    /* 0x33C */ float Unknown33C; // the width of the widest line
    /* 0x340 */ float Unknown340; // the height
    /* 0x344 */ float Unknown344;
};

// Size 0x348.
class cLessonOverlay : public cBackdropOverlay {
public:
    cLessonOverlay() {}
    virtual ~cLessonOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
};

// Size 0x348.
class cLessonControllerOverlay : public cBackdropOverlay {
public:
    cLessonControllerOverlay() {}
    virtual ~cLessonControllerOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
};

#endif /* UI_BACKDROPOVERLAY_H */
