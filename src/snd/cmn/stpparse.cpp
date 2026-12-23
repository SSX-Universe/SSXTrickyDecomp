#include "common.h"

#ifdef SKIP_ASM
#include "string.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/stpparse", SNDI_parsetimbre__FPPvP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// Unpacks the next timbre's tags into patch; returns whether another one follows.
int SNDI_parsetimbre(void** cursor, SNDIPATCHHEADER* patch)
{
    int val[38];     // the values of the common tags
    void* ptr[38];   // and where their data is
    int platval[40]; // the same for the platform tags, from 0x80
    void* platptr[40];
    int azimuth[6];
    SNDTAGINFO info;
    int i;

    memset(azimuth, 0, sizeof(azimuth));
    patch->ptimbre = info.ptag = static_cast<unsigned char*>(*cursor);
    for (i = 0; i < 38; i++) {
        ptr[i] = 0;
    }
    for (i = 0; i < 40; i++) {
        platptr[i] = 0;
    }
    int more = 0;
    val[1] = 0;
    val[2] = 127;
    val[3] = 0;
    val[4] = 127;
    val[6] = 0;
    val[7] = 60;
    val[8] = -1;
    val[9] = 1;
    val[10] = 0;
    val[12] = 64;
    val[13] = 0;
    val[14] = 127;
    val[15] = 0;
    val[16] = 0;
    val[17] = 0;
    val[18] = 0;
    val[19] = 0;
    patch->numuserdata = 0;
    val[23] = 0;
    val[25] = reinterpret_cast<int>(snddefaultenvelope);
    val[28] = 127;
    val[29] = 0;
    val[30] = 0;
    val[31] = 0;
    val[32] = 0;
    val[33] = 0;
    val[34] = 0;
    val[35] = 0;
    val[36] = 0;
    val[37] = 1;
    platval[0] = 0;
    platval[2] = 1;
    platval[4] = 22050;
    platval[5] = 0;
    platval[6] = -1;
    platval[7] = -1;
    platval[32] = 5;
    platval[12] = 8;
    platval[33] = 1;
    platval[8] = 0;
    platval[28] = 0;
    platval[9] = 0;
    platval[29] = 0;
    platval[20] = 0;
    platval[30] = 0;
    platval[21] = 0;
    platval[31] = 0;
    platval[34] = 0;
    platval[38] = 0;
    platval[35] = 0;
    platval[39] = 0;

    while (SNDI_gettag(&info)) {
        if (info.tagtype < 38) {
            val[info.tagtype] = info.tagval;
            ptr[info.tagtype] = info.tagptr;
            if (info.tagtype == 20) {
                patch->puserdata[patch->numuserdata] = info.tagptr;
                patch->userdatasize[patch->numuserdata] = info.tagsize;
                patch->numuserdata++;
            }
        } else if (static_cast<unsigned int>(info.tagtype - 0x80) < 40) {
            platval[info.tagtype - 0x80] = info.tagval;
            platptr[info.tagtype - 0x80] = info.tagptr;
        } else if (info.tagtype == 0xFE) {
            more = 1;
            break;
        }
    }

    patch->velmin = val[1];
    patch->velmax = val[2];
    patch->keymin = val[3];
    patch->keymax = val[4];
    patch->priority = val[6];
    patch->basekey = val[7];
    patch->releaseenvelope = val[8];
    patch->numenvelopes = val[9];
    patch->bendrange = val[10];
    patch->pan = val[12];
    patch->randpan = val[13];
    patch->vol = val[14];
    patch->randvol = val[15];
    patch->detune = val[16];
    patch->randdetune = val[17];
    patch->pvoltable = static_cast<signed char*>(ptr[18]) + val[18];
    patch->fxlevel0 = val[19];
    patch->pbendtable = static_cast<signed char*>(ptr[23]) + val[23];
    patch->penvelope = reinterpret_cast<ENVELOPE*>(static_cast<char*>(ptr[25]) + val[25]);
    patch->initialenvvol = val[28];
    patch->plfovol = static_cast<signed char*>(ptr[29]) + val[29];
    patch->lfovollength = val[30];
    patch->lfovolrand = val[31];
    patch->plfopitch = static_cast<signed char*>(ptr[32]) + val[32];
    patch->lfopitchlength = val[33];
    patch->lfopitchdepth = val[34];
    patch->lfopitchrand = val[35];
    patch->masterranddetune = val[36];
    patch->panmult = val[37];
    patch->platformver = platval[0];
    patch->numchan = platval[2];
    patch->samplerep = platval[32];
    patch->samplerate = platval[4];
    patch->totalframes = platval[5];
    patch->sustainstart = platval[6];
    patch->sustainend = platval[7];
    patch->rendermode = platval[12];
    patch->paudioramaddr = static_cast<int*>(platptr[10]);
    int modes = platval[33]; // the render modes as an older bank version gives them
    patch->sampleoffset[0] = platval[8];
    azimuth[0] = platval[28];
    patch->sampleoffset[1] = platval[9];
    azimuth[1] = platval[29];
    patch->sampleoffset[2] = platval[20];
    azimuth[2] = platval[30];
    patch->sampleoffset[3] = platval[21];
    azimuth[3] = platval[31];
    patch->sampleoffset[4] = platval[34];
    azimuth[4] = platval[38];
    patch->sampleoffset[5] = platval[35];
    azimuth[5] = platval[39];

    for (i = 0; i < patch->numchan; i++) {
        if (sndgs.sso.set.outputchannels == 2 && patch->numchan == 2) {
            azimuth[i] = 0;
        }
        patch->azimuth[i] = sndgs.srcchancfg3d[patch->numchan - 1][i] + azimuth[i];
    }
    if (modes != 1 && patch->rendermode == 8) {
        patch->rendermode = 0;
        if (modes & 1) {
            patch->rendermode = 8;
        }
        if (modes & 2) {
            patch->rendermode |= 4;
        }
        if (modes & 0x80) {
            patch->rendermode |= 0x20;
        }
        if (modes & 0x40) {
            patch->rendermode |= 0x40;
        }
    }
    *cursor = info.ptag;
    return more;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The envelope of a patch that has none.
signed char snddefaultenvelope[5] = { -1, -1, -1, 127, 127 };
