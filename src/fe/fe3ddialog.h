#ifndef FE_FE3DDIALOG_H
#define FE_FE3DDIALOG_H

#include "fe/fe3dstate.h"

// Descriptive name: the pictures a dialog is drawn from: its middle, and each edge in two halves.
enum tDialogPicture {
    kDialogPicture_Middle = 0,
    kDialogPicture_TopLeft = 1,
    kDialogPicture_TopRight = 2,
    kDialogPicture_BottomRight = 3,
    kDialogPicture_BottomLeft = 4,
    kDialogPicture_Count = 5
};

// Descriptive name: the see-through dark of the dialogs and panels.
#define COLOUR_PANEL tARGB(0.88f, 0.1f, 0.1f, 0.1f)

// A dialog box (RTTI name). Size 0x170.
class cFE3DDialog : public cFE3DWGroup {
public:
    cFE3DDialog(cFE3DState* state, cFE3DWidget* parent);
    virtual ~cFE3DDialog() {}
    virtual void render(int matrix);
    virtual void renderText();
    virtual void update();
    // Descriptive name: Draws the dialog's box from its overlay pieces.
    void drawBox();
    // Descriptive name: makes it a box across the middle of the screen, with edges above and below.
    void placeInMiddle(float height);
    // Descriptive name: makes it a box across the top of the screen, with an edge below only.
    void placeAtTop(float height);
    // Descriptive name: Whether the dialog has pictures for its upper edge.
    bool hasTopEdge() { return Pictures[kDialogPicture_TopLeft] >= 0 && Pictures[kDialogPicture_TopRight] >= 0; }
    // Descriptive name: Whether the dialog has pictures for its lower edge.
    bool hasBottomEdge() { return Pictures[kDialogPicture_BottomLeft] >= 0 && Pictures[kDialogPicture_BottomRight] >= 0; }
    // Descriptive name: Returns the picture of the middle.
    int getMiddlePicture() { return Pictures[kDialogPicture_Middle]; }
    // Descriptive name: Stores the picture of the middle.
    void setMiddlePicture(int picture) { Pictures[kDialogPicture_Middle] = picture; }
    // Descriptive name: Returns one of the pictures, by its tDialogPicture.
    int getPicture(int part) { return Pictures[part]; }
    // Descriptive name: Stores one of the pictures, by its tDialogPicture.
    void setPicture(int part, int picture) { Pictures[part] = picture; }
    // Descriptive name: Returns the colour of the edges.
    tARGB getEdgeColour() { return EdgeColour; }
    // Descriptive name: Stores the colour of the edges.
    void setEdgeColour(const tARGB& colour) { EdgeColour = colour; }
    // Descriptive name: Returns the height of an edge.
    float getEdgeHeight() { return EdgeHeight; }
    // Descriptive name: Stores the height of an edge.
    void setEdgeHeight(float height) { EdgeHeight = height; }
    // Descriptive name: Whether this is a dialog; only cFE3DDialog returns 1.
    virtual int isDialog() { return 1; }

    // Descriptive name: The overlay picture of each part, -1 for none.
    /* 0x140 */ int Pictures[kDialogPicture_Count];
    // Descriptive name: The height of an edge.
    /* 0x154 */ float EdgeHeight;
    // Descriptive name: The colour of the edges.
    /* 0x158 */ tARGB EdgeColour;
};

#endif // FE_FE3DDIALOG_H
