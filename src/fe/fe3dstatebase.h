#ifndef FE_FE3DSTATEBASE_H
#define FE_FE3DSTATEBASE_H

#include "ui/uidef.h"

// Descriptive file name (the real one isn't known). fe/fe3dstate.h includes this; it is a file of its own because the
// out-of-line copies of these inline functions are in fe/fe3dstate, while the widgets' are in _Unknown/tu_002AD250.
#pragma interface

class cFE3DWidget;
class cFE3DMenu;
struct tOverlayRecord;

// Base of the menu screens (27 slots; cListNode's two are 1 and 2). Size 0x54. Allocated children are
// cFE3DWidget-derived and the group at 0x34 holds the 3D things the screen shows.
class cFE3DState : public cListNode {
public:
    cFE3DState();
    virtual ~cFE3DState();
    virtual void func_002747B0();
    virtual void func_00274878();
    virtual void func_002749F0();
    virtual void func_002764A8() { Unknown10 = 2; }
    virtual void func_00274B48();
    virtual void func_00274BE0();
    virtual void func_00274C78();
    virtual cFE3DState* func_002764A0() { return 0; }
    virtual void func_00276460();
    virtual void func_002717E8();
    virtual int func_00276430() { return 0xF; }
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00274F18();
    virtual void func_00275148();
    virtual void func_00276428();
    virtual void func_00276420();
    virtual void func_00276418();
    virtual void func_00275888(cFE3DWidget* widget); // slots 21 and 26 take the widget that caused the event
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002763B0(const int* message) {}
    virtual void func_002763A8(cFE3DWidget* widget) {}
    virtual void func_002763A0(cFE3DWidget* widget) {}
    virtual void func_002759A0(cFE3DWidget* widget);

    // Build the screen's title and menu; the mask picks the menu entries that are enabled.
    void func_00274208(float y, int titleId, int mask);
    void func_00274278(float y, int titleId, int mask);
    void func_002742E8();
    void func_002718F0(int mask); // enables the menu entries whose ID bits are in the mask
    void func_002719C0(int mask, cFE3DWidget* parent);
    void func_002720F8(float y, int titleId, int mask, int duration);
    void func_00273F18(float y, int duration);
    void func_00274000(cFE3DWidget* parent);
    void func_00274108(cFE3DWidget* parent);
    void func_002755E8(float y);
    void func_002763F0(cFE3DWidget* widget);
    void func_002763F8(cFE3DWidget* widget);
    void func_00275468(cFE3DWidget* widget);
    int func_002754D8();
    void func_00275760(int id);
    tOverlayRecord* func_002759C8(int index); // a picture
    cListNode* func_00271848(int id);
    int func_00271868(char bit);
    void func_00271888(char bit);
    void func_002718C0(char bit);
    void func_002763B8(int value) { Unknown50 = value; }
    cFE3DWidget* func_002763C0() { return Unknown4C; }
    cFE3DWidget* func_002763C8() { return Unknown44; }
    cFE3DWidget* func_002763D0() { return Unknown40; }
    cFE3DWidget* func_002763D8() { return Unknown3C; }
    cFE3DWidget* func_002763E0() { return Unknown38; }
    cFE3DGroup* func_002763E8() { return Unknown34; }
    cFE3DWidget* func_00276400() { return Unknown30; }
    char func_00276408() { return Unknown2E; }
    void func_00276410(char value) { Unknown2E = value; }
    void func_00276438() { Unknown2D = 0; }
    char func_00276440() { return Unknown2D; }
    void func_00276448(char value) { Unknown2D = value; }
    char func_00276450() { return Unknown2C; }
    void func_00276458(char value) { Unknown2C = value; }
    int func_00276468() { return Unknown28; }
    void func_00276470(int value) { Unknown28 = value; }
    void func_00276478(int value) { Unknown24 = value; }
    void func_00276480(int value) { Unknown20 = value; }
    int func_00276488() { return Unknown1C; }
    void func_00276490(int value) { Unknown1C = value; }
    void func_00276498(int value) { Unknown18 = value; }

    bool isUnknown10(int value) { return Unknown10 == value; }

    /* 0x10 */ int Unknown10; // what the screen is doing: 0 opening, 1 and 3 closing, 2 open, 4 waiting for the camera, 5 done
    /* 0x14 */ cFE3DState* Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ char Unknown2C;
    /* 0x2D */ char Unknown2D;
    /* 0x2E */ char Unknown2E;
    /* 0x30 */ cFE3DWidget* Unknown30;
    /* 0x34 */ cFE3DGroup* Unknown34;
    /* 0x38 */ cFE3DWidget* Unknown38;
    /* 0x3C */ cFE3DWidget* Unknown3C;
    /* 0x40 */ cFE3DWidget* Unknown40;
    /* 0x44 */ cFE3DWidget* Unknown44;
    /* 0x48 */ cFE3DMenu* Unknown48;
    /* 0x4C */ cFE3DWidget* Unknown4C;
    /* 0x50 */ int Unknown50;
};

// The stack of open screens (unnamed; cFE3D keeps it at 0xA8). A closed screen waits in the second list until the next
// update destroys it. Size 0x48.
class cFE3DUnknown2759F0 {
public:
    ~cFE3DUnknown2759F0();
    void func_00275A70();
    void func_00275AC8();
    void func_00275B10(cFE3DState* state); // opens a screen on top
    cFE3DState* func_00275B90(); // takes the top screen off
    void func_00275C10(); // closes the top screen
    void func_00275C60();

    /* 0x00 */ cList Unknown00;
    /* 0x24 */ cList Unknown24;
};

#endif /* FE_FE3DSTATEBASE_H */
