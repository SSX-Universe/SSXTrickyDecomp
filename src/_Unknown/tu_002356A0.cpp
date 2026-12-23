#include "common.h"

#ifdef SKIP_ASM
#include "_Unknown/tu_002307F0.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"

extern float gRiderHearingRadius; // a radius
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", PurgeScriptSpeech__8cBXAudio);
#ifdef SKIP_ASM
// Stops the speech and frees its queue.
void cBXAudio::PurgeScriptSpeech()
{
    if (Unknown6E64) {
        ClearAndPurge(1);
        Unknown6E64 = 0;
        delete Unknown7DD4;
        Unknown7DD4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", QueueScriptLine__8cBXAudioi);
#ifdef SKIP_ASM
// Queues a line for no rider; the numbers below 1000 are sounds.
void cBXAudio::QueueScriptLine(int line)
{
    if (line < 1000) {
        return;
    }
    SayScriptLine(this, 0, line, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", IsScriptLineReady__8cBXAudio);
#ifdef SKIP_ASM
bool cBXAudio::IsScriptLineReady()
{
    if (!Unknown6E64) {
        return 1;
    }
    int handle = SPEECH_GetStreamHandle(1);
    if (!STREAM_Requests(handle)) {
        return 1;
    }
    return STREAM_IsBufferFilled(handle, 500);
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", func_00235778__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00235778(int)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", PlayScriptEvent__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// Plays what a rider says or does: below 128 a sound of bank 7, below 256 one of two music events, from 1000 on a line
// of speech. When there is a speech queue, the lines waiting in it are given the rider's position and started.
void cBXAudio::PlayScriptEvent(cBoarder* rider, int event)
{
    if (!Unknown7DD0) {
        return;
    }
    if (event < 1000) {
        if (event < 0x80) {
            SFX_Begin(7, event);
            OPTS_Viewport(GetClosestCamera(rider));
            OPTS_VolControl(GetCurrAppliedVolumePtr(3));
            OPTS_Radius(gRiderHearingRadius, -1.0f);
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
        SayScriptLine(this, rider, event, 0);
    } else if (Unknown7DD4->Head != Unknown7DD4->Tail) {
        int handle = Pop(Unknown7DD4);
        while (handle != -2) {
            if (handle >= 0) {
                BANKMONITOR_GetHandle(handle, MONITOR_STREAM)->mPosition = &rider->Unknown140;
                STREAM_ReleaseHold(SPEECH_GetStreamHandle(1), handle);
            }
            handle = Pop(Unknown7DD4);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", StopAISpeech__8cBXAudio);
#ifdef SKIP_ASM
// Stops the rider's sound and the speech.
void cBXAudio::StopAISpeech()
{
    BANKMONITOR_StopHandle(Unknown6E08, 0.0f, MONITOR_BANK);
    ClearAndPurge(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002356A0", SayScriptLine__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// Starts a line of speech at a rider, or at the first one when the line is queued without a rider.
void SayScriptLine(cBXAudio* audio, cBoarder* rider, int line, int queue)
{
    if (line < 1000) {
        return;
    }
    func_0022FD00(line);
    t4vect* position = 0;
    if (rider) {
        position = &rider->Unknown140;
    } else if (queue) {
        position = &cAppMan::TheAppMan->Unknown730->getRider(0)->Unknown140;
    }
    if (queue) {
        audio->func_00228BB0(1, -1);
        audio->Unknown7DD8 = 0;
        audio->SPEECH_SetRequest(1, position, StoreScriptHandle, 0, 1500.0f);
        if (!audio->Unknown7DD8) {
            Push(audio->Unknown7DD4, -1);
        }
        Push(audio->Unknown7DD4, -2);
        audio->func_00228BB0(1, 0);
    } else {
        audio->SPEECH_SetRequest(1, position, 0, 0, 1500.0f);
    }
}
#endif
