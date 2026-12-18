#ifndef UTIL_COURSERESOLVE_H
#define UTIL_COURSERESOLVE_H

// The course data resolvers (RTTI names: cCourseResolve : cCourseResolve_PS2 : cCourseResolve_Common). Only what
// decompiled code uses is declared. Each is 0x14 bytes, the vtable pointer last.
class cCourseResolve_Common {
public:
    virtual ~cCourseResolve_Common();
    void* func_002522E0(int index);

    /* 0x00 */ char Unknown00[0x10];
};

class cCourseResolve_PS2 : public cCourseResolve_Common {
public:
    cCourseResolve_PS2();
    virtual ~cCourseResolve_PS2();
};

class cCourseResolve : public cCourseResolve_PS2 {
public:
    cCourseResolve() {}
};

inline void* operator new(unsigned int, void* where) { return where; }

// One course's entry in the table at D_003880C0 (0x30 bytes, ended by an entry whose Count is -1): the ids of
// the files it loads.
struct tCourseEntry {
    /* 0x00 */ int Id;
    /* 0x04 */ int Count;
    /* 0x08 */ int Files[10];
};
extern tCourseEntry D_003880C0[];

// The global at D_00337CE8 (unnamed class): ten resolvers and the slots of the files loaded into them.
class cCourseResolveUnknown {
public:
    ~cCourseResolveUnknown();
    void* func_00185D50(int index);
    void* func_00185D68(int slot);
    int func_00185DC0();
    void func_00185DC8(int value);
    int func_00185C28(const char* name);
    void func_00185B18(int id);

    /* 0x00 */ int NumCourses;
    /* 0x04 */ cCourseResolve Resolvers[10];
    /* 0xCC */ int NumLoaded;
    /* 0xD0 */ int Slots[12];
};
extern cCourseResolveUnknown D_00337CE8;
extern const char* D_00337CB8[]; // the file names, by file id

#endif /* UTIL_COURSERESOLVE_H */
