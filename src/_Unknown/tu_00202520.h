// Descriptive file name (the real one isn't known): the class whose functions stand in tu_00202520.cpp.
#ifndef UNKNOWN_TU_00202520_H
#define UNKNOWN_TU_00202520_H

#include "ai/animbank.h"
#include "math/vector.h"
#include "realmem.h"

// One of the skeletons the rider's sequences move (unnamed): it takes up to ten animations at a time.
class cAIUnknown7C0 {
public:
    // Descriptive name. By value: cSpinControl::loseFocus makes a copy before it takes the height.
    t3Vector getUnknown108() const { return Unknown108[0]; }

    cAIUnknown7C0() : Unknown380(1.0f), Unknown384(-1), Unknown390(0) {}
    // Descriptive name: Removes all animations from the blend.
    void reset();
    // Descriptive name: Adds an animation with its weight to the blend.
    void addAnim(tSequenceAnim* anim, float frame, float weight, float value, bool isMirrored, int count);
    void func_00202990();
    void func_002029D8();
    void func_00202B00();
    // Descriptive name.
    int getNumJoints() { return Unknown388 ? Unknown38C : 0; }
    t3Vector getMiddle() const { return Unknown108[0]; } // descriptive name

    // Descriptive name: Clears the joints' angles.
    void clearJointAngles() { MEM_fill(Unknown000, 0, sizeof(Unknown000)); }

    /* 0x000 */ t3Vector Unknown000[22]; // the joints' angles
    /* 0x108 */ t3Vector Unknown108[22]; // the joints' positions; the first is the middle of the rider's turns
    /* 0x210 */ float Unknown210[30];    // the morph targets' weights
    /* 0x288 */ int Unknown288;          // set once the weights are filled
    /* 0x28C */ int Unknown28C; // the count of the animations
    /* 0x290 */ tSequenceAnim* Unknown290[10];
    /* 0x2B8 */ float Unknown2B8[10];
    /* 0x2E0 */ float Unknown2E0[10];
    /* 0x308 */ float Unknown308[10];
    /* 0x330 */ bool Unknown330[10];
    /* 0x358 */ int Unknown358[10];
    /* 0x380 */ float Unknown380;
    /* 0x384 */ int Unknown384; // which of an animation's children it takes (tSequenceFrames's Unknown08)
    /* 0x388 */ tAnimJoint* Unknown388; // the joints; 0 for a skeleton with weights only
    /* 0x38C */ int Unknown38C;         // how many joints or weights there are
    /* 0x390 */ int Unknown390; // the number of its first joint's bit in cAIUnknown46C0's Unknown01C
};

#endif /* UNKNOWN_TU_00202520_H */
