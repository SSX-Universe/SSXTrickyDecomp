#ifndef SOUND_MIDISYS_H
#define SOUND_MIDISYS_H

#include "common.h"
#include "sound/banksys.h"
#include "sound/monitor.h"

// The MIDI bank system (sound/midisys.cpp in SSX 3's July 17 build). Only the members used by decompiled code are
// declared.
class cMidiSys : public cBankSys {
public:
    cMidiSys(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cMidiSys();
    void MIDI_Open(int bank, char* data); // sets up a MIDI file to play on the bank (SSX 3's name)
    // A monitor callback: plays the sequence in the instance (bank in mData1, data in mData2) again at the volume in
    // mData3, SSX 3's cMidiSys::EchoCallback.
    int func_00222798(cMonitorInstance* instance);
    int MIDI_Play(); // plays it with the current play options (descriptive name, as in SSX 3)

    /* 0xA48 */ char* Unknown0A48; // a 0x20-byte new[] buffer ("MIDIBANKS")
};

// The MIDI system, set by its constructor and cleared by its destructor.
extern cMidiSys* D_00343124;

#endif /* SOUND_MIDISYS_H */
