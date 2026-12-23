#ifndef UNKNOWN_TU_002B6AE0_H
#define UNKNOWN_TU_002B6AE0_H

class CCommDriver;
// descriptive names
typedef void (*tCommHandler)(int, void*, int, void*);
typedef int (*tCommStart)(CCommDriver*, int, void*);
typedef int (*tCommCallback)(CCommDriver*, void*);

class CCommDriver {
public:
    virtual ~CCommDriver();
    virtual void unknownSlot1();
    virtual void unknownSlot2() = 0;
    virtual void unknownSlot3(int* data, int size);
    virtual void unknownSlot4(int* value);
    virtual void unknownSlot5() = 0;
    virtual void unknownSlot6();
    virtual int unknownSlot7() = 0;
    virtual int unknownSlot8();
    virtual void unknownSlot9(tCommHandler handler, void* context);
    virtual tCommHandler unknownSlot10();
    virtual void unknownSlot11(tCommStart start, void* first, tCommCallback step, void* second, tCommCallback end, void* third);
    virtual int unknownSlot12(int* result);
    virtual int unknownSlot13(int value);
    int* func_002B6E60();
    int* func_002B6E68();

    /* 0x00 */ int Unknown00[3];
    /* 0x0C */ int Unknown0C[3];
    /* 0x18 */ tCommHandler Unknown18;
    /* 0x1C */ void* Unknown1C;
    /* 0x20 */ tCommStart Unknown20;
    /* 0x24 */ void* Unknown24;
    /* 0x28 */ tCommCallback Unknown28;
    /* 0x2C */ void* Unknown2C;
    /* 0x30 */ tCommCallback Unknown30;
    /* 0x34 */ void* Unknown34;
    /* 0x38 */ char Unknown38[0x190]; // two arrays of ten 0x14-byte strings
};

#endif /* UNKNOWN_TU_002B6AE0_H */
