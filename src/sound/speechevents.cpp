#include "common.h"
#include "sound/speechevents.h"
#include "spch_internal.h"
#include "string.h"

// The events of the speech library's banks, one function each. This looks like the output of EA's speech tool: the
// functions differ only in the event's key (the bank in the upper half, the event's number, counting up from function
// to function, in the lower) and in the number of parameters.

INCLUDE_ASM("sound/speechevents", addTrickNameEvent__FRCiT0T0T0T0iiT0);
#ifdef SKIP_ASM
int addTrickNameEvent(const int& a, const int& b, const int& c, const int& d, const int& e, int f, int g, const int& h)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100200F;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    event[5] = e;
    event[6] = f;
    event[7] = g;
    event[8] = h;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLateGrabEvent__Fi);
#ifdef SKIP_ASM
int addLateGrabEvent(int a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002010;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022E7C0__FRCiT0T0);
#ifdef SKIP_ASM
int func_0022E7C0(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002012;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022E838__FRCiT0T0T0);
#ifdef SKIP_ASM
int func_0022E838(const int& a, const int& b, const int& c, const int& d)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002013;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022E8C0__Fv);
#ifdef SKIP_ASM
int func_0022E8C0()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100201A;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022E8F8__FRCiT0T0T0);
#ifdef SKIP_ASM
int func_0022E8F8(const int& a, const int& b, const int& c, const int& d)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100201C;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022E980__Fv);
#ifdef SKIP_ASM
int func_0022E980()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100201E;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRoundEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addRoundEvent(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100201F;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EA30__FRCiT0T0);
#ifdef SKIP_ASM
int func_0022EA30(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002020;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EAA8__Fv);
#ifdef SKIP_ASM
int func_0022EAA8()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100202A;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EAE0__FRCi);
#ifdef SKIP_ASM
int func_0022EAE0(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100202B;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPunchEvent__Fv);
#ifdef SKIP_ASM
int addPunchEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100202C;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EB68__FRCi);
#ifdef SKIP_ASM
int func_0022EB68(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100202D;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addWipeoutEvent__FRCi);
#ifdef SKIP_ASM
int addWipeoutEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100202E;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EC08__Fv);
#ifdef SKIP_ASM
int func_0022EC08()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100202F;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBigJumpEvent__FRCi);
#ifdef SKIP_ASM
int addBigJumpEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002030;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EC90__FRCi);
#ifdef SKIP_ASM
int func_0022EC90(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002031;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTurboDenyEvent__FRCi);
#ifdef SKIP_ASM
int addTurboDenyEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002033;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addCheckpointEvent__FRCiT0);
#ifdef SKIP_ASM
int addCheckpointEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002034;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022ED90__Fv);
#ifdef SKIP_ASM
int func_0022ED90()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002035;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTenSecondsLeftEvent__Fv);
#ifdef SKIP_ASM
int addTenSecondsLeftEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002036;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTimeUpEvent__Fv);
#ifdef SKIP_ASM
int addTimeUpEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002037;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTurboUseEvent__FRCi);
#ifdef SKIP_ASM
int addTurboUseEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002046;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EE88__FRCi);
#ifdef SKIP_ASM
int func_0022EE88(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002047;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022EED8__FRCi);
#ifdef SKIP_ASM
int func_0022EED8(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002048;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRankingEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addRankingEvent(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002049;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addEventIntroEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addEventIntroEvent(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100204A;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F018__FRCi);
#ifdef SKIP_ASM
int func_0022F018(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100204B;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addUberStartEvent__Fv);
#ifdef SKIP_ASM
int addUberStartEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100204C;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addUberTrickEvent__Fv);
#ifdef SKIP_ASM
int addUberTrickEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100204D;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F0D8__FRCi);
#ifdef SKIP_ASM
int func_0022F0D8(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100204E;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRiderAngryEvent__Fv);
#ifdef SKIP_ASM
int addRiderAngryEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x100204F;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRiderCollisionEvent__FRCi);
#ifdef SKIP_ASM
int addRiderCollisionEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002050;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F1B0__FRCi);
#ifdef SKIP_ASM
int func_0022F1B0(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002051;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addFinishLineEvent__Fv);
#ifdef SKIP_ASM
int addFinishLineEvent()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002052;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F238__Fv);
#ifdef SKIP_ASM
int func_0022F238()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002053;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F270__FRCi);
#ifdef SKIP_ASM
int func_0022F270(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002054;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F2C0__Fv);
#ifdef SKIP_ASM
int func_0022F2C0()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002055;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F2F8__Fv);
#ifdef SKIP_ASM
int func_0022F2F8()
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x1002056;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRiderToRiderEvent__FRCiT0);
#ifdef SKIP_ASM
int addRiderToRiderEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x300600F;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addAngryPassingEvent__FRCiT0);
#ifdef SKIP_ASM
int addAngryPassingEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006019;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPassingEvent__FRCiT0);
#ifdef SKIP_ASM
int addPassingEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x300601A;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addAngryPassedEvent__FRCiT0);
#ifdef SKIP_ASM
int addAngryPassedEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x300601B;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPassedEvent__FRCiT0);
#ifdef SKIP_ASM
int addPassedEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x300601C;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F510__FRCiT0);
#ifdef SKIP_ASM
int func_0022F510(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006020;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F570__FRCiT0);
#ifdef SKIP_ASM
int func_0022F570(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006021;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F5D0__FRCi);
#ifdef SKIP_ASM
int func_0022F5D0(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006022;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F620__FRCiT0);
#ifdef SKIP_ASM
int func_0022F620(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006023;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F680__FRCiT0);
#ifdef SKIP_ASM
int func_0022F680(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006024;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F6E0__FRCi);
#ifdef SKIP_ASM
int func_0022F6E0(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006025;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F730__FRCi);
#ifdef SKIP_ASM
int func_0022F730(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006026;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addGoodReactionEvent__FRCi);
#ifdef SKIP_ASM
int addGoodReactionEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006027;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addGreatReactionEvent__FRCi);
#ifdef SKIP_ASM
int addGreatReactionEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006028;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBadReactionEvent__FRCi);
#ifdef SKIP_ASM
int addBadReactionEvent(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x300602B;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F870__FRCiT0);
#ifdef SKIP_ASM
int func_0022F870(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006030;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F8D0__FRCiT0);
#ifdef SKIP_ASM
int func_0022F8D0(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006031;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F930__FRCiT0);
#ifdef SKIP_ASM
int func_0022F930(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006032;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F990__FRCi);
#ifdef SKIP_ASM
int func_0022F990(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006033;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022F9E0__FRCi);
#ifdef SKIP_ASM
int func_0022F9E0(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006034;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addBumpEvent__FRCiT0);
#ifdef SKIP_ASM
int addBumpEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006036;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FA90__FRCi);
#ifdef SKIP_ASM
int func_0022FA90(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x3006038;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FAE0__FRCi);
#ifdef SKIP_ASM
int func_0022FAE0(const int& a)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8000;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FB38__FRCiT0);
#ifdef SKIP_ASM
int func_0022FB38(const int& a, const int& b)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8001;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FB90__FRCiT0);
#ifdef SKIP_ASM
int func_0022FB90(const int& a, const int& b)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8002;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FBE8__FRCiT0T0);
#ifdef SKIP_ASM
int func_0022FBE8(const int& a, const int& b, const int& c)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8003;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FC50__FRCi);
#ifdef SKIP_ASM
int func_0022FC50(const int& a)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8004;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FCA8__FRCiT0);
#ifdef SKIP_ASM
int func_0022FCA8(const int& a, const int& b)
{
    int event[20];
    for (int i = 0; i < 20; i++) {
        event[i] = 0;
    }
    event[0] = 0x8005;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addScriptLineEvent__Fi);
#ifdef SKIP_ASM
int addScriptLineEvent(int a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x500A000;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_0022FD48__FRCiT0);
#ifdef SKIP_ASM
int func_0022FD48(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008000;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNarratorLine1000Event__FiRCi);
#ifdef SKIP_ASM
int addNarratorLine1000Event(int a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008002;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNarratorLine3000Event__FiRCi);
#ifdef SKIP_ASM
int addNarratorLine3000Event(int a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008003;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNarratorLine2000Event__FiRCi);
#ifdef SKIP_ASM
int addNarratorLine2000Event(int a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008004;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNarratorLine4000Event__FiRCi);
#ifdef SKIP_ASM
int addNarratorLine4000Event(int a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008005;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRelationsEvent__FRCiT0T0T0);
#ifdef SKIP_ASM
int addRelationsEvent(const int& a, const int& b, const int& c, const int& d)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008006;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRaceResultEvent__FRCiT0T0T0T0);
#ifdef SKIP_ASM
int addRaceResultEvent(const int& a, const int& b, const int& c, const int& d, const int& e)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008007;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    event[5] = e;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230050__FRCiT0T0);
#ifdef SKIP_ASM
int func_00230050(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008008;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addRaceMedalEvent__FRCiT0T0T0T0);
#ifdef SKIP_ASM
int addRaceMedalEvent(const int& a, const int& b, const int& c, const int& d, const int& e)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008009;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    event[5] = e;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230168__FRCiT0);
#ifdef SKIP_ASM
int func_00230168(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x400800A;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNewRecordEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addNewRecordEvent(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x400800B;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230240__FRCiT0T0T0);
#ifdef SKIP_ASM
int func_00230240(const int& a, const int& b, const int& c, const int& d)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x400800C;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addTrackUnlockedEvent__FRCiT0);
#ifdef SKIP_ASM
int addTrackUnlockedEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x400800D;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230328__FRCiT0);
#ifdef SKIP_ASM
int func_00230328(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x400800E;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addLessonLineEvent__FRCiT0T0);
#ifdef SKIP_ASM
int addLessonLineEvent(const int& a, const int& b, const int& c)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x400800F;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addPointDistributionEvent__FRCiT0);
#ifdef SKIP_ASM
int addPointDistributionEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008010;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230460__FRCi);
#ifdef SKIP_ASM
int func_00230460(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008011;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_002304B0__FRCi);
#ifdef SKIP_ASM
int func_002304B0(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008012;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addShowoffResultEvent__FRCiT0T0T0T0T0);
#ifdef SKIP_ASM
int addShowoffResultEvent(const int& a, const int& b, const int& c, const int& d, const int& e, const int& f)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008013;
    event[1] = a;
    event[2] = b;
    event[3] = c;
    event[4] = d;
    event[5] = e;
    event[6] = f;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_002305B0__FRCiT0);
#ifdef SKIP_ASM
int func_002305B0(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008014;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230610__FRCi);
#ifdef SKIP_ASM
int func_00230610(const int& a)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008015;
    event[1] = a;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addNarratorLine6000Event__FiRCi);
#ifdef SKIP_ASM
int addNarratorLine6000Event(int a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008016;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", addOpponentMoodEvent__FRCiT0);
#ifdef SKIP_ASM
int addOpponentMoodEvent(const int& a, const int& b)
{
    int event[20];
    memset(event, 0, sizeof(event));
    event[0] = 0x4008017;
    event[1] = a;
    event[2] = b;
    return iSPCH_AddEvent(event);
}
#endif

INCLUDE_ASM("sound/speechevents", func_00230720__Fi);
#ifdef SKIP_ASM
int func_00230720(int value)
{
    switch (value) {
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

INCLUDE_ASM("sound/speechevents", func_00230788__Fi);
#ifdef SKIP_ASM
int func_00230788(int value)
{
    switch (value) {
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
