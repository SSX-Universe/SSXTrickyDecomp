#ifndef UNKNOWN_TU_0016B9A0_H
#define UNKNOWN_TU_0016B9A0_H

#include "common.h"
#include "main/gamedata.h"

// The eight courses in the order they are opened, with three numbers each (Descriptive name).
struct tCourseOrder {
    /* 0x0 */ tVenue Course;
    /* 0x4 */ int Values[3];
};
extern tCourseOrder D_003352F0[8];
extern tCourseOrder D_00335370[8]; // the same for the other kind of race: the values are its scores

// The place of a course in one of the two; the last one's entry if it isn't in there.
tCourseOrder* func_0016BA18(int course, int* index);
tCourseOrder* func_0016BA60(int course, int* index);

#endif /* UNKNOWN_TU_0016B9A0_H */
