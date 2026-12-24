#ifndef FE_FE3DSOUND_H
#define FE_FE3DSOUND_H

#include "sound/bxaudio.h"

// RTTI at 0x2711E8 and 0x271260. Both vtables have 55 slots.
class cFE3DSoundBase {
public:
    virtual ~cFE3DSoundBase() {}
    virtual void func_002714B8(int value) {} // slot 1
    virtual void func_002714B0(signed char value) {} // slot 2
    virtual void func_002714A8(int value) {} // slot 3
    virtual void func_002714A0(signed char value) {} // slot 4
    virtual void func_00271498() {} // slot 5
    virtual void func_00271490() {} // slot 6
    virtual void func_00271488() {} // slot 7
    virtual void func_00271480() {} // slot 8
    virtual void func_00271478(int value) {} // slot 9
    virtual void func_00271470(int value) {} // slot 10
    virtual void func_00271468() {} // slot 11
    virtual void func_00271460(int value) {} // slot 12
    virtual void func_00271458(int value) {} // slot 13
    virtual void func_00271450(int value) {} // slot 14
    virtual void func_00271448(int value) {} // slot 15
    virtual void func_00271440() {} // slot 16
    virtual void func_00271438() {} // slot 17
    virtual void func_00271430() {} // slot 18
    virtual void func_00271428() {} // slot 19
    virtual void func_00271420() {} // slot 20
    virtual void func_00271418() {} // slot 21
    virtual void func_00271410() {} // slot 22
    virtual void func_00271408() {} // slot 23
    virtual void func_00271400() {} // slot 24
    virtual void func_002713F8() {} // slot 25
    virtual void func_002713F0() {} // slot 26
    virtual void func_002713E8() {} // slot 27
    virtual void func_002713E0(int value) {} // slot 28
    virtual void func_002713D8() {} // slot 29
    virtual int func_002713D0() { return 0; } // slot 30
    virtual void func_002713C8() {} // slot 31
    virtual void func_002713C0() {} // slot 32
    virtual void func_002713B8() {} // slot 33
    virtual void func_002713B0() {} // slot 34
    virtual void func_002713A8() {} // slot 35
    virtual int func_002713A0() { return 1; } // slot 36
    virtual int func_00271398() { return 0; } // slot 37
    virtual void func_00271390(int mode) {} // slot 38
    // Descriptive name: Returns the sound manager's preset.
    virtual int getPreset() { return 0; } // slot 39
    // Descriptive name: Sets the sound manager's preset.
    virtual void setPreset(int value) {} // slot 40
    virtual float func_00271370() { return 0.0f; } // slot 41
    virtual void func_00271368(float value) {} // slot 42
    virtual float func_00271358() { return 0.0f; } // slot 43
    virtual void func_00271350(float value) {} // slot 44
    virtual float func_00271340() { return 0.0f; } // slot 45
    virtual void func_00271338(float value) {} // slot 46
    virtual float func_00271328() { return 0.0f; } // slot 47
    virtual void func_00271320(float value) {} // slot 48
    virtual float func_00271310() { return 0.0f; } // slot 49
    virtual void func_00271308(float value) {} // slot 50
    virtual float func_002712F8() { return 0.0f; } // slot 51
    virtual void func_002712F0(float value) {} // slot 52
    virtual int func_002712E8() { return 0; } // slot 53
    virtual void func_002712E0(int value) {} // slot 54
};

class cFE3DSound : public cFE3DSoundBase {
public:
    cFE3DSound(int value);
    virtual ~cFE3DSound();
    virtual void func_002714B8(int value); // slot 1
    virtual void func_002714B0(signed char value); // slot 2
    virtual void func_002714A8(int value); // slot 3
    virtual void func_002714A0(signed char value); // slot 4
    virtual void func_00271498(); // slot 5
    virtual void func_00271490(); // slot 6
    virtual void func_00271488(); // slot 7
    virtual void func_00271480(); // slot 8
    virtual void func_00271478(int value); // slot 9
    virtual void func_00271470(int value); // slot 10
    virtual void func_00271468(); // slot 11
    virtual void func_00271460(int value); // slot 12
    virtual void func_00271458(int value); // slot 13
    virtual void func_00271450(int value); // slot 14
    virtual void func_00271448(int value); // slot 15
    virtual void func_00271440(); // slot 16
    virtual void func_00271438(); // slot 17
    virtual void func_00271430(); // slot 18
    virtual void func_00271428(); // slot 19
    virtual void func_00271420(); // slot 20
    virtual void func_00271418(); // slot 21
    virtual void func_00271410(); // slot 22
    virtual void func_00271408(); // slot 23
    virtual void func_00271400(); // slot 24
    virtual void func_002713F8(); // slot 25
    virtual void func_002713F0(); // slot 26
    virtual void func_002713E8(); // slot 27
    virtual void func_002713E0(int value); // slot 28
    virtual void func_002713D8(); // slot 29
    virtual int func_002713D0(); // slot 30
    virtual void func_002713C8(); // slot 31
    virtual void func_002713C0(); // slot 32
    virtual void func_002713B8(); // slot 33
    virtual void func_002713B0(); // slot 34
    virtual void func_002713A8(); // slot 35
    virtual int func_002713A0(); // slot 36
    virtual int func_00271398(); // slot 37
    virtual void func_00271390(int mode); // slot 38
    // Descriptive name: Returns the sound manager's preset.
    virtual int getPreset(); // slot 39
    // Descriptive name: Sets the sound manager's preset.
    virtual void setPreset(int value); // slot 40
    virtual float func_00271370(); // slot 41
    virtual void func_00271368(float value); // slot 42
    virtual float func_00271358(); // slot 43
    virtual void func_00271350(float value); // slot 44
    virtual float func_00271340(); // slot 45
    virtual void func_00271338(float value); // slot 46
    virtual float func_00271328(); // slot 47
    virtual void func_00271320(float value); // slot 48
    virtual float func_00271310(); // slot 49
    virtual void func_00271308(float value); // slot 50
    virtual float func_002712F8(); // slot 51
    virtual void func_002712F0(float value); // slot 52
    virtual int func_002712E8(); // slot 53
    virtual void func_002712E0(int value); // slot 54

    /* 0x04 */ int Unknown04;
};

#endif
