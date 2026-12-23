#ifndef _UNKNOWN_TU_00203E98_H
#define _UNKNOWN_TU_00203E98_H

// One of the pair of timers at 0x79C of the rider (0x10 bytes or more).
class cAIUnknown79CTimer {
public:
    void func_00203E98(int value);

    /* 0x00 */ char Unknown00[0x10];
};

// What a rider keeps at 0x4838 (unnamed, 0xF28 bytes up to the matrix at 0x5760).
class cAIUnknown4838 {
public:
    ~cAIUnknown4838();

    /* 0x000 */ char Unknown000[0xF28];
};

#endif /* _UNKNOWN_TU_00203E98_H */
