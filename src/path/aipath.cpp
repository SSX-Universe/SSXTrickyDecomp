#ifdef SKIP_ASM
#pragma implementation "aipath.h"
#endif
#include "common.h"
#include "path/pathsys.h"

// Descriptive names: the extra blocks that a rider's path has in the path data.
enum tAIPathBlock {
    kAIPathBlock_Attributes = 100,
    kAIPathBlock_IsResetPath = 101,
};

INCLUDE_ASM("path/aipath", populateDataWithDefaults__7cAIPath);
#ifdef SKIP_ASM
void cAIPath::populateDataWithDefaults()
{
    PathAttributes = 50;
    IsResetPath = true;
}
#endif

INCLUDE_ASM("path/aipath", populateData__7cAIPathPcii);
#ifdef SKIP_ASM
void cAIPath::populateData(char* data, int type, int size)
{
    if (type == kAIPathBlock_Attributes) {
        pathREAD_tInt32(&PathAttributes, data);
        return;
    }
    if (type == kAIPathBlock_IsResetPath) {
        pathREAD_tInt32(&IsResetPath, data);
    }
}
#endif

INCLUDE_ASM("path/aipath", getResetPos__C7cAIPathRf);
#ifdef SKIP_ASM
// Where a rider who falls at dist is put back: past any jump that covers dist, or to the reset zone around it.
t4Vector cAIPath::getResetPos(float& dist) const
{
    float start = dist;
    float pastJump = start;
    float reset = start;
    for (int i = 0; i < NumEvents; i++) {
        if (start < Events[i].ParamStart || Events[i].ParamEnd < start) {
            continue;
        }
        if (Events[i].Type == PE_Jump) {
            pastJump = Events[i].ParamEnd < pastJump ? pastJump : Events[i].ParamEnd;
        } else if (Events[i].Type == PE_ResetZoneStart) {
            reset = reset < Events[i].ParamStart ? reset : Events[i].ParamStart;
        } else if (Events[i].Type == PE_ResetZoneEnd) {
            reset = Events[i].ParamEnd < reset ? reset : Events[i].ParamEnd;
        }
    }
    if (reset != start) {
        dist = reset;
    } else {
        dist = pastJump;
    }
    return getPathPos(dist, 0);
}
#endif

INCLUDE_ASM("path/aipath", isResetPermitted__FP7cAIPathf);
#ifdef SKIP_ASM
bool isResetPermitted(cAIPath* path, float dist)
{
    for (int i = 0; i < path->NumEvents; i++) {
        if (dist < path->Events[i].ParamStart || path->Events[i].ParamEnd < dist) {
            continue;
        }
        if (path->Events[i].Type == PE_DisableReset) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("path/aipath", _GLOBAL_$I$populateDataWithDefaults__7cAIPath);
#ifdef SKIP_ASM
// Descriptive names: colours that the file makes and doesn't use.
static const t3Vector AIPathMagenta = t3Vector(1.0f, 0.0f, 1.0f);
static const t3Vector AIPathPurple = t3Vector(0.5f, 0.0f, 0.5f);
static const t3Vector AIPathBlue = t3Vector(0.0f, 0.0f, 1.0f);
static const t3Vector AIPathDarkBlue = t3Vector(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("path/aipath", getIsResetPath__C7cAIPath);

INCLUDE_ASM("path/aipath", getPathAttributes__C7cAIPath);

INCLUDE_RODATA("path/aipath", _vt$7cAIPath);

INCLUDE_ASM("path/aipath", __tf7cAIPath);
