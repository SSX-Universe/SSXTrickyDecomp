#ifndef UNKNOWN_TU_00201B50_H
#define UNKNOWN_TU_00201B50_H

#pragma interface

#include "ai/asyncbigfile.h"

class cBoarder;
class cMdfArchive;
struct tCharModel;

// Which of a rider's files to load. Unnamed: called after the function that sets all but Unknown13.
struct tUnknown201A98 {
    void func_00201A38(); // the preset cFE3DCharacter::func_00266320 loads with
    void func_00201A58(); // this one and the next three are the same: everything but Unknown13
    void func_00201A78();
    void func_00201A98();
    void func_00201AB8();
    void func_00201AD8(); // the preset of cFE3DCharacter's slot 12
    void func_00201B10(); // only the board's third and fourth files

    // Descriptive names, after the bits: retail shifts and masks each bit before it tests it, in func_00201E68,
    // func_002021F8 and cBdrLoad's two, as inline accessors do.
    unsigned int has8() const { return Unknown8; }
    unsigned int has9() const { return Unknown9; }
    unsigned int has10() const { return Unknown10; }
    unsigned int has11() const { return Unknown11; }
    unsigned int has12() const { return Unknown12; }

    unsigned char Unknown0; // a bit per level of detail, 0xF for all
    unsigned int Unknown8 : 1; // the character's first two files
    unsigned int Unknown9 : 1; // the character's third file
    unsigned int Unknown10 : 1; // the board's last file
    unsigned int Unknown11 : 1; // the board's third and fourth files
    unsigned int Unknown12 : 1; // the board's first two files
    unsigned int Unknown13 : 1;
    unsigned int Unknown14 : 18;
};

// Descriptive name: what is loaded for a rider: three files of the character and five of the board. Size 0x50.
struct tBdrLoadSlot {
    /* 0x00 */ int State; // 0 free, 1 loading, 2 loaded
    /* 0x04 */ cBoarder* Boarder;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ tUnknown201A98 Flags;
    /* 0x10 */ int CharacterFiles[3]; // indices of the requests, -1 for none
    /* 0x1C */ char* CharacterData[3];
    /* 0x28 */ int BoardFiles[5];
    /* 0x3C */ char* BoardData[5];
};

// Loads the models and textures of a rider (RTTI name). Size 0x8.
class cBdrLoad {
public:
    cBdrLoad() { Unknown00 = 0; }
    virtual ~cBdrLoad();
    void func_00201788(int value);
    void func_002010C8(cBoarder* rider, int arg);
    // Adds the file's part with this name to the model, if there are both.
    void func_00201118(const char* name, tCharModel* model, cMdfArchive* file);
    void func_00201138(tBdrLoadSlot* slot); // gives the loaded data to the rider
    // Loads the files that flags asks for now, gives them to the rider and frees them. It is among this class's functions,
    // before cAsyncBdrLoad's, and uses its object only to call func_00201138.
    void func_00201788(int wait);
    void func_00201790(cBoarder* rider, int arg, tUnknown201A98 flags);

    /* 0x00 */ int Unknown00; // whether to wait for the drawing to finish before a rider's models change
    /* 0x04 */ // vtable pointer
};

// The asynchronous one (RTTI name). Size 0x3D4.
class cAsyncBdrLoad : public cBdrLoad {
public:
    cAsyncBdrLoad();
    virtual ~cAsyncBdrLoad();
    void func_00201C10(cAsyncBigFile* characters, cAsyncBigFile* bodies, cAsyncBigFile* boards);
    void func_00201C20(int index); // frees a slot
    bool func_00201D30(int index); // whether a slot's files are loaded
    int func_00201E68(cBoarder* rider, int arg, tUnknown201A98 flags); // starts loading; returns the slot, or -1 when none is free
    void func_002021F8(int index); // uses what was loaded

    /* 0x08 */ cAsyncBigFile* Unknown08; // the character's files
    /* 0x0C */ cAsyncBigFile* Unknown0C; // where the third of them comes from, or 0
    /* 0x10 */ cAsyncBigFile* Unknown10; // the board's files
    /* 0x14 */ tBdrLoadSlot Slots[12];
};

#endif /* UNKNOWN_TU_00201B50_H */
