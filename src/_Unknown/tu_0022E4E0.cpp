#include "common.h"
#include "_Unknown/tu_0022E6A8.h"
#include "spch_internal.h"
#include "string.h"

INCLUDE_ASM("_Unknown/tu_0022E4E0", AddSpeechEvent0__FRCiT0T0);
#ifdef SKIP_ASM
int AddSpeechEvent0(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif
