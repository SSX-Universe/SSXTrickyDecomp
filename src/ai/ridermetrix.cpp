#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/lessonman.h"
#include "ui/resultsoverlay.h"
#include "main/game.h"
#include <stdio.h>
#include "string.h"
#include "replay/replay.h"

#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

struct tARGB;
#include "math/eamath.h"
#include "ui/hudoverlay.h"
#include "sound/ssxSpeech.h"

#endif

INCLUDE_RODATA("ai/ridermetrix", D_00370180);

#include "ai/ridermetrix_data.inc"

INCLUDE_ASM("ai/ridermetrix", gGenTrickName__FPcPC13tTrickNameDef);
#ifdef SKIP_ASM
// Builds a trick's display name from the string of each of its parts.
void gGenTrickName(char* destBuf, const tTrickNameDef* name)
{
    sprintf(destBuf, "%s%s%s%s%s%s%s%s%s%s%s%s%s%s", gStrTrickNameRail[name->rail], gStrTrickNameRailspin[name->railSpin],
            gStrTrickNameTakeoff[name->takeoff], gStrTrickNameOrient[name->orient], gStrTrickNameSpin[name->spin], gStrTrickNameReps[name->reps],
            gStrTrickNameFlip[name->flip], gStrTrickNameSpecial[name->special], gStrTrickNamePostspin[name->postSpin], gStrTrickNameGrab[name->grab],
            gStrTrickNameTolate[name->toLate], gStrTrickNameGrab[name->lateGrab], gStrTrickNameLand[name->land], gStrTrickNameMonster[name->monster]);
}
#endif

INCLUDE_ASM("ai/ridermetrix", __12cRiderMetrix);
#ifdef SKIP_ASM
cRiderMetrix::cRiderMetrix()
{
    Rider = 0;
    reset();
    evReset();
}
#endif

INCLUDE_ASM("ai/ridermetrix", getCurTrickPower__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::getCurTrickPower()
{
    float value = Score * 0.6786545f;
    return value < 0.0f ? 0.0f : value;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getCurTrickPointsWithMult__12cRiderMetrix);
#ifdef SKIP_ASM
int cRiderMetrix::getCurTrickPointsWithMult()
{
    float value = Multiplier * Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = EA::Math::floatToInt(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getCurTrickPoints__12cRiderMetrix);
#ifdef SKIP_ASM
int cRiderMetrix::getCurTrickPoints()
{
    float value = Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = EA::Math::floatToInt(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getShownTrickName__12cRiderMetrixPi);
#ifdef SKIP_ASM
char* cRiderMetrix::getShownTrickName(int* flag)
{
    *flag = 0;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < kNumScoreEvents; i++, event++) {
        int type = event->Type;
        *flag = type == kHFX_RepeatTrickName;
        if (*flag || type == kHFX_TrickName) {
            return LastTrickName;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getTrickGrade__12cRiderMetrix);
#ifdef SKIP_ASM
// Grades the run's points from 0 (best) to 5 by the thresholds of the rider's roster entry.
int cRiderMetrix::getTrickGrade()
{
    int points = getCurTrickPointsWithMult();
    int step = Rider->Entry->Rank;
    if (step == 0 && points >= 50000) {
        return 0;
    }
    if (step == 1 && points >= 48000) {
        return 0;
    }
    if (step == 2 && points >= 46000) {
        return 0;
    }
    if (step == 3 && points >= 44000) {
        return 0;
    }
    if (step == 4 && points >= 42000) {
        return 0;
    }
    if (step == 5 && points >= 40000) {
        return 0;
    }
    if (step == 6 && points >= 38000) {
        return 0;
    }
    if (step == 7 && points >= 36000) {
        return 0;
    }
    if (step == 8 && points >= 34000) {
        return 0;
    }
    if (step == 9 && points >= 32000) {
        return 0;
    }
    if (step == 0 && points >= 40000) {
        return 1;
    }
    if (step == 1 && points >= 38000) {
        return 1;
    }
    if (step == 2 && points >= 36000) {
        return 1;
    }
    if (step == 3 && points >= 34000) {
        return 1;
    }
    if (step == 4 && points >= 32000) {
        return 1;
    }
    if (step == 5 && points >= 30000) {
        return 1;
    }
    if (step == 6 && points >= 28000) {
        return 1;
    }
    if (step == 7 && points >= 26000) {
        return 1;
    }
    if (step == 8 && points >= 24000) {
        return 1;
    }
    if (step == 9 && points >= 22000) {
        return 1;
    }
    if (step == 0 && points >= 30000) {
        return 2;
    }
    if (step == 1 && points >= 28000) {
        return 2;
    }
    if (step == 2 && points >= 36000) {
        return 2;
    }
    if (step == 3 && points >= 24000) {
        return 2;
    }
    if (step == 4 && points >= 22000) {
        return 2;
    }
    if (step == 5 && points >= 20000) {
        return 2;
    }
    if (step == 6 && points >= 18000) {
        return 2;
    }
    if (step == 7 && points >= 16000) {
        return 2;
    }
    if (step == 8 && points >= 14000) {
        return 2;
    }
    if (step == 9 && points >= 12000) {
        return 2;
    }
    if (step == 0 && points >= 20000) {
        return 3;
    }
    if (step == 1 && points >= 18000) {
        return 3;
    }
    if (step == 2 && points >= 16000) {
        return 3;
    }
    if (step == 3 && points >= 14000) {
        return 3;
    }
    if (step == 4 && points >= 12000) {
        return 3;
    }
    if (step == 5 && points >= 10000) {
        return 3;
    }
    if (step == 6 && points >= 8000) {
        return 3;
    }
    if (step == 7 && points >= 6000) {
        return 3;
    }
    if (step == 8 && points >= 4000) {
        return 3;
    }
    if (step == 9 && points >= 2000) {
        return 3;
    }
    if (step == 0 && points >= 0) {
        return 4;
    }
    if (step == 1 && points >= 0) {
        return 4;
    }
    if (step == 2 && points >= 0) {
        return 4;
    }
    if (step == 3 && points >= 0) {
        return 4;
    }
    if (step == 4 && points >= 0) {
        return 4;
    }
    if (step == 5 && points >= 0) {
        return 4;
    }
    if (step == 6 && points >= 0) {
        return 4;
    }
    if (step == 7 && points >= 0) {
        return 4;
    }
    if (step == 8 && points >= 0) {
        return 4;
    }
    if (step == 9 && points >= 0) {
        return 4;
    }
    return 5;
}
#endif

INCLUDE_ASM("ai/ridermetrix", reset__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::reset()
{
    MEM_fill(&Totals, 0, sizeof(Totals));
    Totals.BestTrickPoints = -1;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < kNumScoreEvents; i++) {
        event->Type = kHFX_None;
        event++;
    }
    MEM_fill(RecentTricks, 0, sizeof(RecentTricks));
    Unknown0C = 0;
    NextRecentTrick = 0;
    CurGrabPowerPerTick = Multiplier = 1.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evReset__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::evReset()
{
    int points = getCurTrickPointsWithMult();
    if (points > 0) {
        addHUDfx(kHFX_LosePoints, points, 0, 1.5f);
    }
    resetCurTrick();
    Totals.Unknown80 = 0;
    Totals.NumResets++;
    return -0.11997082f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evAddPoints__12cRiderMetrixi);
#ifdef SKIP_ASM
float cRiderMetrix::evAddPoints(int points)
{
    Totals.AwardPoints += points;
    addHUDfx(kHFX_AwardPoints, points, 0, 2.5f);
    if (points == 500) {
        Totals.Awards500++;
    }
    if (points == 2000) {
        Totals.Awards2000++;
    }
    if (points == 5000) {
        Totals.Awards5000++;
    }
    return 0.04001183f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addTimeBonus__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::addTimeBonus(float arg)
{
    addHUDfx(kHFX_TimeBonus, EA::Math::floatToInt(arg), 0, 2.5f);
    if (EA::Math::floatToInt(arg) == 1) {
        Totals.Unknown30++;
    }
    if (EA::Math::floatToInt(arg) == 5) {
        Totals.Unknown34++;
    }
    if (EA::Math::floatToInt(arg) == 10) {
        Totals.Unknown38++;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00155C60__12cRiderMetrixif);
#ifdef SKIP_ASM
void cRiderMetrix::func_00155C60(int flag, float value)
{
    if (flag) {
        addHUDfx(kHFX_CheckpointTime, EA::Math::floatToInt(value), 0, 2.5f);
    } else {
        addHUDfx(kHFX_CheckpointLead, EA::Math::floatToInt(-value), 0, 5.0f);
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", showLapsLeft__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::showLapsLeft(int value)
{
    if (value >= 2) {
        addHUDfx(kHFX_LapsLeft, value, 0, 2.5f);
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00155CC8__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::func_00155CC8()
{
}
#endif

INCLUDE_ASM("ai/ridermetrix", evCollectMultiplier__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::evCollectMultiplier(float arg)
{
    if (EA::Math::floatToInt(arg) == 2) {
        Totals.Unknown3C++;
    }
    if (EA::Math::floatToInt(arg) == 3) {
        Totals.Unknown40++;
    }
    if (EA::Math::floatToInt(arg) == 5) {
        Totals.Unknown44++;
    }
    if (arg > Multiplier) {
        addHUDfx(kHFX_TrickMultiplier, EA::Math::floatToInt(arg), 0, -1.0f);
        Multiplier = arg;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evFrag__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::evFrag()
{
    Totals.NumFrags++;
    addHUDfx(kHFX_Frag, 0, 0, 2.1f);
}
#endif

INCLUDE_ASM("ai/ridermetrix", addSpeed__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::addSpeed(float value)
{
    Totals.SumSpeedKmh += value * 0.036000002f;
    Totals.SumTick += 1.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evSpin__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::evSpin(int angle)
{
    Angle30 = angle;
    int rounded = roundToHalfTurn(angle < 0 ? -angle : angle);
    if (rounded > Best48) {
        Best48 = rounded;
        Score += 0.06995432f;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evFlip__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::evFlip(int angle)
{
    Angle34 = angle;
    int rounded = roundToHalfTurn(angle < 0 ? -angle : angle);
    if (rounded > Best4C && rounded % 360 == 0) {
        Best4C = rounded;
        Score += 0.24998979f;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evGrabHold__12cRiderMetrixi);
#ifdef SKIP_ASM
// Scores the trick begun by the number of tricks already in the run and picks its multiplier.
void cRiderMetrix::evGrabHold(int type)
{
    int count;
    for (count = 0; count < 3; count++) {
        if (CurTrickGrabList[count] == kGrab_None) {
            break;
        }
    }
    CurGrabHoldTicks = 0;
    Score += (count + 1) * 0.04249751f;
    switch (type) {
    case kAID_T_CANADIAN:
    case kAID_T_CHICKENSALAD:
    case kAID_T_CRAIL:
    case kAID_T_IGUANA:
    case kAID_T_MELANCHOLY:
    case kAID_T_ROCKET:
    case kAID_T_SKUNK:
    case kAID_T_SLOBAIR:
    case kAID_T_SPAGHETTI:
    case kAID_T_STALEMASKY:
    case kAID_T_SWISSCHEESE:
    case kAID_TW_INDY:
    case kAID_TW_METHOD:
    case kAID_TW_MUTE:
    case kAID_TW_STALEFISH:
        CurGrabPowerPerTick = 2.0f;
        break;
    case kAID_T_CROSS:
    case kAID_T_EXPERIMENT:
    case kAID_TW_FLYINGSQUIRREL:
    case kAID_TW_STIFFY:
        CurGrabPowerPerTick = 2.5f;
        break;
    case kAID_T_FLYINGSQUIRREL:
    case kAID_T_STIFFY:
        CurGrabPowerPerTick = 1.25f;
        break;
    case kAID_T_INDY:
    case kAID_T_METHOD:
    case kAID_T_MUTE:
    case kAID_T_STALEFISH:
        CurGrabPowerPerTick = 1.0f;
        break;
    case kAID_T_JAPAN:
    case kAID_T_LEIN:
    case kAID_T_NUCLEAR:
    case kAID_T_ROASTBEEF:
    case kAID_T_SEATBELTAIR:
        CurGrabPowerPerTick = 1.5f;
        break;
    case kAID_T_NOSEGRAB:
    case kAID_T_TAILGRAB:
        CurGrabPowerPerTick = 1.75f;
        break;
    case kAID_TW_CANADIAN:
    case kAID_TW_CHICKENSALAD:
    case kAID_TW_CRAIL:
    case kAID_TW_IGUANA:
    case kAID_TW_MELANCHOLY:
    case kAID_TW_ROCKET:
    case kAID_TW_SKUNK:
    case kAID_TW_SLOBAIR:
    case kAID_TW_SPAGHETTI:
    case kAID_TW_STALEMASKY:
    case kAID_TW_SWISSCHEESE:
        CurGrabPowerPerTick = 4.0f;
        break;
    case kAID_TW_CROSS:
    case kAID_TW_EXPERIMENT:
        CurGrabPowerPerTick = 5.0f;
        break;
    case kAID_TW_JAPAN:
    case kAID_TW_LEIN:
    case kAID_TW_NUCLEAR:
    case kAID_TW_ROASTBEEF:
    case kAID_TW_SEATBELTAIR:
        CurGrabPowerPerTick = 3.0f;
        break;
    case kAID_TW_NOSEGRAB:
    case kAID_TW_TAILGRAB:
        CurGrabPowerPerTick = 3.5f;
        break;
    case kAID_frUT_MTINDY:
    case kAID_frUT_MTMETHOD:
    case kAID_frUT_MTMUTE:
    case kAID_frUT_MTSTALEFISH:
    case kAID_frUT_SKINDY:
    case kAID_frUT_SKMETHOD:
    case kAID_frUT_SKMUTE:
    case kAID_frUT_SKSTALEFISH:
    case kAID_frUT_OTINDY:
    case kAID_frUT_OTMETHOD:
    case kAID_frUT_OTMUTE:
    case kAID_frUT_OTSTALEFISH:
    case kAID_bxUT_MTINDY:
    case kAID_bxUT_MTMETHOD:
    case kAID_bxUT_MTMUTE:
    case kAID_bxUT_MTSTALEFISH:
    case kAID_bxUT_SKINDY:
    case kAID_bxUT_SKMETHOD:
    case kAID_bxUT_SKMUTE:
    case kAID_bxUT_SKSTALEFISH:
    case kAID_bxUT_OTINDY:
    case kAID_bxUT_OTMETHOD:
    case kAID_bxUT_OTMUTE:
    case kAID_bxUT_OTSTALEFISH:
    case kAID_exUT_MTINDY:
    case kAID_exUT_MTMETHOD:
    case kAID_exUT_MTMUTE:
    case kAID_exUT_MTSTALEFISH:
    case kAID_exUT_SKINDY:
    case kAID_exUT_SKMETHOD:
    case kAID_exUT_SKMUTE:
    case kAID_exUT_SKSTALEFISH:
    case kAID_exUT_OTINDY:
    case kAID_exUT_OTMETHOD:
    case kAID_exUT_OTMUTE:
    case kAID_exUT_OTSTALEFISH:
        CurGrabPowerPerTick = 18.0f;
        break;
    case kAID_frUT_SIGEDD:
    case kAID_frUT_SIGKAO:
    case kAID_bxUT_SIGLUT:
    case kAID_frUT_SIGMAC:
    case kAID_bxUT_SIGMOB:
    case kAID_bxUT_SIGZOE:
    case kAID_frUT_SIGJP:
    case kAID_bxUT_SIGELI:
    case kAID_bxUT_SIGPSY:
    case kAID_frUT_SIGSEE:
    case kAID_exUT_SIGBRO:
    case kAID_exUT_SIGMAR:
        CurGrabPowerPerTick = 20.0f;
        break;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", setGrabPower__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::setGrabPower(int type)
{
    switch (type) {
    case kAID_T_CANADIAN:
    case kAID_T_CHICKENSALAD:
    case kAID_T_CRAIL:
    case kAID_T_IGUANA:
    case kAID_T_MELANCHOLY:
    case kAID_T_ROCKET:
    case kAID_T_SKUNK:
    case kAID_T_SLOBAIR:
    case kAID_T_SPAGHETTI:
    case kAID_T_STALEMASKY:
    case kAID_T_SWISSCHEESE:
    case kAID_TW_INDY:
    case kAID_TW_METHOD:
    case kAID_TW_MUTE:
    case kAID_TW_STALEFISH:
        CurGrabPowerPerTick = 2.0f;
        break;
    case kAID_T_CROSS:
    case kAID_T_EXPERIMENT:
    case kAID_TW_FLYINGSQUIRREL:
    case kAID_TW_STIFFY:
        CurGrabPowerPerTick = 2.5f;
        break;
    case kAID_T_FLYINGSQUIRREL:
    case kAID_T_STIFFY:
        CurGrabPowerPerTick = 1.25f;
        break;
    case kAID_T_INDY:
    case kAID_T_METHOD:
    case kAID_T_MUTE:
    case kAID_T_STALEFISH:
        CurGrabPowerPerTick = 1.0f;
        break;
    case kAID_T_JAPAN:
    case kAID_T_LEIN:
    case kAID_T_NUCLEAR:
    case kAID_T_ROASTBEEF:
    case kAID_T_SEATBELTAIR:
        CurGrabPowerPerTick = 1.5f;
        break;
    case kAID_T_NOSEGRAB:
    case kAID_T_TAILGRAB:
        CurGrabPowerPerTick = 1.75f;
        break;
    case kAID_TW_CANADIAN:
    case kAID_TW_CHICKENSALAD:
    case kAID_TW_CRAIL:
    case kAID_TW_IGUANA:
    case kAID_TW_MELANCHOLY:
    case kAID_TW_ROCKET:
    case kAID_TW_SKUNK:
    case kAID_TW_SLOBAIR:
    case kAID_TW_SPAGHETTI:
    case kAID_TW_STALEMASKY:
    case kAID_TW_SWISSCHEESE:
        CurGrabPowerPerTick = 4.0f;
        break;
    case kAID_TW_CROSS:
    case kAID_TW_EXPERIMENT:
        CurGrabPowerPerTick = 5.0f;
        break;
    case kAID_TW_JAPAN:
    case kAID_TW_LEIN:
    case kAID_TW_NUCLEAR:
    case kAID_TW_ROASTBEEF:
    case kAID_TW_SEATBELTAIR:
        CurGrabPowerPerTick = 3.0f;
        break;
    case kAID_TW_NOSEGRAB:
    case kAID_TW_TAILGRAB:
        CurGrabPowerPerTick = 3.5f;
        break;
    case kAID_frUT_MTINDY:
    case kAID_frUT_MTMETHOD:
    case kAID_frUT_MTMUTE:
    case kAID_frUT_MTSTALEFISH:
    case kAID_frUT_SKINDY:
    case kAID_frUT_SKMETHOD:
    case kAID_frUT_SKMUTE:
    case kAID_frUT_SKSTALEFISH:
    case kAID_frUT_OTINDY:
    case kAID_frUT_OTMETHOD:
    case kAID_frUT_OTMUTE:
    case kAID_frUT_OTSTALEFISH:
    case kAID_bxUT_MTINDY:
    case kAID_bxUT_MTMETHOD:
    case kAID_bxUT_MTMUTE:
    case kAID_bxUT_MTSTALEFISH:
    case kAID_bxUT_SKINDY:
    case kAID_bxUT_SKMETHOD:
    case kAID_bxUT_SKMUTE:
    case kAID_bxUT_SKSTALEFISH:
    case kAID_bxUT_OTINDY:
    case kAID_bxUT_OTMETHOD:
    case kAID_bxUT_OTMUTE:
    case kAID_bxUT_OTSTALEFISH:
    case kAID_exUT_MTINDY:
    case kAID_exUT_MTMETHOD:
    case kAID_exUT_MTMUTE:
    case kAID_exUT_MTSTALEFISH:
    case kAID_exUT_SKINDY:
    case kAID_exUT_SKMETHOD:
    case kAID_exUT_SKMUTE:
    case kAID_exUT_SKSTALEFISH:
    case kAID_exUT_OTINDY:
    case kAID_exUT_OTMETHOD:
    case kAID_exUT_OTMUTE:
    case kAID_exUT_OTSTALEFISH:
        CurGrabPowerPerTick = 18.0f;
        break;
    case kAID_frUT_SIGEDD:
    case kAID_frUT_SIGKAO:
    case kAID_bxUT_SIGLUT:
    case kAID_frUT_SIGMAC:
    case kAID_bxUT_SIGMOB:
    case kAID_bxUT_SIGZOE:
    case kAID_frUT_SIGJP:
    case kAID_bxUT_SIGELI:
    case kAID_bxUT_SIGPSY:
    case kAID_frUT_SIGSEE:
    case kAID_exUT_SIGBRO:
    case kAID_exUT_SIGMAR:
        CurGrabPowerPerTick = 20.0f;
        break;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evReleaseGrab__12cRiderMetrixif);
#ifdef SKIP_ASM
void cRiderMetrix::evReleaseGrab(int type, float value)
{
    if (CurGrabHoldTicks >= 0) {
        bool isUber = false;
        int trick = kGrab_None;
        switch (type) {
        case kAID_T_CANADIAN:
            trick = kGrab_CanadianBacon;
            break;
        case kAID_T_CHICKENSALAD:
            trick = kGrab_ChickenSalad;
            break;
        case kAID_T_CRAIL:
            trick = kGrab_Crail;
            break;
        case kAID_T_CROSS:
            trick = kGrab_Cross;
            break;
        case kAID_T_EXPERIMENT:
            trick = kGrab_Experimental;
            break;
        case kAID_T_FLYINGSQUIRREL:
            trick = kGrab_FlyingSquirrel;
            break;
        case kAID_T_IGUANA:
            trick = kGrab_Iguana;
            break;
        case kAID_T_INDY:
            trick = kGrab_Indy;
            break;
        case kAID_T_JAPAN:
            trick = kGrab_Japan;
            break;
        case kAID_T_LEIN:
            trick = kGrab_Lein;
            break;
        case kAID_T_MELANCHOLY:
            trick = kGrab_Melancholy;
            break;
        case kAID_T_METHOD:
            trick = kGrab_Method;
            break;
        case kAID_T_MUTE:
            trick = kGrab_Mute;
            break;
        case kAID_T_NOSEGRAB:
            trick = kGrab_Nosegrab;
            break;
        case kAID_T_NUCLEAR:
            trick = kGrab_Nuclear;
            break;
        case kAID_T_ROASTBEEF:
            trick = kGrab_RoastBeef;
            break;
        case kAID_T_ROCKET:
            trick = kGrab_Rocket;
            break;
        case kAID_T_SEATBELTAIR:
            trick = kGrab_Seatbelt;
            break;
        case kAID_T_SKUNK:
            trick = kGrab_Skunk;
            break;
        case kAID_T_SLOBAIR:
            trick = kGrab_Slob;
            break;
        case kAID_T_SPAGHETTI:
            trick = kGrab_Spaghetti;
            break;
        case kAID_T_STIFFY:
            trick = kGrab_Stiffy;
            break;
        case kAID_T_STALEFISH:
            trick = kGrab_Stalefish;
            break;
        case kAID_T_STALEMASKY:
            trick = kGrab_Stalemaskey;
            break;
        case kAID_T_SWISSCHEESE:
            trick = kGrab_SwissCheese;
            break;
        case kAID_T_TAILGRAB:
            trick = kGrab_Tailgrab;
            break;
        case kAID_TW_CANADIAN:
            trick = kGrab_CanadianBackBacon;
            break;
        case kAID_TW_CHICKENSALAD:
            trick = kGrab_RubberChickenSalad;
            break;
        case kAID_TW_CRAIL:
            trick = kGrab_HolyCrail;
            break;
        case kAID_TW_CROSS:
            trick = kGrab_CrossTheRoad;
            break;
        case kAID_TW_EXPERIMENT:
            trick = kGrab_UnethicalExperimental;
            break;
        case kAID_TW_FLYINGSQUIRREL:
            trick = kGrab_SkinnedFlyingSquirrel;
            break;
        case kAID_TW_IGUANA:
            trick = kGrab_IguanaKabob;
            break;
        case kAID_TW_INDY:
            trick = kGrab_SinfulIndy;
            break;
        case kAID_TW_JAPAN:
            trick = kGrab_MadeInJapan;
            break;
        case kAID_TW_LEIN:
            trick = kGrab_MeanLein;
            break;
        case kAID_TW_MELANCHOLY:
            trick = kGrab_GleefulMelancholy;
            break;
        case kAID_TW_METHOD:
            trick = kGrab_MethodMadness;
            break;
        case kAID_TW_MUTE:
            trick = kGrab_Mutation;
            break;
        case kAID_TW_NOSEGRAB:
            trick = kGrab_Nosebleed;
            break;
        case kAID_TW_NUCLEAR:
            trick = kGrab_NuclearReactor;
            break;
        case kAID_TW_ROASTBEEF:
            trick = kGrab_RoastBeefJerky;
            break;
        case kAID_TW_ROCKET:
            trick = kGrab_RocketBooster;
            break;
        case kAID_TW_SEATBELTAIR:
            trick = kGrab_BuckledSeatbelt;
            break;
        case kAID_TW_SKUNK:
            trick = kGrab_FunkySkunk;
            break;
        case kAID_TW_SLOBAIR:
            trick = kGrab_TotalSlob;
            break;
        case kAID_TW_SPAGHETTI:
            trick = kGrab_MeatballedSpaghetti;
            break;
        case kAID_TW_STIFFY:
            trick = kGrab_IffyStiffy;
            break;
        case kAID_TW_STALEFISH:
            trick = kGrab_FiletOStalefish;
            break;
        case kAID_TW_STALEMASKY:
            trick = kGrab_FreshStalemaskey;
            break;
        case kAID_TW_SWISSCHEESE:
            trick = kGrab_RipeSwissCheese;
            break;
        case kAID_TW_TAILGRAB:
            trick = kGrab_TailWag;
            break;
        case kAID_frUT_MTINDY:
            trick = kGrab_CanCan;
            isUber = true;
            break;
        case kAID_frUT_MTMETHOD:
            trick = kGrab_HeelClicker;
            isUber = true;
            break;
        case kAID_frUT_MTMUTE:
            trick = kGrab_CliffHanger;
            isUber = true;
            break;
        case kAID_frUT_MTSTALEFISH:
            trick = kGrab_SuperMan;
            isUber = true;
            break;
        case kAID_frUT_SKINDY:
            trick = kGrab_SadSack;
            isUber = true;
            break;
        case kAID_frUT_SKMETHOD:
            trick = kGrab_HandInHand;
            isUber = true;
            break;
        case kAID_frUT_SKMUTE:
            trick = kGrab_PaddleWheel;
            isUber = true;
            break;
        case kAID_frUT_SKSTALEFISH:
            trick = kGrab_Scooter;
            isUber = true;
            break;
        case kAID_frUT_OTINDY:
            trick = kGrab_GutBuster;
            isUber = true;
            break;
        case kAID_frUT_OTMETHOD:
            trick = kGrab_Magician;
            isUber = true;
            break;
        case kAID_frUT_OTMUTE:
            trick = kGrab_ProperPropeller;
            isUber = true;
            break;
        case kAID_frUT_OTSTALEFISH:
            trick = kGrab_BodyBoard;
            isUber = true;
            break;
        case kAID_bxUT_MTINDY:
            trick = kGrab_NacNac;
            isUber = true;
            break;
        case kAID_bxUT_MTMETHOD:
            trick = kGrab_Indian;
            isUber = true;
            break;
        case kAID_bxUT_MTMUTE:
            trick = kGrab_BarHop;
            isUber = true;
            break;
        case kAID_bxUT_MTSTALEFISH:
            trick = kGrab_Nothing;
            isUber = true;
            break;
        case kAID_bxUT_SKINDY:
            trick = kGrab_Blender;
            isUber = true;
            break;
        case kAID_bxUT_SKMETHOD:
            trick = kGrab_Judo;
            isUber = true;
            break;
        case kAID_bxUT_SKMUTE:
            trick = kGrab_Footloose;
            isUber = true;
            break;
        case kAID_bxUT_SKSTALEFISH:
            trick = kGrab_Benihana;
            isUber = true;
            break;
        case kAID_bxUT_OTINDY:
            trick = kGrab_TheRake;
            isUber = true;
            break;
        case kAID_bxUT_OTMETHOD:
            trick = kGrab_FrogHop;
            isUber = true;
            break;
        case kAID_bxUT_OTMUTE:
            trick = kGrab_Torpedo;
            isUber = true;
            break;
        case kAID_bxUT_OTSTALEFISH:
            trick = kGrab_NearMiss;
            isUber = true;
            break;
        case kAID_exUT_MTINDY:
            trick = kGrab_Cordova;
            isUber = true;
            break;
        case kAID_exUT_MTMETHOD:
            trick = kGrab_HartAttack;
            isUber = true;
            break;
        case kAID_exUT_MTMUTE:
            trick = kGrab_Mulisha;
            isUber = true;
            break;
        case kAID_exUT_MTSTALEFISH:
            trick = kGrab_LazyBoy;
            isUber = true;
            break;
        case kAID_exUT_SKINDY:
            trick = kGrab_Madonna;
            isUber = true;
            break;
        case kAID_exUT_SKMETHOD:
            trick = kGrab_Airwalk;
            isUber = true;
            break;
        case kAID_exUT_SKMUTE:
            trick = kGrab_IronCross;
            isUber = true;
            break;
        case kAID_exUT_SKSTALEFISH:
            trick = kGrab_Dervish;
            isUber = true;
            break;
        case kAID_exUT_OTINDY:
            trick = kGrab_TripleH;
            isUber = true;
            break;
        case kAID_exUT_OTMETHOD:
            trick = kGrab_FloorBoard;
            isUber = true;
            break;
        case kAID_exUT_OTMUTE:
            trick = kGrab_CoffinRoll;
            isUber = true;
            break;
        case kAID_exUT_OTSTALEFISH:
            trick = kGrab_StuntMan;
            isUber = true;
            break;
        case kAID_frUT_SIGEDD:
            trick = kGrab_Worm;
            isUber = true;
            break;
        case kAID_frUT_SIGKAO:
            trick = kGrab_PirouetteGrind;
            isUber = true;
            break;
        case kAID_bxUT_SIGLUT:
            trick = kGrab_BroncoBuster;
            isUber = true;
            break;
        case kAID_frUT_SIGMAC:
            trick = kGrab_WalkingTheDog;
            isUber = true;
            break;
        case kAID_bxUT_SIGMOB:
            trick = kGrab_SuperManBarspin;
            isUber = true;
            break;
        case kAID_bxUT_SIGZOE:
            trick = kGrab_PommelMe;
            isUber = true;
            break;
        case kAID_frUT_SIGJP:
            trick = kGrab_HeadSpin2Poseur;
            isUber = true;
            break;
        case kAID_bxUT_SIGELI:
            trick = kGrab_LaLaLaLockStep;
            isUber = true;
            break;
        case kAID_bxUT_SIGPSY:
            trick = kGrab_Guillotine;
            isUber = true;
            break;
        case kAID_frUT_SIGSEE:
            trick = kGrab_SoulGrind;
            isUber = true;
            break;
        case kAID_exUT_SIGBRO:
            trick = kGrab_Hang10Backflip;
            isUber = true;
            break;
        case kAID_exUT_SIGMAR:
            trick = kGrab_AerialSpock540;
            isUber = true;
            break;
        }
        addGrab(trick);
        if (isUber) {
            CurTrickNumUbers++;
        } else {
            CurTrickNumGrabs++;
        }
        float time = CurGrabHoldTicks * (1.0f / 60.0f);
        CurTrickTotalGrabHoldSec += time;
        CurTrickMaxGrabHoldSec = time < CurTrickMaxGrabHoldSec ? CurTrickMaxGrabHoldSec : time;
        Score += value * 0.04500384f * CurGrabPowerPerTick;
        CurGrabHoldTicks = -1;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", evLateSpin__12cRiderMetrixi);
#ifdef SKIP_ASM
// Ends the run: scores the trick being made when it can be named, clears the run and starts its record afresh.
float cRiderMetrix::evLateSpin(int type)
{
    tTrickNameDef trick;
    if (buildTrickName(&trick, 0, type, 0)) {
        addTrick(&trick, addToHistory(&trick) > 0);
    }
    Angle30 = 0;
    Angle34 = 0;
    Best48 = 0;
    Best4C = 0;
    Unknown40 = 0;
    InitTrickRailslideMode = 0;
    CurGrabHoldTicks = -1;
    CurTrickRailTicks = -1;
    MEM_fill(CurTrickGrabList, 0, sizeof(CurTrickGrabList));
    evTakeoff(type, 0, 0, 1);
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evTakeoff__12cRiderMetrixiiii);
#ifdef SKIP_ASM
float cRiderMetrix::evTakeoff(int arg1, int rail, int arg3, int arg4)
{
    if (func_00157C50()) {
        gpBXAudio->TrickSpeechAccepted = 1;
        gpBXAudio->NumTrickNamesSaid = 0;
    }
    float score = 0.0f;
    if (InitTrickRailslideMode) {
        Angle30 = roundToHalfTurn(Angle30);
        int turns = Angle30 / 180;
        int spins = turns < 0 ? -turns : turns;
        float time = CurTrickRailTicks * (1.0f / 60.0f);
        Totals.NumRails++;
        Totals.RailTime += time;
        if (time > Totals.BiggestRailTime) {
            Totals.BiggestRailTime = time;
        }
        if (time > 1.0f) {
            Totals.Unknown80++;
        }
        tTrickNameDef trick;
        MEM_fill(&trick, 0, sizeof(trick));
        trick.rail = rail;
        trick.railSpin = spins;
        addTrick(&trick, 0);
        checkTrickGoals(&trick);
        score = getCurTrickPower();
        int points = getCurTrickPointsWithMult();
        if (points > 0) {
            addHUDfx(kHFX_EarnPoints, points, getCurTrickPoints(), 2.5f);
            Totals.TotalPoints += points;
            if (points > Totals.BestTrickPoints) {
                Totals.BestTrickPoints = points;
                Totals.BestTrick = trick;
            }
        }
        resetCurTrick();
        if (arg1) {
            Multiplier = 1.3f;
        } else {
            Multiplier = 1.0f;
        }
    }
    if (CurTrickAirTicks < 0) {
        CurTrickAirTicks = 0;
    }
    InitTrickIsFakie = arg1;
    Unknown14 = arg3;
    InitTrickRailslideMode = rail;
    Unknown18 = arg4;
    Unknown1C = arg4 && getCurTrickPointsWithMult() > 0;
    return score;
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00156898__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::func_00156898()
{
    if (!Unknown40) {
        Unknown40 = 1;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", getComboPoints__12cRiderMetrixi);
#ifdef SKIP_ASM
int cRiderMetrix::getComboPoints(int count)
{
    switch (count) {
    case 0:
    case 1:
        return 0;
    case 2:
        return 4000;
    case 3:
        return 8000;
    case 4:
        return 12000;
    default:
        return 16000;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", getComboCount__12cRiderMetrixi);
#ifdef SKIP_ASM
int cRiderMetrix::getComboCount(int points)
{
    switch (points) {
    case 4000:
        return 2;
    case 8000:
        return 3;
    case 12000:
        return 4;
    case 16000:
        return 5;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", getAirTimeBonus__12cRiderMetrixf);
#ifdef SKIP_ASM
// The bonus for a time: 1000 points for each second from the fourth.
int cRiderMetrix::getAirTimeBonus(float seconds)
{
    int points = 0;
    if (seconds >= 4.0f) {
        points = static_cast<int>(seconds - 4.0f + 1.0f) * 1000;
    }
    return points;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evLand__12cRiderMetrixiii);
#ifdef SKIP_ASM
// Ends a trick: names it, scores it and clears the state for the next one.
float cRiderMetrix::evLand(int rail, int arg2, int arg3)
{
    tTrickNameDef trick;
    int repeats = 0;
    int named = buildTrickName(&trick, rail, arg2, arg3);
    if (named) {
        Totals.Unknown80++;
        if (InitTrickRailslideMode) {
            Score += 0.19997726f;
        }
        if (rail) {
            Score += 0.18001097f;
        }
        if (!Unknown18) {
            repeats = addToHistory(&trick);
        }
        addTrick(&trick, repeats > 0);
        checkTrickGoals(&trick);
        if (trick.land == kLand_ToRail || trick.takeoff == kTakeoff_RailTo ||
            trick.takeoff == kTakeoff_RailToSwitch || trick.toLate == 1 || Unknown1C) {
            func_00155CC8();
        }
    } else {
        repeats = 0;
        if (Unknown1C) {
            func_00155CC8();
        }
    }
    if (Rider->FinishTime >= 0) {
        resetCurTrick();
        Multiplier = 1.0f;
        return 0.0f;
    }
    int divisor = repeats + 1;
    float score = getCurTrickPower() / divisor;
    Totals.SpinDegs += Angle30 < 0 ? -Angle30 : Angle30;
    Totals.FlipDegs += Angle34 < 0 ? -Angle34 : Angle34;
    Totals.GrabTime += CurTrickTotalGrabHoldSec;
    Totals.NumGrabs += CurTrickNumGrabs;
    Totals.NumUberTricks += CurTrickNumUbers;
    Totals.BiggestGrabTime =
        CurTrickMaxGrabHoldSec < Totals.BiggestGrabTime ? Totals.BiggestGrabTime : CurTrickMaxGrabHoldSec;
    int points = getCurTrickPointsWithMult() / divisor;
    if (trick.land != kLand_ToRail) {
        if (Totals.Unknown80 >= 2) {
            points += getComboPoints(Totals.Unknown80);
            addHUDfx(kHFX_EarnComboPoints, getComboPoints(Totals.Unknown80), 0, 2.2f);
        }
        Totals.Unknown80 = 0;
    }
    float time = CurTrickAirTicks * (1.0f / 60.0f);
    if (time > 0.0f) {
        Totals.AirTime += time;
        if (time > Totals.BiggestAirTime) {
            Totals.BiggestAirTime = time;
        }
        int bonus = getAirTimeBonus(time);
        if (bonus > 0) {
            addHUDfx(kHFX_EarnAirTimePoints, bonus, 0, 2.2f);
            points += bonus;
        }
    }
    if (points > 0) {
        if (repeats > 0) {
            addHUDfx(kHFX_EarnRepeatPoints, points, getCurTrickPoints(), 2.5f);
        } else {
            addHUDfx(kHFX_EarnPoints, points, getCurTrickPoints(), 2.5f);
        }
        Totals.TotalPoints += points;
        int level = getScoreColour(points, 0);
        if (level >= 0) {
            Totals.TricksAtLevel[level]++;
        }
        Totals.NumTricksLanded++;
    }
    if (named && points > Totals.BestTrickPoints) {
        Totals.BestTrickPoints = points;
        Totals.BestTrick = trick;
    }
    if (rail) {
        int frames = CurTrickRailTicks;
        resetCurTrick();
        CurTrickRailTicks = frames + 1;
    } else {
        resetCurTrick();
    }
    InitTrickRailslideMode = rail;
    Multiplier = 1.0f;
    return score;
}
#endif

INCLUDE_ASM("ai/ridermetrix", evWipeout__12cRiderMetrixi);
#ifdef SKIP_ASM
float cRiderMetrix::evWipeout(int arg)
{
    Totals.Unknown80 = 0;
    if (arg) {
        Totals.NumDeaths++;
        addHUDfx(kHFX_Death, 0, 0, 1.5f);
    } else {
        Totals.NumWipeouts++;
    }
    int points = getCurTrickPointsWithMult();
    if (points > 0) {
        addHUDfx(kHFX_LosePoints, points, 0, 1.5f);
    }
    resetCurTrick();
    return -0.09999456f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", update__12cRiderMetrix);
#ifdef SKIP_ASM
// One frame: advances the counters, scores the time in the air or on a rail and ends the events that are over.
void cRiderMetrix::update()
{
    if (CurTrickAirTicks >= 0) {
        CurTrickAirTicks++;
    }
    if (CurGrabHoldTicks >= 0) {
        CurGrabHoldTicks++;
        Score += CurGrabPowerPerTick * 0.00075006403f;
    }
    if (CurTrickRailTicks >= 0) {
        CurTrickRailTicks++;
        float speed = ~static_cast<t4Vector&>(Rider->Velocity);
        float scale = 1.0f;
        if (speed < 800.0f) {
            if (speed < 50.0f) {
                speed = 0.0f;
            }
            scale = speed / (3200.0f - speed * 3.0f);
        }
        Score += scale * 0.0025006225f;
    }
    if (Unknown40 > 0) {
        Unknown40++;
    }
    for (int i = 0; i < kNumScoreEvents; i++) {
        tRiderScoreEvent* event = &Events[i];
        if (event->Type != kHFX_None && event->Duration > 0.0f) {
            event->Time += 1.0f / 60.0f;
            if (event->Time >= event->Duration) {
                event->Type = kHFX_None;
            }
        }
    }
    if (Unknown0C) {
        Totals.TotalPoints = 0;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", resetCurTrick__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::resetCurTrick()
{
    Angle30 = 0;
    Angle34 = 0;
    Best48 = 0;
    Best4C = 0;
    Score = 0.0f;
    Unknown40 = 0;
    InitTrickRailslideMode = 0;
    CurTrickTotalGrabHoldSec = 0.0f;
    CurTrickMaxGrabHoldSec = 0.0f;
    CurTrickNumGrabs = 0;
    CurTrickNumUbers = 0;
    CurGrabHoldTicks = -1;
    CurTrickRailTicks = -1;
    CurTrickAirTicks = -1;
    Multiplier = 1.0f;
    MEM_fill(CurTrickGrabList, 0, sizeof(CurTrickGrabList));
    removeHUDfx(kHFX_TrickMultiplier);
}
#endif

INCLUDE_ASM("ai/ridermetrix", addTrick__12cRiderMetrixPC13tTrickNameDefi);
#ifdef SKIP_ASM
// Names a trick and announces it.
void cRiderMetrix::addTrick(const tTrickNameDef* trick, int arg)
{
    LastTrick = *trick;
    gGenTrickName(LastTrickName, trick);
    if (func_00157C50()) {
        if (arg && gGameData.Roster.Mode != kGameModeLesson) {
            SayRepeatedTrick(gpBXAudio, Rider);
        } else {
            gpBXAudio->SayTrick(Rider, trick, getCurTrickPointsWithMult());
        }
    }
    if (arg) {
        addHUDfx(kHFX_RepeatTrickName, 0, 0, 3.0002961f);
    } else {
        addHUDfx(kHFX_TrickName, 0, 0, 3.0002961f);
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", roundToHalfTurn__12cRiderMetrixi);
#ifdef SKIP_ASM
// The angle rounded to the nearest half turn.
int cRiderMetrix::roundToHalfTurn(int angle)
{
    int rest = angle % 180;
    if (rest < -90) {
        angle = angle - (rest + 180);
    } else if (rest > 90) {
        angle = angle + (180 - rest);
    } else {
        angle -= rest;
    }
    return angle;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addGrab__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::addGrab(int type)
{
    for (int i = 0; i < 3; i++) {
        if (CurTrickGrabList[i] == kGrab_None) {
            CurTrickGrabList[i] = type;
            break;
        }
        if (CurTrickGrabList[i] == type) {
            if (i == 2 || CurTrickGrabList[i + 1] == kGrab_None) {
                CurTrickGrabList[i] = type;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", addToHistory__12cRiderMetrixPC13tTrickNameDef);
#ifdef SKIP_ASM
// How many of the last tricks were this one. The trick takes the place of the oldest.
int cRiderMetrix::addToHistory(const tTrickNameDef* trick)
{
    // A name is two words of bit fields, compared a word at a time: the grabs and spins, then the moves on the board.
    const unsigned int* words = reinterpret_cast<const unsigned int*>(trick);
    unsigned int grabs = words[0];
    unsigned int moves = words[1];
    int count = 0;
    for (int i = 0; i < 5; i++) {
        // Both words are read before the first is compared; with last[1] read in the test it is 95.8%.
        const unsigned int* last = reinterpret_cast<const unsigned int*>(&RecentTricks[i]);
        unsigned int lastGrabs = last[0];
        unsigned int lastMoves = last[1];
        if (lastGrabs == grabs && lastMoves == moves && trick->lateGrab != kGrab_Combo && trick->special != kSpecial_Unnamed) {
            count++;
        }
    }
    RecentTricks[NextRecentTrick] = *trick;
    NextRecentTrick = (NextRecentTrick + 1) % 5;
    return count;
}
#endif

INCLUDE_ASM("ai/ridermetrix", removeHUDfx__12cRiderMetrixi);
#ifdef SKIP_ASM
// Ends the events of a type.
void cRiderMetrix::removeHUDfx(int type)
{
    for (int i = 0; i < kNumScoreEvents; i++) {
        tRiderScoreEvent* event = &Events[i];
        if (event->Type == type) {
            event->Type = kHFX_None;
        }
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", addHUDfx__12cRiderMetrixiiif);
#ifdef SKIP_ASM
// Shows an event: in the place of the last one of its kind, or in a free one.
void cRiderMetrix::addHUDfx(int type, int value, int arg, float duration)
{
    int index = -1;
    float best = 1.0f;
    if (type == kHFX_TrickName || type == kHFX_RepeatTrickName) {
        for (int i = 0; i < kNumScoreEvents; i++) {
            if (Events[i].getType() == kHFX_TrickName || Events[i].getType() == kHFX_RepeatTrickName) {
                index = i;
                break;
            }
        }
    }
    if (type == kHFX_TrickMultiplier) {
        for (int i = 0; i < kNumScoreEvents; i++) {
            if (Events[i].Type == kHFX_TrickMultiplier) {
                index = i;
                break;
            }
        }
    }
    if (index < 0) {
        for (int i = 0; i < kNumScoreEvents; i++) {
            if (Events[i].Type == kHFX_None) {
                index = i;
                break;
            }
            if (Events[i].getProgress() < best) {
                index = i;
            }
        }
    }
    Events[index].set(type, value, arg, duration);
    SayScoreEvent(gpBXAudio, Rider, type, value);
}
#endif

INCLUDE_ASM("ai/ridermetrix", buildTrickName__12cRiderMetrixP13tTrickNameDefiii);
#ifdef SKIP_ASM
// Works out which trick was made; 0 if it was none.
int cRiderMetrix::buildTrickName(tTrickNameDef* trick, int arg2, int type, int arg4)
{
    MEM_fill(trick, 0, sizeof(*trick));
    if (InitTrickIsFakie) {
        Angle30 = -Angle30;
    }
    if (InitTrickRailslideMode == kRSM_BS) {
        Angle34 = -Angle34;
    }
    Angle30 = roundToHalfTurn(Angle30);
    Angle34 = roundToHalfTurn(Angle34);
    int turns = Angle34 / 360;
    int flips = turns < 0 ? -turns : turns;
    int halfTurns = Angle30 / 180;
    int spins = halfTurns < 0 ? -halfTurns : halfTurns;
    int unnamed = 0;
    int reps = 0;
    int spinIndex = spins;
    int flipIndex = flips;
    while (flips > 0 && spins >= 3) {
        flips--;
        spins -= 3;
        reps++;
    }
    flips = flipIndex;
    spins = spinIndex;
    if (Angle30 > 0 || spins >= 11) {
        spinIndex = spins + 10;
    }
    if (Angle34 < 0 || flipIndex >= 4) {
        flipIndex += 3;
    }
    int grabs;
    for (grabs = 0; grabs < 3; grabs++) {
        if (CurTrickGrabList[grabs] == kGrab_None) {
            break;
        }
    }
    if (InitTrickRailslideMode) {
        if (InitTrickIsFakie) {
            trick->takeoff = kTakeoff_RailToSwitch;
        } else {
            trick->takeoff = kTakeoff_RailTo;
        }
    } else if (Unknown18) {
        trick->takeoff = kTakeoff_Late;
    } else if (InitTrickIsFakie) {
        trick->takeoff = kTakeoff_Switch;
    }
    if (spinIndex < 21 && flipIndex < 7) {
        if (Unknown14 && arg4) {
            trick->special = gWallSpecial[spinIndex][flipIndex];
        } else {
            trick->special = gKickerSpecial[spinIndex][flipIndex];
        }
    } else {
        unnamed = 1;
    }
    if (trick->special == kSpecial_None) {
        if (spins > 0) {
            if (Angle30 > 0) {
                trick->orient = kOrient_BS;
            } else {
                trick->orient = kOrient_FS;
            }
        }
        if (flips == 0) {
            trick->spin = spins;
        }
        trick->reps = flips;
        if (flips > 0) {
            if (reps > 0 && reps == flips) {
                if (Angle34 > 0) {
                    trick->flip = kFlip_Misty;
                } else {
                    trick->flip = kFlip_Rodeo;
                }
            } else {
                if (Angle34 > 0) {
                    trick->flip = kFlip_Front;
                } else {
                    trick->flip = kFlip_Back;
                }
            }
        }
    }
    if (flips > 0 && spins != flips * 3 && spins < 11) {
        trick->postSpin = spins;
    }
    if (arg2) {
        trick->land = kLand_ToRail;
    } else if (trick->special == kSpecial_None && (reps == 0 || trick->postSpin != 0)) {
        if (type && !InitTrickIsFakie) {
            trick->land = kLand_ToFakie;
        } else if (spins == 0 && flips == 0 && grabs > 0) {
            trick->land = kLand_Air;
        }
    }
    if (grabs > 0) {
        trick->grab = CurTrickGrabList[0];
        if (grabs >= 2) {
            trick->toLate = 1;
            if (grabs == 2) {
                trick->lateGrab = CurTrickGrabList[1];
            } else {
                trick->lateGrab = kGrab_Combo;
            }
        }
    }
    if (unnamed) {
        MEM_fill(trick, 0, sizeof(*trick));
        trick->special = kSpecial_Unnamed;
    }
    return flips > 0 || spins > 0 || grabs > 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", getTrickName__12cRiderMetrix);
#ifdef SKIP_ASM
const char* cRiderMetrix::getTrickName()
{
    return LastTrickName;
}
#endif

INCLUDE_ASM("ai/ridermetrix", writeToReplayFrame__12cRiderMetrixP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRiderMetrix::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateMarker = 0xDEADBF1F;
    StateSize = 0x24C;
    frame->write(reinterpret_cast<const char*>(this), 0x24C);
}
#endif

INCLUDE_ASM("ai/ridermetrix", readFromReplayFrame__12cRiderMetrixP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRiderMetrix::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x24C);
    gGenTrickName(LastTrickName, &LastTrick);
}
#endif

INCLUDE_ASM("ai/ridermetrix", checkTrickGoals__12cRiderMetrixPC13tTrickNameDef);
#ifdef SKIP_ASM
// Checks the trick against the lesson's, or against the rider's list of tricks to do.
void cRiderMetrix::checkTrickGoals(const tTrickNameDef* trick)
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
    if (replay && replay->isPlayback()) {
        return;
    }
    int id = Rider->Entry->SlotId;
    if (id < 0) {
        return;
    }
    bool found = false;
    tTrickBook* info = gGameData.getTrickBook(id);
    if (cAppMan::TheAppMan->Game->LessonMan) {
        if (isSameTrick(trick,
                          &getTrickDef(info->Rider, cAppMan::TheAppMan->Game->LessonMan->Trick)->Name)) {
            cAppMan::TheAppMan->Game->LessonMan->markTrickDone();
        } else {
            cAppMan::TheAppMan->Game->LessonMan->onWrongTrick();
        }
        return;
    }
    for (int i = 0; i < 30; i++) {
        if (isSameTrick(trick, &getTrickDef(info->Rider, i)->Name)) {
            int bit = 1 << i;
            if (!(info->Done & bit) && !(info->Unknown04 & bit) && getPage(i) == info->countCompletePages()) {
                found = true;
                *gGameData.getNewTricks(Rider->Entry->SlotId) |= bit;
                info->Done |= bit;
            }
        }
    }
    if (found) {
        addHUDfx(kHFX_TrickGoal, 0, 0, 1.2f);
        gpBXAudio->PlayTrickGoalSound();
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", isSameTrick__12cRiderMetrixPC13tTrickNameDefT1);
#ifdef SKIP_ASM
// Whether two tricks are the same for a lesson: rail, takeoff, land, orient and toLate don't count.
bool cRiderMetrix::isSameTrick(const tTrickNameDef* a, const tTrickNameDef* b)
{
    if (a->special == b->special && a->grab == b->grab && a->lateGrab == b->lateGrab && a->spin == b->spin
        && a->postSpin == b->postSpin && a->flip == b->flip && a->reps == b->reps) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00157C50__12cRiderMetrix);
#ifdef SKIP_ASM
int cRiderMetrix::func_00157C50()
{
    return cAppMan::TheAppMan->Game->isFocusRider(Rider->AIIndex) && Rider->FinishTime < 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", _GLOBAL_$I$gGenTrickName__FPcPC13tTrickNameDef);

INCLUDE_RODATA("ai/ridermetrix", D_00371168);

