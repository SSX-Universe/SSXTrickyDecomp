#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"

INCLUDE_ASM("_Unknown/tu_00108310", gainFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::gainFocus(int previous)
{
    AirPredictor.func_00123B10();
    cBoarder* rider = this;
    rider->Unknown1E4 = 0x1A;
    rider->Unknown1E8 = 0;
    rider->Unknown1EC = 0;
    gpBXAudio->func_002174F8(rider, rider->Unknown428 == CS_NaturalAir);
}
#endif

INCLUDE_ASM("_Unknown/tu_00108310", loseFocus__10cAirMotioni);
#ifdef SKIP_ASM
void cAirMotion::loseFocus(int next)
{
    cBoarder* rider = this;
    rider->Unknown13C = 0;
    rider->Unknown138 = 0.0f;
}
#endif
