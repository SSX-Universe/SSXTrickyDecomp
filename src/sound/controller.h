#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"
#include "sound/crowdsys.h"

// Only what decompiled code uses is declared.
class cController : public cCrowdSys {
public:
    cController(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
    ~cController();
};

#endif /* SOUND_CONTROLLER_H */
