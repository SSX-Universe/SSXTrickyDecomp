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

int func_0016BB58(int value); // at most 3
int func_0016BAA8(int score, int course); // 0 to 2: gold, silver or bronze for a score; 3: none
tVenue func_0016B9A0(int index); // entries of three tables, -1 when out of range
tVenue func_0016B9C8(int index);
tVenue func_0016B9F0(int index);

#endif /* UNKNOWN_TU_0016B9A0_H */
