#include "common.h"
#include "sound/speechevents.h"
#include "spch_internal.h"
#include "string.h"

// The events of the speech library's banks, one function each. This looks like the output of EA's speech tool: the
// functions differ only in the event's key (the bank in the upper half, the event's number, counting up from function
// to function, in the lower) and in the number of parameters.

// Descriptive name: starts an event: its key, and every parameter 0. The functions below repeat it 85 times.
#define BEGIN_SPEECH_EVENT(key) \
    int event[20]; \
    memset(event, 0, sizeof(event)); \
    event[0] = key

INCLUDE_ASM("sound/speechevents", addTrickNameEvent__FRCiT0T0T0T0iiT0);
#ifdef SKIP_ASM
int addTrickNameEvent(const int& spin, const int& rail, const int& flip, const int& offAxisFlip,
    const int& flipCount, int grabLine, int specialLine, const int& side)
{
    BEGIN_SPEECH_EVENT(0x100200F);
    event[1] = spin;
    event[2] = rail;
    event[3] = flip;
    event[4] = offAxisFlip;
    event[5] = flipCount;
    event[6] = grabLine;
    event[7] = specialLine;
    event[8] = side;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLateGrabEvent__Fi);
#ifdef SKIP_ASM
int addLateGrabEvent(int line)
{
    BEGIN_SPEECH_EVENT(0x1002010);
    event[1] = line;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addSweetTakeoffEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addSweetTakeoffEvent(const int& choice1, const int& choice2, const int& choice3)
{
    BEGIN_SPEECH_EVENT(0x1002012);
    event[1] = choice1;
    event[2] = choice2;
    event[3] = choice3;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLandEvent__FRCiT0T0T0);
#ifdef SKIP_ASM
int addLandEvent(const int& choice1, const int& choice2, const int& choice3, const int& choice4)
{
    BEGIN_SPEECH_EVENT(0x1002013);
    event[1] = choice1;
    event[2] = choice2;
    event[3] = choice3;
    event[4] = choice4;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRepeatedTrickEvent__Fv);
#ifdef SKIP_ASM
int addRepeatedTrickEvent()
{
    BEGIN_SPEECH_EVENT(0x100201A);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTrickRemarkEvent__FRCiT0T0T0);
#ifdef SKIP_ASM
int addTrickRemarkEvent(const int& choice1, const int& choice2, const int& choice3, const int& choice4)
{
    BEGIN_SPEECH_EVENT(0x100201C);
    event[1] = choice1;
    event[2] = choice2;
    event[3] = choice3;
    event[4] = choice4;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addGoEvent__Fv);
#ifdef SKIP_ASM
int addGoEvent()
{
    BEGIN_SPEECH_EVENT(0x100201E);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRoundEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addRoundEvent(const int& eventKind, const int& kind, const int& round)
{
    BEGIN_SPEECH_EVENT(0x100201F);
    event[1] = eventKind;
    event[2] = kind;
    event[3] = round;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addFirstRoundEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addFirstRoundEvent(const int& eventKind, const int& track, const int& kind)
{
    BEGIN_SPEECH_EVENT(0x1002020);
    event[1] = eventKind;
    event[2] = track;
    event[3] = kind;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPassEvent__Fv);
#ifdef SKIP_ASM
int addPassEvent()
{
    BEGIN_SPEECH_EVENT(0x100202A);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPositioningEvent__FRCi);
#ifdef SKIP_ASM
int addPositioningEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x100202B);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPunchEvent__Fv);
#ifdef SKIP_ASM
int addPunchEvent()
{
    BEGIN_SPEECH_EVENT(0x100202C);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRideApproachEvent__FRCi);
#ifdef SKIP_ASM
int addRideApproachEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x100202D);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addWipeoutEvent__FRCi);
#ifdef SKIP_ASM
int addWipeoutEvent(const int& rank)
{
    BEGIN_SPEECH_EVENT(0x100202E);
    event[1] = rank;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addSlowEvent__Fv);
#ifdef SKIP_ASM
int addSlowEvent()
{
    BEGIN_SPEECH_EVENT(0x100202F);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBigJumpEvent__FRCi);
#ifdef SKIP_ASM
int addBigJumpEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x1002030);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addComboEvent__FRCi);
#ifdef SKIP_ASM
int addComboEvent(const int& size)
{
    BEGIN_SPEECH_EVENT(0x1002031);
    event[1] = size;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTurboDenyEvent__FRCi);
#ifdef SKIP_ASM
int addTurboDenyEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x1002033);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addCheckpointEvent__FRCiT0);
#ifdef SKIP_ASM
int addCheckpointEvent(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x1002034);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addCheckpointRecordEvent__Fv);
#ifdef SKIP_ASM
int addCheckpointRecordEvent()
{
    BEGIN_SPEECH_EVENT(0x1002035);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTenSecondsLeftEvent__Fv);
#ifdef SKIP_ASM
int addTenSecondsLeftEvent()
{
    BEGIN_SPEECH_EVENT(0x1002036);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTimeUpEvent__Fv);
#ifdef SKIP_ASM
int addTimeUpEvent()
{
    BEGIN_SPEECH_EVENT(0x1002037);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTurboUseEvent__FRCi);
#ifdef SKIP_ASM
int addTurboUseEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x1002046);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addSpeedBoostEvent__FRCi);
#ifdef SKIP_ASM
int addSpeedBoostEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x1002047);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTrickBoostEvent__FRCi);
#ifdef SKIP_ASM
int addTrickBoostEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x1002048);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRankingEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addRankingEvent(const int& player, const int& ranking, const int& size)
{
    BEGIN_SPEECH_EVENT(0x1002049);
    event[1] = player;
    event[2] = ranking;
    event[3] = size;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addEventIntroEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addEventIntroEvent(const int& eventKind, const int& track, const int& kind)
{
    BEGIN_SPEECH_EVENT(0x100204A);
    event[1] = eventKind;
    event[2] = track;
    event[3] = kind;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addCheckpointTimeAttackEvent__FRCi);
#ifdef SKIP_ASM
int addCheckpointTimeAttackEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x100204B);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addUberStartEvent__Fv);
#ifdef SKIP_ASM
int addUberStartEvent()
{
    BEGIN_SPEECH_EVENT(0x100204C);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addUberTrickEvent__Fv);
#ifdef SKIP_ASM
int addUberTrickEvent()
{
    BEGIN_SPEECH_EVENT(0x100204D);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addScoreLineEvent__FRCi);
#ifdef SKIP_ASM
int addScoreLineEvent(const int& score)
{
    BEGIN_SPEECH_EVENT(0x100204E);
    event[1] = score;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRiderAngryEvent__Fv);
#ifdef SKIP_ASM
int addRiderAngryEvent()
{
    BEGIN_SPEECH_EVENT(0x100204F);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addKnockdownEvent__FRCi);
#ifdef SKIP_ASM
int addKnockdownEvent(const int& relation)
{
    BEGIN_SPEECH_EVENT(0x1002050);
    event[1] = relation;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addShortcutStartEvent__FRCi);
#ifdef SKIP_ASM
int addShortcutStartEvent(const int& shortcut)
{
    BEGIN_SPEECH_EVENT(0x1002051);
    event[1] = shortcut;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addResetEvent__Fv);
#ifdef SKIP_ASM
int addResetEvent()
{
    BEGIN_SPEECH_EVENT(0x1002052);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addShortcutCompleteEvent__Fv);
#ifdef SKIP_ASM
int addShortcutCompleteEvent()
{
    BEGIN_SPEECH_EVENT(0x1002053);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addShowoffRemarkEvent__FRCi);
#ifdef SKIP_ASM
int addShowoffRemarkEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x1002054);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLandTrickAttackEvent__Fv);
#ifdef SKIP_ASM
int addLandTrickAttackEvent()
{
    BEGIN_SPEECH_EVENT(0x1002055);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPathBigJumpEvent__Fv);
#ifdef SKIP_ASM
int addPathBigJumpEvent()
{
    BEGIN_SPEECH_EVENT(0x1002056);
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRiderToRiderEvent__FRCiT0);
#ifdef SKIP_ASM
int addRiderToRiderEvent(const int& speaker, const int& listener)
{
    BEGIN_SPEECH_EVENT(0x300600F);
    event[1] = speaker;
    event[2] = listener;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addAngryPassingEvent__FRCiT0);
#ifdef SKIP_ASM
int addAngryPassingEvent(const int& speaker, const int& listener)
{
    BEGIN_SPEECH_EVENT(0x3006019);
    event[1] = speaker;
    event[2] = listener;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPassingEvent__FRCiT0);
#ifdef SKIP_ASM
int addPassingEvent(const int& speaker, const int& listener)
{
    BEGIN_SPEECH_EVENT(0x300601A);
    event[1] = speaker;
    event[2] = listener;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addAngryPassedEvent__FRCiT0);
#ifdef SKIP_ASM
int addAngryPassedEvent(const int& speaker, const int& listener)
{
    BEGIN_SPEECH_EVENT(0x300601B);
    event[1] = speaker;
    event[2] = listener;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPassedEvent__FRCiT0);
#ifdef SKIP_ASM
int addPassedEvent(const int& speaker, const int& listener)
{
    BEGIN_SPEECH_EVENT(0x300601C);
    event[1] = speaker;
    event[2] = listener;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F510__FRCiT0);
#ifdef SKIP_ASM
int func_0022F510(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x3006020);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F570__FRCiT0);
#ifdef SKIP_ASM
int func_0022F570(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x3006021);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBumpedEvent__FRCi);
#ifdef SKIP_ASM
int addBumpedEvent(const int& speaker)
{
    BEGIN_SPEECH_EVENT(0x3006022);
    event[1] = speaker;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addHurtEvent__FRCiT0);
#ifdef SKIP_ASM
int addHurtEvent(const int& speaker, const int& line)
{
    BEGIN_SPEECH_EVENT(0x3006023);
    event[1] = speaker;
    event[2] = line;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addHurtEvent2__FRCiT0);
#ifdef SKIP_ASM
int addHurtEvent2(const int& speaker, const int& line)
{
    BEGIN_SPEECH_EVENT(0x3006024);
    event[1] = speaker;
    event[2] = line;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNaturalAirEvent__FRCi);
#ifdef SKIP_ASM
int addNaturalAirEvent(const int& speaker)
{
    BEGIN_SPEECH_EVENT(0x3006025);
    event[1] = speaker;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLongJumpEvent__FRCi);
#ifdef SKIP_ASM
int addLongJumpEvent(const int& speaker)
{
    BEGIN_SPEECH_EVENT(0x3006026);
    event[1] = speaker;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addGoodReactionEvent__FRCi);
#ifdef SKIP_ASM
int addGoodReactionEvent(const int& speaker)
{
    BEGIN_SPEECH_EVENT(0x3006027);
    event[1] = speaker;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addGreatReactionEvent__FRCi);
#ifdef SKIP_ASM
int addGreatReactionEvent(const int& speaker)
{
    BEGIN_SPEECH_EVENT(0x3006028);
    event[1] = speaker;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBadReactionEvent__FRCi);
#ifdef SKIP_ASM
int addBadReactionEvent(const int& speaker)
{
    BEGIN_SPEECH_EVENT(0x300602B);
    event[1] = speaker;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F870__FRCiT0);
#ifdef SKIP_ASM
int func_0022F870(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x3006030);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F8D0__FRCiT0);
#ifdef SKIP_ASM
int func_0022F8D0(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x3006031);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F930__FRCiT0);
#ifdef SKIP_ASM
int func_0022F930(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x3006032);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F990__FRCi);
#ifdef SKIP_ASM
int func_0022F990(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x3006033);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F9E0__FRCi);
#ifdef SKIP_ASM
int func_0022F9E0(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x3006034);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBumpEvent__FRCiT0);
#ifdef SKIP_ASM
int addBumpEvent(const int& speaker, const int& line)
{
    BEGIN_SPEECH_EVENT(0x3006036);
    event[1] = speaker;
    event[2] = line;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FA90__FRCi);
#ifdef SKIP_ASM
int func_0022FA90(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x3006038);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FAE0__FRCi);
#ifdef SKIP_ASM
int func_0022FAE0(const int& choice)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8000;
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FB38__FRCiT0);
#ifdef SKIP_ASM
int func_0022FB38(const int& choice1, const int& choice2)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8001;
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FB90__FRCiT0);
#ifdef SKIP_ASM
int func_0022FB90(const int& choice1, const int& choice2)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8002;
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FBE8__FRCiT0T0);
#ifdef SKIP_ASM
int func_0022FBE8(const int& choice1, const int& choice2, const int& choice3)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8003;
    event[1] = choice1;
    event[2] = choice2;
    event[3] = choice3;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FC50__FRCi);
#ifdef SKIP_ASM
int func_0022FC50(const int& choice)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8004;
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FCA8__FRCiT0);
#ifdef SKIP_ASM
int func_0022FCA8(const int& choice1, const int& choice2)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8005;
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addScriptLineEvent__Fi);
#ifdef SKIP_ASM
int addScriptLineEvent(int line)
{
    BEGIN_SPEECH_EVENT(0x500A000);
    event[1] = line;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addChampionshipIntroEvent__FRCiT0);
#ifdef SKIP_ASM
int addChampionshipIntroEvent(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x4008000);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLocationEvent__FiRCi);
#ifdef SKIP_ASM
int addLocationEvent(int line, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008002);
    event[1] = line;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLocationMomentsEvent__FiRCi);
#ifdef SKIP_ASM
int addLocationMomentsEvent(int line, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008003);
    event[1] = line;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTransitionLocationEvent__FiRCi);
#ifdef SKIP_ASM
int addTransitionLocationEvent(int line, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008004);
    event[1] = line;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTransitionStagingAreaEvent__FiRCi);
#ifdef SKIP_ASM
int addTransitionStagingAreaEvent(int line, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008005);
    event[1] = line;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRelationsEvent__FRCiT0T0T0);
#ifdef SKIP_ASM
int addRelationsEvent(const int& track, const int& others, const int& speaker, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008006);
    event[1] = track;
    event[2] = others;
    event[3] = speaker;
    event[4] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRaceResultEvent__FRCiT0T0T0T0);
#ifdef SKIP_ASM
int addRaceResultEvent(const int& position, const int& beatenRecord, const int& language, const int& resultBits,
    const int& choice5)
{
    BEGIN_SPEECH_EVENT(0x4008007);
    event[1] = position;
    event[2] = beatenRecord;
    event[3] = language;
    event[4] = resultBits;
    event[5] = choice5;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRepeatWinEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addRepeatWinEvent(const int& choice1, const int& choice2, const int& choice3)
{
    BEGIN_SPEECH_EVENT(0x4008008);
    event[1] = choice1;
    event[2] = choice2;
    event[3] = choice3;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRaceMedalEvent__FRCiT0T0T0T0);
#ifdef SKIP_ASM
int addRaceMedalEvent(const int& medal, const int& choice2, const int& language, const int& resultBits,
                      const int& choice5)
{
    BEGIN_SPEECH_EVENT(0x4008009);
    event[1] = medal;
    event[2] = choice2;
    event[3] = language;
    event[4] = resultBits;
    event[5] = choice5;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTopAttackerEvent__FRCiT0);
#ifdef SKIP_ASM
int addTopAttackerEvent(const int& rider, const int& language)
{
    BEGIN_SPEECH_EVENT(0x400800A);
    event[1] = rider;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNewRecordEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addNewRecordEvent(const int& recordKind, const int& list, const int& language)
{
    BEGIN_SPEECH_EVENT(0x400800B);
    event[1] = recordKind;
    event[2] = list;
    event[3] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNextLevelEvent__FRCiT0T0T0);
#ifdef SKIP_ASM
int addNextLevelEvent(const int& choice1, const int& next, const int& language, const int& kind)
{
    BEGIN_SPEECH_EVENT(0x400800C);
    event[1] = choice1;
    event[2] = next;
    event[3] = language;
    event[4] = kind;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTrackUnlockedEvent__FRCiT0);
#ifdef SKIP_ASM
int addTrackUnlockedEvent(const int& track, const int& language)
{
    BEGIN_SPEECH_EVENT(0x400800D);
    event[1] = track;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addChampionshipWinEvent__FRCiT0);
#ifdef SKIP_ASM
int addChampionshipWinEvent(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x400800E);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLessonLineEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addLessonLineEvent(const int& line, const int& language, const int& choice3)
{
    BEGIN_SPEECH_EVENT(0x400800F);
    event[1] = line;
    event[2] = language;
    event[3] = choice3;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPlayerRankEvent__FRCiT0);
#ifdef SKIP_ASM
int addPlayerRankEvent(const int& rank, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008010);
    event[1] = rank;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addGameFinishEvent__FRCi);
#ifdef SKIP_ASM
int addGameFinishEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x4008011);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addFinalShowdownEvent__FRCi);
#ifdef SKIP_ASM
int addFinalShowdownEvent(const int& choice)
{
    BEGIN_SPEECH_EVENT(0x4008012);
    event[1] = choice;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addShowoffResultEvent__FRCiT0T0T0T0T0);
#ifdef SKIP_ASM
int addShowoffResultEvent(const int& medal, const int& choice2, const int& language, const int& resultBits,
    const int& choice5, const int& choice6)
{
    BEGIN_SPEECH_EVENT(0x4008013);
    event[1] = medal;
    event[2] = choice2;
    event[3] = language;
    event[4] = resultBits;
    event[5] = choice5;
    event[6] = choice6;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRaceFollowupEvent__FRCiT0);
#ifdef SKIP_ASM
int addRaceFollowupEvent(const int& choice1, const int& choice2)
{
    BEGIN_SPEECH_EVENT(0x4008014);
    event[1] = choice1;
    event[2] = choice2;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addSilenceEvent__FRCi);
#ifdef SKIP_ASM
int addSilenceEvent(const int& silence)
{
    BEGIN_SPEECH_EVENT(0x4008015);
    event[1] = silence;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTransitionStartgateEvent__FiRCi);
#ifdef SKIP_ASM
int addTransitionStartgateEvent(int line, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008016);
    event[1] = line;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addOpponentMoodEvent__FRCiT0);
#ifdef SKIP_ASM
int addOpponentMoodEvent(const int& mood, const int& language)
{
    BEGIN_SPEECH_EVENT(0x4008017);
    event[1] = mood;
    event[2] = language;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230720__Fi);
#ifdef SKIP_ASM
int func_00230720(int choice)
{
    switch (choice) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 0x20;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("sound/speechevents", getChoiceBit__Fi);
#ifdef SKIP_ASM
int getChoiceBit(int choice)
{
    switch (choice) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 8;
    default:
        return 0;
    }
}
#endif
