#ifndef BX_APPMAN_H
#define BX_APPMAN_H

// The base of the execution managers (the object that runs the game's timer and load threads). Its vtable
// pointer is at 0 and it has no data. Slots 1-4 are pure virtual.
class cExecutionMan {
public:
    virtual ~cExecutionMan();
    virtual void init() = 0;
    virtual void purge() = 0;
    virtual void wait() = 0;
    virtual void wakeup() = 0;
};

// The application manager, as far as the execution manager uses it. The game keeps it in one global.
class cAppMan {
public:
    void OnVBlankEnd();

    /* 0x00 */ char Unknown00[0x28];
    /* 0x28 */ cExecutionMan* ExecutionMan;
};

extern cAppMan* D_00337C58;

#endif /* BX_APPMAN_H */
