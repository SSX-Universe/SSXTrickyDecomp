#include "common.h"
#include "ai/ai.h"

extern int D_0032DE8C;

INCLUDE_ASM("ai/aistate", func_00112B88);

INCLUDE_ASM("ai/aistate", func_00112D10);

INCLUDE_ASM("ai/aistate", OnLoseState__15cPreRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cPreRaceHandler::OnLoseState(cAI& ai)
{
    func_00181D50(D_00337C58->Unknown730);
}
#endif

INCLUDE_ASM("ai/aistate", OnGainState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnGainState(cAI& ai)
{
    cAIUnknown40* net = D_00337C58->Unknown730->Unknown40;
    if (net) {
        func_00191278(net);
    }
}
#endif

INCLUDE_ASM("ai/aistate", OnUpdate__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnUpdate(cAI& ai)
{
    ai.setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("ai/aistate", OnLoseState__17cStartRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cStartRaceHandler::OnLoseState(cAI& ai)
{
    if (!ai.func_00112848()) {
        func_0013BAD8("NoCountdown");
        ai.func_00112550();
    }
}
#endif

INCLUDE_ASM("ai/aistate", func_00113520);

INCLUDE_ASM("ai/aistate", func_00113600);

INCLUDE_ASM("ai/aistate", OnLoseState__17cCountdownHandlerR3cAI);
#ifdef SKIP_ASM
void cCountdownHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/aistate", func_00113740);

INCLUDE_ASM("ai/aistate", func_00113820);

INCLUDE_ASM("ai/aistate", func_00113A88__12cAIUnknown1C);

INCLUDE_ASM("ai/aistate", func_00113BB0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BB0()
{
    EndRaceHandler.func_00113D58(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BC0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BC0()
{
    EndRaceHandler.func_00113BF0(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BD0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BD0()
{
    EndRaceHandler.func_00113C60(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BE0__3cAI);
#ifdef SKIP_ASM
void cAI::func_00113BE0()
{
    EndRaceHandler.func_00113CE8(*this);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113BF0__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113BF0(cAI& ai)
{
    func_00193C98(D_00337C58->Unknown730->Unknown40);
    Unknown04 = 0xB;
    D_00337C58->Unknown730->UnknownA0->func_00175EB8(1);
    D_00337C58->Unknown730->UnknownA0->func_00175DE0("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113C60__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113C60(cAI& ai)
{
    func_00193C98(D_00337C58->Unknown730->Unknown40);
    D_0032B390.func_00161840();
    D_0032B390.func_00163980();
    func_00180B58(D_00337C58->Unknown730);
    D_00337C58->Unknown730->UnknownA0->func_00175EB8(1);
    D_00337C58->Unknown730->UnknownA0->func_00175DE0("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113CE8__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113CE8(cAI& ai)
{
    func_00193C98(D_00337C58->Unknown730->Unknown40);
    Unknown04 = 0xC;
    D_00337C58->Unknown730->UnknownA0->func_00175EB8(1);
    D_00337C58->Unknown730->UnknownA0->func_00175DE0("PreLoad", 1);
}
#endif

INCLUDE_ASM("ai/aistate", func_00113D58__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::func_00113D58(cAI& ai)
{
    Unknown04 = 0xE;
    func_00193C98(D_00337C58->Unknown730->Unknown40);
    D_00337C58->Unknown730->UnknownA0->func_00175EB8(1);
    D_00337C58->Unknown730->UnknownA0->func_00175DE0("PreLoad", 1);
    D_0032B390.func_00163AB0();
    if (D_0032B390.Unknown3260 == 4) {
        func_00180B58(D_00337C58->Unknown730);
    } else {
        D_00337C58->Unknown730->Unknown54 = 1;
    }
}
#endif

INCLUDE_ASM("ai/aistate", func_00113E10);

INCLUDE_ASM("ai/aistate", func_001141E0);

INCLUDE_ASM("ai/aistate", OnLoseState__15cEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cEndRaceHandler::OnLoseState(cAI& ai)
{
}
#endif

INCLUDE_ASM("ai/aistate", update__6cPreAI);
#ifdef SKIP_ASM
void cPreAI::update()
{
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        D_00337C58->Unknown730->func_001814A8(i)->func_00117190();
    }
}
#endif

INCLUDE_ASM("ai/aistate", update__7cPostAI);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
void cPostAI::update()
{
    int i = 0;
    if (i < D_00337C58->Unknown730->Unknown1C->Unknown88) {
        do {
            cAIUnknownBoarder* boarder = D_00337C58->Unknown730->func_001814A8(i);
            boarder->func_00117180();
            if (boarder->Unknown46B0) {
                boarder->func_00129628();
            }
            boarder->func_00126748();
            boarder->Unknown42C = boarder->Unknown16C;
            i++;
        } while (i < D_00337C58->Unknown730->Unknown1C->Unknown88);
    }
    D_00337C58->Unknown730->Unknown1C->func_00113A88();
}
#endif

INCLUDE_ASM("ai/aistate", func_001147F8);

INCLUDE_ASM("ai/aistate", func_001148D0__3cAI);
#ifdef SKIP_ASM
bool cAI::func_001148D0()
{
    return D_0032DE8C == 6;
}
#endif

INCLUDE_ASM("ai/aistate", func_001148E8__3cAIi);
#ifdef SKIP_ASM
cAIUnknownPlayer* cAI::func_001148E8(int arg)
{
    cAIUnknownPlayer* found = Unknown8C[0];
    for (int i = 0; i < Unknown7C; i++) {
        if (Unknown8C[i]->Unknown0->Unknown464->Unknown65 == arg) {
            found = Unknown8C[i];
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("ai/aistate", func_00114948);

INCLUDE_ASM("ai/aistate", _$_7cPostAI);
#ifdef SKIP_ASM
cPostAI::~cPostAI()
{
}
#endif

INCLUDE_ASM("ai/aistate", __7cPostAIi);
#ifdef SKIP_ASM
cPostAI::cPostAI(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("ai/aistate", __tf7cPostAI);

INCLUDE_ASM("ai/aistate", _$_6cPreAI);
#ifdef SKIP_ASM
cPreAI::~cPreAI()
{
}
#endif
