#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd2.h"
#include "snd_internal.h"
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDBANKI_userdatacallback__FP15SNDIPATCHHEADERi);
#ifdef SKIP_ASM
// Hands each of a patch's user data blocks, last first, to every user-data client.
void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int event)
{
    while (patch->numuserdata > 0) {
        SNDUSERDATACBINFO info;
        patch->numuserdata--;
        info.type = event;
        info.pdata = patch->puserdata[patch->numuserdata];
        info.size = patch->userdatasize[patch->numuserdata];
        for (int i = 0; i < D_00350FB8.numuserdataclients; i++) {
            D_00350FB8.userdataclient[i](&info);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDbankadd);
#ifdef SKIP_ASM
// Adds a bank: takes a free banklist entry, copies the bank's IOP part and then its SPU part into newly allocated
// memory 0x1000 bytes at a time, and sets up each patch for both. Returns 7, or 8 when the bank has neither part,
// or -6 when the memory cannot be allocated.
int SNDbankadd(int* handle, void* data)
{
    BANKVER5* header = static_cast<BANKVER5*>(data);
    BANKLIST* bank;
    int iopcpusize = 0;
    int i; // the byte offset in the copy loops, then the patch index
    int size;
    int transfer;
    int state;

    D_00350FB8.bankremove = SNDbankremove;
    *handle = SNDBANKI_alloc();
    bank = &D_00350FB8.banklist[*handle];
    bank->locked = 1;
    bank->phdr = header;
    bank->Unknown04 = 0;
    if (header->ver == 5) {
        iopcpusize = header->iopcpusize;
    }
    if (iopcpusize != 0) {
        bank->Unknown04 = static_cast<char*>(SNDPLATFORM_memalloc(0x100, iopcpusize + 0x40));
        if (bank->Unknown04 == 0) {
            bank->phdr = 0;
            bank->locked = 0;
            return -6;
        }
        for (i = 0; i < iopcpusize; i += 0x1000) {
            size = iopcpusize - i;
            if (size > 0x1000) {
                size = 0x1000;
            }
            transfer = SNDPLATFORM_download(0x100, static_cast<char*>(data) + header->hdrsize + i, bank->Unknown04 + i, size);
            while (SNDPLATFORM_downloadcomplete(transfer) == 0) {
            }
        }
        state = 0;
        for (i = 0; i < header->numpatches; i++) {
            if (header->patch[i] != 0) {
                SNDBANKI_asyncresolvepatch(
                    0x100, reinterpret_cast<TAGGEDPATCH*>(reinterpret_cast<char*>(&header->patch[i]) + header->patch[i]),
                    bank->Unknown04, &state);
            }
        }
    }
    bank->Unknown08 = 0;
    if (header->spusize != 0) {
        bank->Unknown08 = static_cast<char*>(SNDPLATFORM_memalloc(8, header->spusize + 0x30));
        if (bank->Unknown08 == 0) {
            bank->phdr = 0;
            bank->locked = 0;
            return -6;
        }
        for (i = 0; i < header->spusize; i += 0x1000) {
            size = header->spusize - i;
            if (size > 0x1000) {
                size = 0x1000;
            }
            transfer = SNDPLATFORM_download(8, static_cast<char*>(data) + header->hdrsize + iopcpusize + i, bank->Unknown08 + i, size);
            while (SNDPLATFORM_downloadcomplete(transfer) == 0) {
            }
        }
        state = 0;
        for (i = 0; i < header->numpatches; i++) {
            if (header->patch[i] != 0) {
                SNDBANKI_asyncresolvepatch(
                    8, reinterpret_cast<TAGGEDPATCH*>(reinterpret_cast<char*>(&header->patch[i]) + header->patch[i]),
                    bank->Unknown08, &state);
            }
        }
    }
    bank->locked = 0;
    if (header->spusize != 0 || iopcpusize != 0) {
        return 7;
    }
    return 8;
}
#endif
