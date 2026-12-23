#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include <stdio.h>
#include "string.h"
#include "math/eamath.h"

// The strings of each part of a trick's name.
extern const char* D_00320970[];
extern const char* D_00320988[];
extern const char* D_00320998[];
extern const char* D_003209C8[];
extern const char* D_003209D8[];
extern const char* D_003209F0[];
extern const char* D_00320AA8[];
extern const char* D_00320AD8[];
extern const char* D_00320AE8[];
extern const char* D_00320B08[];
extern const char* D_00320B20[];
extern const char* D_00320B50[];
extern const char* D_00320B58[];
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", gGenTrickName__FPcPC13tTrickNameDef);
#ifdef SKIP_ASM
// Builds a trick's display name from the string of each of its parts.
void gGenTrickName(char* destBuf, const tTrickNameDef* name)
{
    sprintf(destBuf, "%s%s%s%s%s%s%s%s%s%s%s%s%s%s", D_00320B08[name->rail], D_00320B20[name->railSpin],
            D_00320970[name->takeoff], D_00320988[name->orient], D_00320998[name->spin], D_003209C8[name->reps],
            D_003209D8[name->flip], D_003209F0[name->special], D_00320AA8[name->postSpin], D_00320B58[name->grab],
            D_00320B50[name->toLate], D_00320B58[name->lateGrab], D_00320AD8[name->land], D_00320AE8[name->monster]);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", __14cAIUnknown5820);
#ifdef SKIP_ASM
cAIUnknown5820::cAIUnknown5820()
{
    Unknown24C = 0;
    func_00155A20();
    func_00155AA8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155410__14cAIUnknown5820);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00155410()
{
    float value = Score * 0.6786545f;
    return value < 0.0f ? 0.0f : value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155440__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::func_00155440()
{
    float value = Multiplier * Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = EA::Math::floatToInt(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_001554C0__14cAIUnknown5820);
#ifdef SKIP_ASM
int cAIUnknown5820::func_001554C0()
{
    float value = Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = EA::Math::floatToInt(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155538__14cAIUnknown5820Pi);
#ifdef SKIP_ASM
char* cAIUnknown5820::func_00155538(int* flag)
{
    *flag = 0;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < 12; i++, event++) {
        int type = event->Type;
        *flag = type == 8;
        if (*flag || type == 7) {
            return Unknown250;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155588__14cAIUnknown5820);
#ifdef SKIP_ASM
// Grades the run's points from 0 (best) to 5 by the thresholds of the rider's roster entry.
int cAIUnknown5820::func_00155588()
{
    int points = func_00155440();
    int step = reinterpret_cast<cBoarder*>(Unknown24C)->Unknown464->Unknown74;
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155A20__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155A20()
{
    MEM_fill(&Unknown74, 0, sizeof(Unknown74));
    char* values = Unknown130;
    Unknown74.Unknown70 = -1;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < 12; i++) {
        event->Type = 0;
        event++;
    }
    MEM_fill(values, 0, sizeof(Unknown130));
    Unknown0C = 0;
    Unknown158 = 0;
    Unknown2C = Multiplier = 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155AA8__14cAIUnknown5820);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00155AA8()
{
    int points = func_00155440();
    if (points > 0) {
        func_00157330(1, points, 0, 1.5f);
    }
    func_00157008();
    Unknown74.Unknown80 = 0;
    Unknown74.Unknown18++;
    return -0.11997082f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155B10__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00155B10(int points)
{
    Unknown74.AwardPoints += points;
    func_00157330(6, points, 0, 2.5f);
    if (points == 500) {
        Unknown74.Awards500++;
    }
    if (points == 2000) {
        Unknown74.Awards2000++;
    }
    if (points == 5000) {
        Unknown74.Awards5000++;
    }
    return 0.04001183f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155BB8__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155BB8(float arg)
{
    func_00157330(9, EA::Math::floatToInt(arg), 0, 2.5f);
    if (EA::Math::floatToInt(arg) == 1) {
        Unknown74.Unknown30++;
    }
    if (EA::Math::floatToInt(arg) == 5) {
        Unknown74.Unknown34++;
    }
    if (EA::Math::floatToInt(arg) == 10) {
        Unknown74.Unknown38++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155C60__14cAIUnknown5820if);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155C60(int flag, float value)
{
    if (flag) {
        func_00157330(11, EA::Math::floatToInt(value), 0, 2.5f);
    } else {
        func_00157330(10, EA::Math::floatToInt(-value), 0, 5.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155CA0__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155CA0(int value)
{
    if (value >= 2) {
        func_00157330(13, value, 0, 2.5f);
    }
}
#endif

void func_00155CC8()
{
}

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155CD0__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155CD0(float arg)
{
    if (EA::Math::floatToInt(arg) == 2) {
        Unknown74.Unknown3C++;
    }
    if (EA::Math::floatToInt(arg) == 3) {
        Unknown74.Unknown40++;
    }
    if (EA::Math::floatToInt(arg) == 5) {
        Unknown74.Unknown44++;
    }
    if (arg > Multiplier) {
        func_00157330(12, EA::Math::floatToInt(arg), 0, -1.0f);
        Multiplier = arg;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155D98__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155D98()
{
    Unknown74.Unknown48++;
    func_00157330(4, 0, 0, 2.1f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155DC8__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155DC8(float value)
{
    Unknown74.Unknown68 += value * 0.036000002f;
    Unknown74.Unknown6C += 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155E00__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155E00(int angle)
{
    Angle30 = angle;
    int rounded = func_00157198(angle < 0 ? -angle : angle);
    if (rounded > Best48) {
        Best48 = rounded;
        Score += 0.06995432f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155E68__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155E68(int angle)
{
    Angle34 = angle;
    int rounded = func_00157198(angle < 0 ? -angle : angle);
    if (rounded > Best4C && rounded % 360 == 0) {
        Best4C = rounded;
        Score += 0.24998979f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155EE8__14cAIUnknown5820i);
#ifdef SKIP_ASM
// Scores the trick begun by the number of tricks already in the run and picks its multiplier.
void cAIUnknown5820::func_00155EE8(int type)
{
    int count;
    for (count = 0; count < 3; count++) {
        if (Unknown60[count] == 0) {
            break;
        }
    }
    Unknown38 = 0;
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
        Unknown2C = 2.0f;
        break;
    case 0x27B:
    case 0x291:
    case 0x296:
    case 0x2A8:
        Unknown2C = 2.5f;
        break;
    case 0x27C:
    case 0x28E:
        Unknown2C = 1.25f;
        break;
    case 0x27E:
    case 0x282:
    case 0x283:
    case 0x28C:
        Unknown2C = 1.0f;
        break;
    case 0x27F:
    case 0x280:
    case 0x285:
    case 0x286:
    case 0x288:
        Unknown2C = 1.5f;
        break;
    case 0x284:
    case 0x290:
        Unknown2C = 1.75f;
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
        Unknown2C = 4.0f;
        break;
    case 0x295:
    case 0x2AB:
        Unknown2C = 5.0f;
        break;
    case 0x299:
    case 0x29A:
    case 0x29F:
    case 0x2A0:
    case 0x2A2:
        Unknown2C = 3.0f;
        break;
    case 0x29E:
    case 0x2AA:
        Unknown2C = 3.5f;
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
        Unknown2C = 18.0f;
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
        Unknown2C = 20.0f;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156050__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00156050(int type)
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
        Unknown2C = 2.0f;
        break;
    case 0x27B:
    case 0x291:
    case 0x296:
    case 0x2A8:
        Unknown2C = 2.5f;
        break;
    case 0x27C:
    case 0x28E:
        Unknown2C = 1.25f;
        break;
    case 0x27E:
    case 0x282:
    case 0x283:
    case 0x28C:
        Unknown2C = 1.0f;
        break;
    case 0x27F:
    case 0x280:
    case 0x285:
    case 0x286:
    case 0x288:
        Unknown2C = 1.5f;
        break;
    case 0x284:
    case 0x290:
        Unknown2C = 1.75f;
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
        Unknown2C = 4.0f;
        break;
    case 0x295:
    case 0x2AB:
        Unknown2C = 5.0f;
        break;
    case 0x299:
    case 0x29A:
    case 0x29F:
    case 0x2A0:
    case 0x2A2:
        Unknown2C = 3.0f;
        break;
    case 0x29E:
    case 0x2AA:
        Unknown2C = 3.5f;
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
        Unknown2C = 18.0f;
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
        Unknown2C = 20.0f;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156148__14cAIUnknown5820if);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00156148(int type, float value)
{
    if (Unknown38 >= 0) {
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
        func_001571E0(trick);
        if (special) {
            Unknown5C++;
        } else {
            Unknown58++;
        }
        float time = Unknown38 * (1.0f / 60.0f);
        Unknown50 += time;
        Unknown54 = time < Unknown54 ? Unknown54 : time;
        Score += value * 0.04500384f * Unknown2C;
        Unknown38 = -1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156568__14cAIUnknown5820i);
#ifdef SKIP_ASM
// Ends the run: scores the trick being made when it can be named, clears the run and starts its record afresh.
float cAIUnknown5820::func_00156568(int type)
{
    tTrickNameDef trick;
    if (func_00157490(&trick, 0, type, 0)) {
        func_00157088(&trick, func_00157268(&trick) > 0);
    }
    Angle30 = 0;
    Angle34 = 0;
    Best48 = 0;
    Best4C = 0;
    Unknown40 = 0;
    Unknown20 = 0;
    Unknown38 = -1;
    Unknown3C = -1;
    MEM_fill(Unknown60, 0, sizeof(Unknown60));
    func_00156618(type, 0, 0, 1);
    return 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156618__14cAIUnknown5820iiii);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00156618(int arg1, int rail, int arg3, int arg4)
{
    if (func_00157C50()) {
        D_00343050->Unknown6E04 = 1;
        D_00343050->Unknown6E00 = 0;
    }
    float score = 0.0f;
    if (Unknown20) {
        Angle30 = func_00157198(Angle30);
        int turns = Angle30 / 180;
        int spins = turns < 0 ? -turns : turns;
        float time = Unknown3C * (1.0f / 60.0f);
        Unknown74.Unknown0C++;
        Unknown74.Unknown58 += time;
        if (time > Unknown74.Unknown64) {
            Unknown74.Unknown64 = time;
        }
        if (time > 1.0f) {
            Unknown74.Unknown80++;
        }
        tTrickNameDef trick;
        MEM_fill(&trick, 0, sizeof(trick));
        trick.rail = rail;
        trick.railSpin = spins;
        func_00157088(&trick, 0);
        func_001579E0(&trick);
        score = func_00155410();
        int points = func_00155440();
        if (points > 0) {
            func_00157330(2, points, func_001554C0(), 2.5f);
            Unknown74.Unknown7C += points;
            if (points > Unknown74.Unknown70) {
                Unknown74.Unknown70 = points;
                Unknown74.Unknown74 = trick;
            }
        }
        func_00157008();
        if (arg1) {
            Multiplier = 1.3f;
        } else {
            Multiplier = 1.0f;
        }
    }
    if (Unknown44 < 0) {
        Unknown44 = 0;
    }
    Unknown10 = arg1;
    Unknown14 = arg3;
    Unknown20 = rail;
    Unknown18 = arg4;
    Unknown1C = arg4 && func_00155440() > 0;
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_001568B0__14cAIUnknown5820i);
#ifdef SKIP_ASM
int cAIUnknown5820::func_001568B0(int count)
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156900__14cAIUnknown5820i);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156968);

INCLUDE_ASM("_Unknown/tu_001551C0", func_001569B0);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156DE0__14cAIUnknown5820i);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156E80__14cAIUnknown5820);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157008__14cAIUnknown5820);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157088__14cAIUnknown5820PC13tTrickNameDefi);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157198__14cAIUnknown5820i);

INCLUDE_ASM("_Unknown/tu_001551C0", func_001571E0__14cAIUnknown5820i);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157268__14cAIUnknown5820PC13tTrickNameDef);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157308);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157330__14cAIUnknown5820iiif);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157490__14cAIUnknown5820P13tTrickNameDefiii);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157978__14cAIUnknown5820);
#ifdef SKIP_ASM
const char* cAIUnknown5820::func_00157978()
{
    return Unknown250;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157980__14cAIUnknown5820P14cBxReplayFrame);

INCLUDE_ASM("_Unknown/tu_001551C0", func_001579A8__14cAIUnknown5820P14cBxReplayFrame);

INCLUDE_ASM("_Unknown/tu_001551C0", func_001579E0__14cAIUnknown5820PC13tTrickNameDef);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157C18);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157C50__14cAIUnknown5820);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157CB0);
