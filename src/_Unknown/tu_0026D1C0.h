#ifndef TU_0026D1C0_H
#define TU_0026D1C0_H

// A record that cFE3D allocates two of (its 0x74): 0x50 bytes, its index at 0x40. Seen from the code: a flag byte at 0x44
// (-1 when unset) and an int at 0x3C that the screens fill in.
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

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04[12]; // the buttons pressed while L1 and R1 are held, for the cheat codes
    /* 0x34 */ char Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Index;
    /* 0x44 */ char Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
};

// The message record the front end builds and hands to slot 28 of a widget (word 0 is the type, 0x3C a flag, 0x40 a value).
// Descriptive name: The message in which a widget is sent a key.
extern tFE3DUnknown74 gKeyMessage;

// Descriptive name: Whether the pad is connected.
int isPadConnected(tFE3DUnknown74* record);
int CheatMatchHelper(const int* buttons, const int* code);

#endif /* TU_0026D1C0_H */
