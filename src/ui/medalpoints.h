// Descriptive file name.
#ifndef UI_MEDALPOINTS_H
#define UI_MEDALPOINTS_H

// Descriptive name: sets the points for the gold, silver and bronze medal of a showoff, if it is on this venue's course.
#define SET_MEDAL_POINTS(points, course, venue, gold, silver, bronze) \
    if (course == venue) {                                            \
        points[0] = gold;                                             \
        points[1] = silver;                                           \
        points[2] = bronze;                                           \
    }

#endif /* UI_MEDALPOINTS_H */
