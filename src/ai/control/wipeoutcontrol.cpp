#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "ui/overlaycolours.h"
#include "util/surfprop.h"
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", gainFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::gainFocus(int previous)
{
    endHighlight();
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", update__15cWipeOutControlRC11tControlCmd);
#ifdef SKIP_ASM
void cWipeOutControl::update(const tControlCmd& cmd)
{
    if (cmd.WipeoutCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.WipeoutCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__15cWipeOutControli);
#ifdef SKIP_ASM
void cWipeOutControl::loseFocus(int next)
{
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", update__22cWipeOutRecoverControlRC11tControlCmd);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::update(const tControlCmd& cmd)
{
    int id = RiderAnim.getCurrentAnimID(kSEQR_Body);
    if (id == kAID_RL_BASECYCLEFAST || id == kAID_J_2GO) {
        setControlState(CS_Cruise);
        setMotionState(MS_Ground);
    } else if (id == kAID_R_FAKIECRUISE) {
        setControlState(CS_FakieCruise);
        setMotionState(MS_Ground);
    }
    if (cmd.WipeoutCmd.Reset || SurfaceType == eST_Reset) {
        IsResetFree = !cmd.WipeoutCmd.Reset;
        resetToPath(kResetHeight);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__22cWipeOutRecoverControli);
#ifdef SKIP_ASM
void cWipeOutRecoverControl::loseFocus(int next)
{
    scheduleBadReaction(1);
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", _GLOBAL_$I$gainFocus__15cWipeOutControli);
