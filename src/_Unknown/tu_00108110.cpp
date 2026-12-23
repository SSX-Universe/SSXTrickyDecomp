#include "common.h"
#include "ai/boarderhandler.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00108110", gainFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::gainFocus(int previous)
{
    func_00122D70();
}
#endif

INCLUDE_ASM("_Unknown/tu_00108110", update__15cWipeOutControlRC11tControlCmd);
#ifdef SKIP_ASM
void cWipeOutControl::update(const tControlCmd& cmd)
{
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00108110", loseFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00108110", update__22cWipeOutRecoverControlRC11tControlCmd);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::update(const tControlCmd& cmd)
{
    int id = Unknown46C0.func_0015FDD0(0);
    if (id == 0x1FF || id == 0x221) {
        func_0011F608(3);
        func_0011F610(2);
    } else if (id == 0x202) {
        func_0011F608(5);
        func_0011F610(2);
    }
    if (cmd.CruiseCmd.Reset || !Unknown290) {
        Unknown304 = !cmd.CruiseCmd.Reset;
        func_00118F10(101.46069f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00108110", loseFocus__22cWipeOutRecoverControli);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::loseFocus(int next)
{
    func_0011F3F8(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_00108110", _GLOBAL_$I$gainFocus__15cWipeOutControli);
