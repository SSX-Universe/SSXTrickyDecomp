#include "common.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ai/ai.h"
#include "camera/camera.h"
#include "camera/camcontrol.h"
#include "camera/camfile.h"
#endif

INCLUDE_ASM("camera/offlineobject", find__14cOfflineObjectPCci);
#ifdef SKIP_ASM
void* cOfflineObject::find(const char* name, int kind)
{
    void* data = findRecord(&D_00336688, name, kind);
    if (data) {
        return data;
    }
    data = findRecord(&D_00336690, name, kind);
    if (data) {
        return data;
    }
    return findRecord(&D_00336698, name, kind);
}
#endif

INCLUDE_ASM("camera/offlineobject", findOfNode__14cOfflineObjectPCcT1i);
#ifdef SKIP_ASM
void* cOfflineObject::findOfNode(const char* name, const char* suffix, int kind)
{
    void* data = findRecordOfNode(&D_00336688, name, suffix, kind);
    if (data) {
        return data;
    }
    data = findRecordOfNode(&D_00336690, name, suffix, kind);
    if (data) {
        return data;
    }
    data = findRecordOfNode(&D_00336698, name, suffix, kind);
    if (data) {
        return data;
    }
    return find(name, kind);
}
#endif

INCLUDE_ASM("camera/offlineobject", _GLOBAL_$I$find__14cOfflineObjectPCci);
