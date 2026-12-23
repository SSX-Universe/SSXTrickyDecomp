#ifndef AI_ANIMBANK_H
#define AI_ANIMBANK_H

#include "ai/asyncbigfile.h"

// Named by the allocation tag of its buffer, "AnimMemBank" (0x378FA0, in func_00157DA0).
class tAnimMemBank {
public:
    ~tAnimMemBank();
    void func_00157DA0(int size);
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
    /* 0x04 */ char Unknown04[5];
    /* 0x09 */ unsigned char ChildCount;
    /* 0x0A */ unsigned short Count;
    /* 0x0C */ unsigned short Marks[4];
    /* 0x14 */ unsigned short Unknown14[4];
    /* 0x1C */ unsigned short Unknown1C[4];
};

// descriptive name
class tSequenceAnim {
public:
    tSequenceAnim();
    void func_001598E8(tSequenceFrames* frames, char* first, char* second);
    void func_00159A80();

    /* 0x000 */ int AnimIndex;
    /* 0x004 */ int BankIndex;
    /* 0x008 */ tSequenceFrames* Frames;
    /* 0x00C */ tSequenceAnim* Children[8];
    /* 0x02C */ char Unknown02C[0x78];
    /* 0x0A4 */ int Unknown0A4[128];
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
    /* 0x00 */ unsigned short Bank;
    /* 0x02 */ unsigned short Anim;
};

// descriptive name
class tAnimBankEntry {
public:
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
    void func_00158D18(int size);
    tAnimKey func_00158D68(int index);
    tSequenceAnim* func_00158DC0(tAnimKey key);
    void func_00158EA0(int mode, int arg, int* list, int count);
    void func_00159070();
    void func_00159140(int immediate);
    void func_00159150(int immediate);
    void func_00159730(int immediate);
    void func_00159738(int index, int immediate);
    void func_001597D0();

    /* 0x000 */ tAnimMemBank Bank;
    /* 0x010 */ int Unknown010;
    /* 0x014 */ int Unknown014;
    /* 0x018 */ int Pending[0x1BE];
    /* 0x710 */ cAsyncBigFile File;
    /* 0x724 */ tAnimBankEntry Entries[0x1BE];
};
extern cAIUnknown3211A8 D_003211A8;

#endif
