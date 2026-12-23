#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("_Unknown/tu_002D2DB0", SNDSTRM_queuerequestid);
#ifdef SKIP_ASM
int SNDSTRM_queuerequestid(int handle, int holdtime, int id)
{
    return SNDSTRMI_queue(handle, holdtime, 0, id, 2);
}
#endif

INCLUDE_ASM("_Unknown/tu_002D2DB0", SNDSTRM_createtap);
#ifdef SKIP_ASM
int SNDSTRM_createtap(int tap, SNDPLAYOPTS* opts, int requests, int channels, void* buffer, int size)
{
    return SNDSTRMI_create(opts, requests, channels, buffer, size, tap, 1);
}
#endif
