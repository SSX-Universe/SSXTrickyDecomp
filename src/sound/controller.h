#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"
#include "sound/crowdsys.h"

// Only what decompiled code uses is declared.
class cController : public cCrowdSys {
public:
    cController(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode);
    ~cController();
    // Overrides of cMonitor's slot 4 and cBankMonitor's slot 7 (SSX 3's names).
    virtual void MONITOR_Update();
    virtual void BANKMONITOR_Update(float Time);
    // Updates the async loader, the crowd, the bank monitors, the music, the speech and the streams (SSX 3's name).
    void Update(float time);

    /* 0x382C */ int Unknown382C; // cleared by the constructor
};

#endif /* SOUND_CONTROLLER_H */
