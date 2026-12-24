#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "sound/bankmanager.h"
#include "sound/midisys.h"
#include "ai/boarder.h"
#endif
#include "filesys_internal.h"
#include "realmem.h"
#include "snd.h"
#include "stdio.h"
#include "string.h"
#include "snd2.h"
#include "sound/controller.h"
#include "sound/sndplayopts.h"

INCLUDE_RODATA("sound/midisys", D_0039FD60);

INCLUDE_ASM("sound/midisys", __8cMidiSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMidiSys::cMidiSys(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cBankSys(MaxBanks, audioMode)
{
    SNDmidiinit();
    mMidiBank = new ("MIDIBANKS", 0) tMidiBank[MAX_OPTS_LEVELS];
    gpMidiSys = this;
}
#endif

INCLUDE_ASM("sound/midisys", _$_8cMidiSys);
#ifdef SKIP_ASM
cMidiSys::~cMidiSys()
{
    if (mMidiBank) {
        delete[] mMidiBank;
    }
    gpMidiSys = 0;
    SNDmidirestore();
}
#endif

INCLUDE_ASM("sound/midisys", MIDI_Open__8cMidiSysiPc);
#ifdef SKIP_ASM
void cMidiSys::MIDI_Open(int bank, char* midiData)
{
    OPTS_Open();
    mMidiBank[mInst].mBank = bank;
    mMidiBank[mInst].mData = midiData;
}
#endif

INCLUDE_ASM("sound/midisys", MIDI_Play__8cMidiSys);
#ifdef SKIP_ASM
// Plays the level's MIDI file, tracks it, and queues its echoes.
int cMidiSys::MIDI_Play()
{
    int baseVol = OPTS_GetVol();
    if (OPTS_GetPos()) {
        OPTS_Vol(0);
    } else if (OPTS_GetVolControl()) {
        OPTS_ScaleVol(*OPTS_GetVolControl());
    }
    int inst = mInst;
    int handle = -1;
    int bank = BANK_Handle(mMidiBank[inst].mBank);
    if (OPTS_GetRadius() == 0.0f && bank >= 0) {
        char* midiData = static_cast<char*>(mMidiBank[inst].mData);
        SNDSYS_entercritical();
        handle = SNDMIDI_play(OPTS_Current(), midiData, bank, -1);
        SNDSYS_leavecritical();
    }
    cBankMonitorInstance* monitor = BANKMONITOR_Create(handle, baseVol, MONITOR_MIDI);
    if (monitor) {
        monitor->SetMIDI(static_cast<char*>(mMidiBank[inst].mData), bank);
    }
    cDelayOpts* delay = OPTS_GetDelay();
    if (delay->mCount > 0) {
        int delayTime = 0;
        int vol = baseVol * delay->mLevel / 100;
        while (delay->mCount > 0) {
            delay->mCount--;
            delayTime += delay->mTime;
            vol = vol * delay->mFeedback / 100;
            if (vol > 0x7F) {
                vol = 0x7F;
            }
            if (vol < 0) {
                vol = 0;
            }
            if (vol == 0) {
                break;
            }
            MONITOR_Create(delayTime, static_cast<tMonitorCallback>(&cMidiSys::EchoCallback), OPTS_GetVolControl(),
                           mMidiBank[inst].mBank, reinterpret_cast<int>(mMidiBank[inst].mData), vol, 0);
        }
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/midisys", EchoCallback__8cMidiSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMidiSys::EchoCallback(cMonitorInstance* instance)
{
    gpMidiSys->MIDI_Open(instance->mData1, reinterpret_cast<char*>(instance->mData2));
    gpMidiSys->OPTS_VolControl(static_cast<float*>(instance->mPtr));
    gpMidiSys->OPTS_Vol(instance->mData3);
    gpMidiSys->MIDI_Play();
    return 1;
}
#endif

INCLUDE_ASM("sound/midisys", _GLOBAL_$I$__8cMidiSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_RODATA("sound/midisys", D_0039FD80);

INCLUDE_RODATA("sound/midisys", _vt$8cMidiSys);

INCLUDE_ASM("sound/midisys", __tf8cMidiSys);

INCLUDE_ASM("sound/midisys", func_00222958__FPv);
