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

    func_002D0908();
    request = SNDSTRMI_getrequestptr(handle);
    if (request != 0) {
        request->holdtime = holdtime;
        result = 0;
    }
    func_002D0938();
    return result;
}
#endif
