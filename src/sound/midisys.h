#ifndef SOUND_MIDISYS_H
#define SOUND_MIDISYS_H

#include "common.h"
#include "sound/banksys.h"

// The MIDI bank system (sound/midisys.cpp in SSX 3's July 17 build). Only the members used by decompiled code are
// declared.
class cMidiSys : public cBankSys {
public:
    cMidiSys(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cMidiSys();

    /* 0xA48 */ char* Unknown0A48; // a 0x20-byte new[] buffer ("MIDIBANKS")
};

// The MIDI system, set by its constructor and cleared by its destructor.
extern cMidiSys* D_00343124;

#endif /* SOUND_MIDISYS_H */
