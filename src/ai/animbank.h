#ifndef AI_ANIMBANK_H
#define AI_ANIMBANK_H

#include "ai/asyncbigfile.h"
#include "math/vector.h"

// Named by the allocation tag of its buffer, "AnimMemBank" (0x378FA0, in func_00157DA0).
class tAnimMemBank {
public:
    tAnimMemBank();
    ~tAnimMemBank();
    void func_00157DA0(int size);
    void func_00157D68();
    char* func_00157E68(int size);
    void func_00157EA8();

    /* 0x00 */ char* Buffer;
    /* 0x04 */ char* Next;
    /* 0x08 */ int Used;
    /* 0x0C */ int Size;
};

// descriptive name
struct tSequenceFrames {
    /* 0x00 */ int NameHash;
    /* 0x04 */ int Unknown04; // an index into the bank's table of offsets
    /* 0x08 */ char Unknown08;
    /* 0x09 */ unsigned char ChildCount;
    /* 0x0A */ unsigned short Count;
    /* 0x0C */ unsigned short Marks[4];
    /* 0x14 */ unsigned short Unknown14[4];
    /* 0x1C */ unsigned short Unknown1C[4];
};

// A joint of a skeleton (descriptive name). Size 0x54.
struct tAnimJoint {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ short Unknown10; // the part ID of the model part its parent is in (func_00206818)
    /* 0x12 */ short Unknown12; // its parent's number in that part, -1 for none
    /* 0x14 */ unsigned short Flags; // descriptive name: 1 and 2 each add three tracks
    /* 0x16 */ short Unknown16; // the joint it takes the tracks of when the animation is played mirrored
    /* 0x18 */ t3Vector Unknown18; // the position it starts from
    /* 0x24 */ t3Vector Unknown24; // the angles it starts from
    /* 0x30 */ t3Vector Unknown30; // for a mirrored animation: added to the angles after Unknown3C
    /* 0x3C */ t3Vector Unknown3C; // the angles' factors in a mirrored animation
    /* 0x48 */ t3Vector Unknown48; // the position's factors in a mirrored animation
};

// Descriptive name: a track of an animation being read.
struct tAnimTrack {
    /* 0x0 */ const char* Data;

    float func_00157ED8(float time);
    float func_00158030(const unsigned char* data, float time);
};

// descriptive name
class tSequenceAnim {
public:
    tSequenceAnim();
    void func_001598E8(tSequenceFrames* frames, char* first, char* second);
    void func_00159910(const tAnimJoint* joints, int count);
    void func_00159A80();

    /* 0x000 */ int AnimIndex;
    /* 0x004 */ int BankIndex;
    /* 0x008 */ tSequenceFrames* Frames;
    /* 0x00C */ tSequenceAnim* Children[8];
    /* 0x02C */ int Unknown02C[30]; // where each joint's tracks start in Unknown0A4
    /* 0x0A4 */ char* Unknown0A4[128];
    /* 0x2A4 */ char* First;
    /* 0x2A8 */ char* Second;
};

// descriptive name
struct tAnimFileHeader {
    /* 0x00 */ short Unknown00;
    /* 0x02 */ short Count;
    /* 0x04 */ int FirstOffset;
    /* 0x08 */ int SecondOffset;
};

// descriptive name
struct tAnimKey {
    // Retail inlines both; each takes its argument by value.
    void operator=(tAnimKey other)
    {
        Bank = other.Bank;
        Anim = other.Anim;
    }
    bool operator==(tAnimKey other) const { return Bank == other.Bank && Anim == other.Anim; }
    bool operator!=(tAnimKey other) const { return Bank != other.Bank || Anim != other.Anim; }

    /* 0x00 */ unsigned short Bank;
    /* 0x02 */ unsigned short Anim;
};

// descriptive name
class tAnimBankEntry {
public:
    tAnimBankEntry()
    {
        Bank = 0;
        Header = 0;
        Records = 0;
        First = 0;
        Second = 0;
        Request = -1;
    }
    ~tAnimBankEntry() { func_00158AF0(); }
    void func_001586C0(int anim, t4Vector& position);
    float func_00158798(int anim, int mark);
    int func_001587E8(int anim, int index);
    void func_00158818(int anim, int index, int value);
    tSequenceAnim* func_00158868(int anim);
    void func_00158908(int index);
    void func_001589B8(cAsyncBigFile* file, int index);
    int func_00158A30(cAsyncBigFile* file);
    void func_00158AF0();
    void func_00158B10(tAnimKey* key);
    void func_00158C10(char* data);

    /* 0x00 */ tAnimMemBank* Bank;
    /* 0x04 */ tAnimFileHeader* Header;
    /* 0x08 */ tSequenceFrames* Records;
    /* 0x0C */ char* First;
    /* 0x10 */ char* Second;
    /* 0x14 */ int Request;
};

// The animation manager at D_003211A8. Each entry points back to the shared bank.
class cAIUnknown3211A8 {
public:
    cAIUnknown3211A8();
    void func_00158CC8();
    void func_00158D18(int size);
    tAnimKey func_00158D68(int index);
    tSequenceAnim* func_00158DC0(tAnimKey key);
    void func_00158EA0(int mode, int immediate, int* list, int count);
    int func_00158FC0();
    // Descriptive names: retail inlines these. It copies the key before each call, as an argument passed by value.
    float getMarkTime(tAnimKey key, int mark) { return Entries[key.Bank].func_00158798(key.Anim, mark); }
    int getMark(tAnimKey key, int index) { return Entries[key.Bank].func_001587E8(key.Anim, index); }
    void setMark(tAnimKey key, int index, int value) { Entries[key.Bank].func_00158818(key.Anim, index, value); }
    void getPosition(tAnimKey key, t4Vector& position) { Entries[key.Bank].func_001586C0(key.Anim, position); }
    void func_00159070();
    void func_00159140(int immediate);
    void func_00159150(int immediate);
    void func_00159730(int immediate);
    void func_00159738(int index, int immediate);
    void func_001597D0();
    void InitAnimationNameHash();

    /* 0x000 */ tAnimMemBank Bank;
    /* 0x010 */ int Unknown010;
    /* 0x014 */ int Unknown014;
    /* 0x018 */ int Pending[0x1BE];
    /* 0x710 */ cAsyncBigFile File;
    /* 0x724 */ tAnimBankEntry Entries[0x1BE];
};
extern cAIUnknown3211A8 D_003211A8;

#endif
