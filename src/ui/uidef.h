#ifndef UI_UIDEF_H
#define UI_UIDEF_H

#include "common.h"
#include "math/matrix.h"
#include "render/graphicstypes.h"

class cListNode;

// Visits list nodes (the cListFE3D...Op classes).
class cListOperator {
public:
    virtual ~cListOperator() {}
    virtual void* onListNode(cListNode* pNode) = 0;
};

// A list node. A list's Start and End are sentinels; End links to itself. Size 0x10, the vtable pointer at 0xC.
class cListNode {
public:
    cListNode()
    {
        ID = -1;
        Prev = this;
        Next = this;
    }
    virtual ~cListNode() { destroyListNode(); }
    cListNode* prev() { return Prev; }
    cListNode* next() { return Next; }
    // Descriptive names, these two.
    int getID() { return ID; }
    void setID(int id) { ID = id; }
    void setPrev(cListNode* pPrev) { Prev = pPrev; }
    void setNext(cListNode* pNext) { Next = pNext; }
    // Descriptive name: the node's place in its list.
    int getIndex();
    virtual void destroyListNode() { removeFromList(); }
    virtual void* traverseFlat(cListOperator* pOperator);
    int isSentinel();
    void removeFromList();

    /* 0x0 */ int ID;
    /* 0x4 */ cListNode* Prev;
    /* 0x8 */ cListNode* Next;
    /* 0xC */ // vtable pointer
};

// A list of nodes between two sentinels. Size 0x24, the vtable pointer at 0x20.
class cList {
public:
    cList();
    virtual ~cList() {}
    virtual void* traverseFlat(cListOperator* pOperator);

    cListNode* first();
    cListNode* last();
    cListNode* getByIndex(int index);
    cListNode* getByID(int id);
    void addToFront(cListNode* pNode);
    void addToEnd(cListNode* pNode);
    void clear();
    void destroyList();
    int size();

    /* 0x00 */ cListNode Start;
    /* 0x10 */ cListNode End;
    /* 0x20 */ // vtable pointer
};

// Descriptive name: the matrix that a group draws its things with. It stands here because retail has the copy of its
// destructor between those of cFE3DThing and cList.
class cFE3DMatrix : public t4Matrix {
public:
    ~cFE3DMatrix() {}
};

// Descriptive name: what a tween changes. An offset and a scale are relative to where the tween starts.
enum tTweenKind {
    kTween_None = 0,
    kTween_Position = 1,
    kTween_Offset = 2,
    kTween_Size = 3,
    kTween_Scale = 4,
    kTween_Colour = 5,
    kTween_Unused = 6 // the functions treat it like a size, but nothing uses it
};

// Descriptive name: what a tween does at its end.
enum tTweenRepeat {
    kTweenRepeat_Once = 0,
    kTweenRepeat_Loop = 1,
    kTweenRepeat_BackAndForth = 2
};

// Descriptive names: the sounds of the front end's widgets (their Sounds), then those the options screen plays for its entries.
enum tFrontEndSound {
    kFESound_None = -1,
    // The menus in front of the stage: mode, character and venue.
    kFESound_StageMove = 0,
    kFESound_StageSelect = 1,
    kFESound_StageBack = 2,
    kFESound_StageRefused = 3,
    // The other menus.
    kFESound_Move = 4,
    kFESound_Select = 5,
    kFESound_Back = 6,
    kFESound_Refused = 7,
    // The same four once more. No menu uses them.
    kFESound_UnusedMove = 8,
    kFESound_UnusedSelect = 9,
    kFESound_UnusedBack = 10,
    kFESound_UnusedRefused = 11,
    // The table of letters.
    kFESound_LetterMove = 12,
    kFESound_LetterChosen = 13,
    kFESound_SpeakerMode = 16,
    kFESound_SoundPreset = 17,
    kFESound_MasterVolume = 18,
    kFESound_MCSpeechVolume = 19,
    kFESound_CharacterSpeechVolume = 21,
    kFESound_SFXVolume = 22,
    kFESound_ArcadeSFX = 23,
    kFESound_MusicVolume = 24,
};

// Base of the front end's 3D things: a place, a colour, and a tween that changes one of them over some frames. The names of
// the members are descriptive, except those of the activity functions, render, renderText and update.
class cFE3DThing : public cListNode {
public:
    cFE3DThing()
        : Active(0),
          Visible(true),
          TweenStarted(false),
          HasTweenStart(false),
          TweenKind(kTween_None),
          TweenTime(0),
          TweenDuration(1),
          TweenRepeat(kTweenRepeat_Once),
          TweenReversed(0),
          TweenStart(0.0f, 0.0f, 0.0f, 0.0f),
          TweenTarget(0.0f, 0.0f, 0.0f, 0.0f),
          Colour(1.0f, 1.0f, 1.0f, 1.0f),
          DrawLayer(0),
          HashName(0)
    {
        Position = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Rotation = t3Vector(0.0f, 0.0f, 0.0f);
    }
    virtual ~cFE3DThing() {}
    // Whether the thing is updated.
    int isActive() { return Active; }
    // Whether the thing is drawn.
    int isVisible() { return Visible; }
    // Starts or stops the updates, and with them the tween.
    virtual void setActive(int value) { Active = value; }
    virtual void setVisible(bool value) { Visible = value; }
    virtual void setActiveDefaultStartData();
    virtual void skipActivity();
    virtual void resetActivity();
    // Whether the tween runs from its target to its start.
    int isTweenReversed() { return TweenReversed; }
    void setTweenReversed(int value) { TweenReversed = value; }
    // A tTweenKind.
    int getTweenKind() { return TweenKind; }
    void setTweenKind(int value) { TweenKind = value; }
    // The tween's current frame.
    int getTweenTime() { return TweenTime; }
    void setTweenTime(int value) { TweenTime = value; }
    // How long the tween is, in frames.
    int getTweenDuration() { return TweenDuration; }
    void setTweenDuration(int value) { TweenDuration = value; }
    virtual void updateActivity() {}
    virtual void setColour(const tARGB& value) { Colour = value; }
    void setColour(float alpha, float red, float green, float blue) { setColour(tARGB(alpha, red, green, blue)); }
    tARGB* getColour() { return &Colour; }
    void getColour(tARGB* out) { *out = Colour; }
    // How many layers above the current one the thing is drawn.
    int getDrawLayer() { return DrawLayer; }
    void setDrawLayer(int value) { DrawLayer = value; }

    // The hash of the name that findByHashName looks for.
    void setHashName(int hash) { HashName = hash; }
    int getHashName() { return HashName; }
    // Draws the thing. The number is the address of the matrix to draw it with.
    virtual void render(int matrix) {}
    virtual void renderText() {}
    virtual void update() { updateActivity(); }
    t4Vector* getPositionPtr() { return &Position; }
    void getPosition(t4Vector* out) { *out = Position; }
    // Moves the thing, and what it holds, to a position. This one stands before the function that it
    // calls: in retail it is always in line and still calls the other one.
    void setPosition(float x, float y, float z, float w) { setPosition(t4Vector(x, y, z, w)); }
    void setPosition(const t4Vector& value)
    {
        t4Vector offset = value - Position;
        offset[3] = 1.0f;
        moveBy(offset);
    }
    // Moves the thing, and what it holds, by an offset.
    virtual void moveBy(const t4Vector& value)
    {
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Position += offset;
    }
    t3Vector* getRotationPtr() { return &Rotation; }
    void getRotation(t3Vector* out) { *out = Rotation; }
    void setRotation(float x, float y, float z) { setRotation(t3Vector(x, y, z)); }
    void setRotation(const t3Vector& value) { Rotation = value; }
    virtual int unknownSlot14() { return 1; }
    // Whether this is a widget; 1 from cFE3DWidget down.
    virtual int isWidget() { return 0; }
    // Whether this is a dialog; only cFE3DDialog returns 1.
    virtual int isDialog() { return 0; }
    // Whether this is a list; only cFE3DWList returns 1.
    virtual int isList() { return 0; }
    // Whether this is a menu; 1 from cFE3DMenu down.
    virtual int isMenu() { return 0; }
    // Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 0; }
    // Whether this is a tiled icon; only cFE3DTiledIcon returns 1.
    virtual int isTiledIcon() { return 0; }
    // Whether this is a widget group; 1 from cFE3DWGroup down.
    virtual int isGroup() { return 0; }
    // Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry() { return 0; }
    // Whether this is a progress bar; only cFE3DProgressBar returns 1.
    virtual int isProgressBar() { return 0; }
    // Whether this is a text box; only cFE3DWText returns 1.
    virtual int isText() { return 0; }
    // Stores the value that a kind of tween starts from.
    void setTweenStart(int kind, const t4Vector& value);
    // Sets up a tween to a target, which starts with the next update while the thing is active.
    void setTween(int kind, const t4Vector& target, int duration, int repeat);
    // Whether this is a coloured text; only cFE3DWColouredText returns 1.
    virtual int isColouredText() { return 0; }
    // Whether this is the name entry; only cFE3DWNameEntry returns 1.
    virtual int isNameEntry() { return 0; }
    virtual int unknownSlot27() { return 0; }

    // Whether the thing is updated.
    /* 0x10 */ int Active;
    // Whether the thing is drawn.
    /* 0x14 */ bool Visible;
    // Whether the tween's first frame has run.
    /* 0x18 */ bool TweenStarted;
    // Whether the value that the tween starts from is given.
    /* 0x1C */ bool HasTweenStart;
    // What the tween changes, a tTweenKind.
    /* 0x20 */ int TweenKind;
    // How many frames the tween has run.
    /* 0x24 */ int TweenTime;
    // How many frames the tween takes.
    /* 0x28 */ int TweenDuration;
    // What the tween does at its end, a tTweenRepeat.
    /* 0x2C */ int TweenRepeat;
    // Whether the tween runs backwards.
    /* 0x30 */ int TweenReversed;
    /* 0x34 */ int Unknown34[3];
    // The values that the tween starts and ends with.
    /* 0x40 */ t4Vector TweenStart;
    /* 0x50 */ t4Vector TweenTarget;
    /* 0x60 */ tARGB Colour;
    // How many layers above the current one the thing is drawn.
    /* 0x70 */ int DrawLayer;
    // The hash of the thing's name.
    /* 0x74 */ int HashName;
    /* 0x78 */ int Unknown78[2];
    /* 0x80 */ t4Vector Position;
    // The turns of the thing about the three axes.
    /* 0x90 */ t3Vector Rotation;
    /* 0x9C */ int Unknown9C;
};

struct t4Matrix;

// Descriptive name: Copies a matrix.
void copyMatrix(t4Matrix* out, const t4Matrix* in);

// Descriptive name: Returns the overlay picture with the index. The object isn't used.
void* getOverlayPicture(void* object, int index);

#endif /* UI_UIDEF_H */
