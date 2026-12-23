#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/ssthold", SNDSTRM_modifyhold);
#ifdef SKIP_ASM
// Changes the hold time of a request.
int SNDSTRM_modifyhold(int handle, int holdtime)
{
    SNDSTREAMREQUEST* request;
    int result = -8;

    SNDSYS_entercritical();
    request = SNDSTRMI_getrequestptr(handle);
    if (request != 0) {
        request->holdtime = holdtime;
        result = 0;
    }
    SNDSYS_leavecritical();
    return result;
}
#endif
