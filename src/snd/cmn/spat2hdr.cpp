#include "common.h"

#ifdef SKIP_ASM
#include "string.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spat2hdr", SNDI_patchtohdr__FPvP11TAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESC);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
// Reads a patch's sample format, attributes and description from its tags.
void SNDI_patchtohdr(void* bank, TAGGEDPATCH* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDSAMPLEDESC* desc)
{
    SNDTAGINFO info;
    int vals[6];
    int n;
    int flags;
    int modes; // the render modes as an older bank version gives them
    char** ref;
    int ch;

    libc__unoptimized_memset(vals, 0, sizeof(vals));
    n = 0;
    flags = 8;
    modes = 1;
    libc__unoptimized_memset(format, 0, sizeof(*format));
    ref = 0;
    libc__unoptimized_memset(attr, 0, sizeof(*attr));
    libc__unoptimized_memset(desc, 0, sizeof(*desc));
    SND_attrsetdef(attr);
    info.ptag = reinterpret_cast<unsigned char*>(patch + 1);
    format->samplerate = 22050;
    format->channels = 1;
    format->samplerep = 5;
    desc->totalframes = 0;
    while (SNDI_gettag(&info)) {
        if (info.tagtype == 160) {
            format->samplerep = info.tagval;
        } else if (info.tagtype == 156) {
            vals[0] = info.tagval;
        } else if (info.tagtype == 157) {
            vals[1] = info.tagval;
        } else if (info.tagtype == 158) {
            vals[2] = info.tagval;
        } else if (info.tagtype == 159) {
            vals[3] = info.tagval;
        } else if (info.tagtype == 166) {
            vals[4] = info.tagval;
        } else if (info.tagtype == 167) {
            vals[5] = info.tagval;
        } else if (info.tagtype == 152) {
            attr->ptsdata[0] = SNDMEMI_allocz(info.tagsize);
            func_002DECAC(attr->ptsdata[0], info.tagptr, info.tagsize);
            attr->tsdatasize[0] = info.tagsize;
        } else if (info.tagtype == 153) {
            attr->ptsdata[1] = SNDMEMI_allocz(info.tagsize);
            func_002DECAC(attr->ptsdata[1], info.tagptr, info.tagsize);
            attr->tsdatasize[1] = info.tagsize;
        } else if (info.tagtype == 154) {
            attr->ptsdata[2] = SNDMEMI_allocz(info.tagsize);
            func_002DECAC(attr->ptsdata[2], info.tagptr, info.tagsize);
            attr->tsdatasize[2] = info.tagsize;
        } else if (info.tagtype == 155) {
            attr->ptsdata[3] = SNDMEMI_allocz(info.tagsize);
            func_002DECAC(attr->ptsdata[3], info.tagptr, info.tagsize);
            attr->tsdatasize[3] = info.tagsize;
        } else if (info.tagtype == 164) {
            attr->ptsdata[4] = SNDMEMI_allocz(info.tagsize);
            func_002DECAC(attr->ptsdata[4], info.tagptr, info.tagsize);
            attr->tsdatasize[4] = info.tagsize;
        } else if (info.tagtype == 165) {
            attr->ptsdata[5] = SNDMEMI_allocz(info.tagsize);
            func_002DECAC(attr->ptsdata[5], info.tagptr, info.tagsize);
            attr->tsdatasize[5] = info.tagsize;
        } else if (info.tagtype == 0x80) {
            attr->platformver = info.tagval;
        } else if (info.tagtype == 130) {
            format->channels = info.tagval;
        } else if (info.tagtype == 132) {
            format->samplerate = info.tagval;
        } else if (info.tagtype == 133) {
            desc->totalframes = info.tagval;
        } else if (info.tagtype == 138) {
            ref = static_cast<char**>(info.tagptr);
        } else if (info.tagtype == 19) {
            attr->fxlevel0 = info.tagval;
        } else if (info.tagtype == 10) {
            attr->bendrange = info.tagval;
        } else if (info.tagtype == 0x06) {
            attr->priority = info.tagval;
        } else if (info.tagtype == 140) {
            flags = info.tagval;
        } else if (info.tagtype == 136) {
            desc->psamples[0] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == 137) {
            desc->psamples[1] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == 148) {
            desc->psamples[2] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == 149) {
            desc->psamples[3] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == 162) {
            desc->psamples[4] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == 163) {
            desc->psamples[5] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == 161) {
            modes = info.tagval;
        } else if (info.tagtype == 20) {
            attr->puserdata[n] = info.tagptr;
            attr->userdatasize[n] = info.tagsize;
            n++;
        }
    }
    if (modes != 1 && flags == 8) {
        flags = 0;
        if (modes & 1) {
            flags |= 8;
        }
        if (modes & 2) {
            flags |= 4;
        }
        if (modes & 0x80) {
            flags |= 0x20;
        }
        if (modes & 0x40) {
            flags |= 0x40;
        }
    }
    attr->rendermode = flags;
    for (ch = format->channels - 1; ch >= 0; ch--) {
        if (D_00350FB8.sso.set.outputchannels == 2 && format->channels == 2) {
            vals[ch] = 0;
        }
        attr->azimuth[ch] = D_00350FB8.srcchancfg3d[format->channels - 1][ch] + vals[ch];
        if (attr->rendermode & 4) {
            desc->psamples[ch] = static_cast<char*>(bank) + reinterpret_cast<int>(desc->psamples[ch]);
        }
        if ((attr->rendermode & 0x308) && ref) {
            if (ch == 0) {
                desc->psamples[0] = *ref;
            } else {
                desc->psamples[ch] =
                    *ref + (static_cast<char*>(desc->psamples[ch]) - static_cast<char*>(desc->psamples[0]));
            }
        }
    }
}
#endif
