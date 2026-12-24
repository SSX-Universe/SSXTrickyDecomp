#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sstqreqi", SNDSTRM_queuerequestid);
#ifdef SKIP_ASM
int SNDSTRM_queuerequestid(int handle, int holdtime, int id)
{
    return SNDSTRMI_queue(handle, holdtime, 0, id, STREAMSOURCE_REQUEST);
}
#endif
