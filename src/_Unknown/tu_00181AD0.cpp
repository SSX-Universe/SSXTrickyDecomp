#include "common.h"

#ifdef SKIP_ASM
#pragma implementation "game.h"
#include "main/game.h" // first: retail's name strings have cGameState before the rider's classes
#include "ai/ai.h"
#include "render/unknown337fe8.h"
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181AD0);

void func_00181B20()
{
}

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B28);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B68__5cGame);
#ifdef SKIP_ASM
cCamControl* cGame::func_00181B68()
{
    return CamControl;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B70__5cGamei);
#ifdef SKIP_ASM
t4Matrix* cGame::func_00181B70(int index)
{
    return &func_00181D40(index)->View.Matrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181B80__5cGameRC8t3Vectori);
#ifdef SKIP_ASM
// A point through the view's matrix.
t3Vector cGame::func_00181B80(const t3Vector& point, int index)
{
    t4Vector result = func_00181D40(index)->View.Matrix * t4Vector(point, 1.0f);
    return reinterpret_cast<t3Vector&>(result);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C08__5cGame);
#ifdef SKIP_ASM
t4Matrix* cGame::func_00181C08()
{
    return &func_00181D28()->View.Matrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C20__5cGamei);
#ifdef SKIP_ASM
t4Matrix* cGame::func_00181C20(int index)
{
    return &func_00181D40(index)->View.Matrix;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C30__5cGame);
#ifdef SKIP_ASM
cBxCamera* cGame::func_00181C30()
{
    return func_00181D28()->Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C48__5cGamei);
#ifdef SKIP_ASM
cBxCamera* cGame::func_00181C48(int index)
{
    return func_00181D40(index)->Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C58__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181C58()
{
    return func_00181D28()->View.Unknown50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C70__5cGamei);
#ifdef SKIP_ASM
float cGame::func_00181C70(int index)
{
    return func_00181D40(index)->View.Unknown50;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C80__5cGamef);
#ifdef SKIP_ASM
void cGame::func_00181C80(float value)
{
    func_00181D28()->View.Unknown58 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181C98__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181C98()
{
    return func_00181D28()->View.Unknown58;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CB0__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181CB0()
{
    return func_00181D28()->View.Unknown54;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CC8__5cGame);
#ifdef SKIP_ASM
cAIUnknownView* cGame::func_00181CC8()
{
    return &func_00181D28()->View;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CE0__5cGamei);
#ifdef SKIP_ASM
cAIUnknownView* cGame::func_00181CE0(int index)
{
    return &func_00181D40(index)->View;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CF0__5cGameb);
#ifdef SKIP_ASM
void cGame::func_00181CF0(bool value)
{
    Unknown29C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181CF8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181CF8()
{
    return CurrentView;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D00__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::func_00181D00(int index)
{
    return func_00181D40(index)->Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D10__5cGame);
#ifdef SKIP_ASM
cBoarder* cGame::func_00181D10()
{
    return func_00181D28()->Unknown14;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D28__5cGame);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D40__5cGamei);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D50__FP5cGame);
#ifdef SKIP_ASM
void func_00181D50(cGame* game)
{
    game->Unknown298 = game->Unknown294;
    func_00180350(game);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D60__5cGame);
#ifdef SKIP_ASM
void cGame::func_00181D60()
{
    Unknown298 = 1;
    func_00180350(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D70__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181D70()
{
    return Unknown294;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D78__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181D78()
{
    return Unknown298;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D80__5cGame);
#ifdef SKIP_ASM
cFont* cGame::func_00181D80()
{
    return D_00337C58->Unknown60;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181D90__5cGame);
#ifdef SKIP_ASM
cFont* cGame::func_00181D90()
{
    return D_00337C58->Unknown5C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DA0__5cGame);
#ifdef SKIP_ASM
void cGame::func_00181DA0()
{
    Unknown4C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DA8__5cGame);
#ifdef SKIP_ASM
void cGame::func_00181DA8()
{
    Unknown4C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DB8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181DB8()
{
    return Unknown68;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DC0__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181DC0()
{
    return Unknown78;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DC8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181DC8()
{
    return Unknown74;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DD0__5cGameb);
#ifdef SKIP_ASM
void cGame::func_00181DD0(bool value)
{
    Unknown48 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181DD8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181DD8()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", unknownSlot3__5cGame);
#ifdef SKIP_ASM
int cGame::unknownSlot3()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00181AD0", __tf5cGame);

INCLUDE_ASM("_Unknown/tu_00181AD0", _$_11cLoadModule);

INCLUDE_RODATA("_Unknown/tu_00181AD0", D_00386EF0);

INCLUDE_ASM("_Unknown/tu_00181AD0", __tf11cLoadModule);

INCLUDE_ASM("_Unknown/tu_00181AD0", _$_11cGameModule);

INCLUDE_ASM("_Unknown/tu_00181AD0", __tf11cGameModule);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181F18);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181F50);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181F80);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00181FB0);

INCLUDE_RODATA("_Unknown/tu_00181AD0", D_00386F40);

INCLUDE_RODATA("_Unknown/tu_00181AD0", D_00386F80);

INCLUDE_ASM("_Unknown/tu_00181AD0", __tf10cGameState);

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00182040__14cUnknown337FE8fff);
#ifdef SKIP_ASM
// Sets the colour, with an alpha of 1.
void cUnknown337FE8::func_00182040(float r, float g, float b)
{
    Colour.A = 1.0f;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

void func_00182060()
{
}

void func_00182068()
{
}

INCLUDE_ASM("_Unknown/tu_00181AD0", func_00182070);
