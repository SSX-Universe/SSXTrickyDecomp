#ifndef UTIL_COURSERESOLVE_H
#define UTIL_COURSERESOLVE_H

#include "main/courseresolve_ps2.h"

// The course data resolver the game uses (RTTI: cCourseResolve : cCourseResolve_PS2 : cCourseResolve_Common).
class cCourseResolve : public cCourseResolve_PS2 {
public:
    cCourseResolve() {}

    // Retail calls these two virtuals through the vtable on a resolver that is a member (cCourseData), where
    // the compiler would call a member object's virtual directly: they go through inline functions (names unknown).
    void unknownInit() { InitCopy_(); }
    void unknownPurge() { InitCopy2_(); }
};

// One course's entry in the table at kCourseFiles (0x30 bytes, ended by an entry whose Count is -1): the ids of
// the files it loads.
struct tCourseEntry {
    /* 0x00 */ int Id;
    /* 0x04 */ int Count;
    /* 0x08 */ int Files[10];
};
// Descriptive name: The ids of the files each course loads.
extern const tCourseEntry kCourseFiles[];

// Descriptive name: loads the models that a course has besides its own, such as the sky.
class cCourseResolvers {
public:
    // Descriptive names: how many models can be loaded, and how many files there are to choose from.
    enum { kMaxResolvers = 10, kNumFiles = 12 };

    // Constructs the ten resolvers, counts the courses and clears the slots.
    cCourseResolvers()
    {
        NumCourses = 0;
        for (const tCourseEntry* entry = kCourseFiles; entry->Count != -1; entry++) {
            NumCourses++;
        }
        for (int i = 0; i < kNumFiles; i++) {
            Slots[i] = -1;
        }
    }
    ~cCourseResolvers() {}
    // Descriptive name: empties every resolver and forgets the loaded models.
    void init();
    // Descriptive name: frees every loaded model, the last one first.
    void freeAll();
    // Descriptive name: frees one loaded model.
    void free(int index);
    // Descriptive name: the resolver of a loaded model.
    cCourseResolve* getResolver(int index);
    void* getLoadedModel(int slot);
    // Descriptive name: how many resolvers are loaded.
    int getNumLoaded();
    // Descriptive name: sets how many resolvers are loaded.
    void setNumLoaded(int value);
    // Descriptive name: loads a model file into the next free resolver and returns its number, or -1.
    int load(const char* name);
    // Descriptive name: loads the model files of a course into their slots.
    void loadCourse(int id);
    // Descriptive name: replaces a loaded file's texture numbers with the textures of its shape file.
    void setTextures(cCourseResolve* resolve, const char* path);

    /* 0x00 */ int NumCourses;
    /* 0x04 */ cCourseResolve Resolvers[kMaxResolvers];
    /* 0xCC */ int NumLoaded;
    /* 0xD0 */ int Slots[kNumFiles]; // which resolver holds a file, by file id; -1 for none
};
extern cCourseResolvers gCourseResolver;
// Descriptive name: the names of the sky models, by file id.
extern const char* kCourseFileNames[];

#endif /* UTIL_COURSERESOLVE_H */
