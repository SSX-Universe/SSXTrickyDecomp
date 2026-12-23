#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "camera/camera.h"
#include "camera/camcontrol.h"
#include "_Unknown/tu_0016DF80.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016E518", func_0016E518__14cOfflineObjectPCci);
#ifdef SKIP_ASM
void* cOfflineObject::func_0016E518(const char* name, int kind)
{
    void* data = func_0016E248(&D_00336688, name, kind);
    if (data) {
        return data;
    }
    data = func_0016E248(&D_00336690, name, kind);
    if (data) {
        return data;
    }
    return func_0016E248(&D_00336698, name, kind);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E518", func_0016E588__14cOfflineObjectPCcT1i);
#ifdef SKIP_ASM
void* cOfflineObject::func_0016E588(const char* name, const char* suffix, int kind)
{
    void* data = func_0016E318(&D_00336688, name, suffix, kind);
    if (data) {
        return data;
    }
    data = func_0016E318(&D_00336690, name, suffix, kind);
    if (data) {
        return data;
    }
    data = func_0016E318(&D_00336698, name, suffix, kind);
    if (data) {
        return data;
    }
    return func_0016E518(name, kind);
}
#endif

INCLUDE_ASM("_Unknown/tu_0016E518", _GLOBAL_$I$func_0016E518__14cOfflineObjectPCci);
