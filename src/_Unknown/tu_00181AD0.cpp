#include "common.h"

#ifdef SKIP_ASM
#include "ai/ai.h"
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181AD0);

void func_00181B20()
{
}

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B28);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B68__13cAIUnknown730);
#ifdef SKIP_ASM
cCamControl* cAIUnknown730::func_00181B68()
{
    return CamControl;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B70__13cAIUnknown730i);
#ifdef SKIP_ASM
t4Matrix* cAIUnknown730::func_00181B70(int index)
{
    return &Views[index].View.Matrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B80__13cAIUnknown730RC8t3Vectori);
#ifdef SKIP_ASM
// A point through the view's matrix.
t3Vector cAIUnknown730::func_00181B80(const t3Vector& point, int index)
{
    t4Vector result = Views[index].View.Matrix * t4Vector(point, 1.0f);
    return reinterpret_cast<t3Vector&>(result);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C08__13cAIUnknown730);
#ifdef SKIP_ASM
t4Matrix* cAIUnknown730::func_00181C08()
{
    return &Views[CurrentView].View.Matrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C20__13cAIUnknown730i);
#ifdef SKIP_ASM
t4Matrix* cAIUnknown730::func_00181C20(int index)
{
    return &Views[index].View.Matrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C30__13cAIUnknown730);
#ifdef SKIP_ASM
cBxCamera* cAIUnknown730::func_00181C30()
{
    tGameView* view = &Views[CurrentView];
    return view->Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C48__13cAIUnknown730i);
#ifdef SKIP_ASM
cBxCamera* cAIUnknown730::func_00181C48(int index)
{
    tGameView* view = &Views[index];
    return view->Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C58__13cAIUnknown730);
#ifdef SKIP_ASM
float cAIUnknown730::func_00181C58()
{
    tGameView* view = &Views[CurrentView];
    return view->View.Unknown50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C70__13cAIUnknown730i);
#ifdef SKIP_ASM
float cAIUnknown730::func_00181C70(int index)
{
    tGameView* view = &Views[index];
    return view->View.Unknown50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C80__13cAIUnknown730f);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181C80(float value)
{
    tGameView* view = &Views[CurrentView];
    view->View.Unknown58 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C98__13cAIUnknown730);
#ifdef SKIP_ASM
float cAIUnknown730::func_00181C98()
{
    tGameView* view = &Views[CurrentView];
    return view->View.Unknown58;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CB0__13cAIUnknown730);
#ifdef SKIP_ASM
float cAIUnknown730::func_00181CB0()
{
    tGameView* view = &Views[CurrentView];
    return view->View.Unknown54;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CC8__13cAIUnknown730);
#ifdef SKIP_ASM
cAIUnknownView* cAIUnknown730::func_00181CC8()
{
    return &Views[CurrentView].View;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CE0__13cAIUnknown730i);
#ifdef SKIP_ASM
cAIUnknownView* cAIUnknown730::func_00181CE0(int index)
{
    return &Views[index].View;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CF0__13cAIUnknown730i);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181CF0(int value)
{
    Unknown29C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CF8__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00181CF8()
{
    return CurrentView;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D00__13cAIUnknown730i);
#ifdef SKIP_ASM
cBoarder* cAIUnknown730::func_00181D00(int index)
{
    tGameView* view = &Views[index];
    return view->Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D10__13cAIUnknown730);
#ifdef SKIP_ASM
cBoarder* cAIUnknown730::func_00181D10()
{
    tGameView* view = &Views[CurrentView];
    return view->Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D28__13cAIUnknown730);
#ifdef SKIP_ASM
tGameView* cAIUnknown730::func_00181D28()
{
    return &Views[CurrentView];
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D40__13cAIUnknown730i);
#ifdef SKIP_ASM
tGameView* cAIUnknown730::func_00181D40(int index)
{
    return &Views[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D50__FP13cAIUnknown730);
#ifdef SKIP_ASM
void func_00181D50(cAIUnknown730* game)
{
    game->Unknown298 = game->Unknown294;
    func_00180350(game);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D60__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181D60()
{
    Unknown298 = 1;
    func_00180350(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D70__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00181D70()
{
    return Unknown294;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D78__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00181D78()
{
    return Unknown298;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D80__13cAIUnknown730);
#ifdef SKIP_ASM
cUnknown19C788* cAIUnknown730::func_00181D80()
{
    return reinterpret_cast<cUnknown19C788*>(D_00337C58->Unknown60);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D90__13cAIUnknown730);
#ifdef SKIP_ASM
cUnknown19C788* cAIUnknown730::func_00181D90()
{
    return reinterpret_cast<cUnknown19C788*>(D_00337C58->Unknown5C);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DA0__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181DA0()
{
    Unknown4C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DA8__13cAIUnknown730);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181DA8()
{
    Unknown4C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DB8__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00181DB8()
{
    return Unknown68;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DC0__13cAIUnknown730);
#ifdef SKIP_ASM
float cAIUnknown730::func_00181DC0()
{
    return Unknown78;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DC8__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00181DC8()
{
    return Unknown74;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DD0__13cAIUnknown730i);
#ifdef SKIP_ASM
void cAIUnknown730::func_00181DD0(int value)
{
    Unknown48 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DD8__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::func_00181DD8()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", unknownSlot3__13cAIUnknown730);
#ifdef SKIP_ASM
int cAIUnknown730::unknownSlot3()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", cGame___rtti_init);

INCLUDE_ASM("_Unknown/tu_00181AD0", _$_11cLoadModule);

INCLUDE_ASM("_Unknown/tu_00181AD0", __tf11cLoadModule);

INCLUDE_ASM("_Unknown/tu_00181AD0", _$_11cGameModule);

INCLUDE_ASM("_Unknown/tu_00181AD0", cGameModule___rtti_init);
