#include "common.h"
#include "sound/speechsys.h"

INCLUDE_ASM("_Unknown/tu_00227B00", findSpeechBank__Fi);
#ifdef SKIP_ASM
// The library's request is the address of the sample's record. Nothing plays while a channel is being played out.
int findSpeechBank(int request)
{
    if (gPlayingOutSpeech) {
        return -1;
    }
    return gpSpeechSys->SPEECH_FindBank(reinterpret_cast<tSpeechSample*>(request));
}
#endif
