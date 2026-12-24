#ifndef FE_FE3DINPUT_H
#define FE_FE3DINPUT_H

// Descriptive name: how many buttons a cheat code has.
#define NUM_CHEAT_BUTTONS 12

// What a pad does in the front end; cFE3D has one for each of the two pads. The name is in the front end's load steps.
class cFE3DInput {
public:
    cFE3DInput(int index)
        : Key(0),
          NumCheatButtons(0),
          CheatsAllowed(1),
          InputAllowed(1),
          Index(index),
          VibrationOn(0),
          VibrationFrames(0)
    {
        clearPlayer();
    }
    ~cFE3DInput() {}
    // Descriptive name: no player uses the pad.
    void clearPlayer() { Player = -1; }
    // Descriptive name: whether the pad shakes when a key is pressed.
    void setVibration(int on);
    // Descriptive name: shakes the pad for a moment, if that is turned on.
    void vibrate();

    /* 0x00 */ int Key; // the key that is pressed, 0 for none
    /* 0x04 */ int CheatButtons[NUM_CHEAT_BUTTONS]; // the buttons pressed while L1 and R1 are held, for the cheat codes
    /* 0x34 */ char NumCheatButtons; // how many of them there are
    /* 0x38 */ int CheatsAllowed; // whether cheat codes are collected
    /* 0x3C */ int InputAllowed; // whether the open screen listens to the pad
    /* 0x40 */ int Index; // which pad
    /* 0x44 */ char Player; // who uses it, -1 for nobody
    /* 0x48 */ int VibrationOn;
    /* 0x4C */ int VibrationFrames;
};

// Descriptive name: The message in which a widget is sent a key.
extern cFE3DInput gKeyMessage;

void readPad(cFE3DInput* record);
// Descriptive name: whether a key that is held repeats.
void setKeyRepeat(cFE3DInput* record, int on);
// Descriptive name: Whether the pad is connected.
int isPadConnected(cFE3DInput* record);
int CheatMatchHelper(const int* buttons, const int* code);

// Descriptive name: Whether the key is Enter.
int isEnterKey(const int* message);
// Descriptive name: Whether the key is Escape.
int isEscapeKey(const int* message);
// Descriptive name: Whether the pad's key selects: X, or Enter on a keyboard.
int isSelectKey(const cFE3DInput* message);
// Descriptive name: Whether the pad's key goes back: triangle, or Escape on a keyboard.
int isBackKey(const cFE3DInput* message);
// Descriptive name: Whether the pad's key is square, which opens the options.
int isSquareKey(const cFE3DInput* message);
// Descriptive name: Whether the key is circle.
int isCircleKey(const int* message);
// Descriptive name: Whether the key is up.
int isUpKey(const int* message);
// Descriptive name: Whether the key is down.
int isDownKey(const int* message);
// Descriptive name: Whether the key is left.
int isLeftKey(const int* message);
// Descriptive name: Whether the key is right.
int isRightKey(const int* message);

#endif /* FE_FE3DINPUT_H */
