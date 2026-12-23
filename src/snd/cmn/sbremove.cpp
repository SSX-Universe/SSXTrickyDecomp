#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd2.h"
#include "snd_internal.h"
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/sbremove", SNDbankremove);
#ifdef SKIP_ASM
// Unloads a bank (or every bank, for -1): stops its sounds, tells the user-data clients about each of its timbres
// and frees its memory. Returns 0, or -8 for a bank that isn't loaded.
int SNDbankremove(int bank)
{
    BANKVER5* header;
    SNDIPATCHHEADER patch;
    void* cursor;
    int i;
    int more;

    if (bank == -1) {
        for (i = 0; i < D_00350FB8.sso.set.maxbanks; i++) {
            SNDbankremove(i);
        }
        return 0;
    }
    if (SNDBANKI_valid(bank) != 0) {
        return -8;
    }
    SNDSYS_entercritical();
    header = D_00350FB8.banklist[bank].phdr;
    for (i = 0; i < D_00350FB8.voicestotal; i++) {
        CHANPUB* chan = &D_00350FB8.chan[i];
        if (chan->bhandle == bank) {
            func_002D3260(chan->handle);
        }
    }
    for (i = 0; i < header->numpatches; i++) {
        cursor = SNDBANKI_getppatch(header, i);
        if (cursor != 0) {
            cursor = static_cast<char*>(cursor) + 4;
            do {
                more = SNDI_parsetimbre(&cursor, &patch);
                SNDBANKI_userdatacallback(&patch, 2);
            } while (more);
        }
    }
    if (D_00350FB8.banklist[bank].Unknown04 != 0) {
        SNDPLATFORM_memfree(0x100, D_00350FB8.banklist[bank].Unknown04);
    }
    if (D_00350FB8.banklist[bank].Unknown08 != 0) {
        SNDPLATFORM_memfree(0x8, D_00350FB8.banklist[bank].Unknown08);
    }
    D_00350FB8.banklist[bank].phdr = 0;
    D_00350FB8.banklist[bank].locked = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif
