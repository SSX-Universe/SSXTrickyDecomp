#ifndef UTIL_COURSERESOLVE_H
#define UTIL_COURSERESOLVE_H

#include "main/courseresolve_ps2.h"

// The course data resolver the game uses (RTTI: cCourseResolve : cCourseResolve_PS2 : cCourseResolve_Common).
class cCourseResolve : public cCourseResolve_PS2 {
public:
    cCourseResolve() {}

    // Retail calls these two virtuals through the vtable on a resolver that is a member (cObjUnknown346488), where
    // the compiler would call a member object's virtual directly: they go through inline functions (names unknown).
    void unknownInit() { InitCopy_(); }
    void unknownPurge() { InitCopy2_(); }
};

// One course's entry in the table at D_003880C0 (0x30 bytes, ended by an entry whose Count is -1): the ids of
// the files it loads.
struct tCourseEntry {
    /* 0x00 */ int Id;
    /* 0x04 */ int Count;
    /* 0x08 */ int Files[10];
};
extern const tCourseEntry D_003880C0[];

// The global at D_00337CE8 (unnamed class): ten resolvers and the slots of the files loaded into them.
class cCourseResolveUnknown {
public:
    // Constructs the ten resolvers, counts the courses and clears the slots.
    cCourseResolveUnknown()
    {
        NumCourses = 0;
        for (const tCourseEntry* entry = D_003880C0; entry->Count != -1; entry++) {
            NumCourses++;
        }
        for (int i = 0; i < 12; i++) {
            Slots[i] = -1;
        }
    }
    ~cCourseResolveUnknown();
    void func_001859C0();
    void func_00185A28();
    void func_00185A78(int index);
    cCourseResolve* func_00185D50(int index);
    void* func_00185D68(int slot);
    int func_00185DC0();
    void func_00185DC8(int value);
    int func_00185C28(const char* name);
    void func_00185B18(int id);
    void func_00185DD0(cCourseResolve* resolve, const char* path);

    /* 0x00 */ int NumCourses;
    /* 0x04 */ cCourseResolve Resolvers[10];
    /* 0xCC */ int NumLoaded;
    /* 0xD0 */ int Slots[12];
};
extern cCourseResolveUnknown D_00337CE8;
extern const char* D_00337CB8[]; // the file names, by file id

#endif /* UTIL_COURSERESOLVE_H */
