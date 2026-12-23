#include "common.h"

#ifdef SKIP_ASM
#include "_Unknown/tu_002307F0.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"

extern float D_00343998; // a radius
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_002356A0__8cBXAudio);
#ifdef SKIP_ASM
// Stops the speech and frees its queue.
void cBXAudio::func_002356A0()
{
    if (Unknown6E64) {
        func_00228D10(1);
        Unknown6E64 = 0;
        delete Unknown7DD4;
        Unknown7DD4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_002356F0__8cBXAudioi);
#ifdef SKIP_ASM
// Queues a line for no rider; the numbers below 1000 are sounds.
void cBXAudio::func_002356F0(int line)
{
    if (line < 1000) {
        return;
    }
    func_00235BA8(this, 0, line, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_00235710__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_00235710()
{
    if (!Unknown6E64) {
        return 1;
    }
    int handle = func_00228E10(this, 1);
    if (!func_00229F60(handle)) {
        return 1;
    }
    return func_0022A048(this, handle, 500);
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_00235778__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00235778(int)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_00235780__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// Plays what a rider says or does: below 128 a sound of bank 7, below 256 one of two music events, from 1000 on a line
// of speech. When there is a speech queue, the lines waiting in it are given the rider's position and started.
void cBXAudio::func_00235780(cBoarder* rider, int event)
{
    if (!Unknown7DD0) {
        return;
    }
    if (event < 1000) {
        if (event < 0x80) {
            SFX_Begin(7, event);
            OPTS_Viewport(GetClosestCamera(rider));
            OPTS_VolControl(GetCurrAppliedVolumePtr(3));
            OPTS_Radius(D_00343998, -1.0f);
            OPTS_Position(&rider->Unknown140);
            Unknown6E08 = SFX_End();
        } else if (event < 0x100) {
            int musicEvent = event - 0x80;
            if (musicEvent == 0x50) {
                func_0021D9B0(rider);
            } else if (musicEvent == 0x51) {
                func_0021D680(rider);
            }
        }
    } else if (!Unknown6E64) {
        func_00235BA8(this, rider, event, 0);
    } else if (Unknown7DD4->Head != Unknown7DD4->Tail) {
        int handle = Pop(Unknown7DD4);
        while (handle != -2) {
            if (handle >= 0) {
                BANKMONITOR_GetHandle(handle, MONITOR_STREAM)->mPosition = &rider->Unknown140;
                func_0022A1E0(this, func_00228E10(this, 1), handle);
            }
            handle = Pop(Unknown7DD4);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_00235B70__8cBXAudio);
#ifdef SKIP_ASM
// Stops the rider's sound and the speech.
void cBXAudio::func_00235B70()
{
    BANKMONITOR_StopHandle(Unknown6E08, 0.0f, MONITOR_BANK);
    func_00228D10(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_00235BA8__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Starts a line of speech at a rider, or at the first one when the line is queued without a rider.
void func_00235BA8(cBXAudio* audio, cBoarder* rider, int line, int queue)
{
    if (line < 1000) {
        return;
    }
    func_0022FD00(line);
    t4vect* position = 0;
    if (rider) {
        position = &rider->Unknown140;
    } else if (queue) {
        position = &D_00337C58->Unknown730->func_001814A8(0)->Unknown140;
    }
    if (queue) {
        func_00228BB0(audio, 1, -1);
        audio->Unknown7DD8 = 0;
        func_00228BD8(audio, 1, position, func_00235530, 0, 1500.0f);
        if (!audio->Unknown7DD8) {
            Push(audio->Unknown7DD4, -1);
        }
        Push(audio->Unknown7DD4, -2);
        func_00228BB0(audio, 1, 0);
    } else {
        func_00228BD8(audio, 1, position, 0, 0, 1500.0f);
    }
}
#endif
