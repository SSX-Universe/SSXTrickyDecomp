#ifndef MAIN_RACEPROGRESS_H
#define MAIN_RACEPROGRESS_H

#include "common.h"
#include "main/gamedata.h"

// The eight courses in the order they are opened, with three numbers each (Descriptive name).
struct tCourseOrder {
    /* 0x0 */ tVenue Course;
    /* 0x4 */ int Values[3];
};
// Descriptive name: The courses in the order the results go through them (8 entries).
extern tCourseOrder kCourseOrder[8];
// Descriptive name: The order of the courses in showoff, with the scores for the medals.
extern tCourseOrder kShowoffCourseOrder[8]; // the same for the other kind of race: the values are its scores

// The place of a course in one of the two; the last one's entry if it isn't in there.
// Descriptive name: the race order's entry for a venue, and its place.
tCourseOrder* findRaceOrder(int course, int* index);
// Descriptive name: the showoff order's entry for a venue, and its place.
tCourseOrder* findShowoffOrder(int course, int* index);

// The medals of an event (after EA's texts kMEDAL_gold_camelcaps and on). The HUD counts them the other way round.
enum tMedal { kMedalGold = 0, kMedalSilver = 1, kMedalBronze = 2, kMedalNone = 3 };

// Descriptive name: the medal for a finishing place: 0 gold, 1 silver, 2 bronze, 3 none.
int getRaceMedal(int value); // at most 3
// Descriptive name: the medal for a score on a course: 0 gold, 1 silver, 2 bronze, 3 none.
int getShowoffMedal(int score, int course); // 0 to 2: gold, silver or bronze for a score; 3: none
// Descriptive name: the venue at a place in the order of the races.
tVenue getRaceVenue(int index); // entries of three tables, -1 when out of range
// Descriptive name: the venue at a place in the order of the showoffs.
tVenue getShowoffVenue(int index);
// Descriptive name: the venue at a place in the list of all venues.
tVenue getVenue(int index);

// Descriptive name: The riders in the order the front end shows them.
extern tRiderId kFrontEndRiderOrder[12];

// The numbers of entries of the tables getRaceVenue, getShowoffVenue and getVenue read.
// Descriptive name: How many venues getRaceVenue can give.
extern const int kNumRaceVenues;
// Descriptive name: How many venues getShowoffVenue can give.
extern const int kNumShowoffVenues;
// Descriptive name: How many venues getVenue can give.
extern const int kNumVenues;

// Descriptive name: Set when prize 6 was given.
extern bool gPrize6Given;
// Descriptive name: Set when prize 7 was given.
extern bool gPrize7Given;

#endif /* MAIN_RACEPROGRESS_H */
