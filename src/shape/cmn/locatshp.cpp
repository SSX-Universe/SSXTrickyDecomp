#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#include "string.h"
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_locatez);
#ifdef SKIP_ASM
// Compares the long name of each image, or its 4-character name when it has none.
SHAPE* SHAPE_locatez(void* file, const char* name)
{
    int count = func_002C2660(file);
    for (int i = 0; i < count; i++) {
        char shortName[8];
        char* imageName = SHAPE_longname(static_cast<SHAPE*>(SHAPE_pointer(file, i)));
        if (imageName == 0) {
            shortName[4] = 0;
            SHAPE_name(file, i, shortName);
            imageName = shortName;
        }
        if (libc__strcmp(imageName, name) == 0) {
            return static_cast<SHAPE*>(INLINESHAPE_pointer(file, i));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_locate);
#ifdef SKIP_ASM
SHAPE* SHAPE_locate(void* file, const char* name)
{
    return SHAPE_locatez(file, name);
}
#endif
