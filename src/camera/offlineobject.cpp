#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "camera/camdirector.h"
#include "camera/camregion.h"
#include "camera/camfile.h"
#include "filesys.h"
#include "stdio.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("camera/offlineobject", loadCameraFile__FPPvPCc);
#ifdef SKIP_ASM
// Loads a camera file (.cml) if there is one.
void loadCameraFile(void** file, const char* name)
{
    char path[0x100];
    sprintf(path, "%s.cml", name);
    *file = 0;
    if (FILE_exists(path)) {
        *file = REAL__loadfileadr_(path, 0);
    }
}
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

INCLUDE_ASM("camera/offlineobject", _GLOBAL_$I$loadCameraFile__FPPvPCc);
