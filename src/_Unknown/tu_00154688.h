#ifndef UNKNOWN_TU_00154688_H
#define UNKNOWN_TU_00154688_H

// The trick information a cLessonMan holds at 0x514 (RTTI names; cGameTrickInfo derives from cTrickInfo). Only
// its destructor is used so far; the size is read off the next member of cLessonMan.
class cLessonRiderLink;

class cTrickInfo {
public:
    virtual ~cTrickInfo();
    virtual void func_001550E8();
    virtual void func_00154688(cLessonRiderLink* link, int arg0, int arg1);
    virtual void func_001550E0();
};

class cGameTrickInfo : public cTrickInfo {
public:
    virtual ~cGameTrickInfo();
    virtual void func_001550E0();
    virtual void func_00154E20();
    virtual void func_00154B18(cLessonRiderLink* link, float arg0, float arg1);

    /* 0x04 */ char Unknown04[0x24];
};

#endif /* UNKNOWN_TU_00154688_H */
