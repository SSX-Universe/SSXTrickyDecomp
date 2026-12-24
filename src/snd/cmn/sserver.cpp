#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd_internal.h"
#include "snddrv.h"
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_timerservice__Fi);
#ifdef SKIP_ASM
// Runs the 100 Hz server as often as needed to keep up with a timer calling this at hz. Does nothing while the library is
// in its critical section; the next call catches up.
void SNDSYSI_timerservice(int hz)
{
    if (sndgs.installed && !sndgs.inserver) {
        if (hz != sndgs.currenttimerhz) {
            sndgs.currenttimerhz = hz;
            sndgs.audiotick = 0;
            sndgs.servertick = 0;
        }
        if (sndgs.incritical) {
            sndgs.numskipped++;
            return;
        }
        sndgs.inserver = 1;
        sndgs.servertick++;
        unsigned int target = sndgs.servertick * 100 / hz;
        while (target >= sndgs.audiotick) {
            sndgs.server100hz();
        }
        sndgs.inserver = 0;
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYSI_100hzserver__Fv);
#ifdef SKIP_ASM
// Runs the 100 Hz clients, then steps every playing channel's LFOs, fade and envelope.
void SNDSYSI_100hzserver()
{
    sndgs.audiotick++;
    iSNDserve();
    for (int client = 0; client < sndgs.numserverclients100hz; client++) {
        sndgs.serverclient100hz[client]();
    }
    for (int i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* chan = &sndgs.chan[i];
        if (chan->status == CHANSTATUS_PLAYING && chan->handle >= 0) {
            if (chan->ppitchlfo) {
                if (++chan->curpitchlfoentry >= chan->pitchlfolength) {
                    chan->curpitchlfoentry = 0;
                }
                chan->detunepitch = 0;
                iSNDcalcpitch(i);
                SNDPLATFORM_setpitch(i);
            }
            int update = 0;
            if (chan->pvollfo) {
                update = 1;
                if (++chan->curvollfoentry >= chan->vollfolength) {
                    chan->curvollfoentry = 0;
                }
            }
            if (chan->fadePer100Hz != 0) {
                chan->programmedVol += chan->fadePer100Hz;
                update = 1;
                if (chan->fadePer100Hz < 0) {
                    if (chan->programmedVol <= chan->fadeTargetVol) {
                        chan->programmedVol = chan->fadeTargetVol;
                        chan->fadePer100Hz = 0;
                    }
                } else {
                    if (chan->programmedVol >= chan->fadeTargetVol) {
                        chan->programmedVol = chan->fadeTargetVol;
                        chan->fadePer100Hz = 0;
                    }
                }
                if (chan->programmedVol < 0) {
                    SNDstop(chan->handle);
                    continue;
                }
            }
            chan->envduration--;
            if (chan->envpertick != 0) {
                chan->envvol += chan->envpertick;
                update = 1;
            }
            if (chan->envduration == 0) {
                if (++chan->curenvelope >= chan->numenvelopes) {
                    SNDstop(chan->handle);
                    continue;
                }
                ENVELOPE* envelope = &chan->paenvelope[chan->curenvelope];
                chan->envduration = envelope->duration;
                if (chan->envduration < 0) {
                    chan->envduration = 0x7FFFFFFF; // for ever
                }
                chan->envpertick = ((envelope->targetvol << 16) - chan->envvol) / chan->envduration;
            }
            if (update) {
                iSNDcalcvol(i);
                if (chan->handle >= 0) {
                    SNDPLATFORM_setvol(i);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_entercritical);
#ifdef SKIP_ASM
// Keeps the sound thread out of the library's state until as many calls of SNDSYS_leavecritical.
void SNDSYS_entercritical()
{
    SNDI_mutexlock();
    sndgs.incritical++;
}
#endif

INCLUDE_ASM("snd/cmn/sserver", SNDSYS_leavecritical);
#ifdef SKIP_ASM
void SNDSYS_leavecritical()
{
    sndgs.incritical--;
    SNDI_mutexunlock();
}
#endif
