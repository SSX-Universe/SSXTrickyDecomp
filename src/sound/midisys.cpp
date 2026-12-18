#include "common.h"
#include "realmem.h"
#include "snd.h"
#include "sound/midisys.h"
#include "sound/sndplayopts.h"

INCLUDE_ASM("sound/midisys", func_00221A00);

INCLUDE_ASM("sound/midisys", func_00221AF0);

INCLUDE_ASM("sound/midisys", func_00221B60);

INCLUDE_ASM("sound/midisys", func_00221BE8);

INCLUDE_ASM("sound/midisys", func_00221C90);

INCLUDE_ASM("sound/midisys", func_00221D58);

INCLUDE_ASM("sound/midisys", func_00221DA0);

INCLUDE_ASM("sound/midisys", func_00221DE8);

INCLUDE_ASM("sound/midisys", func_00221E90);

INCLUDE_ASM("sound/midisys", func_00221EF8);

INCLUDE_ASM("sound/midisys", func_00221F70);

INCLUDE_ASM("sound/midisys", func_00221FD8);

INCLUDE_ASM("sound/midisys", func_00222040__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL.
void func_00222040(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = offset > 0 && offset < D_00345E48.Size;
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/midisys", __8cMidiSysi14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cMidiSys::cMidiSys(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cBankSys(MaxBanks, audioMode)
{
    func_002D4228();
    Unknown0A48 = new ("MIDIBANKS", 0) char[0x20];
    D_00343124 = this;
}
#endif

INCLUDE_ASM("sound/midisys", _$_8cMidiSys);
#ifdef SKIP_ASM
cMidiSys::~cMidiSys()
{
    if (Unknown0A48) {
        func_0014A040(Unknown0A48);
    }
    D_00343124 = 0;
    func_002D42C8();
}
#endif

INCLUDE_ASM("sound/midisys", func_00222160);

INCLUDE_ASM("sound/midisys", func_00222358);

INCLUDE_ASM("sound/midisys", func_00222798);
