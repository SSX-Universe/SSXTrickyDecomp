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

// The named tricks, by the half turns and the flips.
extern int D_00320CF0[21][7];
extern int D_00320F40[21][7];

int func_0019E7A0(int points, tARGB* colour); // the colour for a score and its index
void func_00233220(cBXAudio* audio, cBoarder* rider, int kind, int value);
void func_002333E0(cBXAudio* audio, cBoarder* rider);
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
    int step = Unknown24C->Unknown464->Unknown74;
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
    Unknown74.Unknown70 = -1;
    tRiderScoreEvent* event = Events;
    for (int i = 0; i < 12; i++) {
        event->Type = 0;
        event++;
    }
    MEM_fill(Unknown130, 0, sizeof(Unknown130));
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155CC8__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155CC8()
{
}
#endif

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
#ifdef SKIP_ASM
int cAIUnknown5820::func_00156900(int points)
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156968__14cAIUnknown5820f);
#ifdef SKIP_ASM
// The bonus for a time: 1000 points for each second from the fourth.
int cAIUnknown5820::func_00156968(float seconds)
{
    int points = 0;
    if (seconds >= 4.0f) {
        points = static_cast<int>(seconds - 4.0f + 1.0f) * 1000;
    }
    return points;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_001569B0__14cAIUnknown5820iii);
#ifdef SKIP_ASM
// Ends a trick: names it, scores it and clears the state for the next one.
float cAIUnknown5820::func_001569B0(int rail, int arg2, int arg3)
{
    tTrickNameDef trick;
    int repeats = 0;
    int named = func_00157490(&trick, rail, arg2, arg3);
    if (named) {
        Unknown74.Unknown80++;
        if (Unknown20) {
            Score += 0.19997726f;
        }
        if (rail) {
            Score += 0.18001097f;
        }
        if (!Unknown18) {
            repeats = func_00157268(&trick);
        }
        func_00157088(&trick, repeats > 0);
        func_001579E0(&trick);
        if (trick.land == 3 || trick.takeoff == 2 || trick.takeoff == 3 || trick.toLate == 1 || Unknown1C) {
            func_00155CC8();
        }
    } else {
        repeats = 0;
        if (Unknown1C) {
            func_00155CC8();
        }
    }
    if (Unknown24C->Unknown418 >= 0) {
        func_00157008();
        Multiplier = 1.0f;
        return 0.0f;
    }
    int divisor = repeats + 1;
    float score = func_00155410() / divisor;
    Unknown74.Unknown00 += Angle30 < 0 ? -Angle30 : Angle30;
    Unknown74.Unknown04 += Angle34 < 0 ? -Angle34 : Angle34;
    Unknown74.Unknown54 += Unknown50;
    Unknown74.Unknown08 += Unknown58;
    Unknown74.Unknown14 += Unknown5C;
    Unknown74.Unknown60 = Unknown54 < Unknown74.Unknown60 ? Unknown74.Unknown60 : Unknown54;
    int points = func_00155440() / divisor;
    if (trick.land != 3) {
        if (Unknown74.Unknown80 >= 2) {
            points += func_001568B0(Unknown74.Unknown80);
            func_00157330(15, func_001568B0(Unknown74.Unknown80), 0, 2.2f);
        }
        Unknown74.Unknown80 = 0;
    }
    float time = Unknown44 * (1.0f / 60.0f);
    if (time > 0.0f) {
        Unknown74.Unknown50 += time;
        if (time > Unknown74.Unknown5C) {
            Unknown74.Unknown5C = time;
        }
        int bonus = func_00156968(time);
        if (bonus > 0) {
            func_00157330(16, bonus, 0, 2.2f);
            points += bonus;
        }
    }
    if (points > 0) {
        if (repeats > 0) {
            func_00157330(3, points, func_001554C0(), 2.5f);
        } else {
            func_00157330(2, points, func_001554C0(), 2.5f);
        }
        Unknown74.Unknown7C += points;
        int level = func_0019E7A0(points, 0);
        if (level >= 0) {
            Unknown74.Unknown84[level]++;
        }
        Unknown74.Unknown10++;
    }
    if (named && points > Unknown74.Unknown70) {
        Unknown74.Unknown70 = points;
        Unknown74.Unknown74 = trick;
    }
    if (rail) {
        int frames = Unknown3C;
        func_00157008();
        Unknown3C = frames + 1;
    } else {
        func_00157008();
    }
    Unknown20 = rail;
    Multiplier = 1.0f;
    return score;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156DE0__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00156DE0(int arg)
{
    Unknown74.Unknown80 = 0;
    if (arg) {
        Unknown74.Unknown4C++;
        func_00157330(5, 0, 0, 1.5f);
    } else {
        Unknown74.Unknown1C++;
    }
    int points = func_00155440();
    if (points > 0) {
        func_00157330(1, points, 0, 1.5f);
    }
    func_00157008();
    return -0.09999456f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156E80__14cAIUnknown5820);
#ifdef SKIP_ASM
// One frame: advances the counters, scores the time in the air or on a rail and ends the events that are over.
void cAIUnknown5820::func_00156E80()
{
    if (Unknown44 >= 0) {
        Unknown44++;
    }
    if (Unknown38 >= 0) {
        Unknown38++;
        Score += Unknown2C * 0.00075006403f;
    }
    if (Unknown3C >= 0) {
        Unknown3C++;
        float speed = ~static_cast<t4Vector&>(Unknown24C->Unknown150);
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
        Unknown74.Unknown7C = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157008__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00157008()
{
    Angle30 = 0;
    Angle34 = 0;
    Best48 = 0;
    Best4C = 0;
    Score = 0.0f;
    Unknown40 = 0;
    Unknown20 = 0;
    Unknown50 = 0.0f;
    Unknown54 = 0.0f;
    Unknown58 = 0;
    Unknown5C = 0;
    Unknown38 = -1;
    Unknown3C = -1;
    Unknown44 = -1;
    Multiplier = 1.0f;
    MEM_fill(Unknown60, 0, sizeof(Unknown60));
    func_00157308(12);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157088__14cAIUnknown5820PC13tTrickNameDefi);
#ifdef SKIP_ASM
// Names a trick and announces it.
void cAIUnknown5820::func_00157088(const tTrickNameDef* trick, int arg)
{
    Unknown6C = *trick;
    gGenTrickName(Unknown250, trick);
    if (func_00157C50()) {
        if (arg && D_0032DE8C != 6) {
            func_002333E0(D_00343050, Unknown24C);
        } else {
            D_00343050->func_00232498(Unknown24C, trick, func_00155440());
        }
    }
    if (arg) {
        func_00157330(8, 0, 0, 3.0002961f);
    } else {
        func_00157330(7, 0, 0, 3.0002961f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157198__14cAIUnknown5820i);
#ifdef SKIP_ASM
// The angle rounded to the nearest half turn.
int cAIUnknown5820::func_00157198(int angle)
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_001571E0__14cAIUnknown5820i);
#ifdef SKIP_ASM
void cAIUnknown5820::func_001571E0(int type)
{
    for (int i = 0; i < 3; i++) {
        if (Unknown60[i] == 0) {
            Unknown60[i] = type;
            break;
        }
        if (Unknown60[i] == type) {
            if (i == 2 || Unknown60[i + 1] == 0) {
                Unknown60[i] = type;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157268__14cAIUnknown5820PC13tTrickNameDef);
#ifdef SKIP_ASM
// 82.8%, see doc/problematic_functions.md
// How many of the last tricks were this one. The trick takes the place of the oldest.
int cAIUnknown5820::func_00157268(const tTrickNameDef* trick)
{
    int count = 0;
    for (int i = 0; i < 5; i++) {
        const tTrickNameDef* last = &Unknown130[i];
        if (last->special == trick->special && last->grab == trick->grab && last->lateGrab == trick->lateGrab &&
            last->spin == trick->spin && last->postSpin == trick->postSpin && last->monster == trick->monster &&
            last->railSpin == trick->railSpin && last->flip == trick->flip && last->rail == trick->rail &&
            last->takeoff == trick->takeoff && last->land == trick->land && last->reps == trick->reps &&
            last->orient == trick->orient && last->toLate == trick->toLate &&
            trick->lateGrab != 0x65 && trick->special != 0x2C) {
            count++;
        }
    }
    Unknown130[Unknown158] = *trick;
    Unknown158 = (Unknown158 + 1) % 5;
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157308__14cAIUnknown5820i);
#ifdef SKIP_ASM
// Ends the events of a type.
void cAIUnknown5820::func_00157308(int type)
{
    for (int i = 0; i < 12; i++) {
        tRiderScoreEvent* event = &Events[i];
        if (event->Type == type) {
            event->Type = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157330__14cAIUnknown5820iiif);
#ifdef SKIP_ASM
// Shows an event: in the place of the last one of its kind, or in a free one.
void cAIUnknown5820::func_00157330(int type, int value, int arg, float duration)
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
    func_00233220(D_00343050, Unknown24C, type, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157490__14cAIUnknown5820P13tTrickNameDefiii);
#ifdef SKIP_ASM
// Works out which trick was made; 0 if it was none.
int cAIUnknown5820::func_00157490(tTrickNameDef* trick, int arg2, int type, int arg4)
{
    MEM_fill(trick, 0, sizeof(*trick));
    if (Unknown10) {
        Angle30 = -Angle30;
    }
    if (Unknown20 == 4) {
        Angle34 = -Angle34;
    }
    Angle30 = func_00157198(Angle30);
    Angle34 = func_00157198(Angle34);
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
        if (Unknown60[grabs] == 0) {
            break;
        }
    }
    if (Unknown20) {
        if (Unknown10) {
            trick->takeoff = 3;
        } else {
            trick->takeoff = 2;
        }
    } else if (Unknown18) {
        trick->takeoff = 4;
    } else if (Unknown10) {
        trick->takeoff = 1;
    }
    if (spinIndex < 21 && flipIndex < 7) {
        if (Unknown14 && arg4) {
            trick->special = D_00320F40[spinIndex][flipIndex];
        } else {
            trick->special = D_00320CF0[spinIndex][flipIndex];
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
        if (type && !Unknown10) {
            trick->land = 2;
        } else if (spins == 0 && flips == 0 && grabs > 0) {
            trick->land = 1;
        }
    }
    if (grabs > 0) {
        trick->grab = Unknown60[0];
        if (grabs >= 2) {
            trick->toLate = 1;
            if (grabs == 2) {
                trick->lateGrab = Unknown60[1];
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157978__14cAIUnknown5820);
#ifdef SKIP_ASM
const char* cAIUnknown5820::func_00157978()
{
    return Unknown250;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157980__14cAIUnknown5820P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00157980(cBxReplayFrame* frame)
{
    StateMarker = 0xDEADBF1F;
    StateSize = 0x24C;
    frame->write(reinterpret_cast<const char*>(this), 0x24C);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_001579A8__14cAIUnknown5820P14cBxReplayFrame);
#ifdef SKIP_ASM
void cAIUnknown5820::func_001579A8(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), 0x24C);
    gGenTrickName(Unknown250, &Unknown6C);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_001579E0__14cAIUnknown5820PC13tTrickNameDef);
#ifdef SKIP_ASM
// Checks the trick against the lesson's, or against the rider's list of tricks to do.
void cAIUnknown5820::func_001579E0(const tTrickNameDef* trick)
{
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (replay && replay->isPlayback()) {
        return;
    }
    int id = Unknown24C->Unknown464->Unknown65;
    if (id < 0) {
        return;
    }
    bool found = false;
    tAIUnknownSlotInfo* info = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(id));
    if (D_00337C58->Unknown730->LessonMan) {
        if (func_00157C18(trick,
                          &func_00154638(info->Unknown00, D_00337C58->Unknown730->LessonMan->Unknown4E8)->Name)) {
            D_00337C58->Unknown730->LessonMan->func_0014C2A8();
        } else {
            D_00337C58->Unknown730->LessonMan->func_0014C2B8();
        }
        return;
    }
    for (int i = 0; i < 30; i++) {
        if (func_00157C18(trick, &func_00154638(info->Unknown00, i)->Name)) {
            int bit = 1 << i;
            if (!(info->Unknown08 & bit) && !(info->Unknown04 & bit) && func_001640A8(i) == info->func_00164060()) {
                found = true;
                *D_0032B390.func_00163F50(Unknown24C->Unknown464->Unknown65) |= bit;
                info->Unknown08 |= bit;
            }
        }
    }
    if (found) {
        func_00157330(17, 0, 0, 1.2f);
        D_00343050->func_002190F0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00157C18__14cAIUnknown5820PC13tTrickNameDefT1);
#ifdef SKIP_ASM
// Whether two tricks are the same for a lesson: rail, takeoff, land, orient and toLate don't count.
bool cAIUnknown5820::func_00157C18(const tTrickNameDef* a, const tTrickNameDef* b)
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
    return D_00337C58->Unknown730->func_0017F1F0(Unknown24C->Unknown460) && Unknown24C->Unknown418 < 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", _GLOBAL_$I$gGenTrickName__FPcPC13tTrickNameDef);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
extern const char D_003701B0[];
extern const char D_003701B8[];
extern const char D_003701C0[];
extern const char D_003701D0[];
extern const char D_003701E0[];
extern const char D_003701E8[];
extern const char D_003701F0[];
extern const char D_003701F8[];
extern const char D_00370200[];
extern const char D_00370208[];
extern const char D_00370210[];
extern const char D_00370218[];
extern const char D_00370220[];
extern const char D_00370228[];
extern const char D_00370230[];
extern const char D_00370238[];
extern const char D_00370240[];
extern const char D_00370248[];
extern const char D_00370250[];
extern const char D_00370258[];
extern const char D_00370268[];
extern const char D_00370278[];
extern const char D_00370280[];
extern const char D_00370288[];
extern const char D_00370298[];
extern const char D_003702A8[];
extern const char D_003702B8[];
extern const char D_003702C8[];
extern const char D_003702D0[];
extern const char D_003702E0[];
extern const char D_003702F0[];
extern const char D_00370300[];
extern const char D_00370308[];
extern const char D_00370310[];
extern const char D_00370320[];
extern const char D_00370328[];
extern const char D_00370330[];
extern const char D_00370340[];
extern const char D_00370350[];
extern const char D_00370360[];
extern const char D_00370370[];
extern const char D_00370378[];
extern const char D_00370388[];
extern const char D_00370398[];
extern const char D_003703A8[];
extern const char D_003703B8[];
extern const char D_003703C8[];
extern const char D_003703D8[];
extern const char D_003703E8[];
extern const char D_00370400[];
extern const char D_00370410[];
extern const char D_00370420[];
extern const char D_00370430[];
extern const char D_00370448[];
extern const char D_00370458[];
extern const char D_00370468[];
extern const char D_00370478[];
extern const char D_00370480[];
extern const char D_00370488[];
extern const char D_00370498[];
extern const char D_003704A0[];
extern const char D_003704A8[];
extern const char D_003704B8[];
extern const char D_003704C8[];
extern const char D_003704D8[];
extern const char D_003704F0[];
extern const char D_00370500[];
extern const char D_00370508[];
extern const char D_00370510[];
extern const char D_00370520[];
extern const char D_00370528[];
extern const char D_00370538[];
extern const char D_00370550[];
extern const char D_00370568[];
extern const char D_00370580[];
extern const char D_00370590[];
extern const char D_003705A0[];
extern const char D_003705B0[];
extern const char D_003705C0[];
extern const char D_003705D8[];
extern const char D_003705E8[];
extern const char D_003705F8[];
extern const char D_00370608[];
extern const char D_00370618[];
extern const char D_00370628[];
extern const char D_00370630[];
extern const char D_00370638[];
extern const char D_00370648[];
extern const char D_00370660[];
extern const char D_00370668[];
extern const char D_00370670[];
extern const char D_00370678[];
extern const char D_00370680[];
extern const char D_00370690[];
extern const char D_00370698[];
extern const char D_003706A0[];
extern const char D_003706B0[];
extern const char D_003706C0[];
extern const char D_003706D0[];
extern const char D_003706D8[];
extern const char D_003706E8[];
extern const char D_003706F0[];
extern const char D_003706F8[];
extern const char D_00370708[];
extern const char D_00370710[];
extern const char D_00370720[];
extern const char D_00370730[];
extern const char D_00370740[];
extern const char D_00370750[];
extern const char D_00370768[];
extern const char D_00370780[];
extern const char D_00370790[];
extern const char D_003707A0[];
extern const char D_003707B8[];
extern const char D_003707D8[];
extern const char D_003707E8[];
extern const char D_003707F8[];
extern const char D_00370808[];
extern const char D_00370818[];
extern const char D_00370830[];
extern const char D_00370840[];
extern const char D_00370850[];
extern const char D_00370860[];
extern const char D_00370878[];
extern const char D_00370890[];
extern const char D_003708A0[];
extern const char D_003708B8[];
extern const char D_003708C8[];
extern const char D_003708D8[];
extern const char D_003708F0[];
extern const char D_00370900[];
extern const char D_00370918[];
extern const char D_00370930[];
extern const char D_00370948[];
extern const char D_00370958[];
extern const char D_00370968[];
extern const char D_00370978[];
extern const char D_00370988[];
extern const char D_00370998[];
extern const char D_003709A8[];
extern const char D_003709B8[];
extern const char D_003709C8[];
extern const char D_003709D8[];
extern const char D_003709E8[];
extern const char D_003709F8[];
extern const char D_00370A10[];
extern const char D_00370A20[];
extern const char D_00370A30[];
extern const char D_00370A38[];
extern const char D_00370A48[];
extern const char D_00370A58[];
extern const char D_00370A68[];
extern const char D_00370A70[];
extern const char D_00370A80[];
extern const char D_00370A90[];
extern const char D_00370AA0[];
extern const char D_00370AB0[];
extern const char D_00370AC0[];
extern const char D_00370AD0[];
extern const char D_00370AE0[];
extern const char D_00370AF0[];
extern const char D_00370B00[];
extern const char D_00370B10[];
extern const char D_00370B20[];
extern const char D_00370B30[];
extern const char D_00370B40[];
extern const char D_00370B50[];
extern const char D_00370B60[];
extern const char D_00370B70[];
extern const char D_00370B80[];
extern const char D_00370B88[];
extern const char D_00370BA0[];
extern const char D_00370BB0[];
extern const char D_00370BC8[];
extern const char D_00370BE0[];
extern const char D_00370BF0[];
extern const char D_00370C08[];
extern const char D_00370C20[];
extern const char D_00370C30[];
extern const char D_00370C40[];
extern const char D_00370C58[];
extern const char D_00370C70[];
// The words trick names are put together from.
const char* D_00320970[6] = { D_003701B0, D_003701B8, D_003701C0, D_003701D0, D_003701E0, 0 };
const char* D_00320988[4] = { D_003701B0, D_003701E8, D_003701F0, 0 };
const char* D_00320998[12] = {
    D_003701B0, D_003701F8, D_00370200, D_00370208, D_00370210, D_00370218,
    D_00370220, D_00370228, D_00370230, D_00370238, D_00370240, 0
};
const char* D_003209C8[4] = { D_003701B0, D_003701B0, D_00370248, D_00370250 };
const char* D_003209D8[6] = { D_003701B0, D_00370258, D_00370268, D_00370278, D_00370280, 0 };
const char* D_003209F0[46] = {
    D_003701B0, D_00370288, D_00370298, D_003702A8, D_003702B8, D_003702C8,
    D_003702D0, D_003702E0, D_003702F0, D_00370300, D_00370308, D_00370310,
    D_00370320, D_00370328, D_00370330, D_00370340, D_00370350, D_00370360,
    D_00370370, D_00370378, D_00370388, D_00370398, D_003703A8, D_003703B8,
    D_003703C8, D_003703D8, D_003703E8, D_00370400, D_00370410, D_00370420,
    D_00370430, D_00370448, D_00370458, D_00370468, D_00370478, D_00370480,
    D_00370488, D_00370498, D_003704A0, D_003704A8, D_003704B8, D_003704C8,
    D_003704D8, D_003704F0, D_00370500, 0
};
const char* D_00320AA8[12] = {
    D_003701B0, D_003701F8, D_00370200, D_00370208, D_00370210, D_00370218,
    D_00370220, D_00370228, D_00370230, D_00370238, D_00370240, 0
};
const char* D_00320AD8[4] = { D_003701B0, D_00370508, D_00370510, D_00370520 };
const char* D_00320AE8[8] = {
    D_003701B0, D_00370528, D_00370538, D_00370550, D_00370568, D_00370580,
    D_00370590, D_003705A0
};
const char* D_00320B08[6] = { D_003701B0, D_003705B0, D_003705C0, D_003705D8, D_003705E8, 0 };
const char* D_00320B20[12] = {
    D_003701B0, D_003701F8, D_00370200, D_00370208, D_00370210, D_00370218,
    D_00370220, D_00370228, D_00370230, D_00370238, D_00370240, 0
};
const char* D_00320B50[2] = { D_003701B0, D_003705F8 };
const char* D_00320B58[102] = {
    D_003701B0, D_00370608, D_00370618, D_00370628, D_00370630, D_00370638,
    D_00370648, D_00370660, D_00370668, D_00370670, D_00370678, D_00370680,
    D_00370690, D_00370698, D_003706A0, D_003706B0, D_003706C0, D_003706D0,
    D_003706D8, D_003706E8, D_003706F0, D_003706F8, D_00370708, D_00370710,
    D_00370720, D_00370730, D_00370740, D_00370750, D_00370768, D_00370780,
    D_00370790, D_003707A0, D_003707B8, D_003707D8, D_003707E8, D_003707F8,
    D_00370808, D_00370818, D_00370830, D_00370840, D_00370850, D_00370860,
    D_00370878, D_00370890, D_003708A0, D_003708B8, D_003708C8, D_003708D8,
    D_003708F0, D_00370900, D_00370918, D_00370930, D_00370948, D_00370958,
    D_00370968, D_00370978, D_00370988, D_00370998, D_003709A8, D_003709B8,
    D_003709C8, D_003709D8, D_003709E8, D_003709F8, D_00370A10, D_00370A20,
    D_00370A30, D_00370A38, D_00370A48, D_00370A58, D_00370A68, D_00370A70,
    D_00370A80, D_00370A90, D_00370AA0, D_00370330, D_00370AB0, D_00370AC0,
    D_00370AD0, D_00370AE0, D_00370AF0, D_00370B00, D_00370B10, D_00370B20,
    D_00370B30, D_00370B40, D_00370B50, D_00370B60, D_00370B70, D_00370B80,
    D_00370B88, D_00370BA0, D_00370BB0, D_00370BC8, D_00370BE0, D_00370BF0,
    D_00370C08, D_00370C20, D_00370C30, D_00370C40, D_00370C58, D_00370C70
};
int D_00320CF0[21][7] = {
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 6, 16, 0, 25, 35 },
    { 0, 0, 0, 17, 0, 0, 36 },
    { 0, 0, 7, 18, 0, 26, 37 },
    { 0, 0, 8, 19, 0, 27, 43 },
    { 0, 0, 9, 0, 0, 28, 0 },
    { 0, 0, 10, 0, 0, 29, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 20, 0, 0, 39 },
    { 0, 0, 11, 21, 0, 30, 40 },
    { 0, 0, 0, 22, 0, 0, 41 },
    { 0, 0, 12, 23, 0, 31, 42 },
    { 0, 0, 13, 24, 0, 32, 43 },
    { 0, 0, 14, 0, 0, 33, 0 },
    { 0, 0, 15, 0, 0, 34, 0 }
};
int D_00320F40[21][7] = {
    { 0, 2, 0, 0, 2, 0, 0 },
    { 0, 0, 0, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 5, 6, 16, 0, 25, 35 },
    { 0, 0, 0, 17, 0, 0, 36 },
    { 0, 0, 7, 18, 0, 26, 37 },
    { 0, 0, 8, 19, 0, 27, 43 },
    { 0, 0, 9, 0, 0, 28, 0 },
    { 0, 0, 10, 0, 0, 29, 0 },
    { 0, 0, 0, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 3, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 20, 0, 0, 39 },
    { 0, 0, 11, 21, 0, 30, 40 },
    { 0, 0, 0, 22, 0, 0, 41 },
    { 0, 0, 12, 23, 0, 31, 42 },
    { 0, 0, 13, 24, 0, 32, 43 },
    { 0, 0, 14, 0, 0, 33, 0 },
    { 0, 0, 15, 0, 0, 34, 0 }
};
