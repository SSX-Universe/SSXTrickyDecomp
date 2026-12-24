#ifndef UNKNOWN_TU_00154688_H
#define UNKNOWN_TU_00154688_H

// The trick information at 0x514 in cLessonMan. Both classes have size 0x28.
class cFont;
class cInput;

class cTrickInfo {
public:
    cTrickInfo()
    {
        Font = 0;
        Unknown04 = 0;
    }
    virtual ~cTrickInfo() {}
    // Descriptive name: sets the font the trick is drawn with.
    void setFont(cFont* font) { Font = font; }
    virtual void func_001550E8() {}
    // Descriptive name: sets which trick is shown and measures its width.
    virtual void setTrick(cInput* input, int arg0, int arg1);
    // Descriptive name: draws the picture of a key.
    virtual void drawIcon(float* x, int index, float y) {}
    // Descriptive name: how wide the trick is drawn; 0 in the base class cTrickInfo.
    virtual float getWidth(cInput* input) { return 0.0f; }
    // Descriptive name: draws the keys of the trick.
    virtual void draw(cInput* input, float x, float y) {}
    void func_001550C0(int value) { Unknown04 = value; }

    /* 0x00 */ cFont* Font; // descriptive name
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ // vtable pointer
};

class cGameTrickInfo : public cTrickInfo {
public:
    cGameTrickInfo();
    virtual ~cGameTrickInfo() {}
    // Descriptive name: draws the picture of a key and moves x on.
    virtual void drawIcon(float* x, int index, float y);
    // Descriptive name: how wide the trick is drawn; 0 in the base class cTrickInfo.
    virtual float getWidth(cInput* input);
    // Descriptive name: draws the keys of the trick, centred on x.
    virtual void draw(cInput* input, float arg0, float arg1);
};

#endif /* UNKNOWN_TU_00154688_H */
