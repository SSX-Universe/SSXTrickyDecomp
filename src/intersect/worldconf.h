#ifndef INTERSECT_WORLDCONF_H
#define INTERSECT_WORLDCONF_H

#include "render/graphicstypes.h"

// The settings of the courses. Descriptive file name (the real one isn't known).

// A near/far pair the sky and terrain nodes read (0x60 and 0x64 of what 0x2C of the 0x730 object points to).
// Descriptive name: The settings of one course.
class cCourseConf {
public:
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    // Descriptive name: The colour the screen is cleared to, 0 to 255.
    /* 0x48 */ int ScreenColour[3]; // the colour the screen is cleared to, 0 to 255
    // Descriptive name: How likely it is to snow on the course, 0 to 1.
    /* 0x54 */ float SnowChance; // how likely it is to snow
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ int Unknown68; // whether the two texture filter settings below apply
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ float Unknown80; // how much of the colour below the riders' light takes
    /* 0x84 */ tRGB Unknown84;
    /* 0x90 */ float Unknown90; // scales the riders' light
};

// The game keeps one, allocated as "WorldConf".
class cWorldConf {
public:
    // Descriptive name: fills in the values of each course.
    void initConfigs();
    void func_00259028(); // empty

    /* 0x000 */ cCourseConf Configs[13]; // descriptive name: one per course
};

#endif /* INTERSECT_WORLDCONF_H */
