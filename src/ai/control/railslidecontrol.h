#ifndef AI_CONTROL_RAILSLIDECONTROL_H
#define AI_CONTROL_RAILSLIDECONTROL_H

class cBoarder;

// What ai/control/railslidecontrol gives other files; the class is in ai/boarderhandler.h.

// Descriptive name: called when a rider gets on a rail, at the start and the end of each quarter turn on it, and when they
// leave it. Empty.
void onRailslideChange(cBoarder* rider);

#endif /* AI_CONTROL_RAILSLIDECONTROL_H */
