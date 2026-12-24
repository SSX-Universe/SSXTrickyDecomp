// The system library's shared variables, in a file without code (doc/evidence/data_only_units.md).
#include "common.h"
#include "abortmsg.h"
#include "realtimer.h"

volatile int ticks = 0;
volatile int libticks = 0;
// Nothing refers to the D_ variables here.
int D_003BBA94 = 0;
int D_003BBA98 = 0;
int TIMERhz = 0;
int D_003BBAA0 = 0;
int D_003BBAA4 = 0;
int D_003BBAA8 = 0;
void (*REALabortmessage)(const char* format, ...) = SYSTEM_abortmessage;
int D_003BBAB0 = 0;
