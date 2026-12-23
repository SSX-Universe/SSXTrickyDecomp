#ifndef AI_TRICKNAME_H
#define AI_TRICKNAME_H

// The parts of a trick's name, each an index into its own string table. Class and member names are SSX 3's; the
// layout and the table each member picks from are Tricky's (gGenTrickName). Size 0x8.
struct tTrickNameDef {
    unsigned int special : 8;
    unsigned int grab : 8;
    unsigned int lateGrab : 8;
    unsigned int spin : 4;
    unsigned int postSpin : 4;
    unsigned int monster : 4;
    unsigned int railSpin : 4;
    unsigned int flip : 4;
    unsigned int rail : 4;
    unsigned int takeoff : 4;
    unsigned int land : 4;
    unsigned int reps : 3;
    unsigned int orient : 3;
    unsigned int toLate : 2;
};

// A trick of the lessons (an entry of the table D_0031E210). Size 0x1C.
struct tUnknown31E210 {
    /* 0x00 */ tTrickNameDef Name;
    /* 0x08 */ char Unknown08[0x14];
};
const tUnknown31E210* func_00154638(int page, int index);

void gGenTrickName(char* destBuf, const tTrickNameDef* name);

#endif /* AI_TRICKNAME_H */
