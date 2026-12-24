#ifndef FE_FE3DINPUT_H
#define FE_FE3DINPUT_H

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

void readPad(tFE3DUnknown74* record);
void func_0026CF28(tFE3DUnknown74* record, int value);
// Descriptive name: Whether the pad is connected.
int isPadConnected(tFE3DUnknown74* record);
int CheatMatchHelper(const int* buttons, const int* code);

// Descriptive name: Whether the key is Enter.
int isEnterKey(const int* message);
// Descriptive name: Whether the key is Escape.
int isEscapeKey(const int* message);
// Descriptive name: Whether the pad's key selects: X, or Enter on a keyboard.
int isSelectKey(const tFE3DUnknown74* message);
// Descriptive name: Whether the pad's key goes back: triangle, or Escape on a keyboard.
int isBackKey(const tFE3DUnknown74* message);
// Descriptive name: Whether the pad's key is square, which opens the options.
int isKeyA(const tFE3DUnknown74* message);
// Descriptive name: Whether the key is circle.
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
