#ifndef SOUND_BANKSYS_H
#define SOUND_BANKSYS_H

// The inline functions have out-of-line copies in sound/banksys (#pragma implementation in the .cpp).
#pragma interface

#include "common.h"
#include "sound/bankmanager.h"

// Picks the sound bank and patch per play-options level. Tricky's chain has it between cBankManager and cMidiSys,
// with the vtable pointer at 0x4 like every class of the chain. Only the members used by decompiled code are
// declared.
class cBankSys : public cBankManager {
public:
    cBankSys(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cBankSys();
    // Slot 12, the one new virtual (SSX 3's name; its body is SFX_Begin then SFX_End): opens a level of play options
    // for the bank's patch and plays it, returning the sound's handle.
    virtual int SFX_Play2D(int Bank, int Patch);
    int SFX_Play2DVol(int Bank, int Patch, int Vol); // SFX_Play2D at a volume (SSX 3's name)
    // Set the current level's bank and patch (SSX 3's names, like SFX_Begin's).
    void SFX_Bank(int Bank) { mBank[mInst] = Bank; }
    void SFX_Patch(int Patch) { mPatch[mInst] = Patch; }
    // Opens a level of play options, for a bank or a bank's patch.
    void SFX_Begin();
    void SFX_Begin(int Bank);
    void SFX_Begin(int Bank, int Patch);
    // Plays the current play-options level's patch and closes the level (SSX 3's name).
    int SFX_End();
    // The monitor callback of a delayed 2D sound: patch mData2 of bank mData1 at volume mData3 under the volume control
    // in mPtr (SSX 3's name).
    int Play2DCallback(cMonitorInstance* Inst);

    /* 0xA40 */ int* mBank; // the bank of each play-options level ("mBank" is its allocation tag)
    /* 0xA44 */ int* mPatch; // the patch of each level
};

inline void cBankSys::SFX_Begin()
{
    OPTS_Open();
}

inline void cBankSys::SFX_Begin(int Bank)
{
    OPTS_Open();
    mBank[mInst] = Bank;
}

inline void cBankSys::SFX_Begin(int Bank, int Patch)
{
    OPTS_Open();
    mBank[mInst] = Bank;
    mPatch[mInst] = Patch;
}

// The one cBankSys, set by its constructor.
extern cBankSys* D_00342C48;

#endif /* SOUND_BANKSYS_H */
