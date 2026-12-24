#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

#ifdef SKIP_ASM
// The MIDI events: the high half of the status byte.
#define MIDI_NOTEOFF 0x80
#define MIDI_NOTEON 0x90
#define MIDI_CONTROL 0xB0
#define MIDI_PROGRAM 0xC0
#define MIDI_PITCHBEND 0xE0
#define MIDI_META 0xF0
#define MIDIMETA_ENDOFTRACK 0x2F

// The controls that the player knows. The two for repeating are EA's own.
#define MIDICONTROL_VOLUME 7
#define MIDICONTROL_PAN 10
#define MIDICONTROL_REPEATSTART 20
#define MIDICONTROL_REPEATEND 30
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midigetseqindex__Fi);
#ifdef SKIP_ASM
// The slot of the sequence with this handle, the low 5 bits.
int SNDI_midigetseqindex(int handle)
{
    int index;

    if (handle < 0) {
        return SNDERR_BADPARAM;
    }
    index = handle & 31;
    if (index >= 16) {
        return SNDERR_BADPARAM;
    }
    if (sndms.ssi[index].seqhandle != handle) {
        return SNDERR_BADPARAM;
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiupdatefade__Fi);
#ifdef SKIP_ASM
// Steps a sequence's fade and applies the volume to its notes. Returns 1 if that stopped the sequence.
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
    for (int i = 0; i < MIDI_NUMPARTIALS; i++) {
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
// 1 once none of a sequence's notes sounds any more.
int SNDI_midiseqover(int seqindex)
{
    int over = 1;

    for (int i = 0; i < MIDI_NUMPARTIALS; i++) {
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
    int end = lastpartial + MIDI_NUMPARTIALS + 1;
    int found = 0;
    int i;
    int bank;
    int patch;

    for (i = ++lastpartial; i < end; i++) {
        lastpartial = i % MIDI_NUMPARTIALS;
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
// Releases a note.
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
    } while (i < MIDI_NUMPARTIALS);
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsecontrol__FiP11SNDMIDICHANii);
#ifdef SKIP_ASM
// Handles a control event: volume and pan, for the notes that are sounding too, and the start and end of a part to repeat.
void SNDI_midiparsecontrol(int seqindex, SNDMIDICHAN* smc, int channel, int control)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    int i;

    if (control == MIDICONTROL_REPEATSTART) {
        seq->prepeatpos = ++seq->psongpos;
    } else if (control == MIDICONTROL_REPEATEND) {
        if (seq->numrepeats >= 127) {
            seq->numrepeats = *seq->psongpos;
        }
        if (seq->numrepeats != 0) {
            seq->numrepeats--;
            seq->psongpos = seq->prepeatpos;
        } else {
            seq->psongpos++;
        }
    } else if (control == MIDICONTROL_VOLUME) {
        smc->vol = *seq->psongpos++;
        for (i = 0; i < MIDI_NUMPARTIALS; i++) {
            SNDMIDIPARTIAL* partial = &sndms.smp[i];
            if (partial->seqindex == seqindex && partial->channel == channel) {
                SNDvol(partial->shandle, static_cast<int>(smc->vol) * (seq->progvol >> 16) >> 7);
            }
        }
    } else if (control == MIDICONTROL_PAN) {
        smc->azimuth10 = SNDI_pantoazimuth(*seq->psongpos++) >> 6;
        for (i = 0; i < MIDI_NUMPARTIALS; i++) {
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
// Bends a channel's notes. The value is 14 bits, the low half first; the library uses the high 7.
void SNDI_midiparsepitchbend(int seqindex, SNDMIDICHAN* smc, int channel, int lsb)
{
    SNDSEQINSTANCE* seq = &sndms.ssi[seqindex];
    int msb = *seq->psongpos++;

    smc->bend = ((msb << 7) + lsb) / 128;
    for (int i = 0; i < MIDI_NUMPARTIALS; i++) {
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
    if (hi == MIDI_META && data == MIDIMETA_ENDOFTRACK) {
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
        case MIDI_NOTEON:
            SNDI_midiparsenoteon(seqindex, smc, channel, data);
            break;
        case MIDI_NOTEOFF:
            SNDI_midiparsenoteoff(seqindex, channel, data);
            break;
        case MIDI_CONTROL:
            SNDI_midiparsecontrol(seqindex, smc, channel, data);
            break;
        case MIDI_PITCHBEND:
            SNDI_midiparsepitchbend(seqindex, smc, channel, data);
            break;
        case MIDI_PROGRAM:
            smc->patch = data;
            break;
        case MIDI_META:
            if (data == MIDIMETA_ENDOFTRACK) {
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
        if (seq->status != SEQSTATUS_PLAYING) {
            break;
        }
    }
    seq->nextevent = delta;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiserver__Fv);
#ifdef SKIP_ASM
// The 100 Hz client: steps every playing sequence as far as its tempo says.
void SNDI_midiserver(void)
{
    for (int i = 0; i < MIDI_NUMSEQS; i++) {
        SNDSEQINSTANCE* seq = &sndms.ssi[i];
        if (seq->status == SEQSTATUS_PLAYING) {
            if (seq->fadepertick != 0 && SNDI_midiupdatefade(i)) {
                continue;
            }
            unsigned int tick = seq->servertick * seq->tempo / 100;
            seq->servertick++;
            while (tick >= seq->miditick && seq->status == SEQSTATUS_PLAYING) {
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
    for (int i = 0; i < MIDI_NUMPARTIALS; i++) {
        SNDMIDIPARTIAL* partial = &sndms.smp[i];
        partial->channel = -1;
        partial->key = 0;
        partial->velocity = 0;
        partial->shandle = -1;
    }
    for (int j = 0; j < MIDI_NUMSEQS; j++) {
        SNDSEQINSTANCE* seq = &sndms.ssi[j];
        seq->seqhandle = -1;
        seq->status = SEQSTATUS_FREE;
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
// Stops every sequence.
int SNDmidistopall(void)
{
    SNDSYS_entercritical();
    for (int i = 0; i < MIDI_NUMSEQS; i++) {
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
    if (seq->status != SEQSTATUS_FREE) {
        for (int i = 0; i < MIDI_NUMPARTIALS; i++) {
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
        seq->status = SEQSTATUS_STOPPED;
        return 0;
    }
    return -1;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "snd_internal.h"

int lastpartial = 0;
SNDMIDISTATE sndms = { { { 0 } } };
