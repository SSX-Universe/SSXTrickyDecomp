#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bxaudio.h"
#include "camera/camdirector.h"
#include "camera/camregion.h"
#endif
#include "filesys.h"
#include "stdio.h"

INCLUDE_RODATA("_Unknown/tu_0016E4C0", D_0037FB98);

INCLUDE_ASM("_Unknown/tu_0016E4C0", loadCameraFile__FPPvPCc);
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
