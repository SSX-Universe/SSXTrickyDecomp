#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sresopat", SNDBANKI_asyncresolvepatch__FiP11TAGGEDPATCHPcPi);
#ifdef SKIP_ASM
// Resolves a patch's sample addresses against the uploaded sample data and sends its user data, for each of its
// timbres that needs the given kind of memory (RENDERMODE_SPU or RENDERMODE_IOPCPU). Returns 0.
int SNDBANKI_asyncresolvepatch(int type, TAGGEDPATCH* patch, char* mem, int* state)
{
    SNDIPATCHHEADER timbre;
    void* cursor;
    int more;

    cursor = reinterpret_cast<char*>(patch) + sizeof(TAGGEDPATCH);
    do {
        more = SNDI_parsetimbre(&cursor, &timbre);
        if (timbre.rendermode & type) {
            SNDPLATFORM_asyncresolvetimbre(&timbre, mem, state);
            SNDBANKI_userdatacallback(&timbre, USERDATA_BANKADDED);
        }
    } while (more != 0);
    return 0;
}
#endif
