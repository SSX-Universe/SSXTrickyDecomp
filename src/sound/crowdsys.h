#ifndef SOUND_CROWDSYS_H
#define SOUND_CROWDSYS_H

#include "common.h"
#include "sound/soundsys.h"

// The crowd sound system, a base of cController (the chain of the classes between cSoundSys and it is not
// modelled yet). Only what decompiled code uses is declared.
class cCrowdSys : public cSoundSys {
public:
    ~cCrowdSys();
};

#endif /* SOUND_CROWDSYS_H */
