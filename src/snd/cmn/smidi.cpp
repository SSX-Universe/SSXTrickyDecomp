#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midigetseqindex__Fi);
#ifdef SKIP_ASM
int SNDI_midigetseqindex(int handle)
{
    int index;

    if (handle < 0) {
        return -8;
    }
    index = handle & 0x1F;
    if (index >= 16) {
        return -8;
    }
    if (sndms.ssi[index].seqhandle != handle) {
        return -8;
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiupdatefade__Fi);
#ifdef SKIP_ASM
int SNDI_midiupdatefade(int seqindex)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];

    seq->progvol += seq->fadepertick;
    if (seq->fadepertick < 0) {
        if (seq->progvol <= seq->fadetargetvol) {
            seq->progvol = seq->fadetargetvol;
            seq->fadepertick = 0;
        }
    } else if (seq->progvol >= seq->fadetargetvol) {
        seq->progvol = seq->fadetargetvol;
        seq->fadepertick = 0;
    }
    if (seq->progvol < 0) {
        SNDseqstop(seq->seqhandle);
        return 1;
    }
    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &sndms.smp[i];
        if (partial->seqindex == seqindex && partial->shandle >= 0) {
            SNDvol(partial->shandle, static_cast<int>(seq->smc[partial->channel].vol) * (seq->progvol >> 16) >> 7);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiseqover__Fi);
#ifdef SKIP_ASM
int SNDI_midiseqover(int seqindex)
{
    int over = 1;

    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &sndms.smp[i];
        if (partial->seqindex == seqindex && partial->shandle >= 0 && SNDVOICEI_get(partial->shandle) >= 0) {
            over = 0;
            break;
        }
    }
    return over;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteon__FiP11SNDMIDICHANii);
#ifdef SKIP_ASM
// Takes the next free partial, round robin from the last one used, and plays the note on it; channel 9 uses the
// drum bank when the sequence has one.
void SNDI_midiparsenoteon(int seqindex, SNDMIDICHAN* smc, int channel, int key)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    SNDMIDIPARTIAL* partial = 0;
    SNDPLAYOPTS opts;
    int end = lastpartial + 25;
    int found = 0;
    int i;
    int bank;
    int patch;

    for (i = ++lastpartial; i < end; i++) {
        lastpartial = i % 24;
        partial = &sndms.smp[lastpartial];
        if (SNDVOICEI_get(partial->shandle) < 0) {
            found = 1;
            break;
        }
    }
    if (found) {
        SNDplaysetdef(&opts);
        opts.vol = static_cast<int>(smc->vol) * (seq->progvol >> 16) >> 7;
        opts.velocity = *seq->psongpos;
        unsigned short azimuth = smc->azimuth10 * 64;
        signed char bend = smc->bend;
        azimuth += seq->azimuth;
        opts.azimuth = azimuth;
        opts.pitchmult = seq->pitchmult;
        opts.bend = bend;
        if (channel == 9 && seq->drumbhandle >= 0) {
            opts.keynum = 60;
            bank = seq->drumbhandle;
            patch = key;
        } else {
            patch = smc->patch;
            bank = seq->bhandle;
            opts.keynum = key;
        }
        partial->shandle = SNDBANK_play(bank, patch, &opts);
        partial->velocity = *seq->psongpos++;
        if (partial->shandle >= 0) {
            partial->seqindex = seqindex;
            partial->channel = channel;
            partial->key = key;
        }
    } else {
        seq->psongpos++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteoff__Fiii);
#ifdef SKIP_ASM
void SNDI_midiparsenoteoff(int seqindex, int channel, int key)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    int i = 0;

    seq->psongpos++;
    do {
        SNDMIDIPARTIAL* partial = &sndms.smp[i];

        if (partial->seqindex == seqindex && partial->channel == channel && partial->key == key &&
            partial->velocity >= 0) {
            SNDrelease(partial->shandle);
            partial->velocity = -1;
            return;
        }
        i++;
    } while (i < 24);
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsecontrol__FiP11SNDMIDICHANii);
#ifdef SKIP_ASM
void SNDI_midiparsecontrol(int seqindex, SNDMIDICHAN* smc, int channel, int control)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    int i;

    if (control == 20) {
        seq->prepeatpos = ++seq->psongpos;
    } else if (control == 30) {
        if (seq->numrepeats >= 127) {
            seq->numrepeats = *seq->psongpos;
        }
        if (seq->numrepeats != 0) {
            seq->numrepeats--;
            seq->psongpos = seq->prepeatpos;
        } else {
            seq->psongpos++;
        }
    } else if (control == 7) {
        smc->vol = *seq->psongpos++;
        for (i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &sndms.smp[i];
            if (partial->seqindex == seqindex && partial->channel == channel) {
                SNDvol(partial->shandle, static_cast<int>(smc->vol) * (seq->progvol >> 16) >> 7);
            }
        }
    } else if (control == 10) {
        smc->azimuth10 = SNDI_pantoazimuth(*seq->psongpos++) >> 6;
        for (i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &sndms.smp[i];
            if (partial->seqindex == seqindex && partial->channel == channel) {
                SND3dpos(partial->shandle, ((smc->azimuth10 << 6) + seq->azimuth) & 0xFFFF, 0);
            }
        }
    } else {
        seq->psongpos++;
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsepitchbend__FiP11SNDMIDICHANii);
#ifdef SKIP_ASM
void SNDI_midiparsepitchbend(int seqindex, SNDMIDICHAN* smc, int channel, int lsb)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    int msb = *seq->psongpos++;

    smc->bend = ((msb << 7) + lsb) / 128;
    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &sndms.smp[i];
        if (partial->seqindex == seqindex && partial->channel == channel) {
            SNDpitchbend(partial->shandle, smc->bend);
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiprocesstick__Fi);
#ifdef SKIP_ASM
// Runs the sequence's events that are due: peeks for the end of track first, then, once the delay has run out,
// parses events until one is followed by a delay or the sequence stops playing.
void SNDI_midiprocesstick(int seqindex)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    unsigned char delta;
    unsigned char status;
    unsigned char data;
    unsigned char* readpos;
    int hi;
    int channel;

    readpos = seq->psongpos;
    readpos++;
    seq->psongpos = readpos;
    seq->nextevent--;
    hi = *readpos & 0xF0;
    seq->psongpos = readpos + 1;
    data = readpos[1];
    seq->psongpos = readpos - 1;
    if (hi == 0xF0 && data == 0x2F) {
        if (SNDI_midiseqover(seqindex)) {
            SNDseqstop(seq->seqhandle);
        }
        return;
    }
    if (seq->nextevent != 0) {
        return;
    }
    for (;;) {
        SNDMIDICHAN* smc;
        delta = *seq->psongpos++;
        status = *seq->psongpos++;
        data = *seq->psongpos++;
        hi = status & 0xF0;
        channel = status & 0xF;
        smc = &seq->smc[channel];
        switch (hi) {
        case 0x90:
            SNDI_midiparsenoteon(seqindex, smc, channel, data);
            break;
        case 0x80:
            SNDI_midiparsenoteoff(seqindex, channel, data);
            break;
        case 0xB0:
            SNDI_midiparsecontrol(seqindex, smc, channel, data);
            break;
        case 0xE0:
            SNDI_midiparsepitchbend(seqindex, smc, channel, data);
            break;
        case 0xC0:
            smc->patch = data;
            break;
        case 0xF0:
            if (data == 0x2F) {
                if (SNDI_midiseqover(seqindex)) {
                    SNDseqstop(seq->seqhandle);
                } else {
                    delta = 1;
                    seq->psongpos -= 3;
                    seq->nextevent++;
                }
            }
            break;
        }
        if (delta != 0) {
            break;
        }
        if (seq->status != 3) {
            break;
        }
    }
    seq->nextevent = delta;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiserver__Fv);
#ifdef SKIP_ASM
void SNDI_midiserver(void)
{
    for (int i = 0; i < 16; i++) {
        SNDSEQINSTANCE* seq = &sndms.ssi[i];
        if (seq->status == 3) {
            if (seq->fadepertick != 0 && SNDI_midiupdatefade(i)) {
                continue;
            }
            unsigned int tick = seq->servertick * seq->tempo / 100;
            seq->servertick++;
            while (tick >= seq->miditick && seq->status == 3) {
                SNDI_midiprocesstick(i);
                seq->miditick++;
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidiinit);
#ifdef SKIP_ASM
int SNDmidiinit(void)
{
    SNDSYS_entercritical();
    for (int i = 0; i < 24; i++) {
        SNDMIDIPARTIAL* partial = &sndms.smp[i];
        partial->channel = -1;
        partial->key = 0;
        partial->velocity = 0;
        partial->shandle = -1;
    }
    for (int j = 0; j < 16; j++) {
        SNDSEQINSTANCE* seq = &sndms.ssi[j];
        seq->seqhandle = -1;
        seq->status = 0;
    }
    SNDSYS_add100hzclient(SNDI_midiserver);
    sndgs.midirestore = SNDmidirestore;
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidirestore);
#ifdef SKIP_ASM
int SNDmidirestore(void)
{
    SNDSYS_entercritical();
    SNDmidistopall();
    SNDSYS_remove100hzclient(SNDI_midiserver);
    sndgs.midirestore = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDmidistopall);
#ifdef SKIP_ASM
int SNDmidistopall(void)
{
    SNDSYS_entercritical();
    for (int i = 0; i < 16; i++) {
        SNDseqstop(sndms.ssi[i].seqhandle);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDseqstop);
#ifdef SKIP_ASM
int SNDseqstop(int handle)
{
    int index = SNDI_midigetseqindex(handle);
    SNDSEQINSTANCE* seq;

    if (index < 0) {
        return index;
    }
    seq = &sndms.ssi[index];
    if (seq->status != 0) {
        for (int i = 0; i < 24; i++) {
            SNDMIDIPARTIAL* partial = &sndms.smp[i];
            if (partial->seqindex == index) {
                if (partial->shandle >= 0) {
                    SNDstop(partial->shandle);
                }
                partial->channel = -1;
                partial->key = 0;
                partial->velocity = 0;
                partial->shandle = -1;
            }
        }
        seq->seqhandle = -1;
        seq->status = 2;
        return 0;
    }
    return -1;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "snd_internal.h"

int lastpartial = 0;
SNDMIDISTATE sndms = { { { 0 } } };
