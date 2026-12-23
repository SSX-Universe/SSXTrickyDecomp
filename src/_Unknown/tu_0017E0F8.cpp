#include "common.h"
#ifdef SKIP_ASM
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "main/gamedata.h"
#include "replay/replay.h"
#include "ui/overlayman.h"
#include "util/menu.h"

extern int D_00337C70[11];
extern int D_00337CA0[3];
extern int D_00337CB0[1];
extern cMenuSys D_00337E08;
extern int D_0032CA40; // D_0032B390.Options.Unknown16A8
extern int D_0032CA18; // D_0032B390.Options.Unknown1680
void func_00180350(cAIUnknown730* game);

class cVideoLoadModule : public cLoadModule {
public:
    virtual ~cVideoLoadModule();
    virtual int unknownSlot3();
};
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame__cGame);

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame__Init);

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame___cGame);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F078__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F078()
{
    bool paused = false;
    if (Unknown48 || D_00337E08.isActive() || (Unknown40 && Unknown40->isPauseAI()) || Unknown38->func_001A77F8()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F0F8__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F0F8()
{
    bool paused = false;
    if (Unknown48 || D_00337E08.isActive() || Unknown38->func_001A77F8()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F158__FP13cAIUnknown730);
#ifdef SKIP_ASM
int func_0017F158(cAIUnknown730* game)
{
    return D_0032CA40;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F168__13cAIUnknown730i);
#ifdef SKIP_ASM
void cAIUnknown730::func_0017F168(int value)
{
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    if (value != options->Unknown16A8) {
        options->Unknown16A8 = value;
        table->Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F190__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_0017F190()
{
    return D_0032CA18 != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F1A0__13cAIUnknown730i);
#ifdef SKIP_ASM
void cAIUnknown730::func_0017F1A0(int value)
{
    Unknown29C = value ^ 1;
    func_00180350(this);
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    if (value != options->Unknown1680) {
        options->Unknown1680 = value;
        table->Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F1F0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F328__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_0017F328()
{
    for (int i = 0; i < Unknown298; i++) {
        Views[i].Unknown10->func_00177DB0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F390__13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180030);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001802B8);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180350__FP13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180518);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180760);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180848);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180A10);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180B58__FP13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180C70);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180D08);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180DF0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180E00);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001811A0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181470__Fi);
#ifdef SKIP_ASM
// 83.6%, see doc/problematic_functions.md
cBxCamera* func_00181470(int id)
{
    if (id < D_00337C58->Unknown730->Unknown294) {
        return D_00337C58->Unknown730->Views[id].Unknown10;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001814A8__13cAIUnknown730i);
#ifdef SKIP_ASM
cBoarder* cAIUnknown730::func_001814A8(int index)
{
    return Unknown1C->Boarders[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001814C0__13cAIUnknown730);
#ifdef SKIP_ASM
// 95.4%, see doc/problematic_functions.md
void cAIUnknown730::func_001814C0()
{
    if (func_0017F078()) {
        for (int i = 0; i < 3; i++) {
            gBucketMan.updateBucket(D_00337CA0[i]);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            gBucketMan.updateBucket(D_00337C70[i]);
        }
        for (int i = 0; i < 1; i++) {
            gBucketMan.mergeBucket(D_00337CB0[i]);
        }
        gBucketMan.updateBucket(12);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001815A0__13cAIUnknown730);
#ifdef SKIP_ASM
bool cAIUnknown730::func_001815A0()
{
    if (Unknown38->func_001A77A8()) {
        return false;
    }
    tAIState state = Unknown1C->CurrentAIState;
    if (state == AIS_PreRace) {
        return false;
    }
    if (state == AIS_LoadLesson) {
        return false;
    }
    if (state == AIS_EndRace) {
        if (Unknown40 && Unknown40->isPlayback()) {
            return true;
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181638);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181878__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181878()
{
    gBucketMan.updateBucket(9);
    func_0017F390();
    Unknown50++;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001818C0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181908);

void func_001819B0()
{
}

void func_001819B8()
{
}

void func_001819C0()
{
}

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot3__16cVideoLoadModule);
#ifdef SKIP_ASM
int cVideoLoadModule::unknownSlot3()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001819D0);

void func_001819D8()
{
}

INCLUDE_ASM("_Unknown/tu_0017E0F8", _$_16cVideoLoadModule);
#ifdef SKIP_ASM
cVideoLoadModule::~cVideoLoadModule()
{
}
#endif
