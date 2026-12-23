#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_001551C0);

INCLUDE_ASM("_Unknown/tu_001551C0", __14cAIUnknown5820);
#ifdef SKIP_ASM
cAIUnknown5820::cAIUnknown5820()
{
    tRiderScoreEvent* event = Events;
    for (int i = 11; i != -1; i--) {
        event->Type = 0;
        event++;
    }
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
// 79.8%, see doc/problematic_functions.md
int cAIUnknown5820::func_00155440()
{
    float value = Multiplier * Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = static_cast<int>(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_001554C0__14cAIUnknown5820);
#ifdef SKIP_ASM
// 78.5%, see doc/problematic_functions.md
int cAIUnknown5820::func_001554C0()
{
    float value = Score * 0.6786545f;
    if (value < 0.0f) {
        return 0;
    }
    int points = static_cast<int>(value * 10000.0f + 5.0f);
    return points - points % 10;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155538__14cAIUnknown5820Pi);
#ifdef SKIP_ASM
char* cAIUnknown5820::func_00155538(int* flag)
{
    *flag = 0;
    for (int i = 0; i < 12; i++) {
        int type = Events[i].Type;
        *flag = type == 8;
        if (*flag || type == 7) {
            return Unknown250;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155588);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155A20__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155A20()
{
    MEM_fill(Unknown74, 0, 0xBC);
    char* values = Unknown130;
    UnknownE4 = -1;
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
    UnknownF4 = 0;
    Unknown8C++;
    return -0.11997082f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155B10__14cAIUnknown5820i);
#ifdef SKIP_ASM
float cAIUnknown5820::func_00155B10(int points)
{
    AwardPoints += points;
    func_00157330(6, points, 0, 2.5f);
    if (points == 500) {
        Awards500++;
    }
    if (points == 2000) {
        Awards2000++;
    }
    if (points == 5000) {
        Awards5000++;
    }
    return 0.04001183f;
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155BB8__14cAIUnknown5820f);
#ifdef SKIP_ASM
// 61.5%, see doc/problematic_functions.md
void cAIUnknown5820::func_00155BB8(float arg)
{
    func_00157330(9, static_cast<int>(arg), 0, 2.5f);
    if (static_cast<int>(arg) == 1) {
        UnknownA4++;
    }
    if (static_cast<int>(arg) == 5) {
        UnknownA8++;
    }
    if (static_cast<int>(arg) == 10) {
        UnknownAC++;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155C60__14cAIUnknown5820if);
#ifdef SKIP_ASM
// 48.8%, see doc/problematic_functions.md
void cAIUnknown5820::func_00155C60(int flag, float value)
{
    if (flag) {
        func_00157330(11, static_cast<int>(value), 0, 2.5f);
    } else {
        func_00157330(10, static_cast<int>(-value), 0, 5.0f);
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
// 69.5%, see doc/problematic_functions.md
void cAIUnknown5820::func_00155CD0(float arg)
{
    if (static_cast<int>(arg) == 2) {
        UnknownB0++;
    }
    if (static_cast<int>(arg) == 3) {
        UnknownB4++;
    }
    if (static_cast<int>(arg) == 5) {
        UnknownB8++;
    }
    if (arg > Multiplier) {
        func_00157330(12, static_cast<int>(arg), 0, -1.0f);
        Multiplier = arg;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155D98__14cAIUnknown5820);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155D98()
{
    UnknownBC++;
    func_00157330(4, 0, 0, 2.1f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155DC8__14cAIUnknown5820f);
#ifdef SKIP_ASM
void cAIUnknown5820::func_00155DC8(float value)
{
    UnknownDC += value * 0.036000002f;
    UnknownE0 += 1.0f;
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

INCLUDE_ASM("_Unknown/tu_001551C0", func_00155EE8);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156050);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156148);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156568);

INCLUDE_ASM("_Unknown/tu_001551C0", func_00156618);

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
