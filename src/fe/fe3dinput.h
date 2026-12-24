#ifndef FE_FE3DINPUT_H
#define FE_FE3DINPUT_H

// Descriptive name: the keys that have no character: Escape, and the arrows with their scan code in the upper byte.
enum tFE3DKey {
    kKey_Escape = 0x1B,
    kKey_Up = 0x4800,
    kKey_Left = 0x4B00,
    kKey_Right = 0x4D00,
    kKey_Down = 0x5000
};

// What a pad does in the front end; cFE3D has one for each of the two pads. Size 0x50.
class tFE3DUnknown74 {
public:
    tFE3DUnknown74(int index)
        : Unknown00(0),
          Unknown34(0),
          Unknown38(1),
          Unknown3C(1),
          Index(index),
          Unknown48(0),
          Unknown4C(0)
    {
        func_00265BB8();
    }
    ~tFE3DUnknown74() {}
    void func_00265BB8() { Unknown44 = -1; }
    void func_0026D1C0(int value);
    void func_0026D1C8();

    /* 0x00 */ int Unknown00; // the key that is pressed, 0 for none
    /* 0x04 */ int Unknown04[12]; // the buttons pressed while L1 and R1 are held, for the cheat codes
    /* 0x34 */ char Unknown34; // how many of them there are
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Index;
    /* 0x44 */ char Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
};

// Descriptive name: The message in which a widget is sent a key.
extern tFE3DUnknown74 gKeyMessage;

// Descriptive name: Whether the pad is connected.
int isPadConnected(tFE3DUnknown74* record);
int CheatMatchHelper(const int* buttons, const int* code);

// Descriptive name: Whether the key is Enter ('\r').
int isEnterKey(const int* message);
// Descriptive name: Whether the key is Escape.
int isEscapeKey(const int* message);
// Descriptive name: Whether the pad's key selects ('d' or Enter).
int isSelectKey(const tFE3DUnknown74* message);
// Descriptive name: Whether the pad's key goes back ('b' or Escape).
int isBackKey(const tFE3DUnknown74* message);
// Descriptive name: Whether the pad's key is 'a', which opens the options.
int isKeyA(const tFE3DUnknown74* message);
// Descriptive name: Whether the key is 'c'.
int isKeyC(const int* message);
// Descriptive name: Whether the key is up.
int isUpKey(const int* message);
// Descriptive name: Whether the key is down.
int isDownKey(const int* message);
// Descriptive name: Whether the key is left.
int isLeftKey(const int* message);
// Descriptive name: Whether the key is right.
int isRightKey(const int* message);

#endif /* FE_FE3DINPUT_H */
