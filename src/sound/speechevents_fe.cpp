#include "common.h"
#include "sound/speechevents.h"
#include "spch_internal.h"
#include "string.h"

INCLUDE_ASM("sound/speechevents_fe", AddSpeechEvent0__FRCiT0T0);
#ifdef SKIP_ASM
int AddSpeechEvent0(const int& sentence, const int& choice, const int& language)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0;
    event[1] = sentence;
    event[2] = choice;
    event[3] = language;
    return iSPCH_AddEvent(event);
}
#endif
