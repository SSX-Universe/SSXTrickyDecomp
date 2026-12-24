#ifndef UNKNOWN_TU_00201B50_H
#define UNKNOWN_TU_00201B50_H

#include "ai/asyncbigfile.h"

class cBoarder;
class cMdfArchive;
struct tCharModel;

// Which of a rider's files to load. Unnamed: called after the function that sets all but Unknown13.
// Descriptive name: Which of a rider's files to load.
struct tBoarderLoadFlags {
    // Descriptive name: everything in one level of detail.
    void setForFrontEnd(); // the preset cFE3DCharacter::startLoad loads with
    void func_00201A58(); // this one and the next three are the same: everything but Unknown13
    void func_00201A78();
    // Descriptive name: everything in all levels of detail.
    void setForRace();
    void func_00201AB8();
    void func_00201AD8(); // the preset of cFE3DCharacter's slot 12
    void func_00201B10(); // only the board's third and fourth files

    // Descriptive names, after the bits: retail shifts and masks each bit before it tests it, in startLoad,
    // finishLoad and cBdrLoad's two, as inline accessors do.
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
    /* 0x0C */ tBoarderLoadFlags Flags;
    /* 0x10 */ int CharacterFiles[3]; // indices of the requests, -1 for none
    /* 0x1C */ char* CharacterData[3];
    /* 0x28 */ int BoardFiles[5];
    /* 0x3C */ char* BoardData[5];
};

// Loads the models and textures of a rider (RTTI name). Size 0x8.
class cBdrLoad {
public:
    cBdrLoad() { Unknown00 = 0; }
    virtual ~cBdrLoad() {}
    // Descriptive name: Creates the textures of the boarder.
    void createTextures(cBoarder* rider, int arg);
    // Adds the file's part with this name to the model, if there are both.
    // Descriptive name: adds a part to the model by its name, if there are both.
    void addPart(const char* name, tCharModel* model, cMdfArchive* file);
    // Descriptive name: Builds the boarder from the loaded files.
    void buildBoarder(tBdrLoadSlot* slot); // gives the loaded data to the rider
    // Loads the files that flags asks for now, gives them to the rider and frees them. It is among this class's functions,
    // before cAsyncBdrLoad's, and uses its object only to call buildBoarder.
    // Descriptive name: sets whether to wait for the drawing before a rider's models change.
    void setWaitForDrawing(int wait);
    // Descriptive name: Loads the boarder's files and builds him before it returns.
    void loadBoarder(cBoarder* rider, int arg, tBoarderLoadFlags flags);

    /* 0x00 */ int Unknown00; // whether to wait for the drawing to finish before a rider's models change
    /* 0x04 */ // vtable pointer
};

// The asynchronous one (RTTI name). Size 0x3D4.
class cAsyncBdrLoad : public cBdrLoad {
public:
    cAsyncBdrLoad();
    virtual ~cAsyncBdrLoad();
    // Descriptive name: sets the archives that the files come from.
    void setArchives(cAsyncBigFile* characters, cAsyncBigFile* bodies, cAsyncBigFile* boards);
    // Descriptive name: Cancels the load in a slot.
    void cancel(int index); // frees a slot
    // Descriptive name: Tells whether the files of a slot are loaded.
    bool isLoaded(int index); // whether a slot's files are loaded
    // Descriptive name: Starts to load a boarder's files and returns the slot.
    // starts loading; returns the slot, or -1 when none is free
    int startLoad(cBoarder* rider, int arg, tBoarderLoadFlags flags);
    // Descriptive name: Builds the boarder from the loaded files of a slot.
    void finishLoad(int index); // uses what was loaded

    // Descriptive name: The archive of the character's files.
    /* 0x08 */ cAsyncBigFile* CharacterArchive; // the character's files
    // Descriptive name: The archive the third character file comes from, or 0.
    /* 0x0C */ cAsyncBigFile* BodyArchive; // where the third of them comes from, or 0
    // Descriptive name: The archive of the board's files.
    /* 0x10 */ cAsyncBigFile* BoardArchive; // the board's files
    /* 0x14 */ tBdrLoadSlot Slots[12];
};

#endif /* UNKNOWN_TU_00201B50_H */
