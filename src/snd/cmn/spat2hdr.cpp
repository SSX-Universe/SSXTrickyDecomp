#include "common.h"

#ifdef SKIP_ASM
#include "string.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spat2hdr", SNDI_patchtohdr__FPvP11TAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESC);
#ifdef SKIP_ASM
// Reads a patch's sample format, attributes and description from its tags.
void SNDI_patchtohdr(void* bank, TAGGEDPATCH* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDSAMPLEDESC* desc)
{
    SNDTAGINFO info;
    int azimuth[6];
    int numuserdata;
    int rendermode;
    int modes; // the render modes as an older bank version gives them
    char** paudioramaddr;
    int ch;

    memset(azimuth, 0, sizeof(azimuth));
    numuserdata = 0;
    rendermode = RENDERMODE_SPU;
    modes = OLDRENDERMODE_SPU;
    memset(format, 0, sizeof(*format));
    paudioramaddr = 0;
    memset(attr, 0, sizeof(*attr));
    memset(desc, 0, sizeof(*desc));
    SND_attrsetdef(attr);
    info.ptag = reinterpret_cast<unsigned char*>(patch + 1);
    format->samplerate = 22050;
    format->channels = 1;
    format->samplerep = SAMPLEREP_VAG;
    desc->totalframes = 0;
    while (SNDI_gettag(&info)) {
        if (info.tagtype == SNDTAG_SAMPLEREP) {
            format->samplerep = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH0) {
            azimuth[0] = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH1) {
            azimuth[1] = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH2) {
            azimuth[2] = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH3) {
            azimuth[3] = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH4) {
            azimuth[4] = info.tagval;
        } else if (info.tagtype == SNDTAG_AZIMUTH5) {
            azimuth[5] = info.tagval;
        } else if (info.tagtype == SNDTAG_TSDATA0) {
            attr->ptsdata[0] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[0], info.tagptr, info.tagsize);
            attr->tsdatasize[0] = info.tagsize;
        } else if (info.tagtype == SNDTAG_TSDATA1) {
            attr->ptsdata[1] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[1], info.tagptr, info.tagsize);
            attr->tsdatasize[1] = info.tagsize;
        } else if (info.tagtype == SNDTAG_TSDATA2) {
            attr->ptsdata[2] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[2], info.tagptr, info.tagsize);
            attr->tsdatasize[2] = info.tagsize;
        } else if (info.tagtype == SNDTAG_TSDATA3) {
            attr->ptsdata[3] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[3], info.tagptr, info.tagsize);
            attr->tsdatasize[3] = info.tagsize;
        } else if (info.tagtype == SNDTAG_TSDATA4) {
            attr->ptsdata[4] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[4], info.tagptr, info.tagsize);
            attr->tsdatasize[4] = info.tagsize;
        } else if (info.tagtype == SNDTAG_TSDATA5) {
            attr->ptsdata[5] = SNDMEMI_allocz(info.tagsize);
            SNDI_memcpy(attr->ptsdata[5], info.tagptr, info.tagsize);
            attr->tsdatasize[5] = info.tagsize;
        } else if (info.tagtype == SNDTAG_PLATFORMVER) {
            attr->platformver = info.tagval;
        } else if (info.tagtype == SNDTAG_CHANNELS) {
            format->channels = info.tagval;
        } else if (info.tagtype == SNDTAG_SAMPLERATE) {
            format->samplerate = info.tagval;
        } else if (info.tagtype == SNDTAG_TOTALFRAMES) {
            desc->totalframes = info.tagval;
        } else if (info.tagtype == SNDTAG_AUDIORAMADDR) {
            paudioramaddr = static_cast<char**>(info.tagptr);
        } else if (info.tagtype == SNDTAG_FXLEVEL) {
            attr->fxlevel0 = info.tagval;
        } else if (info.tagtype == SNDTAG_BENDRANGE) {
            attr->bendrange = info.tagval;
        } else if (info.tagtype == SNDTAG_PRIORITY) {
            attr->priority = info.tagval;
        } else if (info.tagtype == SNDTAG_RENDERMODE) {
            rendermode = info.tagval;
        } else if (info.tagtype == SNDTAG_SAMPLE0) {
            desc->psamples[0] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == SNDTAG_SAMPLE1) {
            desc->psamples[1] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == SNDTAG_SAMPLE2) {
            desc->psamples[2] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == SNDTAG_SAMPLE3) {
            desc->psamples[3] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == SNDTAG_SAMPLE4) {
            desc->psamples[4] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == SNDTAG_SAMPLE5) {
            desc->psamples[5] = reinterpret_cast<void*>(info.tagval);
        } else if (info.tagtype == SNDTAG_OLDRENDERMODES) {
            modes = info.tagval;
        } else if (info.tagtype == SNDTAG_USERDATA) {
            attr->puserdata[numuserdata] = info.tagptr;
            attr->userdatasize[numuserdata] = info.tagsize;
            numuserdata++;
        }
    }
    if (modes != OLDRENDERMODE_SPU && rendermode == RENDERMODE_SPU) {
        rendermode = 0;
        if (modes & OLDRENDERMODE_SPU) {
            rendermode |= RENDERMODE_SPU;
        }
        if (modes & OLDRENDERMODE_MAINCPU) {
            rendermode |= RENDERMODE_MAINCPU;
        }
        if (modes & OLDRENDERMODE_PAN) {
            rendermode |= RENDERMODE_PAN;
        }
        if (modes & OLDRENDERMODE_SURROUND) {
            rendermode |= RENDERMODE_SURROUND;
        }
    }
    attr->rendermode = rendermode;
    for (ch = format->channels - 1; ch >= 0; ch--) {
        if (sndgs.sso.set.outputchannels == 2 && format->channels == 2) {
            azimuth[ch] = 0;
        }
        attr->azimuth[ch] = sndgs.srcchancfg3d[format->channels - 1][ch] + azimuth[ch];
        if (attr->rendermode & RENDERMODE_MAINCPU) {
            desc->psamples[ch] = static_cast<char*>(bank) + reinterpret_cast<int>(desc->psamples[ch]);
        }
        if ((attr->rendermode & (RENDERMODE_IOPCPU | RENDERMODE_SPU | 0x200)) && paudioramaddr) {
            if (ch == 0) {
                desc->psamples[0] = *paudioramaddr;
            } else {
                desc->psamples[ch] =
                    *paudioramaddr + (static_cast<char*>(desc->psamples[ch]) - static_cast<char*>(desc->psamples[0]));
            }
        }
    }
}
#endif
