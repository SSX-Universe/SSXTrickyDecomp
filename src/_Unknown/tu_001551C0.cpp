#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include <stdio.h>
#include "string.h"
#include "main/lessonman.h"
#include "replay/replay.h"

#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

struct tARGB;
#include "math/eamath.h"

int func_0019E7A0(int points, tARGB* colour); // the colour for a score and its index
void func_00233220(cBXAudio* audio, cBoarder* rider, int kind, int value);
void func_002333E0(cBXAudio* audio, cBoarder* rider);
#endif

INCLUDE_RODATA("_Unknown/tu_001551C0", D_00370180);

#include "_Unknown/tu_001551C0_data.inc"

INCLUDE_ASM("_Unknown/tu_001551C0", gGenTrickName__FPcPC13tTrickNameDef);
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

INCLUDE_ASM("_Unknown/tu_001551C0", __14cAIUnknown5820);
#ifdef SKIP_ASM
cAIUnknown5820::cAIUnknown5820()
{
    Rider = 0;
    reset();
    evReset();
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getCurTrickPower__14cAIUnknown5820);
#ifdef SKIP_ASM
float cAIUnknown5820::getCurTrickPower()
{
    float value = Score * 0.6786545f;
    return value < 0.0f ? 0.0f : value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getCurTrickPointsWithMult__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::getCurTrickPointsWithMult()
{
    float value = Multiplier * Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = EA::Math::floatToInt(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getCurTrickPoints__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::getCurTrickPoints()
{
    float value = Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = EA::Math::floatToInt(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getShownTrickName__14cAIUnknown5820Pi);
#ifdef SKIP_ASM
char* cAIUnknown5820::getShownTrickName(int* flag)
{
    *flag = 0;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < 12; i++, event++) {
        int type = event->Type;
        *flag = type == 8;
        if (*flag || type == 7) {
            return LastTrickName;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getTrickGrade__14cAIUnknown5820);
#ifdef SKIP_ASM
// Grades the run's points from 0 (best) to 5 by the thresholds of the rider's roster entry.
int cAIUnknown5820::getTrickGrade()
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

INCLUDE_ASM("_Unknown/tu_001551C0", reset__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::reset()
{
    MEM_fill(&Totals, 0, sizeof(Totals));
    Totals.BestTrickPoints = -1;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < 12; i++) {
        event->Type = 0;
        event++;
    }
    MEM_fill(RecentTricks, 0, sizeof(RecentTricks));
    Unknown0C = 0;
    NextRecentTrick = 0;
    CurGrabPowerPerTick = Multiplier = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evReset__14cAIUnknown5820);
#ifdef SKIP_ASM
float cAIUnknown5820::evReset()
{
    int points = getCurTrickPointsWithMult();
    if (points > 0) {
        addHUDfx(1, points, 0, 1.5f);
    }
    resetCurTrick();
    Totals.Unknown80 = 0;
    Totals.NumResets++;
    return -0.11997082f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evAddPoints__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::evAddPoints(int points)
{
    Totals.AwardPoints += points;
    addHUDfx(6, points, 0, 2.5f);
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

INCLUDE_ASM("_Unknown/tu_001551C0", addTimeBonus__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::addTimeBonus(float arg)
{
    addHUDfx(9, EA::Math::floatToInt(arg), 0, 2.5f);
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155C60__14cAIUnknown5820if);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155C60(int flag, float value)
{
    if (flag) {
        addHUDfx(11, EA::Math::floatToInt(value), 0, 2.5f);
    } else {
        addHUDfx(10, EA::Math::floatToInt(-value), 0, 5.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", showLapsLeft__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::showLapsLeft(int value)
{
    if (value >= 2) {
        addHUDfx(13, value, 0, 2.5f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155CC8__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155CC8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evCollectMultiplier__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::evCollectMultiplier(float arg)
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
        addHUDfx(12, EA::Math::floatToInt(arg), 0, -1.0f);
        Multiplier = arg;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evFrag__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::evFrag()
{
    Totals.NumFrags++;
    addHUDfx(4, 0, 0, 2.1f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", addSpeed__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::addSpeed(float value)
{
    Totals.SumSpeedKmh += value * 0.036000002f;
    Totals.SumTick += 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evSpin__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::evSpin(int angle)
{
    Angle30 = angle;
    int rounded = roundToHalfTurn(angle < 0 ? -angle : angle);
    if (rounded > Best48) {
        Best48 = rounded;
        Score += 0.06995432f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evFlip__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::evFlip(int angle)
{
    Angle34 = angle;
    int rounded = roundToHalfTurn(angle < 0 ? -angle : angle);
    if (rounded > Best4C && rounded % 360 == 0) {
        Best4C = rounded;
        Score += 0.24998979f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evGrabHold__14cAIUnknown5820i);
#ifdef SKIP_ASM
// Scores the trick begun by the number of tricks already in the run and picks its multiplier.
void cAIUnknown5820::evGrabHold(int type)
{
    int count;
    for (count = 0; count < 3; count++) {
        if (CurTrickGrabList[count] == 0) {
            break;
        }
    }
    CurGrabHoldTicks = 0;
    Score += (count + 1) * 0.04249751f;
    switch (type) {
    case 0x278:
    case 0x279:
    case 0x27A:
    case 0x27D:
    case 0x281:
    case 0x287:
    case 0x289:
    case 0x28A:
    case 0x28B:
    case 0x28D:
    case 0x28F:
    case 0x298:
    case 0x29C:
    case 0x29D:
    case 0x2A6:
        CurGrabPowerPerTick = 2.0f;
        break;
    case 0x27B:
    case 0x291:
    case 0x296:
    case 0x2A8:
        CurGrabPowerPerTick = 2.5f;
        break;
    case 0x27C:
    case 0x28E:
        CurGrabPowerPerTick = 1.25f;
        break;
    case 0x27E:
    case 0x282:
    case 0x283:
    case 0x28C:
        CurGrabPowerPerTick = 1.0f;
        break;
    case 0x27F:
    case 0x280:
    case 0x285:
    case 0x286:
    case 0x288:
        CurGrabPowerPerTick = 1.5f;
        break;
    case 0x284:
    case 0x290:
        CurGrabPowerPerTick = 1.75f;
        break;
    case 0x292:
    case 0x293:
    case 0x294:
    case 0x297:
    case 0x29B:
    case 0x2A1:
    case 0x2A3:
    case 0x2A4:
    case 0x2A5:
    case 0x2A7:
    case 0x2A9:
        CurGrabPowerPerTick = 4.0f;
        break;
    case 0x295:
    case 0x2AB:
        CurGrabPowerPerTick = 5.0f;
        break;
    case 0x299:
    case 0x29A:
    case 0x29F:
    case 0x2A0:
    case 0x2A2:
        CurGrabPowerPerTick = 3.0f;
        break;
    case 0x29E:
    case 0x2AA:
        CurGrabPowerPerTick = 3.5f;
        break;
    case 0x2AC:
    case 0x2AD:
    case 0x2AE:
    case 0x2AF:
    case 0x2B0:
    case 0x2B1:
    case 0x2B2:
    case 0x2B3:
    case 0x2B4:
    case 0x2B5:
    case 0x2B6:
    case 0x2B7:
    case 0x2B8:
    case 0x2B9:
    case 0x2BA:
    case 0x2BB:
    case 0x2BC:
    case 0x2BD:
    case 0x2BE:
    case 0x2BF:
    case 0x2C0:
    case 0x2C1:
    case 0x2C2:
    case 0x2C3:
    case 0x2C4:
    case 0x2C5:
    case 0x2C6:
    case 0x2C7:
    case 0x2C8:
    case 0x2C9:
    case 0x2CA:
    case 0x2CB:
    case 0x2CC:
    case 0x2CD:
    case 0x2CE:
    case 0x2CF:
        CurGrabPowerPerTick = 18.0f;
        break;
    case 0x2D0:
    case 0x2D1:
    case 0x2D2:
    case 0x2D3:
    case 0x2D4:
    case 0x2D5:
    case 0x2D6:
    case 0x2D7:
    case 0x2D8:
    case 0x2D9:
    case 0x2DA:
    case 0x2DB:
        CurGrabPowerPerTick = 20.0f;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", setGrabPower__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::setGrabPower(int type)
{
    switch (type) {
    case 0x278:
    case 0x279:
    case 0x27A:
    case 0x27D:
    case 0x281:
    case 0x287:
    case 0x289:
    case 0x28A:
    case 0x28B:
    case 0x28D:
    case 0x28F:
    case 0x298:
    case 0x29C:
    case 0x29D:
    case 0x2A6:
        CurGrabPowerPerTick = 2.0f;
        break;
    case 0x27B:
    case 0x291:
    case 0x296:
    case 0x2A8:
        CurGrabPowerPerTick = 2.5f;
        break;
    case 0x27C:
    case 0x28E:
        CurGrabPowerPerTick = 1.25f;
        break;
    case 0x27E:
    case 0x282:
    case 0x283:
    case 0x28C:
        CurGrabPowerPerTick = 1.0f;
        break;
    case 0x27F:
    case 0x280:
    case 0x285:
    case 0x286:
    case 0x288:
        CurGrabPowerPerTick = 1.5f;
        break;
    case 0x284:
    case 0x290:
        CurGrabPowerPerTick = 1.75f;
        break;
    case 0x292:
    case 0x293:
    case 0x294:
    case 0x297:
    case 0x29B:
    case 0x2A1:
    case 0x2A3:
    case 0x2A4:
    case 0x2A5:
    case 0x2A7:
    case 0x2A9:
        CurGrabPowerPerTick = 4.0f;
        break;
    case 0x295:
    case 0x2AB:
        CurGrabPowerPerTick = 5.0f;
        break;
    case 0x299:
    case 0x29A:
    case 0x29F:
    case 0x2A0:
    case 0x2A2:
        CurGrabPowerPerTick = 3.0f;
        break;
    case 0x29E:
    case 0x2AA:
        CurGrabPowerPerTick = 3.5f;
        break;
    case 0x2AC:
    case 0x2AD:
    case 0x2AE:
    case 0x2AF:
    case 0x2B0:
    case 0x2B1:
    case 0x2B2:
    case 0x2B3:
    case 0x2B4:
    case 0x2B5:
    case 0x2B6:
    case 0x2B7:
    case 0x2B8:
    case 0x2B9:
    case 0x2BA:
    case 0x2BB:
    case 0x2BC:
    case 0x2BD:
    case 0x2BE:
    case 0x2BF:
    case 0x2C0:
    case 0x2C1:
    case 0x2C2:
    case 0x2C3:
    case 0x2C4:
    case 0x2C5:
    case 0x2C6:
    case 0x2C7:
    case 0x2C8:
    case 0x2C9:
    case 0x2CA:
    case 0x2CB:
    case 0x2CC:
    case 0x2CD:
    case 0x2CE:
    case 0x2CF:
        CurGrabPowerPerTick = 18.0f;
        break;
    case 0x2D0:
    case 0x2D1:
    case 0x2D2:
    case 0x2D3:
    case 0x2D4:
    case 0x2D5:
    case 0x2D6:
    case 0x2D7:
    case 0x2D8:
    case 0x2D9:
    case 0x2DA:
    case 0x2DB:
        CurGrabPowerPerTick = 20.0f;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evReleaseGrab__14cAIUnknown5820if);
#ifdef SKIP_ASM
void cAIUnknown5820::evReleaseGrab(int type, float value)
{
    if (CurGrabHoldTicks >= 0) {
        int special = 0;
        int trick = 0;
        switch (type) {
        case 0x278:
            trick = 1;
            break;
        case 0x279:
            trick = 2;
            break;
        case 0x27A:
            trick = 3;
            break;
        case 0x27B:
            trick = 4;
            break;
        case 0x291:
            trick = 5;
            break;
        case 0x27C:
            trick = 6;
            break;
        case 0x27D:
            trick = 7;
            break;
        case 0x27E:
            trick = 8;
            break;
        case 0x27F:
            trick = 9;
            break;
        case 0x280:
            trick = 10;
            break;
        case 0x281:
            trick = 11;
            break;
        case 0x282:
            trick = 12;
            break;
        case 0x283:
            trick = 13;
            break;
        case 0x284:
            trick = 14;
            break;
        case 0x285:
            trick = 15;
            break;
        case 0x286:
            trick = 16;
            break;
        case 0x287:
            trick = 17;
            break;
        case 0x288:
            trick = 18;
            break;
        case 0x289:
            trick = 19;
            break;
        case 0x28A:
            trick = 20;
            break;
        case 0x28B:
            trick = 21;
            break;
        case 0x28E:
            trick = 22;
            break;
        case 0x28C:
            trick = 23;
            break;
        case 0x28D:
            trick = 24;
            break;
        case 0x28F:
            trick = 25;
            break;
        case 0x290:
            trick = 26;
            break;
        case 0x292:
            trick = 27;
            break;
        case 0x293:
            trick = 28;
            break;
        case 0x294:
            trick = 29;
            break;
        case 0x295:
            trick = 30;
            break;
        case 0x2AB:
            trick = 31;
            break;
        case 0x296:
            trick = 32;
            break;
        case 0x297:
            trick = 33;
            break;
        case 0x298:
            trick = 34;
            break;
        case 0x299:
            trick = 35;
            break;
        case 0x29A:
            trick = 36;
            break;
        case 0x29B:
            trick = 37;
            break;
        case 0x29C:
            trick = 38;
            break;
        case 0x29D:
            trick = 39;
            break;
        case 0x29E:
            trick = 40;
            break;
        case 0x29F:
            trick = 41;
            break;
        case 0x2A0:
            trick = 42;
            break;
        case 0x2A1:
            trick = 43;
            break;
        case 0x2A2:
            trick = 44;
            break;
        case 0x2A3:
            trick = 45;
            break;
        case 0x2A4:
            trick = 46;
            break;
        case 0x2A5:
            trick = 47;
            break;
        case 0x2A8:
            trick = 48;
            break;
        case 0x2A6:
            trick = 49;
            break;
        case 0x2A7:
            trick = 50;
            break;
        case 0x2A9:
            trick = 51;
            break;
        case 0x2AA:
            trick = 52;
            break;
        case 0x2AC:
            trick = 53;
            special = 1;
            break;
        case 0x2AD:
            trick = 54;
            special = 1;
            break;
        case 0x2AE:
            trick = 55;
            special = 1;
            break;
        case 0x2AF:
            trick = 56;
            special = 1;
            break;
        case 0x2B0:
            trick = 57;
            special = 1;
            break;
        case 0x2B1:
            trick = 58;
            special = 1;
            break;
        case 0x2B2:
            trick = 59;
            special = 1;
            break;
        case 0x2B3:
            trick = 60;
            special = 1;
            break;
        case 0x2B4:
            trick = 61;
            special = 1;
            break;
        case 0x2B5:
            trick = 62;
            special = 1;
            break;
        case 0x2B6:
            trick = 63;
            special = 1;
            break;
        case 0x2B7:
            trick = 64;
            special = 1;
            break;
        case 0x2B8:
            trick = 65;
            special = 1;
            break;
        case 0x2B9:
            trick = 66;
            special = 1;
            break;
        case 0x2BA:
            trick = 67;
            special = 1;
            break;
        case 0x2BB:
            trick = 68;
            special = 1;
            break;
        case 0x2BC:
            trick = 69;
            special = 1;
            break;
        case 0x2BD:
            trick = 70;
            special = 1;
            break;
        case 0x2BE:
            trick = 71;
            special = 1;
            break;
        case 0x2BF:
            trick = 72;
            special = 1;
            break;
        case 0x2C0:
            trick = 73;
            special = 1;
            break;
        case 0x2C1:
            trick = 74;
            special = 1;
            break;
        case 0x2C2:
            trick = 75;
            special = 1;
            break;
        case 0x2C3:
            trick = 76;
            special = 1;
            break;
        case 0x2C4:
            trick = 77;
            special = 1;
            break;
        case 0x2C5:
            trick = 78;
            special = 1;
            break;
        case 0x2C6:
            trick = 79;
            special = 1;
            break;
        case 0x2C7:
            trick = 80;
            special = 1;
            break;
        case 0x2C8:
            trick = 81;
            special = 1;
            break;
        case 0x2C9:
            trick = 82;
            special = 1;
            break;
        case 0x2CA:
            trick = 83;
            special = 1;
            break;
        case 0x2CB:
            trick = 84;
            special = 1;
            break;
        case 0x2CC:
            trick = 85;
            special = 1;
            break;
        case 0x2CD:
            trick = 86;
            special = 1;
            break;
        case 0x2CE:
            trick = 87;
            special = 1;
            break;
        case 0x2CF:
            trick = 88;
            special = 1;
            break;
        case 0x2D0:
            trick = 89;
            special = 1;
            break;
        case 0x2D1:
            trick = 90;
            special = 1;
            break;
        case 0x2D2:
            trick = 91;
            special = 1;
            break;
        case 0x2D3:
            trick = 92;
            special = 1;
            break;
        case 0x2D4:
            trick = 93;
            special = 1;
            break;
        case 0x2D5:
            trick = 94;
            special = 1;
            break;
        case 0x2D6:
            trick = 95;
            special = 1;
            break;
        case 0x2D7:
            trick = 96;
            special = 1;
            break;
        case 0x2D8:
            trick = 97;
            special = 1;
            break;
        case 0x2D9:
            trick = 98;
            special = 1;
            break;
        case 0x2DA:
            trick = 99;
            special = 1;
            break;
        case 0x2DB:
            trick = 100;
            special = 1;
            break;
        }
        addGrab(trick);
        if (special) {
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

INCLUDE_ASM("_Unknown/tu_001551C0", evLateSpin__14cAIUnknown5820i);
#ifdef SKIP_ASM
// Ends the run: scores the trick being made when it can be named, clears the run and starts its record afresh.
float cAIUnknown5820::evLateSpin(int type)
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

INCLUDE_ASM("_Unknown/tu_001551C0", evTakeoff__14cAIUnknown5820iiii);
#ifdef SKIP_ASM
float cAIUnknown5820::evTakeoff(int arg1, int rail, int arg3, int arg4)
{
    if (func_00157C50()) {
        gpBXAudio->Unknown6E04 = 1;
        gpBXAudio->Unknown6E00 = 0;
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
            addHUDfx(2, points, getCurTrickPoints(), 2.5f);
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156898__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00156898()
{
    if (!Unknown40) {
        Unknown40 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getComboPoints__14cAIUnknown5820i);
#ifdef SKIP_ASM
int cAIUnknown5820::getComboPoints(int count)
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

INCLUDE_ASM("_Unknown/tu_001551C0", getComboCount__14cAIUnknown5820i);
#ifdef SKIP_ASM
int cAIUnknown5820::getComboCount(int points)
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

INCLUDE_ASM("_Unknown/tu_001551C0", getAirTimeBonus__14cAIUnknown5820f);
#ifdef SKIP_ASM
// The bonus for a time: 1000 points for each second from the fourth.
int cAIUnknown5820::getAirTimeBonus(float seconds)
{
    int points = 0;
    if (seconds >= 4.0f) {
        points = static_cast<int>(seconds - 4.0f + 1.0f) * 1000;
    }
    return points;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", evLand__14cAIUnknown5820iii);
#ifdef SKIP_ASM
// Ends a trick: names it, scores it and clears the state for the next one.
float cAIUnknown5820::evLand(int rail, int arg2, int arg3)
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
        if (trick.land == 3 || trick.takeoff == 2 || trick.takeoff == 3 || trick.toLate == 1 || Unknown1C) {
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
    if (trick.land != 3) {
        if (Totals.Unknown80 >= 2) {
            points += getComboPoints(Totals.Unknown80);
            addHUDfx(15, getComboPoints(Totals.Unknown80), 0, 2.2f);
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
            addHUDfx(16, bonus, 0, 2.2f);
            points += bonus;
        }
    }
    if (points > 0) {
        if (repeats > 0) {
            addHUDfx(3, points, getCurTrickPoints(), 2.5f);
        } else {
            addHUDfx(2, points, getCurTrickPoints(), 2.5f);
        }
        Totals.TotalPoints += points;
        int level = func_0019E7A0(points, 0);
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

INCLUDE_ASM("_Unknown/tu_001551C0", evWipeout__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::evWipeout(int arg)
{
    Totals.Unknown80 = 0;
    if (arg) {
        Totals.NumDeaths++;
        addHUDfx(5, 0, 0, 1.5f);
    } else {
        Totals.NumWipeouts++;
    }
    int points = getCurTrickPointsWithMult();
    if (points > 0) {
        addHUDfx(1, points, 0, 1.5f);
    }
    resetCurTrick();
    return -0.09999456f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", update__14cAIUnknown5820);
#ifdef SKIP_ASM
// One frame: advances the counters, scores the time in the air or on a rail and ends the events that are over.
void cAIUnknown5820::update()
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
    for (int i = 0; i < 12; i++) {
        tRiderScoreEvent* event = &Events[i];
        if (event->Type && event->Duration > 0.0f) {
            event->Time += 1.0f / 60.0f;
            if (event->Time >= event->Duration) {
                event->Type = 0;
            }
        }
    }
    if (Unknown0C) {
        Totals.TotalPoints = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", resetCurTrick__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::resetCurTrick()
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
    removeHUDfx(12);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", addTrick__14cAIUnknown5820PC13tTrickNameDefi);
#ifdef SKIP_ASM
// Names a trick and announces it.
void cAIUnknown5820::addTrick(const tTrickNameDef* trick, int arg)
{
    LastTrick = *trick;
    gGenTrickName(LastTrickName, trick);
    if (func_00157C50()) {
        if (arg && D_0032B390.Roster.Mode != 6) {
            func_002333E0(gpBXAudio, Rider);
        } else {
            gpBXAudio->SayTrick(Rider, trick, getCurTrickPointsWithMult());
        }
    }
    if (arg) {
        addHUDfx(8, 0, 0, 3.0002961f);
    } else {
        addHUDfx(7, 0, 0, 3.0002961f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", roundToHalfTurn__14cAIUnknown5820i);
#ifdef SKIP_ASM
// The angle rounded to the nearest half turn.
int cAIUnknown5820::roundToHalfTurn(int angle)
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

INCLUDE_ASM("_Unknown/tu_001551C0", addGrab__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::addGrab(int type)
{
    for (int i = 0; i < 3; i++) {
        if (CurTrickGrabList[i] == 0) {
            CurTrickGrabList[i] = type;
            break;
        }
        if (CurTrickGrabList[i] == type) {
            if (i == 2 || CurTrickGrabList[i + 1] == 0) {
                CurTrickGrabList[i] = type;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", addToHistory__14cAIUnknown5820PC13tTrickNameDef);
#ifdef SKIP_ASM
// 82.8%, see doc/problematic_functions.md
// How many of the last tricks were this one. The trick takes the place of the oldest.
int cAIUnknown5820::addToHistory(const tTrickNameDef* trick)
{
    int count = 0;
    for (int i = 0; i < 5; i++) {
        const tTrickNameDef* last = &RecentTricks[i];
        if (last->special == trick->special && last->grab == trick->grab && last->lateGrab == trick->lateGrab &&
            last->spin == trick->spin && last->postSpin == trick->postSpin && last->monster == trick->monster &&
            last->railSpin == trick->railSpin && last->flip == trick->flip && last->rail == trick->rail &&
            last->takeoff == trick->takeoff && last->land == trick->land && last->reps == trick->reps &&
            last->orient == trick->orient && last->toLate == trick->toLate &&
            trick->lateGrab != 0x65 && trick->special != 0x2C) {
            count++;
        }
    }
    RecentTricks[NextRecentTrick] = *trick;
    NextRecentTrick = (NextRecentTrick + 1) % 5;
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", removeHUDfx__14cAIUnknown5820i);
#ifdef SKIP_ASM
// Ends the events of a type.
void cAIUnknown5820::removeHUDfx(int type)
{
    for (int i = 0; i < 12; i++) {
        tRiderScoreEvent* event = &Events[i];
        if (event->Type == type) {
            event->Type = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", addHUDfx__14cAIUnknown5820iiif);
#ifdef SKIP_ASM
// Shows an event: in the place of the last one of its kind, or in a free one.
void cAIUnknown5820::addHUDfx(int type, int value, int arg, float duration)
{
    int index = -1;
    float best = 1.0f;
    if (type == 7 || type == 8) {
        for (int i = 0; i < 12; i++) {
            if (Events[i].getType() == 7 || Events[i].getType() == 8) {
                index = i;
                break;
            }
        }
    }
    if (type == 12) {
        for (int i = 0; i < 12; i++) {
            if (Events[i].Type == 12) {
                index = i;
                break;
            }
        }
    }
    if (index < 0) {
        for (int i = 0; i < 12; i++) {
            if (Events[i].Type == 0) {
                index = i;
                break;
            }
            if (Events[i].getProgress() < best) {
                index = i;
            }
        }
    }
    Events[index].set(type, value, arg, duration);
    func_00233220(gpBXAudio, Rider, type, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", buildTrickName__14cAIUnknown5820P13tTrickNameDefiii);
#ifdef SKIP_ASM
// Works out which trick was made; 0 if it was none.
int cAIUnknown5820::buildTrickName(tTrickNameDef* trick, int arg2, int type, int arg4)
{
    MEM_fill(trick, 0, sizeof(*trick));
    if (InitTrickIsFakie) {
        Angle30 = -Angle30;
    }
    if (InitTrickRailslideMode == 4) {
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
        if (CurTrickGrabList[grabs] == 0) {
            break;
        }
    }
    if (InitTrickRailslideMode) {
        if (InitTrickIsFakie) {
            trick->takeoff = 3;
        } else {
            trick->takeoff = 2;
        }
    } else if (Unknown18) {
        trick->takeoff = 4;
    } else if (InitTrickIsFakie) {
        trick->takeoff = 1;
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
    if (trick->special == 0) {
        if (spins > 0) {
            if (Angle30 > 0) {
                trick->orient = 2;
            } else {
                trick->orient = 1;
            }
        }
        if (flips == 0) {
            trick->spin = spins;
        }
        trick->reps = flips;
        if (flips > 0) {
            if (reps > 0 && reps == flips) {
                if (Angle34 > 0) {
                    trick->flip = 4;
                } else {
                    trick->flip = 3;
                }
            } else {
                if (Angle34 > 0) {
                    trick->flip = 1;
                } else {
                    trick->flip = 2;
                }
            }
        }
    }
    if (flips > 0 && spins != flips * 3 && spins < 11) {
        trick->postSpin = spins;
    }
    if (arg2) {
        trick->land = 3;
    } else if (trick->special == 0 && (reps == 0 || trick->postSpin != 0)) {
        if (type && !InitTrickIsFakie) {
            trick->land = 2;
        } else if (spins == 0 && flips == 0 && grabs > 0) {
            trick->land = 1;
        }
    }
    if (grabs > 0) {
        trick->grab = CurTrickGrabList[0];
        if (grabs >= 2) {
            trick->toLate = 1;
            if (grabs == 2) {
                trick->lateGrab = CurTrickGrabList[1];
            } else {
                trick->lateGrab = 0x65;
            }
        }
    }
    if (unnamed) {
        MEM_fill(trick, 0, sizeof(*trick));
        trick->special = 0x2C;
    }
    return flips > 0 || spins > 0 || grabs > 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", getTrickName__14cAIUnknown5820);
#ifdef SKIP_ASM
const char* cAIUnknown5820::getTrickName()
{
    return LastTrickName;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", writeToReplayFrame__14cAIUnknown5820P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown5820::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateMarker = 0xDEADBF1F;
    StateSize = 0x24C;
    frame->write(reinterpret_cast<const char*>(this), 0x24C);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", readFromReplayFrame__14cAIUnknown5820P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown5820::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x24C);
    gGenTrickName(LastTrickName, &LastTrick);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", checkTrickGoals__14cAIUnknown5820PC13tTrickNameDef);
#ifdef SKIP_ASM
// Checks the trick against the lesson's, or against the rider's list of tricks to do.
void cAIUnknown5820::checkTrickGoals(const tTrickNameDef* trick)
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
    tAIUnknownSlotInfo* info = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(id));
    if (cAppMan::TheAppMan->Game->LessonMan) {
        if (isSameTrick(trick,
                          &getTrickDef(info->Rider, cAppMan::TheAppMan->Game->LessonMan->Unknown4E8)->Name)) {
            cAppMan::TheAppMan->Game->LessonMan->func_0014C2A8();
        } else {
            cAppMan::TheAppMan->Game->LessonMan->func_0014C2B8();
        }
        return;
    }
    for (int i = 0; i < 30; i++) {
        if (isSameTrick(trick, &getTrickDef(info->Rider, i)->Name)) {
            int bit = 1 << i;
            if (!(info->Unknown08 & bit) && !(info->Unknown04 & bit) && getPage(i) == info->countCompletePages()) {
                found = true;
                *D_0032B390.func_00163F50(Rider->Entry->SlotId) |= bit;
                info->Unknown08 |= bit;
            }
        }
    }
    if (found) {
        addHUDfx(17, 0, 0, 1.2f);
        gpBXAudio->PlayTrickGoalSound();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", isSameTrick__14cAIUnknown5820PC13tTrickNameDefT1);
#ifdef SKIP_ASM
// Whether two tricks are the same for a lesson: rail, takeoff, land, orient and toLate don't count.
bool cAIUnknown5820::isSameTrick(const tTrickNameDef* a, const tTrickNameDef* b)
{
    if (a->special == b->special && a->grab == b->grab && a->lateGrab == b->lateGrab && a->spin == b->spin
        && a->postSpin == b->postSpin && a->flip == b->flip && a->reps == b->reps) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157C50__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::func_00157C50()
{
    return cAppMan::TheAppMan->Game->isFocusRider(Rider->AIIndex) && Rider->FinishTime < 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", _GLOBAL_$I$gGenTrickName__FPcPC13tTrickNameDef);

INCLUDE_RODATA("_Unknown/tu_001551C0", D_00371168);

