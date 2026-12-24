#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/smidplay", SNDMIDI_play);
#ifdef SKIP_ASM
// Starts a MIDI sequence in a free slot; returns its handle, or SNDERR_NONEFREE when every slot is busy. The data may
// start with an 8-byte "MD" header or a 4-byte "MIDx" one.
int SNDMIDI_play(SNDPLAYOPTS* opts, const char* data, int bank, int drumbank)
{
    int result = SNDERR_NONEFREE;
    int i;

    if (*reinterpret_cast<const short*>(data) == 0x444D) { // "MD"
        data += 8;
    } else if (*reinterpret_cast<const int*>(data) == 0x7844494D) { // "MIDx"
        data += 4;
    }
    sndms.lasthandle += 32; // the low 5 bits are the slot
    if (sndms.lasthandle < 0) {
        sndms.lasthandle = 0;
    }
    for (i = 0; i < MIDI_NUMSEQS; i++) {
        SNDSEQINSTANCE* seq = &sndms.ssi[i];
        if (seq->seqhandle < 0) {
            seq->miditick = 0;
            seq->servertick = 0;
            seq->tempo = (opts->tempomult * 100) >> 12;
            seq->seqhandle = sndms.lasthandle | i;
            seq->psongpos = reinterpret_cast<unsigned char*>(const_cast<char*>(data));
            seq->bhandle = bank;
            seq->drumbhandle = drumbank;
            seq->numrepeats = 255;
            seq->nextevent = 1;
            seq->fadepertick = 0;
            seq->prepeatpos = 0;
            seq->progvol = opts->vol << 16;
            seq->status = SEQSTATUS_PLAYING;
            seq->azimuth = opts->azimuth;
            seq->pitchmult = opts->pitchmult;
            for (int j = 0; j < MIDI_NUMCHANNELS; j++) {
                SNDMIDICHAN* smc = &seq->smc[j];
                smc->azimuth10 = 0;
                smc->vol = 127;
                smc->bend = 64;
                smc->patch = -1;
            }
            result = seq->seqhandle;
            break;
        }
    }
    return result;
}
#endif
