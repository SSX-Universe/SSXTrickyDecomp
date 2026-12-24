#ifndef INPUT_INPUT_H
#define INPUT_INPUT_H

#include "common.h"
#include "input/padcache.h"

// Reads one pad through tables of button masks, set up from a text file. The vtable pointer sits at the end
// (0x270, GCC 2.x layout; the object is 0x274 bytes). Only the members used by decompiled code are declared.
class cInput {
public:
    // One of the 16 entries at 0x14C (descriptive name).
    struct tAxis {
        int Flags;
        int Inverted;
    };

    // Virtual slots in the order of the retail vtable; each takes an index into the tables.
    // Descriptive name: whether the buttons held are exactly an entry's.
    virtual bool checkExact(int index);
    // Descriptive name: whether any of an entry's buttons is held.
    virtual bool checkAny(int index);
    // Descriptive name: whether the buttons that just went down are exactly an entry's.
    virtual bool checkExactPressed(int index);
    // Descriptive name: whether any of an entry's buttons just went down.
    virtual bool checkAnyPressed(int index);

    // Descriptive name: sets up the default controls on a pad.
    void setDefaults(cPadDevice* pad);
    // Descriptive name: whether the buttons held are exactly an entry's.
    bool isExact(int index);
    // Descriptive name: whether the buttons that just went down are exactly an entry's.
    bool isExactPressed(int index);
    // Descriptive name: whether any of an entry's buttons is held.
    int isAny(int index);
    // Descriptive name: whether any of an entry's buttons just went down.
    int isAnyPressed(int index);
    // Descriptive name: the value of an axis entry.
    float getAxis(int index);
    // Descriptive name: the value of an axis entry, 0 inside the dead zone or when it points the wrong way.
    float readAxis(int index);
    // Descriptive name: sets an entry's buttons, and the others that must be up.
    void setButtons(int index, unsigned int value, int others);
    // Descriptive name: sets an axis entry's inputs, and whether it is inverted.
    void setAxis(int index, int flags, int inverted);
    void func_00179850(int index, int value);
    // Descriptive name: copies the buttons and axes out.
    void getMap(unsigned int* values, int* masks, tAxis* axes); // copies its three tables out
    // Descriptive name: copies the buttons and axes in.
    void setMap(unsigned int* values, int* masks, tAxis* axes); // the reverse
    int func_0017A358(int index);
    // Descriptive name: an entry's buttons.
    unsigned int getButtons(int index);
    // Descriptive name: the pad the controls are on.
    cPadDevice* getPad();
    // Descriptive name: forgets the pad's present key.
    void clearKey();
    // Descriptive name: the pad's present key.
    int getKey();

    /* 0x000 */ cPadDevice* Pad;
    /* 0x004 */ unsigned int Values[41]; // -1: unused
    /* 0x0A8 */ int Masks[41];
    /* 0x14C */ tAxis Axes[16];
    /* 0x1CC */ int Unknown1CC[41];
    /* 0x270 */ // vtable pointer
};

// A pair of values read from a config text file.
struct tInputPair {
    int First;
    int Second;
};

// Reads the pad config text: entries of button names turned into masks. Only the members used by
// decompiled code are declared.
// Descriptive name: Reads the text that sets up a pad's buttons.
class cPadConfigParser {
public:
    cPadConfigParser() : NumA(0), NumB(0), NumC(0) {}
    ~cPadConfigParser() {}

    // Descriptive name: loads a button map file, data/config/btnmap%d.dat.
    int loadFile(int index); // reads a button map file
    // Descriptive name: turns a list of button names into their mask.
    int parseButtons(const char* names);
    // Descriptive name: adds an entry to the list IS_BOOL.
    void addBool(const char* first, const char* second);
    // Descriptive name: returns the first button mask of an entry of IS_BOOL.
    int getBoolFirst(int index);
    // Descriptive name: returns the second button mask of an entry of IS_BOOL.
    int getBoolSecond(int index);
    // Descriptive name: adds an entry to the list IS_BOOLGRAB.
    void addBoolGrab(const char* first, const char* second);
    // Descriptive name: adds an entry to the list IS_ANALOG.
    void addAnalog(const char* first, const char* second);
    // Descriptive name: returns the first button mask of an entry of IS_ANALOG.
    int getAnalogFirst(int index);
    // Descriptive name: returns the second button mask of an entry of IS_ANALOG.
    int getAnalogSecond(int index);
    // Descriptive name: returns the first button mask of an entry of IS_BOOLGRAB.
    int getBoolGrabFirst(int index);
    // Descriptive name: returns the second button mask of an entry of IS_BOOLGRAB.
    int getBoolGrabSecond(int index);
    // Descriptive name: skips the white space at the read position.
    int skipSpace();
    // Descriptive name: skips to a list by its name and past its opening bracket.
    int findEntry(const char* name);
    // Descriptive name: whether the text is at the end of a list or has run out.
    int isAtEnd();
    // Descriptive name: moves to the start of the next line.
    int nextLine();
    // Descriptive name: reads the three lists of a button map.
    void parse(); // parses its text

    /* 0x00 */ const char* Text;
    /* 0x04 */ int Remaining; // characters left in Text
    /* 0x08 */ int NumA;
    /* 0x0C */ int NumB;
    /* 0x10 */ int NumC;
    /* 0x14 */ tInputPair A[14];
    /* 0x84 */ tInputPair B[15];
    /* 0xFC */ tInputPair C[16];
};

#endif /* INPUT_INPUT_H */
