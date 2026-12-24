#ifndef UI_BACKDROPOVERLAY_H
#define UI_BACKDROPOVERLAY_H

// The base of most overlays: a panel, a title and a text that slide and fade in, and a message with its prompts.

#include "ui/overlayman.h"
#include "main/loadmodules.h"

// Descriptive name: The pulsing scale of a list's selected text.
extern float gSelectedTextScale;
// Descriptive name: How much the selected text's scale changes per draw.
extern float gSelectedTextScaleStep;

// Descriptive names: how the panel and the text come in (PanelFlags, TextFlags). The text only fades or comes from the
// sides.
enum tOverlayMove {
    MOVE_NONE = 0x1,
    MOVE_FADE = 0x2,
    MOVE_FROM_RIGHT = 0x4,
    MOVE_FROM_LEFT = 0x8,
    MOVE_FROM_TOP = 0x10,
    MOVE_FROM_BOTTOM = 0x20,
    MOVE_GROW = 0x40
};

// Descriptive names: how the title comes in (TitleFlags).
enum tTitleMove {
    TITLE_MOVE_NONE = 0x1,
    TITLE_MOVE_FROM_LEFT = 0x2,
    TITLE_MOVE_FROM_TOP = 0x4
};

// Descriptive names: the parts that drawBox draws.
enum tBoxPart {
    BOX_FILLING = 0x1,
    BOX_FRAME = 0x2 // draws no frame, only raises the draw layer
};

// Descriptive names: the prompts of a message, as getMessageAnswer gives them.
enum tMessageAnswer {
    ANSWER_NONE,
    ANSWER_ACCEPT,
    ANSWER_CANCEL,
    ANSWER_REFUSE
};

class cBackdropOverlay : public cScreenOverlay {
public:
    cBackdropOverlay();
    virtual ~cBackdropOverlay() {}
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Tells whether a message is up.
    bool hasMessage() const { return MessageLines[0] != 0; }

    // Descriptive name: writes how angry a rider is with a player as a coloured word; limit is not used.
    void drawAnger(float x, float y, float anger, float limit);
    // Descriptive name: draws a percentage bar for a change from one value to another, with the new value and a word
    // for it.
    void drawChangeBar(float x, float y, float a, float b, float time);
    // Descriptive name: Draws the title of the screen.
    void drawTitle(const unsigned short* text, int layer, float y);
    // Descriptive name: Draws the backdrop with the given height on a draw layer.
    void drawBackdrop(float height, int layer);
    // Descriptive name: draws the parts of a box (tBoxPart). Of the frame nothing is left but its layer.
    void drawBox(int parts, float x, float y, float width, float height);
    // Descriptive name: Sets the message with its two lines and its prompts.
    void setMessage(const unsigned short* line0, const unsigned short* line1, const unsigned short* prompt0,
                    const unsigned short* prompt1, const unsigned short* prompt2);
    // Descriptive name: Draws the message set with setMessage and its prompts.
    void drawPromptMessage();
    // Draws a column of texts under a title (either may be missing). align: 1 right, 4 centred, 2 above y, 8 centred
    // on y. The selected text (-1: none) is drawn in yellow, with the picture (-1: none) beside it; a text that isn't
    // enabled is grey. With animate set the selected text grows and shrinks.
    // Descriptive name: Draws the lines of a menu and marks the selected one.
    void drawMenu(float x, float y, int align, const unsigned short* title, float scale,
                  const unsigned short** texts, int count, int selected, int picture, int unused, int animate,
                  bool* enabled);
    // Descriptive name: Returns the prompt that was chosen for the message and closes the message.
    int getMessageAnswer(int pad);
    // Descriptive name: sets how the panel comes in. The number is its full alpha with MOVE_FADE, the delay with MOVE_GROW.
    void startPanelMove(int moves, float alphaOrDelay);
    // Descriptive name: sets how the text comes in.
    void startTextMove(int moves, float delay);
    // Descriptive name: sets how the title comes in.
    void startTitleMove(int moves, float unused);
    // Descriptive name: moves and fades the panel on.
    void updatePanelMove();
    // Descriptive name: moves and fades the text on.
    void updateTextMove();
    // Descriptive name: moves the title on.
    void updateTitleMove();

    // Descriptive name: The height the panel is drawn with, growing while it opens.
    /* 0x2C */ float PanelHeight;
    // Descriptive name: How much the panel's height grows each frame.
    /* 0x30 */ float PanelHeightStep;
    // Descriptive name: the height the panel grows to.
    /* 0x34 */ float PanelFullHeight;
    // Descriptive name: how far the panel is from its place sideways while it slides in.
    /* 0x38 */ float PanelX;
    // Descriptive name: how far the panel slides sideways each frame.
    /* 0x3C */ float PanelStepX;
    // Descriptive name: how much PanelStepX changes each frame, so that the panel slows down.
    /* 0x40 */ float PanelStepChangeX;
    // Descriptive name: the step the panel slows down to.
    /* 0x44 */ float PanelLastStepX;
    // Descriptive name: how far the panel is from its place up or down while it slides in.
    /* 0x48 */ float PanelY;
    // Descriptive name: how far the panel slides up or down each frame.
    /* 0x4C */ float PanelStepY;
    // Descriptive name: the alpha of the panel.
    /* 0x50 */ float PanelAlpha;
    // Descriptive name: How much the panel's alpha grows each frame.
    /* 0x54 */ float PanelAlphaStep;
    // Descriptive name: The alpha the panel fades in to.
    /* 0x58 */ float PanelFullAlpha;
    // Descriptive name: the frames to wait before the panel grows.
    /* 0x5C */ float PanelDelay;
    // Descriptive name: Which ways the panel comes in: bits for fading, sliding and growing.
    /* 0x60 */ int PanelFlags;
    // Descriptive name: How far the text is from its place sideways while it slides in.
    /* 0x64 */ float TextX;
    // Descriptive name: How far the text slides sideways each frame.
    /* 0x68 */ float TextStepX;
    // Descriptive name: how much TextStepX changes each frame.
    /* 0x6C */ float TextStepChangeX;
    // Descriptive name: The alpha that scales the text's colours while it fades in.
    /* 0x70 */ float TextAlpha;
    // Descriptive name: How much the text's alpha grows each frame.
    /* 0x74 */ float TextAlphaStep;
    // Descriptive name: The frames to wait before the text comes in.
    /* 0x78 */ float TextDelay;
    // Descriptive name: Which ways the text comes in: bits for fading and sliding.
    /* 0x7C */ int TextFlags;
    // Descriptive name: How far the title is from its place sideways while it slides in.
    /* 0x80 */ float TitleX;
    // Descriptive name: How far the title slides sideways each frame.
    /* 0x84 */ float TitleStepX;
    // Descriptive name: How far the title is from its place up or down while it slides in.
    /* 0x88 */ float TitleY;
    // Descriptive name: How far the title slides up or down each frame.
    /* 0x8C */ float TitleStepY;
    // Descriptive name: Which ways the title comes in: bits for sliding sideways and down.
    /* 0x90 */ int TitleFlags;
    // Descriptive name: the steps in which the lines and numbers appear.
    /* 0x94 */ cValueSequence Timeline;
    // Descriptive name: The two lines of the message that is shown, 0 for none.
    /* 0x328 */ const unsigned short* MessageLines[2];
    // Descriptive name: the text beside the X button, 0 for none.
    /* 0x330 */ const unsigned short* AcceptPrompt;
    // Descriptive name: the text beside the triangle, which SELECT stands for too; 0 for none.
    /* 0x334 */ const unsigned short* CancelPrompt;
    // Descriptive name: the text beside the circle, 0 for none.
    /* 0x338 */ const unsigned short* RefusePrompt;
    // Descriptive name: The width of the message's widest line.
    /* 0x33C */ float MessageWidth;
    // Descriptive name: The height of the message's box.
    /* 0x340 */ float MessageHeight;
    // Descriptive name: where the prompts start, from the message's left edge.
    /* 0x344 */ float PromptsLeft;
};

#endif /* UI_BACKDROPOVERLAY_H */
