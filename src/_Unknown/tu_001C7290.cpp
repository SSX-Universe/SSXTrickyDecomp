#include "common.h"
#include "main/game.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "main/lessonman.h"
#include "render/ps2graphicsman.h"
#include "replay/replay.h"
#include "ui/overlayman.h"
#include "util/menu.h"

extern cMenuSys D_00337E08;
extern int D_0033D7D8[13]; // the buckets that are drawn, in order

INCLUDE_ASM("_Unknown/tu_001C7290", func_001C7290__FP5cGame);
#ifdef SKIP_ASM
// Draws the nodes of the buckets, in the order of the table.
void func_001C7290(cGame* game)
{
    for (int i = 0; i < 13; i++) {
        gBucketMan.func_0017D9D8(D_0033D7D8[i]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C7290", func_001C72E8__FP5cGame);
#ifdef SKIP_ASM
// Descriptive name: a value kept between two limits.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}

// Draws the game: each view, then the menu, the lessons and the overlays over the whole screen.
void func_001C72E8(cGame* game)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (game->Unknown70 < 0.0f) {
        game->Unknown70 = 0.0f;
    }
    int now = D_00337C58->Unknown10;
    int last = game->Unknown6C;
    game->Unknown6C = now;
    int ticks = now - last;
    if (ticks > 0) {
        game->Unknown70 = game->Unknown70 * (5.0f / 6.0f) + 60.0f / ticks * (1.0f / 6.0f);
    }
    float farZ = 30000.0f;
    if (D_00337C58->Unknown730->Unknown40 != 0 && D_00337C58->Unknown730->Unknown40->isPlayback()) {
        if (!(game->Unknown2C->Unknown60 < farZ)) {
            farZ = game->Unknown2C->Unknown60;
        }
    } else if (D_00337C58->Unknown730->Unknown1C->CurrentAIState == 1) {
        farZ = game->Unknown2C->Unknown60 < 30000.0f ? 30000.0f : game->Unknown2C->Unknown60;
    } else if (game->Unknown2C != 0) {
        if (game->Unknown298 >= 2) {
            farZ = game->Unknown2C->Unknown64;
        } else {
            farZ = game->Unknown2C->Unknown60;
        }
    }
    graphics->func_001E9338(0, 0);
    if (game->Unknown298 >= 2) {
        graphics->Unknown640 = kUnknown640_0;
    } else {
        graphics->Unknown640 = kUnknown640_1;
    }
    float brightness = 0.0f;
    for (int i = 0; i < game->Unknown298; i++) {
        game->CurrentView = i;
        graphics->SetViewportWindow(reinterpret_cast<const tViewportWindow&>(game->Views[i].Window));
        graphics->SetViewportPerspective((game->Views + game->CurrentView)->View.Unknown50,
                                         (game->Views + game->CurrentView)->View.Unknown54, farZ);
        graphics->SetView(game->Views[game->CurrentView].View.Matrix);
        graphics->func_001E9418(0);
        int layer = graphics->func_001E9448();
        graphics->func_001E9458(3);
        func_001C7290(game);
        graphics->func_001E9458(layer);
        layer = graphics->func_001E9448();
        graphics->func_001E9458(2);
        graphics->SetView(game->Views[game->CurrentView].View.Matrix);
        graphics->func_001E9038();
        graphics->func_001E9458(layer);
        if (game->Views[game->CurrentView].View.Unknown58 > brightness) {
            brightness = game->Views[game->CurrentView].View.Unknown58;
        }
    }
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        graphics->SetScreenBrightness(0.0f);
    } else {
        graphics->SetScreenBrightness(clamp(brightness, 0.0f, 1.0f));
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    if (D_00337E08.isActive()) {
        D_00337E08.render();
    }
    if (game->LessonMan != 0) {
        game->LessonMan->func_0017DF00();
    }
    graphics->DrawFrame();
    graphics->Unknown640 = kUnknown640_1;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
int D_0033D7D8[13] = { 0, 1, 2, 3, 5, 7, 8, 4, 9, 10, 11, 6, 12 }; // the buckets that are drawn, in order
