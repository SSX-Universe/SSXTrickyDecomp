#ifndef MAIN_RACEPROGRESS_H
#define MAIN_RACEPROGRESS_H

#include "common.h"
#include "main/gamedata.h"

// Descriptive name: one of the eight courses of the world circuit, in the order they are opened.
struct tCourseOrder {
    /* 0x0 */ tVenue Course;
    /* 0x4 */ int MedalLimits[3]; // gold, silver, bronze: a finishing place, or the score that is needed
};
// Descriptive name: the courses of the races.
extern tCourseOrder kCourseOrder[8];
// Descriptive name: the courses of the showoffs.
extern tCourseOrder kShowoffCourseOrder[8];

// Descriptive name: the race order's entry for a course, and its place there. The last entry if the course isn't there.
tCourseOrder* findRaceOrder(int course, int* index);
// Descriptive name: the same for the showoffs.
tCourseOrder* findShowoffOrder(int course, int* index);

// The medals of an event (after EA's texts kMEDAL_gold_camelcaps and on). The HUD counts them the other way round.
enum tMedal { kMedalGold = 0, kMedalSilver = 1, kMedalBronze = 2, kMedalNone = 3 };

// Descriptive name: the tMedal for a finishing place, which counts from 0.
int getRaceMedal(int place);
// Descriptive name: the tMedal for a score on a course.
int getShowoffMedal(int score, int course);
// Descriptive name: the venue at a place in the order of the races. kVenueNone past the end, as with the next two.
tVenue getRaceVenue(int index);
// Descriptive name: the venue at a place in the order of the showoffs.
tVenue getShowoffVenue(int index);
// Descriptive name: the venue at a place in the list of all venues.
tVenue getVenue(int index);

// Descriptive name: The riders in the order the front end shows them.
extern tRiderId kFrontEndRiderOrder[12];

// Descriptive name: How many venues getRaceVenue can give.
extern const int kNumRaceVenues;
// Descriptive name: How many venues getShowoffVenue can give.
extern const int kNumShowoffVenues;
// Descriptive name: How many venues getVenue can give.
extern const int kNumVenues;

// Descriptive name: whether the last showoff opened the course Pipedream.
extern bool gPipedreamOpened;
// Descriptive name: whether the last race opened the course Untracked.
extern bool gUntrackedOpened;

#endif /* MAIN_RACEPROGRESS_H */
