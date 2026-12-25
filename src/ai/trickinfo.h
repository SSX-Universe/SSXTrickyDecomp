#ifndef AI_TRICKINFO_H
#define AI_TRICKINFO_H

class cFont;
class cInput;

// Shows how a trick is done: its buttons and directions (RTTI names). The functions' and members' names are descriptive.
class cTrickInfo {
public:
    cTrickInfo()
    {
        Font = 0;
        Unknown04 = 0;
    }
    virtual ~cTrickInfo() {}
    void setFont(cFont* font) { Font = font; }
    virtual void func_001550E8() {}
    // Sets which trick is shown and measures its width.
    virtual void setTrick(cInput* input, int rider, int trick);
    // Draws the picture of a button and moves x on.
    virtual void drawIcon(float* x, int index, float y) {}
    virtual float getWidth(cInput* input) { return 0.0f; }
    // Draws the trick, centred on x.
    virtual void draw(cInput* input, float x, float y) {}
    void func_001550C0(int value) { Unknown04 = value; }

    /* 0x00 */ cFont* Font;
    /* 0x04 */ int Unknown04; // only func_001550C0 sets it, and nothing calls that
    /* 0x08 */ int Rider; // whose tricks, a tRiderId
    /* 0x0C */ int Trick; // which of their tricks
    /* 0x10 */ float Width;
    /* 0x14 */ float Unknown14; // cGameTrickInfo sets it to 240 and the next to 20; nothing reads them
    /* 0x18 */ float Unknown18; // see above
    /* 0x1C */ int Unknown1C; // nothing uses it
    /* 0x20 */ float Scale;
    /* 0x24 */ // vtable pointer
};

class cGameTrickInfo : public cTrickInfo {
public:
    cGameTrickInfo();
    virtual ~cGameTrickInfo() {}
    virtual void drawIcon(float* x, int index, float y);
    virtual float getWidth(cInput* input);
    virtual void draw(cInput* input, float x, float y);
};

#endif /* AI_TRICKINFO_H */
