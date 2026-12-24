#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd2.h"
#include "snd_internal.h"
#include "snddrv.h"
#endif

#ifdef SKIP_ASM
#define LOADSIZE 0x1000 // descriptive name: what goes to sound memory at a time
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDBANKI_userdatacallback__FP15SNDIPATCHHEADERi);
#ifdef SKIP_ASM
// Hands each of a patch's user data blocks, last first, to every user-data client.
void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int type)
{
    while (patch->numuserdata > 0) {
        SNDUSERDATACBINFO info;
        patch->numuserdata--;
        info.type = type;
        info.pdata = patch->puserdata[patch->numuserdata];
        info.size = patch->userdatasize[patch->numuserdata];
        for (int i = 0; i < sndgs.numuserdataclients; i++) {
            sndgs.userdataclient[i](&info);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sbadd", SNDbankadd);
#ifdef SKIP_ASM
// Adds a bank: takes a free banklist entry, copies the bank's IOP part and then its SPU part into newly allocated
// memory 4 KB at a time, and sets up each patch for both. Returns 7, or 8 when the bank has neither part,
// or SNDERR_NOMEMORY.
int SNDbankadd(int* handle, void* bankfile)
{
    BANKVER5* header = static_cast<BANKVER5*>(bankfile);
    BANKLIST* bank;
    int iopcpusize = 0;
    int i; // the byte offset in the copy loops, then the patch index
    int size;
    int transfer;
    int state;

    sndgs.bankremove = SNDbankremove;
    *handle = SNDBANKI_alloc();
    bank = &sndgs.banklist[*handle];
    bank->locked = 1;
    bank->phdr = header;
    bank->piopcpumem = 0;
    if (header->ver == 5) {
        iopcpusize = header->iopcpusize;
    }
    if (iopcpusize != 0) {
        bank->piopcpumem = static_cast<char*>(SNDPLATFORM_memalloc(RENDERMODE_IOPCPU, iopcpusize + 64));
        if (bank->piopcpumem == 0) {
            bank->phdr = 0;
            bank->locked = 0;
            return SNDERR_NOMEMORY;
        }
        for (i = 0; i < iopcpusize; i += LOADSIZE) {
            size = iopcpusize - i;
            if (size > LOADSIZE) {
                size = LOADSIZE;
            }
            transfer = SNDPLATFORM_download(RENDERMODE_IOPCPU, static_cast<char*>(bankfile) + header->hdrsize + i,
                                            bank->piopcpumem + i, size);
            while (SNDPLATFORM_downloadcomplete(transfer) == 0) {
            }
        }
        state = 0;
        for (i = 0; i < header->numpatches; i++) {
            if (header->patch[i] != 0) {
                SNDBANKI_asyncresolvepatch(
                    RENDERMODE_IOPCPU,
                    reinterpret_cast<TAGGEDPATCH*>(reinterpret_cast<char*>(&header->patch[i]) + header->patch[i]),
                    bank->piopcpumem, &state);
            }
        }
    }
    bank->pspumem = 0;
    if (header->spusize != 0) {
        bank->pspumem = static_cast<char*>(SNDPLATFORM_memalloc(RENDERMODE_SPU, header->spusize + 48));
        if (bank->pspumem == 0) {
            bank->phdr = 0;
            bank->locked = 0;
            return SNDERR_NOMEMORY;
        }
        for (i = 0; i < header->spusize; i += LOADSIZE) {
            size = header->spusize - i;
            if (size > LOADSIZE) {
                size = LOADSIZE;
            }
            transfer = SNDPLATFORM_download(RENDERMODE_SPU, static_cast<char*>(bankfile) + header->hdrsize + iopcpusize + i,
                                            bank->pspumem + i, size);
            while (SNDPLATFORM_downloadcomplete(transfer) == 0) {
            }
        }
        state = 0;
        for (i = 0; i < header->numpatches; i++) {
            if (header->patch[i] != 0) {
                SNDBANKI_asyncresolvepatch(
                    RENDERMODE_SPU,
                    reinterpret_cast<TAGGEDPATCH*>(reinterpret_cast<char*>(&header->patch[i]) + header->patch[i]),
                    bank->pspumem, &state);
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
