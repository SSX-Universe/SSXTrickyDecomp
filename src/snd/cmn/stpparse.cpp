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
    int val[NUMCOMMONTAGS];       // the values of the common tags
    void* ptr[NUMCOMMONTAGS];     // and where their data is
    int platval[NUMPLATFORMTAGS]; // the same for the platform tags, from SNDTAG_PLATFORM
    void* platptr[NUMPLATFORMTAGS];
    int azimuth[6];
    SNDTAGINFO info;
    int i;

    memset(azimuth, 0, sizeof(azimuth));
    patch->ptimbre = info.ptag = static_cast<unsigned char*>(*cursor);
    for (i = 0; i < NUMCOMMONTAGS; i++) {
        ptr[i] = 0;
    }
    for (i = 0; i < NUMPLATFORMTAGS; i++) {
        platptr[i] = 0;
    }
    int more = 0;
    val[SNDTAG_VELMIN] = 0;
    val[SNDTAG_VELMAX] = 127;
    val[SNDTAG_KEYMIN] = 0;
    val[SNDTAG_KEYMAX] = 127;
    val[SNDTAG_PRIORITY] = 0;
    val[SNDTAG_BASEKEY] = 60;
    val[SNDTAG_RELEASEENVELOPE] = -1;
    val[SNDTAG_NUMENVELOPES] = 1;
    val[SNDTAG_BENDRANGE] = 0;
    val[SNDTAG_PAN] = 64;
    val[SNDTAG_RANDPAN] = 0;
    val[SNDTAG_VOL] = 127;
    val[SNDTAG_RANDVOL] = 0;
    val[SNDTAG_DETUNE] = 0;
    val[SNDTAG_RANDDETUNE] = 0;
    val[SNDTAG_VOLTABLE] = 0;
    val[SNDTAG_FXLEVEL] = 0;
    patch->numuserdata = 0;
    val[SNDTAG_BENDTABLE] = 0;
    val[SNDTAG_ENVELOPE] = reinterpret_cast<int>(snddefaultenvelope);
    val[SNDTAG_INITIALENVVOL] = 127;
    val[SNDTAG_LFOVOL] = 0;
    val[SNDTAG_LFOVOLLENGTH] = 0;
    val[SNDTAG_LFOVOLRAND] = 0;
    val[SNDTAG_LFOPITCH] = 0;
    val[SNDTAG_LFOPITCHLENGTH] = 0;
    val[SNDTAG_LFOPITCHDEPTH] = 0;
    val[SNDTAG_LFOPITCHRAND] = 0;
    val[SNDTAG_MASTERRANDDETUNE] = 0;
    val[SNDTAG_PANMULT] = 1;
    platval[SNDTAG_PLATFORMVER - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_CHANNELS - SNDTAG_PLATFORM] = 1;
    platval[SNDTAG_SAMPLERATE - SNDTAG_PLATFORM] = 22050;
    platval[SNDTAG_TOTALFRAMES - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_SUSTAINSTART - SNDTAG_PLATFORM] = -1;
    platval[SNDTAG_SUSTAINEND - SNDTAG_PLATFORM] = -1;
    platval[SNDTAG_SAMPLEREP - SNDTAG_PLATFORM] = SAMPLEREP_VAG;
    platval[SNDTAG_RENDERMODE - SNDTAG_PLATFORM] = RENDERMODE_SPU;
    platval[SNDTAG_OLDRENDERMODES - SNDTAG_PLATFORM] = OLDRENDERMODE_SPU;
    platval[SNDTAG_SAMPLE0 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_AZIMUTH0 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_SAMPLE1 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_AZIMUTH1 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_SAMPLE2 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_AZIMUTH2 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_SAMPLE3 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_AZIMUTH3 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_SAMPLE4 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_AZIMUTH4 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_SAMPLE5 - SNDTAG_PLATFORM] = 0;
    platval[SNDTAG_AZIMUTH5 - SNDTAG_PLATFORM] = 0;

    while (SNDI_gettag(&info)) {
        if (info.tagtype < NUMCOMMONTAGS) {
            val[info.tagtype] = info.tagval;
            ptr[info.tagtype] = info.tagptr;
            if (info.tagtype == SNDTAG_USERDATA) {
                patch->puserdata[patch->numuserdata] = info.tagptr;
                patch->userdatasize[patch->numuserdata] = info.tagsize;
                patch->numuserdata++;
            }
        } else if (static_cast<unsigned int>(info.tagtype - SNDTAG_PLATFORM) < NUMPLATFORMTAGS) {
            platval[info.tagtype - SNDTAG_PLATFORM] = info.tagval;
            platptr[info.tagtype - SNDTAG_PLATFORM] = info.tagptr;
        } else if (info.tagtype == SNDTAG_NEXTTIMBRE) {
            more = 1;
            break;
        }
    }

    patch->velmin = val[SNDTAG_VELMIN];
    patch->velmax = val[SNDTAG_VELMAX];
    patch->keymin = val[SNDTAG_KEYMIN];
    patch->keymax = val[SNDTAG_KEYMAX];
    patch->priority = val[SNDTAG_PRIORITY];
    patch->basekey = val[SNDTAG_BASEKEY];
    patch->releaseenvelope = val[SNDTAG_RELEASEENVELOPE];
    patch->numenvelopes = val[SNDTAG_NUMENVELOPES];
    patch->bendrange = val[SNDTAG_BENDRANGE];
    patch->pan = val[SNDTAG_PAN];
    patch->randpan = val[SNDTAG_RANDPAN];
    patch->vol = val[SNDTAG_VOL];
    patch->randvol = val[SNDTAG_RANDVOL];
    patch->detune = val[SNDTAG_DETUNE];
    patch->randdetune = val[SNDTAG_RANDDETUNE];
    patch->pvoltable = static_cast<signed char*>(ptr[SNDTAG_VOLTABLE]) + val[SNDTAG_VOLTABLE];
    patch->fxlevel0 = val[SNDTAG_FXLEVEL];
    patch->pbendtable = static_cast<signed char*>(ptr[SNDTAG_BENDTABLE]) + val[SNDTAG_BENDTABLE];
    patch->penvelope = reinterpret_cast<ENVELOPE*>(static_cast<char*>(ptr[SNDTAG_ENVELOPE]) + val[SNDTAG_ENVELOPE]);
    patch->initialenvvol = val[SNDTAG_INITIALENVVOL];
    patch->plfovol = static_cast<signed char*>(ptr[SNDTAG_LFOVOL]) + val[SNDTAG_LFOVOL];
    patch->lfovollength = val[SNDTAG_LFOVOLLENGTH];
    patch->lfovolrand = val[SNDTAG_LFOVOLRAND];
    patch->plfopitch = static_cast<signed char*>(ptr[SNDTAG_LFOPITCH]) + val[SNDTAG_LFOPITCH];
    patch->lfopitchlength = val[SNDTAG_LFOPITCHLENGTH];
    patch->lfopitchdepth = val[SNDTAG_LFOPITCHDEPTH];
    patch->lfopitchrand = val[SNDTAG_LFOPITCHRAND];
    patch->masterranddetune = val[SNDTAG_MASTERRANDDETUNE];
    patch->panmult = val[SNDTAG_PANMULT];
    patch->platformver = platval[SNDTAG_PLATFORMVER - SNDTAG_PLATFORM];
    patch->numchan = platval[SNDTAG_CHANNELS - SNDTAG_PLATFORM];
    patch->samplerep = platval[SNDTAG_SAMPLEREP - SNDTAG_PLATFORM];
    patch->samplerate = platval[SNDTAG_SAMPLERATE - SNDTAG_PLATFORM];
    patch->totalframes = platval[SNDTAG_TOTALFRAMES - SNDTAG_PLATFORM];
    patch->sustainstart = platval[SNDTAG_SUSTAINSTART - SNDTAG_PLATFORM];
    patch->sustainend = platval[SNDTAG_SUSTAINEND - SNDTAG_PLATFORM];
    patch->rendermode = platval[SNDTAG_RENDERMODE - SNDTAG_PLATFORM];
    patch->paudioramaddr = static_cast<int*>(platptr[SNDTAG_AUDIORAMADDR - SNDTAG_PLATFORM]);
    int modes = platval[SNDTAG_OLDRENDERMODES - SNDTAG_PLATFORM]; // the render modes as an older bank version gives them
    patch->sampleoffset[0] = platval[SNDTAG_SAMPLE0 - SNDTAG_PLATFORM];
    azimuth[0] = platval[SNDTAG_AZIMUTH0 - SNDTAG_PLATFORM];
    patch->sampleoffset[1] = platval[SNDTAG_SAMPLE1 - SNDTAG_PLATFORM];
    azimuth[1] = platval[SNDTAG_AZIMUTH1 - SNDTAG_PLATFORM];
    patch->sampleoffset[2] = platval[SNDTAG_SAMPLE2 - SNDTAG_PLATFORM];
    azimuth[2] = platval[SNDTAG_AZIMUTH2 - SNDTAG_PLATFORM];
    patch->sampleoffset[3] = platval[SNDTAG_SAMPLE3 - SNDTAG_PLATFORM];
    azimuth[3] = platval[SNDTAG_AZIMUTH3 - SNDTAG_PLATFORM];
    patch->sampleoffset[4] = platval[SNDTAG_SAMPLE4 - SNDTAG_PLATFORM];
    azimuth[4] = platval[SNDTAG_AZIMUTH4 - SNDTAG_PLATFORM];
    patch->sampleoffset[5] = platval[SNDTAG_SAMPLE5 - SNDTAG_PLATFORM];
    azimuth[5] = platval[SNDTAG_AZIMUTH5 - SNDTAG_PLATFORM];

    for (i = 0; i < patch->numchan; i++) {
        if (sndgs.sso.set.outputchannels == 2 && patch->numchan == 2) {
            azimuth[i] = 0;
        }
        patch->azimuth[i] = sndgs.srcchancfg3d[patch->numchan - 1][i] + azimuth[i];
    }
    if (modes != OLDRENDERMODE_SPU && patch->rendermode == RENDERMODE_SPU) {
        patch->rendermode = 0;
        if (modes & OLDRENDERMODE_SPU) {
            patch->rendermode = RENDERMODE_SPU;
        }
        if (modes & OLDRENDERMODE_MAINCPU) {
            patch->rendermode |= RENDERMODE_MAINCPU;
        }
        if (modes & OLDRENDERMODE_PAN) {
            patch->rendermode |= RENDERMODE_PAN;
        }
        if (modes & OLDRENDERMODE_SURROUND) {
            patch->rendermode |= RENDERMODE_SURROUND;
        }
    }
    *cursor = info.ptag;
    return more;
}
#endif

// The match needs this after the functions: the static initialiser is named after the first global that a file defines.
// The envelope of a patch that has none.
signed char snddefaultenvelope[5] = { -1, -1, -1, 127, 127 };
