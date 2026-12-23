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
    // Descriptive name: Stores the active flag that isActive returns; groups pass it on.
    virtual void setActive(int value);
    // Descriptive name: Stores the visible flag that isVisible returns.
    virtual void setVisible(bool value);
    virtual void unknownSlot9(const tVec4F& value);
    virtual void renderText();
    virtual void update();
    virtual void unknownSlot13(const t4Vector& value);
    // Descriptive name: Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry();
    virtual int onInput(const tFE3DUnknown74* message);
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value);
    // Descriptive name: Stores the enabled flag and updates the colour.
    virtual void setEnabled(int value);
    // Descriptive name: Sets the colour used while the widget is focused and enabled.
    virtual void setFocusedColour(const tVec4F& value);
    // Descriptive name: Sets the colour used while the widget is enabled without the focus.
    virtual void setUnfocusedColour(const tVec4F& value);
    // Descriptive name: Sets the colour used while the widget is disabled without the focus.
    virtual void setDisabledColour(const tVec4F& value);
    // Descriptive name: Sets the colour used while the widget is disabled and focused.
    virtual void setDisabledFocusedColour(const tVec4F& value);
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void format();

    // Set up an entry with an icon and a line of text: the icon on the left (AE098) or on the right (AE230).
    void func_002AE098(int icon, int text);
    void func_002AE230(int icon, int text);
    // Descriptive name: Whether the second widget is centred between top and bottom.
    int isWidgetCentredVertically();
    // Descriptive name: Whether the second widget is aligned at the bottom.
    int isWidgetAlignedBottom();
    // Descriptive name: Whether the second widget is aligned at the top.
    int isWidgetAlignedTop();
    // Descriptive name: Whether the second widget is centred in both directions.
    int isWidgetCentred();
    // Descriptive name: Whether the second widget is centred between left and right.
    int isWidgetCentredHorizontally();
    // Descriptive name: Whether the second widget is aligned at the left.
    int isWidgetAlignedLeft();
    // Descriptive name: Whether the second widget is aligned at the right.
    int isWidgetAlignedRight();
    // Descriptive name: Stores the second widget's alignment flags.
    void setWidgetAlignment(int value);
    // Descriptive name: Returns the second widget's alignment flags.
    int getWidgetAlignment();
    // Descriptive name: Stores the size of the box that the second widget is aligned in.
    void setWidgetBox(const t4Vector& value);
    // Descriptive name: Returns the size of the box that the second widget is aligned in.
    t4Vector getWidgetBox();
    // Descriptive name: Whether the first widget is centred between top and bottom.
    int isEntryCentredVertically();
    // Descriptive name: Whether the first widget is aligned at the bottom.
    int isEntryAlignedBottom();
    // Descriptive name: Whether the first widget is aligned at the top.
    int isEntryAlignedTop();
    // Descriptive name: Whether the first widget is centred in both directions.
    int isEntryCentred();
    // Descriptive name: Whether the first widget is centred between left and right.
    int isEntryCentredHorizontally();
    // Descriptive name: Whether the first widget is aligned at the left.
    int isEntryAlignedLeft();
    // Descriptive name: Whether the first widget is aligned at the right.
    int isEntryAlignedRight();
    // Descriptive name: Stores the first widget's alignment flags.
    void setEntryAlignment(int value);
    // Descriptive name: Returns the first widget's alignment flags.
    int getEntryAlignment();
    // Descriptive name: Stores the size of the box that the first widget is aligned in.
    void setEntryBox(const t4Vector& value);
    // Descriptive name: Returns the size of the box that the first widget is aligned in.
    t4Vector getEntryBox();
    // Descriptive name: Stores the space between the two widgets.
    void setSpacing(float value);
    // Descriptive name: Returns the space between the two widgets.
    float getSpacing();
    // Descriptive name: Deletes the pair's old second widget and stores the new one.
    void setWidget(cFE3DWidget* value)
    {
        if (Unknown114) {
            delete Unknown114;
        }
        Unknown114 = value;
    }
    // Descriptive name: Returns the pair's second widget.
    cFE3DWidget* getWidget();
    // Descriptive name: Returns the pair's first widget.
    cFE3DWidget* getEntry();
    // Descriptive name: Deletes the pair's old first widget and stores the new one.
    void setEntry(cFE3DWidget* value)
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
