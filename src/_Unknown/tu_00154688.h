#ifndef UNKNOWN_TU_00154688_H
#define UNKNOWN_TU_00154688_H

#pragma interface

// The trick information at 0x514 in cLessonMan. Both classes have size 0x28.
class cFont;
class cLessonRiderLink;

class cFont;

class cTrickInfo {
public:
    cTrickInfo()
    {
        Font = 0;
        Unknown04 = 0;
    }
    virtual ~cTrickInfo();
    virtual void func_001550E8();
    virtual void func_00154688(cLessonRiderLink* link, int arg0, int arg1);
    virtual void func_001550E0(float* x, int index, float y);
    virtual float func_00154E20(cLessonRiderLink* link);
    virtual void func_00154B18(cLessonRiderLink* link, float arg0, float arg1);
    void func_001550F0(cFont* font);

    /* 0x00 */ cFont* Font; // descriptive name
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ // vtable pointer
};

class cGameTrickInfo : public cTrickInfo {
public:
    cGameTrickInfo();
    virtual ~cGameTrickInfo();
    virtual void func_001550E0(float* x, int index, float y);
    virtual float func_00154E20(cLessonRiderLink* link);
    virtual void func_00154B18(cLessonRiderLink* link, float arg0, float arg1);
    void func_001550C0(int value);
};

#endif /* UNKNOWN_TU_00154688_H */
