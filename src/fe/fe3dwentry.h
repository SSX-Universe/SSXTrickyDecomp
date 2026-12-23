// cFE3DWEntry, out of fe/fe3dstate.h so that its inline functions get their out-of-line copies in fe/fe3dwidgets, where
// retail has them. Included by fe/fe3dstate.h, after cFE3DWidget; don't include it directly.
#ifndef FE_FE3DWENTRY_H
#define FE_FE3DWENTRY_H

#pragma interface

// A widget that holds one entry of a menu (40 slots). The members and the accessors (defined in
// fe/fe3dwidgets) are placeholders: two flag words, at 0x11C and 0x130, are tested bit by bit.
class cFE3DWEntry : public cFE3DWidget {
public:
    // Out-of-line copies of the constructors and of the two setters below stand in fe/fe3dwidgets, in the block of the
    // class's inline functions (0x2B3158 to 0x2B36F0). Nothing in retail calls the setters: cFE3DState::func_002719C0 has
    // them in line.
    cFE3DWEntry() {}
    cFE3DWEntry(cFE3DState* state, cFE3DWidget* parent, int unknown11C, int unknown130)
        : cFE3DWidget(state, parent),
          Unknown110(0),
          Unknown114(0),
          Unknown118(15.0f),
          Unknown11C(unknown11C),
          Unknown120(0.0f, 0.0f, 0.0f, 1.0f),
          Unknown130(unknown130),
          Unknown140(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }
    virtual ~cFE3DWEntry();
    virtual void destroyListNode();
    virtual void unknownSlot3(int value);
    virtual void unknownSlot4(bool value);
    virtual void unknownSlot9(const tVec4F& value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot22();
    virtual int unknownSlot28(const tFE3DUnknown74* message);
    virtual void unknownSlot29(int value);
    virtual void unknownSlot31(int value);
    virtual void unknownSlot32(const tVec4F& value);
    virtual void unknownSlot33(const tVec4F& value);
    virtual void unknownSlot34(const tVec4F& value);
    virtual void unknownSlot35(const tVec4F& value);
    virtual void unknownSlot36(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot39();

    // Set up an entry with an icon and a line of text: the icon on the left (AE098) or on the right (AE230).
    void func_002AE098(int icon, int text);
    void func_002AE230(int icon, int text);
    int func_002B3158();
    int func_002B3168();
    int func_002B3178();
    int func_002B3188();
    int func_002B3198();
    int func_002B31A8();
    int func_002B31B8();
    void func_002B31C8(int value);
    int func_002B31D0();
    void func_002B31D8(const t4Vector& value);
    t4Vector func_002B31E8();
    int func_002B31F8();
    int func_002B3208();
    int func_002B3218();
    int func_002B3228();
    int func_002B3238();
    int func_002B3248();
    int func_002B3258();
    void func_002B3268(int value);
    int func_002B3270();
    void func_002B3278(const t4Vector& value);
    t4Vector func_002B3288();
    void func_002B3298(float value);
    float func_002B32A0();
    void func_002B32A8(cFE3DWidget* value)
    {
        if (Unknown114) {
            delete Unknown114;
        }
        Unknown114 = value;
    }
    cFE3DWidget* func_002B32F8();
    cFE3DWidget* func_002B3350();
    void func_002B3300(cFE3DWidget* value)
    {
        if (Unknown110) {
            delete Unknown110;
        }
        Unknown110 = value;
    }

    /* 0x110 */ cFE3DWidget* Unknown110;
    /* 0x114 */ cFE3DWidget* Unknown114;
    /* 0x118 */ float Unknown118;
    /* 0x11C */ int Unknown11C;
    /* 0x120 */ t4Vector Unknown120;
    /* 0x130 */ int Unknown130;
    /* 0x140 */ t4Vector Unknown140;
};

#endif /* FE_FE3DWENTRY_H */
