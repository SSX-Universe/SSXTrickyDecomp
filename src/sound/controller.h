#ifndef SOUND_CONTROLLER_H
#define SOUND_CONTROLLER_H

#include "common.h"
#include "sound/crowdsys.h"

// Only what decompiled code uses is declared.
class cController : public cCrowdSys {
public:
    cController(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
    ~cController();
    // Overrides of cMonitor's slot 4 and cBankMonitor's slot 7 (SSX 3's names).
    virtual void MONITOR_Update();
    virtual void BANKMONITOR_Update(float Time);
    void func_0021EB70(float time); // updates every part of the sound system (unnamed)
};

#endif /* SOUND_CONTROLLER_H */
